/* Bounded ordinary text/locale/time operations, separated from the CPU
   translation unit to leave room in the stock medium-model text banks. */
#include "text-api.h"
#if !defined(W32_ELKS_WIDE) || defined(W32_NANOX)
#include <string.h>
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
#include <sys/time.h>
#include <stdlib.h>
#endif
typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
#define ASCII_CAP 256u
static U16 r16(const U8 *p){return (U16)(p[0]|(U16)p[1]<<8);}
/* Read at most limit bytes within a single validated guest region. A bounded
 * copy may stop at its prefix limit; full string callers require a NUL. */
int w32_guest_scan(U32 addr,U8 *buf,unsigned limit,unsigned *len,unsigned *terminated)
{
    unsigned i;
    if(!limit||limit>ASCII_CAP)return 0;
    *terminated=0;
    for(i=0;i<limit;++i) {
        if(!w32_guest_span(addr,i+1u,0)||!w32_guest_read(addr+i,buf+i,1)||buf[i]>127u)return 0;
        if(!buf[i]){*terminated=1;*len=i;return 1;}
    }
    *len=limit;return 1;
}
static int ascii_full(U32 addr,U8 *buf,unsigned *len)
{
    unsigned terminated;
    return w32_guest_scan(addr,buf,ASCII_CAP,len,&terminated)&&terminated;
}
static unsigned ascii_fold(unsigned ch)
{
    return ch>='A'&&ch<='Z'?ch+('a'-'A'):ch;
}
static const char *ascii_api(unsigned api,U32 *a,U32 *result)
{
    U8 left[ASCII_CAP],right[ASCII_CAP];
    unsigned n=0,m=0,limit,terminated,readn,i,x,y;
    *result=0;
    if(api==W32_TEXT_CHARNEXT||api==W32_TEXT_CHARPREV) {
        if(!ascii_full(a[0],left,&n))return "invalid bounded ASCII navigation string";
        if(api==W32_TEXT_CHARNEXT){*result=a[0]+(n?1u:0u);return 0;}
        if(a[1]<a[0]||a[1]-a[0]>n)return "CharPrevA outside bounded string";
        *result=a[1]==a[0]?a[0]:a[1]-1u;return 0;
    }
    if(api==W32_TEXT_STRCPYN) {
        if(!a[2]||a[2]>ASCII_CAP)return "unsupported lstrcpynA capacity";
        limit=(unsigned)a[2];
        if(!w32_guest_scan(a[1],left,limit>1u?limit-1u:1u,&n,&terminated))
            return "invalid lstrcpynA ASCII source";
        readn=n+terminated;
        if(n>=limit)n=limit-1u;
        if(!w32_guest_span(a[0],limit,1)||w32_guest_overlaps(a[0],limit,a[1],readn))
            return "invalid lstrcpynA destination or overlap";
        left[n]=0;
        if(!w32_guest_write(a[0],left,n+1u))return "invalid lstrcpynA destination";
        *result=a[0];return 0;
    }
    if(!ascii_full(a[0],left,&n)||!ascii_full(a[1],right,&m))
        return "invalid bounded ASCII string";
    if(api==W32_TEXT_STRCMPI) {
        for(i=0;;++i) {
            x=ascii_fold(left[i]);y=ascii_fold(right[i]);
            if(x!=y){*result=x<y?0xffffffffuL:1u;return 0;}
            if(!x)return 0;
        }
    }
    if(api==W32_TEXT_STRCAT) {
        if(m>ASCII_CAP-1u-n||!w32_guest_span(a[0],n+m+1u,1)||
           w32_guest_overlaps(a[0],n+m+1u,a[1],m+1u))return "invalid lstrcatA destination or overlap";
        if(!w32_guest_write(a[0]+n,right,m+1u))return "invalid lstrcatA destination";
        *result=a[0];return 0;
    }
    return "unsupported bounded ASCII API";
}
/* The local display-title convention always includes extensions. This only
 * examines an ASCII string; no filesystem, device/UNC paths, or shell lookup.
 * Keep the Win32 WORD capacity and signed short result semantics. */
