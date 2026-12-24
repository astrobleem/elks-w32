/* Original PE32 read-only explicitly supplied regular-file witness. */
#include "win32.h"
typedef int HFILE;
extern HFILE WINAPI _lopen(const char*,int);
extern UINT WINAPI _lread(HFILE,void*,UINT);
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
static void deny(const char *s,int access,DWORD err)
{
    need(_lopen(s,access)==HFILE_ERROR,22);
    need(GetLastError()==err,23);
}
void entry(void)
{
    HFILE a,b,c,d,e;
    HANDLE memory;unsigned char *ptr;
#if defined(NO_CAPABILITY)
    deny("NOTE.TXT",0,5);ExitProcess(79);
#elif defined(BAD_NAME_POINTER)
    _lopen((const char*)1,0);ExitProcess(99);
#endif
    deny("OTHER.TXT",0,5);
    deny("EXPECT.TXT",0,5);
    deny("../NOTE.TXT",0,123);
    deny("C:\\NOTE.TXT",0,123);
    deny("/NOTE.TXT",0,123);
    deny("NUL.TXT",0,123);
    deny("COM1.TXT",0,123);
    deny("123456789.TXT",0,123);
    deny("NOTE.TXT",1,5);deny("NOTE.TXT",2,5);deny("NOTE.TXT",0x10,5);
    a=_lopen("NOTE.TXT",0);need(a>0,24);
#ifdef BAD_READ_OUTPUT
    _lread(a,(void*)1,1);ExitProcess(99);
#endif
    b=_lopen("note.txt",0x40);c=_lopen("Note.Txt",0);d=_lopen("NOTE.TXT",0);
    need(b>0,25);need(c>0,26);need(d>0,27);
    need(a!=b,28);need(b!=c,29);need(c!=d,30);
    deny("NOTE.TXT",0,4);
    need(_lclose(c)==0,31);
    need(_lread(c,buf,1)==(UINT)-1&&GetLastError()==6,32);
    e=_lopen("NOTE.TXT",0);need(e>0&&e!=c,33);
    need(_lclose(c)==HFILE_ERROR&&GetLastError()==6,34);
    need(_llseek(c,0,0)==HFILE_ERROR&&GetLastError()==6,35);
    need(_lread(a,(void *)1,0)==0,36);
    put(buf+512,'!');
    need(_lread(a,buf,512)==512,37);pattern(buf,512);
    need(byte(buf+512)=='!',38);
    need(_llseek(a,0,1)==512,39);
    need(_llseek(b,0,1)==0,40);
    need(_lread(b,buf,16)==16,41);pattern(buf,16);
    need(_llseek(b,0,1)==16,42);
    need(_llseek(a,0,1)==512,43);
    put(buf+23,'!');
    need(_lread(a,buf,512)==23,44);pattern(buf,16);ending(buf+16);
    need(byte(buf+23)=='!',45);
    need(_llseek(a,0,1)==535,46);
    put(buf,'!');need(_lread(a,buf,16)==0&&byte(buf)=='!',47);
    need(_llseek(a,-7,2)==528,48);
    put(buf+7,'!');need(_lread(a,buf,7)==7,49);ending(buf);
    need(byte(buf+7)=='!',50);
    need(_llseek(a,-1,0)==HFILE_ERROR&&GetLastError()==87,51);
    need(_llseek(a,1,2)==HFILE_ERROR&&GetLastError()==87,52);
    need(_llseek(a,0,3)==HFILE_ERROR&&GetLastError()==87,53);
    need(_llseek(a,0,1)==535,54);
    need(_llseek(a,0,0)==0,55);
    put(buf,'!');need(_lread(a,buf,513)==(UINT)-1&&GetLastError()==87,56);
    need(byte(buf)=='!'&&_llseek(a,0,1)==0,57);
    memory=GlobalAlloc(2,32);need(memory!=0,58);
    ptr=(unsigned char*)GlobalLock(memory);need(ptr!=0,59);
    need(_llseek(a,512,0)==512,60);put(ptr+23,'!');
    need(_lread(a,ptr,32)==23,61);pattern(ptr,16);ending(ptr+16);
    need(byte(ptr+23)=='!',62);
    need(!GlobalUnlock(memory)&&GetLastError()==0,63);
    need(!GlobalFree(memory),64);
    need(_lclose(a)==0,65);need(_lclose(b)==0,66);need(_lclose(d)==0,67);
    /* A remaining guest handle is closed by interpreter process cleanup. */
    need(_llseek(e,0,1)==0,68);
    ExitProcess(79);
}
