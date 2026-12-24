/* Original PE32 exact-name file metadata witness. No path or handle is
   received from the host; the operator independently delegates fd 3. */
#include "win32.h"
extern HANDLE WINAPI FindFirstFileA(const char*,void*);
extern BOOL WINAPI FindClose(HANDLE);
extern DWORD WINAPI GetLastError(void);
extern HANDLE WINAPI GlobalAlloc(UINT,DWORD);
extern void *WINAPI GlobalLock(HANDLE);
extern BOOL WINAPI GlobalUnlock(HANDLE);
extern HANDLE WINAPI GlobalFree(HANDLE);
#define INVALID_FIND ((HANDLE)-1)
#define DATA_SIZE 320u
static unsigned char data[DATA_SIZE+1u];
static const unsigned char fixed_time[]={0x00,0xbd,0x96,0x7b,0x6b,0x6b,0xda,0x01};
static const unsigned char filename[]="NOTE.TXT";
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static unsigned __attribute__((noinline)) byte(const volatile unsigned char *p){return *p;}
static void __attribute__((noinline)) put(volatile unsigned char *p,unsigned char ch){*p=ch;}
static void fill(void)
{
    unsigned i;
    for(i=0;i<=DATA_SIZE;++i)put(data+i,'!');
}
static void untouched(void)
{
    unsigned i;
    for(i=0;i<=DATA_SIZE;++i)need(byte(data+i)=='!',20);
}
static void deny(const char *name,DWORD error)
{
    fill();
    need(FindFirstFileA(name,data)==INVALID_FIND,21);
    need(GetLastError()==error,22);untouched();
}
static void verify(const unsigned char *p)
{
    unsigned i,b;
    for(i=0;i<DATA_SIZE;++i){
        b=0;
        if(i==0){
#ifdef READONLY_FILE
            b=1;
#else
            b=0x80;
#endif
        }else if(i>=20u&&i<28u){
#ifdef FIXED_TIME
            b=byte(fixed_time+i-20u);
#else
            continue;
#endif
        }else if(i==32u)b=0x17;
        else if(i==33u)b=2;
        else if(i>=44u&&i<52u)b=byte(filename+i-44u);
        need(byte(p+i)==b,23);
    }
    b=0;for(i=20u;i<28u;++i)b|=byte(p+i);
    need(b!=0,24);
    need(byte(p+DATA_SIZE)=='!',25);
}
void entry(void)
{
    HANDLE a,b,memory;unsigned char *ptr;
#ifdef NO_CAPABILITY
    deny("NOTE.TXT",5);ExitProcess(81);
#elif defined(BAD_NAME)
    FindFirstFileA((const char*)1,data);ExitProcess(99);
#elif defined(BAD_DEST)
    FindFirstFileA("NOTE.TXT",(void*)1);ExitProcess(99);
#elif defined(READONLY_DEST)
    FindFirstFileA("NOTE.TXT",(void*)filename);ExitProcess(99);
#endif
    deny("OTHER.TXT",5);
    deny("EXPECT.TXT",5);
    deny("*.*",123);
    deny("NOTE.?XT",123);
    deny("../NOTE.TXT",123);
    deny("C:\\NOTE.TXT",123);
    deny("/NOTE.TXT",123);
    deny("NUL.TXT",123);
    need(!FindClose(0)&&GetLastError()==6,26);
    need(!FindClose((HANDLE)0x61000001)&&GetLastError()==6,27);
    fill();a=FindFirstFileA("note.txt",data);
    need(a!=INVALID_FIND&&a!=0,28);verify(data);
    deny("NOTE.TXT",4);
    need(!FindClose((HANDLE)0x62000001)&&GetLastError()==6,29);
    need(FindClose(a)!=0,30);
    need(!FindClose(a)&&GetLastError()==6,31);
    memory=GlobalAlloc(2,DATA_SIZE+1u);need(memory!=0,32);
    ptr=(unsigned char*)GlobalLock(memory);need(ptr!=0,33);
    put(ptr+DATA_SIZE,'!');
    b=FindFirstFileA("NOTE.TXT",ptr);
    need(b!=INVALID_FIND&&b!=a&&b!=0,34);verify(ptr);
    need(!FindClose(a)&&GetLastError()==6,35);
    need(!GlobalUnlock(memory)&&GetLastError()==0,36);need(!GlobalFree(memory),37);
    /* Remaining virtual search is released at interpreter process exit. */
    ExitProcess(81);
}