static const char *file_title_api(U32 *a,U32 *result)
{
    U8 path[ASCII_CAP];
    unsigned n,base=0,i,c,required,capacity=(unsigned)(a[2]&0xffffuL);
    *result=0xffffffffuL;
    if(!ascii_full(a[0],path,&n))return "invalid bounded GetFileTitleA path";
    if(!n)return 0;
    if(n>=2&&path[1]==':') {
        c=ascii_fold(path[0]);
        if(c<'a'||c>'z')return 0;
        base=2;
    }
    /* A drive-relative name and single rooted separator are permitted.
       Doubled leading separators (UNC or device namespaces) are not. */
    if(base+1u<n&&(path[base]=='/'||path[base]=='\\')&&
       (path[base+1u]=='/'||path[base+1u]=='\\'))return 0;
    for(i=base;i<n;++i) {
        c=path[i];
        if(c=='/'||c=='\\'){base=i+1u;continue;}
        if(c<32u||c>126u||c=='<'||c=='>'||c==':'||c=='"'||
           c=='|'||c=='?'||c=='*')return 0;
    }
    if(base==n||path[n-1u]==' '||path[n-1u]=='.')return 0;
    required=n-base+1u;
    if(capacity<required){*result=required;return 0;}
    if(!w32_guest_span(a[1],required,1)||w32_guest_overlaps(a[1],required,a[0],n+1u)||
       !w32_guest_write(a[1],path+base,required))
        return "invalid GetFileTitleA destination or overlap";
    *result=0;
    return 0;
}
#include "date-time.h"
static const char *datetime_fail(U32 *last_error,unsigned error)
{
    if(last_error)*last_error=error;
    return 0;
}
static const char *datetime_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    U8 wire[16],pattern[DATE_PATTERN_CAP],out[DATE_TEXT_CAP];
    struct date_fields f;
    unsigned n=0,terminated,required,flags;
    int is_time=api==W32_TEXT_TIMEFORMAT;
    *result=0;
    /* Only explicit English (US). No inferred user/system locale or clock. */
    if(a[0]!=0x0409u||!a[2]||a[5]>0x7fffffffuL)return datetime_fail(last_error,87);
    if(!w32_guest_span(a[2],16,0)||!w32_guest_read(a[2],wire,16))
        return "invalid date/time SYSTEMTIME span";
    f.weekday=0;f.year=r16(wire);f.month=r16(wire+2);f.day=r16(wire+6);
    f.hour=r16(wire+8);f.minute=r16(wire+10);f.second=r16(wire+12);f.millis=r16(wire+14);
    if(is_time?!time_validate(&f):!date_validate(&f))return datetime_fail(last_error,87);
    if(a[3]) {
        if(a[1])return datetime_fail(last_error,1004);
        if(!w32_guest_scan(a[3],pattern,DATE_PATTERN_CAP,&n,&terminated))
            return "invalid bounded date/time pattern";
        if(!terminated)return datetime_fail(last_error,87);
    } else {
        /* Fixed guest convention. A default request for explicit en-US never
           consults an external configuration. LOCALE_NOUSEROVERRIDE may
           accompany the supported default-pattern flags. */
        if(a[1]&~(0x80000000uL|(is_time?15uL:3uL)))return datetime_fail(last_error,1004);
        flags=(unsigned)(a[1]&15uL);
        if(!is_time){
            if(flags==3u)return datetime_fail(last_error,1004);
            strcpy((char *)pattern,flags==2u?en_us_longdate:en_us_shortdate);
        } else if(!flags) {
            strcpy((char *)pattern,en_us_timeformat);
        } else {
            pattern[0]=(flags&8u)?'H':'h';n=1;
            if(!(flags&1u)){memcpy(pattern+n,":mm",3);n+=3;
                if(!(flags&2u)){memcpy(pattern+n,":ss",3);n+=3;}}
            if(!(flags&4u)){memcpy(pattern+n," tt",3);n+=3;}
            pattern[n]=0;
        }
    }
    required=date_render(is_time,&f,(char *)pattern,(char *)out);
    if(!required)return datetime_fail(last_error,87);
    if(!a[5]){*result=required;return 0;}
    if(a[5]<required||!a[4])return datetime_fail(last_error,122);
    if(!w32_guest_span(a[4],required,1)||w32_guest_overlaps(a[4],required,a[2],16)||
       (a[3]&&w32_guest_overlaps(a[4],required,a[3],n+1u))||
       !w32_guest_write(a[4],out,required))return "invalid date/time destination or overlap";
    *result=required;return 0;
}
/* Text-only explicit en-US date/time metadata; no host locale, numeric
   return mode, user overrides, or other locale fields. */
