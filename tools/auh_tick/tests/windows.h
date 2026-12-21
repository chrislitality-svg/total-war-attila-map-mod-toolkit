/* Minimal in-memory Win32 test double, included only by the Mac test build. */
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <wchar.h>
#include "esf_core.h"
typedef uint64_t ULONGLONG;
typedef uintptr_t ULONG_PTR;
typedef void *HANDLE,*LPVOID,*HMODULE;
typedef const void *LPCVOID;
typedef const wchar_t *LPCWSTR;
typedef wchar_t WCHAR;
typedef unsigned char BYTE;
typedef uint32_t DWORD;
typedef int LONG;
typedef struct {void *lpMinimumApplicationAddress,*lpMaximumApplicationAddress;} SYSTEM_INFO;
typedef struct {void *BaseAddress;size_t RegionSize;DWORD State;} MEMORY_BASIC_INFORMATION;
#define MEM_FREE 0x10000
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
static SYSTEM_INFO sys;
static MEMORY_BASIC_INFORMATION map[8];
static int calls;
static void GetSystemInfo(SYSTEM_INFO *s){*s=sys;}
static size_t VirtualQuery(LPCVOID p,MEMORY_BASIC_INFORMATION *m,size_t n){
 if(!calls)assert(p==sys.lpMinimumApplicationAddress);
 assert(++calls<9);
 for(int i=0;i<8;i++)if(map[i].State&&map[i].BaseAddress==p){*m=map[i];return n;}
 return 0;
}
static void memory(U mb){
 calls=0;
 sys=(SYSTEM_INFO){(void*)0x10000,(void*)(uintptr_t)(mb*MIB+0xffff)};
 map[0]=(MEMORY_BASIC_INFORMATION){sys.lpMinimumApplicationAddress,mb*MIB,MEM_FREE};
}
#define WINAPI
#define __declspec(x)
#define __cdecl
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#define GENERIC_READ 1
#define GENERIC_WRITE 2
#define FILE_SHARE_DELETE 4
#define OPEN_EXISTING 1
#define CREATE_NEW 2
#define FILE_ATTRIBUTE_REPARSE_POINT 1
#define FILE_ATTRIBUTE_DIRECTORY 2
#define FILE_ATTRIBUTE_NORMAL 0
#define FILE_FLAG_OPEN_REPARSE_POINT 0
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 2
#define HEAP_ZERO_MEMORY 0
#define ERROR_NO_MORE_FILES 18
#define WC_ERR_INVALID_CHARS 0
#define CP_UTF8 65001
#define GET_MODULE_HANDLE_EX_FLAG_PIN 1
#define GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS 4
#define WAIT_TIMEOUT 258
#define FILE_NOTIFY_CHANGE_FILE_NAME 1
#define FILE_NOTIFY_CHANGE_SIZE 8
#define FILE_NOTIFY_CHANGE_LAST_WRITE 16
#define FALSE 0
#define HeapAlloc(h,f,n) calloc(1,n)
#define HeapFree(h,f,p) free(p)
#define lstrlenW(s) ((int)wcslen(s))
#define lstrlenA(s) ((int)strlen(s))
#define lstrcpyW wcscpy
#define lstrcatW wcscat
#define lstrcpyA strcpy
#define lstrcatA strcat
#define lstrcmpA strcmp
#define lstrcmpW wcscmp
#define lstrcmpiW wcscmp
#define GetModuleHandleExW(a,b,c) ((void)(c),1)
#define CreateThread(a,b,f,d,e,g) ((f)(d),(HANDLE)1)
#define InterlockedIncrement(x) (++*(x))
#define InterlockedExchange(x,v) (*(x)=v)
static int InterlockedCompareExchange(volatile LONG*p,int n,int v){int old=*p;if(old==v)*p=n;return old;}
typedef struct {DWORD dwLowDateTime,dwHighDateTime;} FILETIME;
typedef union {struct {DWORD LowPart,HighPart;}; ULONGLONG QuadPart;} ULARGE_INTEGER;
typedef struct {
 DWORD nNumberOfLinks,dwFileAttributes,nFileSizeHigh,nFileSizeLow,dwVolumeSerialNumber,nFileIndexLow,nFileIndexHigh;
 FILETIME ftLastWriteTime;
} BY_HANDLE_FILE_INFORMATION;
typedef struct {WCHAR cFileName[128]; FILETIME ftLastWriteTime; DWORD nFileSizeLow,nFileSizeHigh,dwFileAttributes;} WIN32_FIND_DATAW;
typedef struct {WCHAR name[128];char data[512];DWORD stamp,idx,pos;} File;
static File files[12];
static int changed,fail_commit,writes,find_idx;
static DWORD now_tick;
static File *lookup(LPCWSTR path){
 for(int i=0;i<12;i++)if(!wcscmp(files[i].name,path))return &files[i];
 return NULL;
}
static File *putfile(LPCWSTR path,const char *s,DWORD stamp){
 File*f=lookup(path);if(!f)f=lookup(L"");
 assert(f);wcscpy(f->name,path);strcpy(f->data,s);f->stamp=stamp;
 f->idx=(DWORD)(f-files+1);f->pos=0;return f;
}
#define SAVE L"D\\The Creative Assembly\\Attila\\save_games\\My Save.save"
#define REQ L"D\\xiyu\\esf_req.txt"
#define RES L"D\\xiyu\\esf_res.txt"
static HANDLE CreateFileW(LPCWSTR path,int mode,int share,void*sa,int create,int flags,void*template){
 File*f=lookup(path);
 if(create==CREATE_NEW){
    if(f)return INVALID_HANDLE_VALUE;
    if(wcsstr(path,L"save_games"))writes++;
    f=putfile(path,"",125);
 }
 if(!f)return INVALID_HANDLE_VALUE;
 f->pos=0;return f;
}
static void CloseHandle(HANDLE h){}
static int GetFileInformationByHandle(HANDLE h,BY_HANDLE_FILE_INFORMATION*x){
 File*f=h;if(h==INVALID_HANDLE_VALUE)return 0;
 *x=(BY_HANDLE_FILE_INFORMATION){1,0,0,(DWORD)strlen(f->data),9,f->idx,0,{f->stamp,0}};
 return 1;
}
static int ReadFile(HANDLE h,void*b,DWORD n,DWORD*got,void*x){
 File*f=h;assert(f->pos+n<=strlen(f->data));memcpy(b,f->data+f->pos,n);f->pos+=n;*got=n;return 1;
}
static int WriteFile(HANDLE h,const void*b,DWORD n,DWORD*got,void*x){
 File*f=h;assert(f->pos+n<sizeof f->data);memcpy(f->data+f->pos,b,n);f->pos+=n;f->data[f->pos]=0;*got=n;return 1;
}
static int FlushFileBuffers(HANDLE h){return 1;}
static void DeleteFileW(LPCWSTR path){File*f=lookup(path);if(f)*f=(File){0};}
static int MoveFileExW(LPCWSTR a,LPCWSTR b,int flags){
 if(fail_commit&&!wcscmp(b,SAVE))return 0;
 File*f=lookup(a);assert(f);DeleteFileW(b);wcscpy(f->name,b);return 1;
}
static int FindNextFileW(HANDLE h,WIN32_FIND_DATAW*w){
 while(find_idx<12){
    File*f=&files[find_idx++];
    if(!wcsstr(f->name,L"save_games"))continue;
    *w=(WIN32_FIND_DATAW){0};wcscpy(w->cFileName,wcsrchr(f->name,L'\\')+1);
    w->ftLastWriteTime.dwLowDateTime=f->stamp;w->nFileSizeLow=(DWORD)strlen(f->data);return 1;
 }
 return 0;
}
static HANDLE FindFirstFileW(LPCWSTR p,WIN32_FIND_DATAW*w){find_idx=0;return FindNextFileW(NULL,w)?(HANDLE)1:INVALID_HANDLE_VALUE;}
static void FindClose(HANDLE h){}
static DWORD GetLastError(void){return ERROR_NO_MORE_FILES;}
static HANDLE FindFirstChangeNotificationW(LPCWSTR p,int sub,int flags){changed=0;return (HANDLE)2;}
static int WaitForSingleObject(HANDLE h,int ms){return changed?0:WAIT_TIMEOUT;}
static void FindCloseChangeNotification(HANDLE h){}
static void GetSystemTimeAsFileTime(FILETIME*t){*t=(FILETIME){105,0};}
static int CompareFileTime(const FILETIME*a,const FILETIME*b){return (int)a->dwLowDateTime-(int)b->dwLowDateTime;}
static DWORD GetTickCount(void){return now_tick;}
static void Sleep(DWORD n){now_tick+=n;}
static DWORD GetEnvironmentVariableW(LPCWSTR name,WCHAR*dst,int cap){wcscpy(dst,L"D");return 1;}
static int WideCharToMultiByte(int cp,int flags,LPCWSTR p,int len,char*b,int max,void*x,void*y){
 int n=snprintf(b,max,"%ls",p);return n<0||n>=max?0:n+1;
}
/* mech152: recovery save (exercised for real by rec_test.exe under wine; these only let the host tests compile) */
#define FILE_WRITE_ATTRIBUTES 0x100
static int SetFileTime(HANDLE h,const FILETIME*a,const FILETIME*b,const FILETIME*c){(void)h;(void)a;(void)b;(void)c;return 1;}
