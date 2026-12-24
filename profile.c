/* Original console PE32 witness for explicit guest Win.ini state. */
#include "win32.h"
extern DWORD WINAPI GetProfileStringA(const char*,const char*,const char*,char*,DWORD);
extern DWORD WINAPI GetLastError(void);
extern int WINAPI lstrcmpA(const char*,const char*);
static char out[256];
static void need(int ok,UINT n){if(!ok)ExitProcess(n);}
static void __attribute__((noinline)) put(volatile char *p,char ch){*p=ch;}
static unsigned __attribute__((noinline)) byte(const volatile char *p){return (unsigned char)*p;}
static void exact(const char *section,const char *key,const char *fallback,DWORD cap,const char *expected,unsigned n)
{
    unsigned i;
    for(i=0;i<256;++i)put(out+i,'!');
    need(GetProfileStringA(section,key,fallback,out,cap)==n&&!lstrcmpA(out,expected),20);
    need(!byte(out+n)&&byte(out+n+1u)=='!'&&byte(out+255)=='!',21);
}
void entry(void)
{
#ifdef PROFILE_NO
    put(out,'!');
    need(!GetProfileStringA("windows","device","default",out,sizeof out)&&byte(out)=='!',22);
    need(GetLastError()==5u||GetLastError()==123u,23);ExitProcess(85);
#elif defined(PROFILE_INVALID)
    put(out,'!');
    need(!GetProfileStringA("windows","device","default",out,sizeof out)&&byte(out)=='!',24);
    need(GetLastError()==13u||GetLastError()==223u,25);ExitProcess(86);
#elif defined(PROFILE_ABSENT)
    exact("windows","device","none   ",sizeof out,"none",4);
    exact("Notepad","WordWrap",NULL,sizeof out,"",0);
    ExitProcess(87);
#elif defined(PROFILE_BADOUT)
    GetProfileStringA("windows","device","default",(char*)1,32);ExitProcess(99);
#elif defined(PROFILE_BADIN)
    GetProfileStringA((const char*)1,"device","default",out,32);ExitProcess(99);
#else
    exact("WiNdOwS","dEVice","wrong",sizeof out,"DEMO,DRIVER,LPT1",16);
    exact("windowS","Blank","wrong",sizeof out,"",0);
    exact("WINDOWS","Quoted","wrong",sizeof out," Space kept ",12);
    exact("windows","Other","wrong",sizeof out,"left=right;data",15);
    exact("Notepad","device","wrong",sizeof out,"Writer",6);
    exact("NOTEPAD","WordWrap","wrong",sizeof out,"1",1);
    exact("windows","Device","wrong",5,"DEMO",4);
    exact("windows","Device","wrong",1,"",0);
    exact("missing","Device","fallback   ",sizeof out,"fallback",8);
    exact("windows","missing",NULL,sizeof out,"",0);
    put(out,'!');
    need(!GetProfileStringA(NULL,"Device","fallback",out,32)&&GetLastError()==87&&byte(out)=='!',26);
    need(!GetProfileStringA("windows",NULL,"fallback",out,32)&&byte(out)=='!',27);
    need(!GetProfileStringA("windows","Device","fallback",out,0)&&byte(out)=='!',28);
    need(!GetProfileStringA("windows","Device","fallback",out,257)&&byte(out)=='!',29);
    exact("windows","Device","wrong",sizeof out,"DEMO,DRIVER,LPT1",16);
    ExitProcess(84);
#endif
}