static const char *locale_api(U32 *a,U32 *result,U32 *last_error)
{
    U8 out[DATE_TEXT_CAP];
    unsigned required;
    *result=0;
    if(a[0]!=0x0409u||a[3]>0x7fffffffuL)return datetime_fail(last_error,87);
    if(a[1]&~0x8000ffffuL)return datetime_fail(last_error,1004);
    required=date_locale_text((unsigned)(a[1]&0xffffuL),(char *)out);
    if(!required)return datetime_fail(last_error,1004);
    if(!a[3]){*result=required;return 0;}
    if(!a[2])return datetime_fail(last_error,87);
    if(a[3]<required)return datetime_fail(last_error,122);
    if(!w32_guest_span(a[2],required,1)||
       !w32_guest_write(a[2],out,required))return "invalid locale information destination";
    *result=required;return 0;
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
#include "clock-local.h"
/* Real ordinary ELKS clock read; no host-side implementation, setters,
   timezone database, DST inference or guest-defined native address. */
const char *w32_local_clock_api(U32 address,U32 *result)
{
    struct timeval now;
    struct tm *local;
    time_t second;
    struct date_fields f;
    unsigned words[8],i;
    U8 wire[16];
    int west;
    *result=0; /* GetLocalTime has no return value. */
    if(!w32_guest_span(address,sizeof wire,1))return "invalid GetLocalTime SYSTEMTIME destination";
    if(!fixed_clock_zone(getenv("TZ"),&west))return "unsupported ELKS clock timezone";
    /* Bounded to the signed 32-bit ELKS timeval second range. The libc
       time_t is unsigned but this avoids its post-2038 signed products. */
    if(gettimeofday(&now,0)<0||now.tv_sec<0||now.tv_usec<0||now.tv_usec>=1000000L)
        return "ELKS clock unavailable or out of range";
    second=(time_t)now.tv_sec;
    local=localtime(&second);
    if(!local||timezone!=(long)west*3600L||local->tm_year<69||local->tm_year>138||
       local->tm_mon<0||local->tm_mon>11||local->tm_wday<0||local->tm_wday>6)
        return "unsupported ELKS local clock result";
    f.year=(unsigned)(local->tm_year+1900);f.month=(unsigned)(local->tm_mon+1);
    f.day=(unsigned)local->tm_mday;f.hour=(unsigned)local->tm_hour;
    f.minute=(unsigned)local->tm_min;f.second=(unsigned)local->tm_sec;
    f.millis=(unsigned)(now.tv_usec/1000L);
    if(!date_validate(&f)||!time_validate(&f)||f.weekday!=(unsigned)local->tm_wday)
        return "invalid ELKS local clock fields";
    words[0]=f.year;words[1]=f.month;words[2]=f.weekday;words[3]=f.day;
    words[4]=f.hour;words[5]=f.minute;words[6]=f.second;words[7]=f.millis;
    for(i=0;i<8u;++i){wire[2u*i]=(U8)words[i];wire[2u*i+1u]=(U8)(words[i]>>8);}
    if(!w32_guest_write(address,wire,sizeof wire))return "invalid GetLocalTime SYSTEMTIME destination";
    return 0;
}
#endif

/* Caption validation uses the same checked guest-copy boundary. */
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
#include "legacy-text.h"
/* Cold setup: emit exactly the quoted basename into the fixed 81-byte
 * runtime buffer. No filesystem access or host path exposure. */
unsigned w32_command_basename(const char *path,U8 *out)
{
    const char *name=path,*p;
    unsigned n=1;
    for(p=path;*p;++p)if(*p=='/'||*p=='\\')name=p+1;
    if(!*name)return 0;
    out[0]='"';
    while(*name) {
        unsigned c=(U8)*name++;
        if(c<32||c>126||c=='"'||n>=79u)return 0;
        out[n++]=(U8)c;
    }
    out[n++]='"';out[n++]=0;
    return n;
}
int w32_caption_args(U32 msg,U32 wp,U32 lp,char *title)
{
    unsigned i;
    if(msg==0x000cu){
        title[0]=0;
        if(wp||(lp&&!w32_guest_ansi(lp,title,49u)))return 0;
        for(i=0;title[i];++i)if((unsigned char)title[i]<32u||(unsigned char)title[i]>126u)return 0;
        return 1;
    }
    if(msg==0x000du)
        return wp<=1024uL&&(!wp||w32_guest_span(lp,(unsigned)wp,1));
    return msg==0x000eu&&!wp&&!lp;
}
#endif

const char *w32_text_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    if(api<=W32_TEXT_STRCAT)return ascii_api(api,a,result);
    if(api==W32_TEXT_FILETITLE)return file_title_api(a,result);
    if(api==W32_TEXT_DATEFORMAT||api==W32_TEXT_TIMEFORMAT)
        return datetime_api(api,a,result,last_error);
    if(api==W32_TEXT_LOCALEINFO)return locale_api(a,result,last_error);
    return "unsupported bounded text API";
}
#endif
