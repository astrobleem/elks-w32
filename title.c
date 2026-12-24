/* Original PE32 witness: display-only short GetFileTitleA result. */
#include "win32.h"
extern short WINAPI GetFileTitleA(const char*,char*,unsigned short);
extern int WINAPI lstrcmpA(const char*,const char*);
extern int title_cwde(void);
#ifdef WITH_LOCAL
extern DWORD WINAPI LocalAlloc(UINT,UINT);
extern char *WINAPI LocalLock(DWORD);
extern BOOL WINAPI LocalUnlock(DWORD);
extern DWORD WINAPI LocalFree(DWORD);
#endif
static char title[32],full[256],limit[257],longsrc[257],overlap[16]="DIR\\OK.TXT";
static void need(int ok,UINT code){if(!ok)ExitProcess(code);}
static void __attribute__((noinline)) byteput(volatile char *p,char c){*p=c;}
static void check(const char *path,const char *expected,unsigned short required)
{
    byteput(title,'!');byteput(title+required,'!');
    need(GetFileTitleA(path,0,0)==required,20);
    need(GetFileTitleA(path,title,required-1u)==required&&title[0]=='!',21);
    need(!GetFileTitleA(path,title,required)&&!lstrcmpA(title,expected)&&title[required]=='!',22);
}
static void reject(const char *s)
{
    byteput(title,'!');
    need(GetFileTitleA(s,title,sizeof title)<0&&title[0]=='!',23);
}
void entry(void)
{
    unsigned i;
    char scratch[24];
    need(title_cwde(),19);
    check("X:\\NOTREAL\\Sample.v1.txt","Sample.v1.txt",14);
    check("C:FILE.TXT","FILE.TXT",9);
    check("\\root\\REPORT","REPORT",7);
    check("../notes/Hello World.txt","Hello World.txt",16);
    check("plain","plain",6);
    check("D:/test\\Notes.TXT","Notes.TXT",10);
    check(".hidden",".hidden",8);
    reject("");reject("C:");reject("C:\\");reject("dir/");reject("a?.txt");
    reject("dir/*");reject("sub:notes");reject("9:foo");reject("file.");
    reject("file ");reject("bad\nname");reject("\\\\server\\share\\name");reject("//?/x");
    byteput(scratch+4,'!');
    need(!GetFileTitleA("C:abc",scratch,sizeof scratch)&&!lstrcmpA(scratch,"abc")&&scratch[4]=='!',24);
    for(i=0;i<255;++i)full[i]='X';full[255]=0;
    byteput(limit+256,'!');byteput(limit,'!');
    need(GetFileTitleA(full,0,0)==256&&GetFileTitleA(full,limit,255)==256&&limit[0]=='!',25);
    need(!GetFileTitleA(full,limit,256)&&!limit[255]&&limit[256]=='!',26);
    for(i=0;i<255;++i)need(limit[i]=='X',27);
#ifdef WITH_LOCAL
    {
        DWORD h=LocalAlloc(0x42u,64);char *p=LocalLock(h);
        need(h&&p,28);
        need(!GetFileTitleA("C:\\notes\\Test.TXT",p,64)&&!lstrcmpA(p,"Test.TXT"),29);
        need(!GetFileTitleA(p,scratch,sizeof scratch)&&!lstrcmpA(scratch,"Test.TXT"),30);
        need(!LocalUnlock(h)&&!LocalFree(h),31);
    }
#endif
#ifdef BAD_OUTPUT
    GetFileTitleA("Test.txt",(char*)1,16);ExitProcess(99);
#elif defined(BAD_OVERLAP)
    GetFileTitleA(overlap,overlap+4,12);ExitProcess(99);
#elif defined(BAD_LONG)
    for(i=0;i<256;++i)longsrc[i]='A';longsrc[256]=0;
    GetFileTitleA(longsrc,0,0);ExitProcess(99);
#endif
    ExitProcess(75);
}
