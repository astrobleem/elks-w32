/* Original PE32 witness for explicit fixed en-US date/time metadata. */
#include "win32.h"
typedef unsigned short WORD;
typedef struct { WORD year,month,weekday,day,hour,minute,second,millisecond; } SYSTEMTIME;
extern int WINAPI GetLocaleInfoA(DWORD,DWORD,char*,int);
extern int WINAPI GetDateFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI GetTimeFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
#ifdef WITH_ERROR
extern DWORD WINAPI GetLastError(void);
#endif
#define EN_US 0x0409u
#define NO_OVERRIDE 0x80000000u
static const SYSTEMTIME example={2026,12,0,23,15,7,9,0};
static char out[64],formatted[64],default_out[64];
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void __attribute__((noinline)) put(volatile char *p,char c){*p=c;}
static void check(DWORD field,const char *exact,int count)
{
    put(out,'!');put(out+count,'!');
    need(GetLocaleInfoA(EN_US,field,0,0)==count,20);
    need(GetLocaleInfoA(EN_US,field,(char*)1,0)==count,21);
    need(!GetLocaleInfoA(EN_US,field,out,count-1)&&out[0]=='!',22);
#ifdef WITH_ERROR
    need(GetLastError()==122,23);
#endif
    need(GetLocaleInfoA(EN_US,field,out,count)==count&&!lstrcmpA(out,exact)&&out[count]=='!',24);
    need(GetLocaleInfoA(EN_US,field|NO_OVERRIDE,out,sizeof out)==count&&!lstrcmpA(out,exact)&&out[count]=='!',25);
}
#define TEXT(field,exact) check(field,exact,sizeof exact)
static void reject(DWORD locale,DWORD field,int cap,unsigned err)
{
    put(out,'!');
    need(!GetLocaleInfoA(locale,field,out,cap)&&out[0]=='!',26);
#ifdef WITH_ERROR
    need(GetLastError()==err,27);
#else
    (void)err;
#endif
}
static void format_check(DWORD field,DWORD flags,int time,const char *expected)
{
    int n,def,as_query;
    need(GetLocaleInfoA(EN_US,field,out,sizeof out)>1,28);
    if(time){
        n=GetTimeFormatA(EN_US,0,&example,out,formatted,sizeof formatted);
        def=GetTimeFormatA(EN_US,flags,&example,0,default_out,sizeof default_out);
        as_query=GetTimeFormatA(EN_US,0,&example,out,0,0);
    }else{
        n=GetDateFormatA(EN_US,0,&example,out,formatted,sizeof formatted);
        def=GetDateFormatA(EN_US,flags,&example,0,default_out,sizeof default_out);
        as_query=GetDateFormatA(EN_US,0,&example,out,0,0);
    }
    need(n>1,29);need(n==def,32);need(n==as_query,33);
    need(!lstrcmpA(formatted,expected),34);need(!lstrcmpA(default_out,formatted),35);
}
void entry(void)
{
    TEXT(0x1d,"/");TEXT(0x1e,":");TEXT(0x1f,"M/d/yyyy");
    TEXT(0x20,"dddd, MMMM d, yyyy");TEXT(0x1003,"h:mm:ss tt");
    TEXT(0x21,"0");TEXT(0x22,"0");TEXT(0x23,"0");TEXT(0x24,"1");
    TEXT(0x25,"0");TEXT(0x26,"0");TEXT(0x27,"0");TEXT(0x1005,"0");
    TEXT(0x28,"AM");TEXT(0x29,"PM");
    TEXT(0x2a,"Monday");TEXT(0x2b,"Tuesday");TEXT(0x2c,"Wednesday");
    TEXT(0x2d,"Thursday");TEXT(0x2e,"Friday");TEXT(0x2f,"Saturday");TEXT(0x30,"Sunday");
    TEXT(0x31,"Mon");TEXT(0x32,"Tue");TEXT(0x33,"Wed");TEXT(0x34,"Thu");
    TEXT(0x35,"Fri");TEXT(0x36,"Sat");TEXT(0x37,"Sun");
    TEXT(0x38,"January");TEXT(0x39,"February");TEXT(0x3a,"March");TEXT(0x3b,"April");
    TEXT(0x3c,"May");TEXT(0x3d,"June");TEXT(0x3e,"July");TEXT(0x3f,"August");
    TEXT(0x40,"September");TEXT(0x41,"October");TEXT(0x42,"November");TEXT(0x43,"December");
    TEXT(0x44,"Jan");TEXT(0x45,"Feb");TEXT(0x46,"Mar");TEXT(0x47,"Apr");
    TEXT(0x48,"May");TEXT(0x49,"Jun");TEXT(0x4a,"Jul");TEXT(0x4b,"Aug");
    TEXT(0x4c,"Sep");TEXT(0x4d,"Oct");TEXT(0x4e,"Nov");TEXT(0x4f,"Dec");
    format_check(0x1f,0,0,"12/23/2026");
    format_check(0x20,2,0,"Wednesday, December 23, 2026");
    format_check(0x1003,0,1,"3:07:09 PM");
    reject(0x0400,0x1f,sizeof out,87); /* no implicit user locale */
    reject(0x0800,0x1f,sizeof out,87); /* no implicit system locale */
    reject(0x0407,0x1f,sizeof out,87);
    reject(EN_US,0x4fffffff,sizeof out,1004);
    reject(EN_US,0x20000023,sizeof out,1004); /* no binary numeric mode */
    reject(EN_US,0x00000050,sizeof out,1004); /* outside date/time fields */
    reject(EN_US,0x1003,-1,87);
    need(!GetLocaleInfoA(EN_US,0x1f,0,8),30);
#ifdef WITH_ERROR
    need(GetLastError()==87,31);
#endif
#ifdef BAD_LOCALE_OUTPUT
    GetLocaleInfoA(EN_US,0x1f,(char *)1,16);ExitProcess(99);
#elif defined(BAD_LOCALE_READONLY)
    GetLocaleInfoA(EN_US,0x1f,(char *)&example,16);ExitProcess(99);
#endif
    ExitProcess(77);
}
