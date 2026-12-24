/* Original PE32 witness: explicit SYSTEMTIME and fixed en-US format pictures. */
#include "win32.h"
typedef unsigned short WORD;
typedef struct { WORD year,month,weekday,day,hour,minute,second,millisecond; } SYSTEMTIME;
extern int WINAPI GetDateFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI GetTimeFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
#ifdef WITH_ERROR
extern DWORD WINAPI GetLastError(void);
#endif
typedef int (WINAPI *FORMAT)(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
#define EN_US 0x0409u
static const SYSTEMTIME leap={2000,2,6,29,25,60,91,1001};
static const SYSTEMTIME earliest={1601,1,6,1,0,0,0,0};
static const SYSTEMTIME last={9999,12,4,31,0,0,0,0};
static const SYSTEMTIME invalid={1900,2,0,29,0,0,0,0};
static const SYSTEMTIME wednesday={2026,12,0,23,0,0,0,0};
static const SYSTEMTIME midnight={0,99,99,99,0,5,9,999};
static const SYSTEMTIME noon={0,99,99,99,12,5,9,999};
static const SYSTEMTIME evening={0,99,99,99,23,7,0,999};
static const SYSTEMTIME badtime={0,0,0,0,24,0,0,0};
static const SYSTEMTIME badms={0,0,0,0,12,0,0,1000};
static char out[129];
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void __attribute__((noinline)) put(volatile char *p,char c){*p=c;}
/* Direct calls rather than arbitrary function pointer dispatch: the interpreter
   resolves only its existing statically known import thunks. */
static int formatted(int clock,DWORD locale,DWORD flags,const SYSTEMTIME *d,const char *fmt,char *dst,int cap)
{
    if(clock)return GetTimeFormatA(locale,flags,d,fmt,dst,cap);
    return GetDateFormatA(locale,flags,d,fmt,dst,cap);
}
static void check(int clock,DWORD flags,const SYSTEMTIME *d,const char *fmt,const char *exact,int len)
{
    put(out,'!');put(out+len,'!');
    need(formatted(clock,EN_US,flags,d,fmt,0,0)==len,20);
    need(!formatted(clock,EN_US,flags,d,fmt,out,len-1)&&out[0]=='!',21);
#ifdef WITH_ERROR
    need(GetLastError()==122,22);
#endif
    need(formatted(clock,EN_US,flags,d,fmt,out,len)==len&&!lstrcmpA(out,exact)&&out[len]=='!',23);
}
static void reject(int clock,DWORD locale,DWORD flags,const SYSTEMTIME *d,const char *fmt,unsigned err)
{
    put(out,'!');
    need(!formatted(clock,locale,flags,d,fmt,out,sizeof out)&&out[0]=='!',24);
#ifdef WITH_ERROR
    need(GetLastError()==err,25);
#else
    (void)err;
#endif
}
void entry(void)
{
    check(0,0,&leap,"yyyy-MM-dd","2000-02-29",11);
    check(0,0,&leap,"ddd, MMM dd yy","Tue, Feb 29 00",15);
    check(0,0,&leap,"'Date:' dddd MMMM d, yyyy","Date: Tuesday February 29, 2000",32);
    check(0,0,&leap,"MMMM ''''yy","February '00",13);
    check(0,0,&earliest,"dddd, M/d/yyyy","Monday, 1/1/1601",17);
    check(0,0,&last,"ddd, M/d/yyyy","Fri, 12/31/9999",16);
    check(0,0,&leap,0,"2/29/2000",10);
    check(0,0x80000002u,&leap,0,"Tuesday, February 29, 2000",27);
    check(1,0,&midnight,"hh:mm:ss tt","12:05:09 AM",12);
    check(1,0,&noon,"h:m:s t","12:5:9 P",9);
    check(1,0,&evening,"HH':'mm':'ss","23:07:00",9);
    check(1,0,&midnight,"H:m:s","0:5:9",6);
    check(1,2,&evening,0,"11:07 PM",9);
    check(1,12,&evening,0,"23:07:00",9);
    check(1,8,&evening,0,"23:07:00 PM",12);
    check(1,1,&midnight,0,"12 AM",6);
    reject(0,EN_US,0,&invalid,"yyyy-MM-dd",87);
    reject(0,EN_US,0,0,"yyyy-MM-dd",87);
    reject(0,0x0407u,0,&leap,"yyyy-MM-dd",87);
    reject(0,0x0400u,0,&leap,0,87);
    reject(0,EN_US,3,&earliest,0,1004);
    reject(0,EN_US,1,&leap,"yyyy-MM-dd",1004);
    reject(0,EN_US,0,&leap,"'unterminated",87);
    reject(0,EN_US,0,&leap,"yyyy q",87);
    reject(0,EN_US,0,&wednesday,"dddd dddd dddd dddd dddd dddd dddd dddd dddd dddd dddd dddd dddd",87);
    reject(1,EN_US,0,&badtime,"HH:mm",87);
    reject(1,EN_US,0,&badms,"HH:mm",87);
    reject(1,EN_US,16,&noon,0,1004);
#ifdef BAD_DATE_INPUT
    GetDateFormatA(EN_US,0,(const SYSTEMTIME*)1,0,out,sizeof out);ExitProcess(99);
#elif defined(BAD_DATE_OUTPUT)
    GetTimeFormatA(EN_US,0,&evening,0,(char*)1,128);ExitProcess(99);
#endif
    ExitProcess(76);
}
