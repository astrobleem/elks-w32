/* Independent PE32 witness: process-owned GlobalAlloc objects. */
#include "win32.h"
extern DWORD WINAPI GlobalAlloc(UINT,UINT);
extern char *WINAPI GlobalLock(DWORD);
extern BOOL WINAPI GlobalUnlock(DWORD);
extern DWORD WINAPI GlobalFree(DWORD);
extern DWORD WINAPI LocalAlloc(UINT,UINT);
extern DWORD WINAPI LocalFree(DWORD);
extern DWORD WINAPI GetLastError(void);
extern int WINAPI lstrlenA(const char *);
extern char *WINAPI lstrcpynA(char *,const char *,int);
extern int WINAPI lstrcmpA(const char *,const char *);
static void need(int b,UINT code){if(!b)ExitProcess(code);}
void entry(void)
{
    DWORD h,f,discard,local,slots[4];char *p;unsigned i;
#ifdef BAD_STALE
    f=GlobalAlloc(0,8);need(f!=0,90);p=(char*)f;need(!GlobalFree(f),91);
    need(*(volatile unsigned char *)p==0,92);ExitProcess(99);
#elif defined(BAD_UNLOCKED)
    h=GlobalAlloc(2,8);p=GlobalLock(h);need(h&&p,93);need(!GlobalUnlock(h),94);
    need(*(volatile unsigned char *)p==0,95);ExitProcess(99);
#elif defined(BAD_GLOBAL_EDGE)
    f=GlobalAlloc(0,8);need(f!=0,96);p=(char*)f;
    need(*(volatile unsigned char *)(p+8)==0,97);ExitProcess(99);
#endif
    need(!GlobalAlloc(0x4000u,4)&&GetLastError()==87,20);
    need(!GlobalAlloc(2u,8193u)&&GetLastError()==8,21);
    f=GlobalAlloc(0x40u,16);need(!!f,22);p=(char*)f;
    need(!lstrlenA(p),23);need(p[15]==0,24);
    need(lstrcpynA(p,"Fixed",16)==p&&!lstrcmpA(p,"Fixed"),25);
    need(GlobalLock(f)==p&&GlobalUnlock(f),26);
    need(!GlobalFree(f)&&!GlobalLock(f)&&GetLastError()==6,27);
    h=GlobalAlloc(0x2042u,32);need(h&&h!=f,28);p=GlobalLock(h);
    need(p&&p!=(char*)h&&GlobalLock(h)==p,29);
    need(!lstrlenA(p)&&lstrcpynA(p,"Movable",32)==p,30);
    need(GlobalUnlock(h)&&!GlobalUnlock(h)&&!GetLastError(),31);
    need(!GlobalUnlock(h)&&GetLastError()==158,32);
    need(GlobalLock(h)==p&&!lstrcmpA(p,"Movable"),33);
    need(!GlobalFree(h)&&!GlobalLock(h)&&GetLastError()==6,34);
    discard=GlobalAlloc(2,0);need(discard&&!GlobalLock(discard)&&GetLastError()==157,35);
    need(!GlobalFree(discard)&&!GlobalFree(0),36);
    local=LocalAlloc(0x42u,16);need(local&&!GlobalLock(local)&&GetLastError()==6,37);
    need(GlobalFree(local)==local&&GetLastError()==6&&!LocalFree(local),38);
    f=GlobalAlloc(0,16);need(f&&LocalFree(f)==f&&GetLastError()==6&&!GlobalFree(f),39);
    for(i=0;i<4;++i){slots[i]=GlobalAlloc(2,1);need(slots[i]!=0,40);}
    need(!GlobalAlloc(2,1)&&GetLastError()==8,41);
    for(i=0;i<3;++i)need(!GlobalFree(slots[i]),42);
    /* One ordinary allocation is intentionally left to process teardown. */
    ExitProcess(74);
}
