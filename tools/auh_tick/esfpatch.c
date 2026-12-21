/* Win32 only. No Lua calls and no engine object access on the worker. */
#include <windows.h>
#include "esf_core.h"
/* Use a wide exclusive limit: a 32-bit region may end at 0x100000000.
   A partial scan is not evidence that a reload is safe. */
static U free_block_mb(void){
 SYSTEM_INFO si; MEMORY_BASIC_INFORMATION m;
 GetSystemInfo(&si);
 ULONGLONG pos=(ULONG_PTR)si.lpMinimumApplicationAddress;
 ULONGLONG end=(ULONGLONG)(ULONG_PTR)si.lpMaximumApplicationAddress+1,best=0;
 while(pos<end){
    if(VirtualQuery((LPCVOID)(ULONG_PTR)pos,&m,sizeof m)!=sizeof m)return 0;
    ULONGLONG base=(ULONG_PTR)m.BaseAddress,next=base+m.RegionSize;
    if(base>pos||next<=pos)return 0;
    if(next>end)next=end;
    if(m.State==MEM_FREE&&next-pos>best)best=next-pos;
    pos=next;
 }
 return (U)(best/MIB);
}
void xlog(const char*,...);
#define BAD INVALID_HANDLE_VALUE
#define REPLACE (MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)
#define CAP 768
#define CHECK(x,msg) do{if(!(x)){why=msg;goto done;}}while(0)
static volatile LONG busy,serial;
/* Protected by busy. The pinned module survives the next Lua VM. */
static U commits;
void *reserve_bytes(Pool*p,U n){
 if(n>360*MIB-p->live)return NULL;
 U*b=HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,n+8);
 if(!b)return NULL;
 *b=n;p->live+=n;if(p->peak<p->live)p->peak=p->live;
 return b+2;
}
void release_bytes(Pool*p,void*q){
 if(q){U*b=(U*)q-2;p->live-=*b;HeapFree(GetProcessHeap(),0,b);}
}
static int join(WCHAR*dst,const WCHAR*a,const WCHAR*b){
 if(lstrlenW(a)+lstrlenW(b)>=CAP)return 0;
 lstrcpyW(dst,a);lstrcatW(dst,b);return 1;
}
static HANDLE reader(WCHAR*path,DWORD share){
 return CreateFileW(path,GENERIC_READ,share,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
}
static int info(HANDLE h,BY_HANDLE_FILE_INFORMATION*x){
 return GetFileInformationByHandle(h,x)&&x->nNumberOfLinks==1&&
    !(x->dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))&&
    !x->nFileSizeHigh&&x->nFileSizeLow&&x->nFileSizeLow<=MAX_SAVE;
}
static int write_new(WCHAR*path,Buf b){
 HANDLE h=CreateFileW(path,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
 if(h==BAD)return 0;
 DWORD n;int ok=WriteFile(h,b.p,b.n,&n,NULL)&&n==b.n&&FlushFileBuffers(h);
 CloseHandle(h);if(!ok)DeleteFileW(path);return ok;
}
static int same(HANDLE h,Buf b){
 BYTE tmp[8192];DWORD n;BY_HANDLE_FILE_INFORMATION f;
 if(!info(h,&f)||f.nFileSizeLow!=b.n)return 0;
 for(U i=0;i<b.n;){
    U z=b.n-i<sizeof tmp?b.n-i:sizeof tmp;
    if(!ReadFile(h,tmp,z,&n,NULL)||n!=z)return 0;
    for(U j=0;j<z;j++)if(tmp[j]!=b.p[i+j])return 0;
    i+=z;
 }
 return 1;
}
typedef struct {WCHAR path[CAP];FILETIME stamp;DWORD len;} Candidate;
static int newest(WCHAR*dir,FILETIME cutoff,Candidate*c){
 WCHAR pat[CAP];WIN32_FIND_DATAW f;int tie=0,changed=0;c->stamp=cutoff;c->len=0;
 if(!join(pat,dir,L"*.save"))return 0;
 HANDLE h=FindFirstFileW(pat,&f);if(h==BAD)return 0;
 do{
    int n=lstrlenW(f.cFileName);
    if(n<=5||lstrcmpiW(f.cFileName+n-5,L".save"))continue;
    if(CompareFileTime(&f.ftLastWriteTime,&cutoff)>0)changed++;
    int cmp=CompareFileTime(&f.ftLastWriteTime,&c->stamp);
    if(cmp==0)tie=1;
    if(cmp<=0)continue;
    c->stamp=f.ftLastWriteTime;tie=0;
    c->len=!f.nFileSizeHigh&&f.nFileSizeLow<=MAX_SAVE&&
        !(f.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
        join(c->path,dir,f.cFileName)?f.nFileSizeLow:0;
 }while(FindNextFileW(h,&f));
 int complete=GetLastError()==ERROR_NO_MORE_FILES;
 FindClose(h);return complete&&changed==1&&!tie&&c->len;
}
static int matches(Candidate*a,Candidate*b){
 return a->len==b->len&&!CompareFileTime(&a->stamp,&b->stamp)&&!lstrcmpW(a->path,b->path);
}
static int parse(char*b,char**v,Request*r){
 for(U i=0;i<6;i++){
    v[i]=b;
    while((*b>='0'&&*b<='9')||(*b>='a'&&*b<='z')||(*b>='A'&&*b<='Z')||*b=='_')b++;
    if(b==v[i]||b-v[i]>96||(*b!=(i==5?0:' ')))return 0;
    *b++=0;
 }
 for(char*t=v[5];*t;t++){
    if(*t<'0'||*t>'9'||r->turn>100000)return 0;
    r->turn=r->turn*10+*t-'0';
 }
 r->region=v[2];r->faction=v[3];r->player=v[4];
 return r->turn>0;
}
/* mech132: "<id> names <player> <turn> <cqi:fam:fore:old>[,...]" (decimal ids, fore 0 keeps;
   mech151: fam 0 keeps the family slot empty, then fore is required). */
static int digits(char**b,U*out,char stop){
 U x=0,n=0;
 while(**b>='0'&&**b<='9'){if(x>214748364u||n>10)return 0;x=x*10+(*(*b)++-'0');n++;}
 if(!n||**b!=stop)return 0;
 if(stop)(*b)++;
 *out=x;return 1;
}
static int parse_names(char*b,char**v,Request*r){
 for(U i=0;i<4;i++){
    v[i]=b;
    while((*b>='0'&&*b<='9')||(*b>='a'&&*b<='z')||(*b>='A'&&*b<='Z')||*b=='_')b++;
    if(b==v[i]||b-v[i]>96||*b!=' ')return 0;
    *b++=0;
 }
 if(lstrcmpA(v[1],"names"))return 0;
 for(char*t=v[3];*t;t++){
    if(*t<'0'||*t>'9'||r->turn>100000)return 0;
    r->turn=r->turn*10+*t-'0';
 }
 r->player=r->faction=v[2];r->region=NULL;r->nfix=0;
 for(;;){
    if(r->nfix>=MAX_FIX)return 0;
    NameFix*f=r->fix+r->nfix++;
    if(!digits(&b,&f->cqi,':')||!digits(&b,&f->fam,':')||!digits(&b,&f->fore,':'))return 0;
    char*q=b;while(*q>='0'&&*q<='9')q++;
    char stop=*q;
    if((stop!=','&&stop!=0)||!digits(&b,&f->old,stop))return 0;
    if(!f->cqi||!f->old||(!f->fam&&!f->fore))return 0;
    if(!stop)break;
 }
 return r->turn>0;
}
/* At most one watch, retired on check or the next request. The watch
   also catches a save created and removed between commit and polling. */
static struct {
 char id[97]; WCHAR dir[CAP]; Candidate file; FILETIME cutoff;
 BY_HANDLE_FILE_INFORMATION info;
 HANDLE watch;
} last;
static void forget(void){
 if(last.watch&&last.watch!=BAD)FindCloseChangeNotification(last.watch);
 last.watch=NULL;last.id[0]=0;
}
static int still_latest(void){
 Candidate cur;BY_HANDLE_FILE_INFORMATION f;
 if(!last.watch||last.watch==BAD)return 0;
 HANDLE h=reader(last.file.path,0);
 if(h==BAD){xlog("esf check %s: cannot open save err=%lu",last.id,(unsigned long)GetLastError());return 0;}
 /* mech118d diagnostics: evaluate every condition and log which failed. */
 int a=info(h,&f);
 int vol=a&&f.dwVolumeSerialNumber==last.info.dwVolumeSerialNumber;
 int idx=a&&f.nFileIndexLow==last.info.nFileIndexLow&&f.nFileIndexHigh==last.info.nFileIndexHigh;
 int len=a&&f.nFileSizeLow==last.file.len;
 int stamp=a&&!CompareFileTime(&f.ftLastWriteTime,&last.file.stamp);
 int nw=newest(last.dir,last.cutoff,&cur);
 int mt=nw&&matches(&last.file,&cur);
 int quiet=WaitForSingleObject(last.watch,0)==WAIT_TIMEOUT;
 /* mech118d 12-16: under Wine the directory watch fires for our own commit
    rename (delivered late), so "quiet" is logged only. The identity checks
    (same file index, stamp, size, still the newest .save) already prove the
    file quick_load will pick is the one we wrote. */
 int ok=a&&vol&&idx&&len&&stamp&&nw&&mt;
 xlog("esf check %s: info=%d vol=%d idx=%d len=%d stamp=%d newest=%d match=%d quiet=%d -> %d (idx %08lx%08lx/%08lx%08lx t %08lx%08lx/%08lx%08lx)",
    last.id,a,vol,idx,len,stamp,nw,mt,quiet,ok,
    (unsigned long)f.nFileIndexHigh,(unsigned long)f.nFileIndexLow,(unsigned long)last.info.nFileIndexHigh,(unsigned long)last.info.nFileIndexLow,
    (unsigned long)f.ftLastWriteTime.dwHighDateTime,(unsigned long)f.ftLastWriteTime.dwLowDateTime,
    (unsigned long)last.file.stamp.dwHighDateTime,(unsigned long)last.file.stamp.dwLowDateTime);
 CloseHandle(h);return ok;
}
/* Second call on the Lua thread, no engine API or worker turnaround.
   Only append the exact UTF-8 path to a fresh "<id> check" challenge. */
static int check_request(void){
 WCHAR path[CAP],env[CAP];char buf[128],utf[CAP*3+2];DWORD n;
 if(!last.id[0])return 0;
 n=GetEnvironmentVariableW(L"LOCALAPPDATA",env,CAP);
 if(!n||n>=CAP||!join(path,env,L"\\xiyu\\esf_req.txt"))return 0;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
 if(h==BAD)return 0;
 BY_HANDLE_FILE_INFORMATION meta;
 DWORD len=lstrlenA(last.id);
 int check=info(h,&meta)&&meta.nFileSizeLow==len+6&&
    ReadFile(h,buf,len+6,&n,NULL)&&n==len+6;
 if(check){
    buf[n]=0;check=!lstrcmpA(buf+len," check");buf[len]=0;
    check=check&&!lstrcmpA(buf,last.id);
 }
 if(!check)xlog("esf check: challenge mismatch for %s (size %lu)",last.id,(unsigned long)meta.nFileSizeLow);
 if(check){
    utf[0]='\n';
    int bytes=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,last.file.path,-1,utf+1,sizeof utf-1,NULL,NULL);
    if(bytes&&free_block_mb()>=800&&still_latest())
       WriteFile(h,utf,bytes,&n,NULL); /* newline + path without NUL, Lua compares all bytes */
 }
 CloseHandle(h);
 return check;
}
static void number(char*line,U v){
 char digits[12];int i=11;digits[i]=0;
 do{digits[--i]='0'+v%10;v/=10;}while(v);
 lstrcatA(line,digits+i);
}
/* mech152: a copy of a committed capital move under its own name, dated 2 s before the
   request so newest()/still_latest() never count it. quick_load and later autosaves or
   manual saves never write this name, so the move survives when no reload happens. */
static int save_recovery(WCHAR*dir,Buf b,FILETIME cutoff){
 WCHAR dst[CAP],tmp[CAP];ULARGE_INTEGER t;FILETIME ft;
 if(!join(dst,dir,L"\u5929\u4e0b\u5927\u540c_\u9077\u90fd\u5b58\u6a94.save")||!join(tmp,dst,L".auh_tmp"))return 0;
 DeleteFileW(tmp);
 if(!write_new(tmp,b))return 0;
 t.LowPart=cutoff.dwLowDateTime;t.HighPart=cutoff.dwHighDateTime;t.QuadPart-=20000000;
 ft.dwLowDateTime=t.LowPart;ft.dwHighDateTime=t.HighPart;
 HANDLE h=CreateFileW(tmp,FILE_WRITE_ATTRIBUTES,0,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
 int ok=h!=BAD&&SetFileTime(h,NULL,NULL,&ft);
 if(h!=BAD)CloseHandle(h);
 if(!ok||!MoveFileExW(tmp,dst,REPLACE)){DeleteFileW(tmp);return 0;}
 return 1;
}
static void reply(WCHAR*base,char*id,const char*why,WCHAR*path,U mb,int keep){
 WCHAR dst[CAP],tmp[CAP];char line[3300];int n;
 if(!join(dst,base,L"esf_res.txt")||!join(tmp,base,L"esf_res.tmp"))return;
 lstrcpyA(line,id);lstrcatA(line,why?" fail ":" ok ");
 if(why){
    lstrcatA(line,why);
    if(!lstrcmpA(why,"lowmem")){lstrcatA(line," ");number(line,mb);}
 }
 else{
    n=lstrlenA(line);
    if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path,-1,line+n,sizeof(line)-n-64,NULL,NULL))return;
    lstrcatA(line," commits=");number(line,commits);
    lstrcatA(line," freeblk=");number(line,mb);
    if(keep>=0){lstrcatA(line," keep=");number(line,(U)keep);}
 }
 lstrcatA(line,"\n");
 if(write_new(tmp,(Buf){(Byte*)line,lstrlenA(line)})){
    for(int i=0;i<10;i++){if(MoveFileExW(tmp,dst,REPLACE))return;Sleep(25);}
    DeleteFileW(tmp);
 }
 xlog("esf: cannot publish result");
}
static DWORD WINAPI worker(LPVOID unused){
 (void)unused;
 WCHAR env[CAP],base[CAP],req[CAP],dir[CAP],tmp[CAP],bak[CAP],stage[CAP];
 Candidate c,again;BY_HANDLE_FILE_INFORMATION meta,orig,now;
 HANDLE request=BAD,h=BAD,th=BAD,bh=BAD;
 char line[640],*v[6],*id=NULL;Request r={0};DWORD got,start=GetTickCount();
 U mb=0;int has_tmp=0,has_stage=0,keep=-1;Pool pool={0};Buf in={0},file={0},expected={0},disk={0};
 const char*why="request";LONG seq=InterlockedIncrement(&serial);
 int logit=seq<=20||seq%100==0;
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",env,CAP);
 CHECK(n&&n<CAP&&join(base,env,L"\\xiyu\\")&&join(req,base,L"esf_req.txt"),"request path");
 request=reader(req,0);
 CHECK(info(request,&meta)&&meta.nFileSizeLow<sizeof line&&ReadFile(request,line,meta.nFileSizeLow,&got,NULL)&&got==meta.nFileSizeLow,"request read");
 line[got]=0;
 {char*q=line;while(*q&&*q!=' ')q++;
  int is_names=q[0]==' '&&q[1]=='n'&&q[2]=='a'&&q[3]=='m'&&q[4]=='e'&&q[5]=='s'&&q[6]==' ';
  keep=is_names?-1:0;
  CHECK((U)lstrlenA(line)==got,"request format");
  if(is_names){CHECK(parse_names(line,v,&r),"request format");id=v[0];}
  else{CHECK(parse(line,v,&r),"request format");id=v[0];
       CHECK(!lstrcmpA(v[1],"move")&&!lstrcmpA(r.player,r.faction),"unsupported request");}}
 FILETIME clock;GetSystemTimeAsFileTime(&clock);
 ULARGE_INTEGER a,b;a.LowPart=clock.dwLowDateTime;a.HighPart=clock.dwHighDateTime;
 b.LowPart=meta.ftLastWriteTime.dwLowDateTime;b.HighPart=meta.ftLastWriteTime.dwHighDateTime;
 CHECK(a.QuadPart>=b.QuadPart&&a.QuadPart-b.QuadPart<50000000,"stale request");
 CHECK((mb=free_block_mb())>=400,"lowmem");
 n=GetEnvironmentVariableW(L"APPDATA",env,CAP);
 CHECK(n&&n<CAP&&join(dir,env,L"\\The Creative Assembly\\Attila\\save_games\\"),"save path");
 if(logit)xlog("esf %s: waiting for closed save",id);
 while(GetTickCount()-start<40000){
    Sleep(200);
    if(!newest(dir,meta.ftLastWriteTime,&c))continue;
    Sleep(500);
    if(!newest(dir,meta.ftLastWriteTime,&again)||!matches(&c,&again))continue;
    h=reader(c.path,0);if(h==BAD)continue;
    if(info(h,&orig)&&orig.nFileSizeLow==c.len&&!CompareFileTime(&orig.ftLastWriteTime,&c.stamp))break;
    CloseHandle(h);h=BAD;
 }
 CHECK(h!=BAD,"no stable save");
 CHECK(join(tmp,c.path,L".auh_tmp")&&join(bak,c.path,L".auh_bak")&&join(stage,c.path,L".auh_bak.tmp"),"long path");
 CHECK((mb=free_block_mb())>=400,"lowmem");
 in.n=c.len;in.p=reserve_bytes(&pool,in.n);
 CHECK(in.p&&ReadFile(h,in.p,in.n,&got,NULL)&&got==in.n,"read");
 if(logit)xlog("esf %s: check headers, decode, edit and encode (%u bytes)",id,in.n);
 why=process_save(&pool,in,&r,&file,&expected);if(why)goto done;
 CHECK((mb=free_block_mb())>=400,"lowmem");
 CHECK(write_new(tmp,file),"write tmp");has_tmp=1;
 if(logit)xlog("esf %s: verify temporary save",id);
 th=reader(tmp,FILE_SHARE_DELETE);
 CHECK(info(th,&now)&&now.nFileSizeLow==file.n,"tmp size");
 disk.n=file.n;disk.p=reserve_bytes(&pool,disk.n);
 CHECK(disk.p&&ReadFile(th,disk.p,disk.n,&got,NULL)&&got==disk.n,"tmp read");
 for(U i=0;i<disk.n;i++)CHECK(file.p[i]==disk.p[i],"tmp differs");
 why=verify_save(&pool,disk,&r,expected);if(why)goto done;
 if(logit)xlog("esf %s: backup and check source again",id);
 CHECK((mb=free_block_mb())>=400,"lowmem");
 CHECK(write_new(stage,in),"backup write");has_stage=1;
 bh=reader(stage,FILE_SHARE_DELETE);CHECK(same(bh,in),"backup verify");
 CHECK(MoveFileExW(stage,bak,REPLACE),"backup rename");has_stage=0;
 CloseHandle(h);h=reader(c.path,FILE_SHARE_DELETE);
 CHECK(info(h,&now)&&now.dwVolumeSerialNumber==orig.dwVolumeSerialNumber&&
       now.nFileIndexLow==orig.nFileIndexLow&&now.nFileIndexHigh==orig.nFileIndexHigh&&same(h,in),"source changed");
 CHECK(newest(dir,meta.ftLastWriteTime,&again)&&matches(&c,&again)&&GetTickCount()-start<53000,"late or superseded");
 CHECK((mb=free_block_mb())>=400,"lowmem");
 /* mech118c: capture the temp's identity first (a rename keeps the file
    index and write time), then close every handle on both names. Classic
    rename-with-replace fails while the destination is open, even with
    FILE_SHARE_DELETE (seen under Wine 12-16, likely on Windows too). */
 BY_HANDLE_FILE_INFORMATION tinfo;int have_t=info(th,&tinfo);
 CloseHandle(th);th=BAD;CloseHandle(bh);bh=BAD;CloseHandle(h);h=BAD;
 {int moved=0;DWORD err=0;
  for(int i=0;i<8&&!moved;i++){moved=MoveFileExW(tmp,c.path,REPLACE);if(!moved){err=GetLastError();Sleep(50);}}
  if(!moved)xlog("esf %s: commit rename failed err=%lu",id,(unsigned long)err);
  CHECK(moved,"commit");}
 has_tmp=0;why=NULL;
 ++commits;
 if(keep==0){keep=save_recovery(dir,file,meta.ftLastWriteTime);if(logit)xlog("esf %s: recovery save %s",id,keep?"written":"FAILED");}
 last.watch=FindFirstChangeNotificationW(dir,FALSE,FILE_NOTIFY_CHANGE_FILE_NAME|
                    FILE_NOTIFY_CHANGE_SIZE|FILE_NOTIFY_CHANGE_LAST_WRITE);
 lstrcpyA(last.id,id);lstrcpyW(last.dir,dir);last.cutoff=meta.ftLastWriteTime;
 lstrcpyW(last.file.path,c.path);last.file.len=file.n;
 /* The renamed temp keeps its identity, so a replacement at this path
    cannot pass check_request. */
 if(have_t){last.info=tinfo;last.file.stamp=tinfo.ftLastWriteTime;}
 else forget();
done:
 if(h!=BAD)CloseHandle(h);
 if(th!=BAD)CloseHandle(th);
 if(bh!=BAD)CloseHandle(bh);
 if(has_tmp)DeleteFileW(tmp);
 if(has_stage)DeleteFileW(stage);
 release_bytes(&pool,in.p);release_bytes(&pool,file.p);release_bytes(&pool,disk.p);release_bytes(&pool,expected.p);
 if(logit)xlog("esf: %s peak=%u live=%u elapsed=%lu",why?why:"committed",pool.peak,pool.live,GetTickCount()-start);
 if(request!=BAD)CloseHandle(request);
 if(id)reply(base,id,why,c.path,why?mb:free_block_mb(),keep);
 InterlockedExchange(&busy,0);return 0;
}
__declspec(dllexport) int __cdecl auh_esf_run(void*L){
 (void)L;
 if(InterlockedCompareExchange(&busy,1,0))return 0;
 int checked=check_request();
 forget();
 if(checked){InterlockedExchange(&busy,0);return 0;}
 HMODULE module;HANDLE h=NULL;
 if(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN|GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,(LPCWSTR)(void*)worker,&module))
    h=CreateThread(NULL,0,worker,NULL,0,NULL);
 if(h)CloseHandle(h);else InterlockedExchange(&busy,0);
 return 0;
}
