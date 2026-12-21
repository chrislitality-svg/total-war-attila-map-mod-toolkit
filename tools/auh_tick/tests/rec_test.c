/* mech152: recovery save under real Win32 (run with wine): it must exist with the edited bytes,
   be dated before the request, and never be picked by newest() (so the reload check still passes). */
#include "../esfpatch.c"
#include <stdio.h>
void xlog(const char*f,...){(void)f;}
static void put_file(WCHAR*p,const char*s){HANDLE h=CreateFileW(p,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,0,NULL);DWORD n;WriteFile(h,s,lstrlenA(s),&n,NULL);CloseHandle(h);}
int main(void){
 WCHAR dir[CAP],a[CAP],req[CAP],autos[CAP],rec[CAP];FILETIME cutoff;
 GetTempPathW(CAP,dir);lstrcatW(dir,L"m152t\\");CreateDirectoryW(dir,NULL);
 join(a,dir,L"old_manual.save");put_file(a,"old");Sleep(1100);
 join(req,dir,L"req.txt");put_file(req,"x");
 HANDLE h=CreateFileW(req,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
 BY_HANDLE_FILE_INFORMATION m;GetFileInformationByHandle(h,&m);CloseHandle(h);cutoff=m.ftLastWriteTime;
 Sleep(1100);join(autos,dir,L"auto_save.save");put_file(autos,"edited-autosave");
 Buf b={(Byte*)"edited-autosave",15};
 for(int round=0;round<2;round++){
    if(!save_recovery(dir,b,cutoff)){puts("FAIL write");return 1;}
    join(rec,dir,L"天下大同_遷都存檔.save");
    h=CreateFileW(rec,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    if(h==BAD){puts("FAIL missing");return 2;}
    BY_HANDLE_FILE_INFORMATION r;GetFileInformationByHandle(h,&r);
    int same_bytes=same(h,b);CloseHandle(h);
    if(!same_bytes){puts("FAIL bytes");return 3;}
    if(CompareFileTime(&r.ftLastWriteTime,&cutoff)>=0){puts("FAIL not older than request");return 4;}
    Candidate c;
    if(!newest(dir,cutoff,&c)){puts("FAIL newest refused (recovery counted)");return 5;}
    int n=lstrlenW(c.path);
    if(n<14||lstrcmpiW(c.path+n-14,L"auto_save.save")){puts("FAIL newest picked another file");return 6;}
 }
 WIN32_FIND_DATAW f;WCHAR pat[CAP];join(pat,dir,L"*.auh_tmp");
 if(FindFirstFileW(pat,&f)!=BAD){puts("FAIL temp left");return 7;}
 puts("rec_test OK: recovery written twice, edited bytes, dated before the request, newest() still picks the autosave, no temp left");
 return 0;
}
