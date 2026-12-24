/* Original independent PE32 modern-open/legacy-I/O capability witness.
 * No source data or handle originates outside the two delegated guest files. */
#include "win32.h"
typedef int HFILE;
extern HANDLE WINAPI CreateFileA(const char*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
extern UINT WINAPI _lread(HFILE,void*,UINT);
extern UINT WINAPI _lwrite(HFILE,const void*,UINT);
extern LONG WINAPI _llseek(HFILE,LONG,int);
extern HFILE WINAPI _lclose(HFILE);
#ifndef CF_ONLY
extern HFILE WINAPI _lopen(const char*,int);
#endif
extern DWORD WINAPI GetLastError(void);
#define READ_ACCESS 0x80000000u
#define APPEND_ACCESS 4u
#define FAIL_HANDLE ((HANDLE)0xffffffffu)
#define OPEN_EXISTING 3u
#define FILE_SHARE_READ 1u
#define NORMAL 0x80u
static unsigned char buf[513];
static const unsigned char digits[]="0123456789ABCDEF";
static const unsigned char tail[]="\r\nEND\r\n";
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static HANDLE cf(const char *name,DWORD access,DWORD share)
{
    return CreateFileA(name,access,share,NULL,OPEN_EXISTING,NORMAL,0);
}
static void deny(const char *name,DWORD access,DWORD share,DWORD disposition,DWORD flags,DWORD err)
{
    need(CreateFileA(name,access,share,NULL,disposition,flags,0)==FAIL_HANDLE,10);
    need(GetLastError()==err,11);
}
static unsigned __attribute__((noinline)) byte(const volatile unsigned char *p){return *p;}
static void __attribute__((noinline)) put(volatile unsigned char *p,unsigned char c){*p=c;}
static void pattern(const unsigned char *p,unsigned n)
{
    unsigned i;for(i=0;i<n;++i)need(byte(p+i)==byte(digits+(i&15u)),12);
}
static void ending(const unsigned char *p)
{
    unsigned i;for(i=0;i<7u;++i)need(byte(p+i)==byte(tail+i),13);
}
static HFILE opened(HANDLE h)
{
    need(h!=FAIL_HANDLE&&h!=0,14);return (HFILE)h;
}
void entry(void)
{
    HFILE a,b,c,d,e,out;
#if defined(CF_NONE)
    deny("NOTE.TXT",READ_ACCESS,1,3,NORMAL,5);
    deny("OUT.TXT",APPEND_ACCESS,0,3,NORMAL,5);
    ExitProcess(90);
#elif defined(CF_BAD)
    cf((const char*)1,READ_ACCESS,1);ExitProcess(99);
#elif defined(CF_BAD_OUT)
    a=opened(cf("NOTE.TXT",READ_ACCESS,1));_lread(a,(void*)1,1);ExitProcess(99);
#elif defined(CF_FULL)
    deny("OUT.TXT",APPEND_ACCESS,0,3,NORMAL,5);ExitProcess(90);
#elif defined(CF_ONLY)
    /* Import table intentionally contains neither _lopen nor _lcreat.
       Both file capabilities must actually be prepared for CreateFileA. */
    e=opened(CreateFileA("note.txt",READ_ACCESS,1,NULL,3,0,0));
    out=opened(cf("solo.txt",APPEND_ACCESS,1));
#else
    deny("OTHER.TXT",READ_ACCESS,1,3,NORMAL,5);
    deny("../NOTE.TXT",READ_ACCESS,1,3,NORMAL,123);
    deny("C:\\NOTE.TXT",READ_ACCESS,1,3,NORMAL,123);
    deny("NUL.TXT",READ_ACCESS,1,3,NORMAL,123);
    deny("NOTE.TXT",0x40000000u,1,3,NORMAL,5);
    deny("NOTE.TXT",0xc0000000u,1,3,NORMAL,5);
    deny("NOTE.TXT",0,1,3,NORMAL,5);
    deny("NOTE.TXT",READ_ACCESS,2,3,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,4,3,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,1,1,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,1,2,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,1,4,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,1,5,NORMAL,87);
    deny("NOTE.TXT",READ_ACCESS,1,3,0x04000000u,87);
    deny("NOTE.TXT",READ_ACCESS,1,3,0x40000000u,87);
    need(CreateFileA("NOTE.TXT",READ_ACCESS,1,(void*)1,3,NORMAL,0)==FAIL_HANDLE&&GetLastError()==87,15);
    need(CreateFileA("NOTE.TXT",READ_ACCESS,1,NULL,3,NORMAL,1)==FAIL_HANDLE&&GetLastError()==87,16);
    a=opened(cf("NOTE.TXT",READ_ACCESS,0)); /* no-share, only inside this interpreter */
    deny("NOTE.TXT",READ_ACCESS,1,3,NORMAL,32);
    deny("NOTE.TXT",READ_ACCESS,0,3,NORMAL,32);
    need(_lopen("NOTE.TXT",0x40)==-1&&GetLastError()==32,17);
    need(_lread(a,buf,16)==16,18);pattern(buf,16);
    need(_lclose(a)==0,19);
    b=opened(cf("note.txt",READ_ACCESS,1));
    c=opened(cf("NOTE.TXT",READ_ACCESS,1));
    d=_lopen("Note.Txt",0x40);need(d>0,20);
    e=opened(cf("NOTE.TXT",READ_ACCESS,1));
    need(a!=b&&b!=c&&c!=d&&d!=e,21);
    deny("NOTE.TXT",READ_ACCESS,1,3,NORMAL,4);
    deny("NOTE.TXT",READ_ACCESS,0,3,NORMAL,32);
    need(_lread(b,buf,16)==16,22);pattern(buf,16);
    need(_llseek(c,0,1)==0&&_llseek(b,0,1)==16,23);
    need(_lclose(c)==0,24);
    need(_lread(c,buf,1)==(UINT)-1&&GetLastError()==6,25);
    a=opened(cf("NOTE.TXT",READ_ACCESS,1));need(a!=c&&a!=b,26);
    need(_lclose(a)==0&&_lclose(b)==0&&_lclose(d)==0,27);
    need(_lclose(c)==-1&&GetLastError()==6,28);
    deny("NOTE.TXT",READ_ACCESS,0,3,NORMAL,32);
    need(_llseek(e,0,1)==0,29);
    deny("NOTE.TXT",APPEND_ACCESS,0,3,NORMAL,5);
    deny("OUT.TXT",READ_ACCESS,1,3,NORMAL,5);
    deny("OUT.TXT",APPEND_ACCESS,0,1,NORMAL,87);
    deny("OUT.TXT",APPEND_ACCESS,0,2,NORMAL,87);
    deny("OUT.TXT",APPEND_ACCESS,0,5,NORMAL,87);
    deny("OUT.TXT",0x40000000u,0,3,NORMAL,5);
    out=opened(cf("out.txt",APPEND_ACCESS,0));
    deny("OUT.TXT",APPEND_ACCESS,1,3,NORMAL,32);
#endif
    need(_lread(out,buf,1)==(UINT)-1&&GetLastError()==5,30);
    need(_lwrite(e,buf,1)==(UINT)-1&&GetLastError()==5,31);
    need(_lwrite(out,buf,0)==(UINT)-1&&GetLastError()==87,32);
    put(buf+512,'!');
    need(_lread(e,buf,512)==512,33);pattern(buf,512);
    need(_lwrite(out,buf,512)==512&&byte(buf+512)=='!',34);
    need(_llseek(out,0,1)==512&&_llseek(e,0,1)==512,35);
    need(_llseek(out,0,0)==-1&&GetLastError()==87,36);
    put(buf+23,'!');
    need(_lread(e,buf,512)==23,37);pattern(buf,16);ending(buf+16);
    need(_lwrite(out,buf,23)==23&&byte(buf+23)=='!',38);
    need(_llseek(out,0,2)==535&&_lread(e,buf,16)==0,39);
    need(_lclose(out)==0,40);
    need(_lwrite(out,buf,1)==(UINT)-1&&GetLastError()==6,41);
#ifdef CF_ONLY
    deny("SOLO.TXT",APPEND_ACCESS,0,3,NORMAL,5);
#else
    deny("OUT.TXT",APPEND_ACCESS,0,3,NORMAL,5);
#endif
    /* One remaining read handle is released by interpreter process cleanup. */
    need(_llseek(e,0,1)==535,42);
    ExitProcess(90);
}
