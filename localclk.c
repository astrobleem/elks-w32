/* Original PE32 witness. The native harness sets only the isolated RTC,
   then uses the ELKS stock boot clock command and explicit process TZ. */
#include "win32.h"
typedef unsigned short WORD;
typedef struct { WORD year,month,weekday,day,hour,minute,second,millisecond; } SYSTEMTIME;
extern void WINAPI GetLocalTime(SYSTEMTIME*);
extern int WINAPI GetDateFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI GetTimeFormatA(DWORD,DWORD,const SYSTEMTIME*,const char*,char*,int);
extern int WINAPI lstrcmpA(const char*,const char*);
static struct { DWORD before;SYSTEMTIME value;DWORD after; } result;
static const SYSTEMTIME readonly={2000,1,1,1,1,1,1,1};
static char text[64];
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static unsigned __attribute__((noinline)) word(const volatile WORD *w){return *w;}
#ifdef CLOCK_EAST
#define DAY 1u
#define MONTH 3u
#define WEEKDAY 5u
#define HOUR 8u
#define MDY "3/1/2024"
#define DAYNAME "Friday"
#define HH "08"
#elif defined(CLOCK_WEST)
#define DAY 29u
#define MONTH 2u
#define WEEKDAY 4u
#define HOUR 17u
#define MDY "2/29/2024"
#define DAYNAME "Thursday"
#define HH "17"
#else
#define DAY 29u
#define MONTH 2u
#define WEEKDAY 4u
#define HOUR 23u
#define MDY "2/29/2024"
#define DAYNAME "Thursday"
#define HH "23"
#endif
void entry(void)
{
    unsigned startsec,startms,i,sec,ms;
#ifdef BAD_CLOCK_OUTPUT
    GetLocalTime((SYSTEMTIME*)1);ExitProcess(99);
#elif defined(BAD_CLOCK_READONLY)
    GetLocalTime((SYSTEMTIME*)&readonly);ExitProcess(99);
#endif
    result.before=0x1234abcdu;result.after=0x89abcdefu;
    GetLocalTime(&result.value);
    startsec=word(&result.value.second);startms=word(&result.value.millisecond);
    need(startsec<60u,20);need(startms<1000u,21);
    /* Demand a real advance, including at least one actual nonzero
       fractional tick. This is a bounded test on an isolated stable RTC,
       not an application duration clock. */
    for(i=0;i<1024u;++i){
        GetLocalTime(&result.value);
        sec=word(&result.value.second);ms=word(&result.value.millisecond);
        need(sec<60u,22);need(ms<1000u,23);
        if(ms&&(sec!=startsec||ms!=startms))break;
    }
    need(i<1024u,24);
    need(result.before==0x1234abcdu,25);need(result.after==0x89abcdefu,26);
    need(word(&result.value.year)==2024u,27);
    need(word(&result.value.month)==MONTH,28);
    need(word(&result.value.day)==DAY,29);
    need(word(&result.value.weekday)==WEEKDAY,30);
    need(word(&result.value.hour)==HOUR,31);
    need(word(&result.value.minute)>=30u,32);
    need(word(&result.value.minute)<40u,33);
    need(GetDateFormatA(0x409u,0,&result.value,0,text,sizeof text)==sizeof MDY,34);
    need(!lstrcmpA(text,MDY),35);
    need(GetDateFormatA(0x409u,0,&result.value,"dddd",text,sizeof text)==sizeof DAYNAME,36);
    need(!lstrcmpA(text,DAYNAME),37);
    need(GetTimeFormatA(0x409u,0,&result.value,"HH",text,sizeof text)==3,38);
    need(!lstrcmpA(text,HH),39);
    ExitProcess(78);
}
