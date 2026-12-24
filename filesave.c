/* Original PE32: copy one explicitly delegated input to an independently
   delegated, already-empty, append-only guest output. */
#include "win32.h"
typedef int HFILE;
extern HFILE WINAPI _lopen(const char*,int);
extern HFILE WINAPI _lcreat(const char*,int);
extern UINT WINAPI _lread(HFILE,void*,UINT);
extern UINT WINAPI _lwrite(HFILE,const void*,UINT);
extern HFILE WINAPI _lclose(HFILE);
extern LONG WINAPI _llseek(HFILE,LONG,int);
extern DWORD WINAPI GetLastError(void);
extern HANDLE WINAPI GlobalAlloc(UINT,DWORD);
extern void *WINAPI GlobalLock(HANDLE);
extern BOOL WINAPI GlobalUnlock(HANDLE);
extern HANDLE WINAPI GlobalFree(HANDLE);
#define HFILE_ERROR (-1)
static unsigned char buf[513];
static const unsigned char digits[]="0123456789ABCDEF";
static const unsigned char tail[]="\r\nEND\r\n";
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static unsigned __attribute__((noinline)) byte(const volatile unsigned char *p){return *p;}
static void __attribute__((noinline)) put(volatile unsigned char *p,unsigned char ch){*p=ch;}
static void pattern(const unsigned char *p,unsigned n)
{
    unsigned i;
    for(i=0;i<n;++i)need(byte(p+i)==byte(digits+(i&15u)),20);
}
static void ending(const unsigned char *p)
{
    unsigned i;
    for(i=0;i<7u;++i)need(byte(p+i)==byte(tail+i),21);
}
static void deny(const char *s,int attr,DWORD err)
{
    need(_lcreat(s,attr)==HFILE_ERROR,22);
    need(GetLastError()==err,23);
}
void entry(void)
{
    HFILE in,out;
    HANDLE memory;unsigned char *ptr;
#if defined(NO_OUTPUT)
    deny("OUT.TXT",0,5);ExitProcess(80);
#elif defined(NONEMPTY_OUTPUT)
    deny("OUT.TXT",0,80);ExitProcess(80);
#elif defined(BAD_CREATE_POINTER)
    _lcreat((const char*)1,0);ExitProcess(99);
#elif defined(BAD_WRITE_SOURCE)
    out=_lcreat("OUT.TXT",0);need(out>0,24);
    _lwrite(out,(const void*)1,1);ExitProcess(99);
#endif
    deny("NOTE.TXT",0,5);deny("OTHER.TXT",0,5);
    deny("../OUT.TXT",0,123);deny("C:\\OUT.TXT",0,123);
    deny("NUL.TXT",0,123);deny("OUT.TXT",1,87);
    in=_lopen("NOTE.TXT",0);need(in>0,25);
    out=_lcreat("out.txt",0);need(out>0&&out!=in,26);
    deny("OUT.TXT",0,80); /* one claim, even when still empty */
    need(_llseek(out,0,0)==0,27);
    need(_llseek(out,0,2)==0,28);
    need(_lwrite(out,(const void *)1,0)==(UINT)-1&&GetLastError()==87,29);
    need(_lwrite(out,buf,513)==(UINT)-1&&GetLastError()==87,30);
    need(_lwrite(in,buf,1)==(UINT)-1&&GetLastError()==5,31);
    need(_lread(out,buf,1)==(UINT)-1&&GetLastError()==5,32);
    need(_llseek(out,0,1)==0,33);
    need(_llseek(in,0,1)==0,34);
    put(buf+512,'!');
    need(_lread(in,buf,512)==512,35);pattern(buf,512);
    need(_lwrite(out,buf,512)==512,36);pattern(buf,512);
    need(byte(buf+512)=='!',37);
    need(_llseek(out,0,1)==512,38);
    need(_llseek(out,0,2)==512,39);
    need(_llseek(out,0,0)==HFILE_ERROR&&GetLastError()==87,40);
    need(_llseek(out,-1,1)==HFILE_ERROR&&GetLastError()==87,41);
    need(_llseek(out,1,2)==HFILE_ERROR&&GetLastError()==87,42);
    need(_llseek(out,0,1)==512,43);
    memory=GlobalAlloc(2,32);need(memory!=0,44);
    ptr=(unsigned char*)GlobalLock(memory);need(ptr!=0,45);put(ptr+23,'!');
    need(_lread(in,ptr,32)==23,46);pattern(ptr,16);ending(ptr+16);
    need(_lwrite(out,ptr,23)==23,47);pattern(ptr,16);ending(ptr+16);
    need(byte(ptr+23)=='!',48);
    need(!GlobalUnlock(memory)&&GetLastError()==0,49);need(!GlobalFree(memory),50);
    need(_llseek(out,0,1)==535,51);
    need(_llseek(out,0,2)==535,52);
    need(_lread(in,buf,32)==0,53);
    need(_lclose(out)==0,54); /* Actual delegated descriptor closes now. */
    need(_lclose(out)==HFILE_ERROR&&GetLastError()==6,55);
    need(_lwrite(out,buf,1)==(UINT)-1&&GetLastError()==6,56);
    deny("OUT.TXT",0,80);
    need(_llseek(in,0,0)==0,57);
    need(_lread(in,buf,16)==16,58);pattern(buf,16);
    need(_lclose(in)==0,59);
    ExitProcess(80);
}
