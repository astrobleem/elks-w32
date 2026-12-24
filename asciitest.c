/* Original PE32 witness for bounded ASCII utility functions. */
#include "win32.h"
extern char *WINAPI CharNextA(const char *);
extern char *WINAPI CharPrevA(const char *,const char *);
extern char *WINAPI lstrcpynA(char *,const char *,int);
extern char *WINAPI lstrcatA(char *,const char *);
extern int WINAPI lstrcmpA(const char *,const char *);
extern int WINAPI lstrcmpiA(const char *,const char *);
extern int WINAPI lstrlenA(const char *);
#ifdef WITH_LOCAL
extern DWORD WINAPI LocalAlloc(UINT,UINT);
extern char *WINAPI LocalLock(DWORD);
extern BOOL WINAPI LocalUnlock(DWORD);
extern DWORD WINAPI LocalFree(DWORD);
#endif
static const char text[8]="Az09";
static const char foreign[3]={'A',(char)0xe9,0};
static char dst[16]="X";
static char longsrc[300],large[256];
static __attribute__((noinline)) void put(volatile char *p,char c){*p=c;}
static void need(int b,UINT code){if(!b)ExitProcess(code);}
void entry(void)
{
    unsigned i;
    char scratch[16];
    need(CharNextA(text)==text+1&&CharNextA(text+3)==text+4&&CharNextA(text+4)==text+4,20);
    need(CharPrevA(text,text)==text&&CharPrevA(text,text+4)==text+3&&CharPrevA(text,text+2)==text+1,21);
    need(!lstrcmpiA("AbC-19","aBc-19")&&lstrcmpiA("ALPHA","beta")<0&&lstrcmpiA("z","A")>0,22);
    need(lstrcmpiA("abc","ABCD")<0&&lstrcmpiA("ABCD","abc")>0,23);
    put(scratch+5,'!');need(lstrcpynA(scratch,"ABCDEFG",5)==scratch,24);
    need(!lstrcmpA(scratch,"ABCD")&&scratch[5]=='!',25);
    put(scratch+1,'!');need(lstrcpynA(scratch,"A",1)==scratch&&!scratch[0]&&scratch[1]=='!',26);
    put(scratch+3,'!');need(lstrcpynA(scratch,"hi",8)==scratch&&!lstrcmpA(scratch,"hi")&&scratch[3]=='!',27);
    put(dst+4,'!');need(lstrcatA(dst,"Yz")==dst&&!lstrcmpA(dst,"XYz")&&dst[4]=='!',28);
    need(lstrcatA(dst,"")==dst&&!lstrcmpA(dst,"XYz"),29);
    for(i=0;i<299;++i)longsrc[i]='b';longsrc[299]=0;
    need(lstrcpynA(large,longsrc,256)==large&&large[254]=='b'&&!large[255],30);
    need(CharNextA(large+254)==large+255&&CharNextA(large+255)==large+255,31);
    need(CharPrevA(large,large+255)==large+254,32);
#ifdef WITH_LOCAL
    {
        DWORD h=LocalAlloc(0x42u,32);char *p=LocalLock(h);
        need(h&&p,33);
        need(lstrcpynA(p,"Local",32)==p&&lstrcatA(p," Data")==p,34);
        need(!lstrcmpiA(p,"LOCAL DATA")&&lstrlenA(p)==10&&CharPrevA(p,p+10)==p+9,35);
        need(!LocalUnlock(h)&&!LocalFree(h),36);
    }
#endif
#ifdef BAD_NONASCII
    CharNextA(foreign);ExitProcess(99);
#elif defined(BAD_PREV)
    CharPrevA(text,text+5);ExitProcess(99);
#elif defined(BAD_COPY)
    lstrcpynA((char*)text,"hi",3);ExitProcess(99);
#elif defined(BAD_OVERLAP)
    lstrcatA(dst,dst);ExitProcess(99);
#elif defined(BAD_LARGE)
    CharNextA(longsrc);ExitProcess(99);
#endif
    ExitProcess(73);
}
