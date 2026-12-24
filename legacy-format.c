/* Existing bounded ANSI and decimal formatting, separated only for
 * ordinary code-bank capacity. Uses the same checked interpreter copies. */
#include <stdint.h>
#include <string.h>
#include "legacy-text.h"
#include "text-api.h"
typedef uint8_t U8;
typedef uint32_t U32;
static U32 legacy_get32(const U8 *p)
{
    return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);
}
const char *w32_legacy_string_api(unsigned api,U32 *a,U32 *result)
{
    char left[121],right[121];
    unsigned n;
    if (api==W32_LEGACY_STRLEN) {
        if (!a[0]) {*result=0;return 0;}
        if (!w32_guest_ansi(a[0],left,sizeof left))return "invalid lstrlenA string";
        *result=(U32)strlen(left);return 0;
    }
    if (api==W32_LEGACY_STRCPY) {
        if (!w32_guest_ansi(a[1],right,sizeof right))return "invalid lstrcpyA source";
        n=(unsigned)strlen(right)+1u;
        if(!w32_guest_span(a[0],n,1))return "invalid lstrcpyA destination";
        if(!w32_guest_write(a[0],(U8*)right,n))return "invalid GUI output region";
        *result=a[0];return 0;
    }
    if (!w32_guest_ansi(a[0],left,sizeof left)||!w32_guest_ansi(a[1],right,sizeof right))
        return "invalid lstrcmpA string";
    /* ASCII ordinal equality/comparison; locale collation is not supplied. */
    n=0;
    while(left[n]&&left[n]==right[n])++n;
    *result=(U32)(int32_t)((int)(U8)left[n]-(int)(U8)right[n]);
    return 0;
}
/* Actual cdecl variadic call path, restricted to bounded decimal formatting
 * and %% for ordinary scoreboard labels. Never delegate a guest format to
 * the host's printf; every argument is read from checked guest stack bytes. */
const char *w32_legacy_format_api(U32 out,U32 format,U32 argsp,U32 *result)
{
    char text[121],fmt[81],rev[12];
    unsigned i=0,n=0,k,argn=0,negative;
    U32 value;
    U8 argbuf[32];
    if (!w32_guest_ansi(format,fmt,sizeof fmt))return "invalid wsprintfA format";
    while (fmt[i]) {
        char ch=fmt[i++];
        if (ch!='%') {
            if (n>=120u)return "wsprintfA output too long";
            text[n++]=ch;continue;
        }
        ch=fmt[i++];
        if (ch=='%') {
            if(n>=120u)return "wsprintfA output too long";
            text[n++]='%';continue;
        }
        if (ch=='l')ch=fmt[i++];
        if (ch!='u'&&ch!='d')return "unsupported wsprintfA format";
        if (argn>=8 || argsp<W32_LEGACY_STACK_BASE ||
            argsp-W32_LEGACY_STACK_BASE>W32_LEGACY_STACK_SIZE-4u*(argn+1u))
            return "invalid wsprintfA argument stack";
        if(!w32_guest_read(argsp,argbuf,4u*(argn+1u)))return "invalid wsprintfA argument";
        value=legacy_get32(argbuf+4u*argn++);
        negative=ch=='d'&&(value&0x80000000uL)!=0;
        if(negative)value=0uL-value;
        k=0;
        do {rev[k++]=(char)('0'+value%10uL);value/=10uL;}while(value);
        if(n+k+negative>120u)return "wsprintfA output too long";
        if(negative)text[n++]='-';
        while(k)text[n++]=rev[--k];
    }
    if(!w32_guest_span(out,n+1u,1))return "invalid wsprintfA destination";
    text[n]=0;
    if(!w32_guest_write(out,(U8*)text,n+1u))return "invalid GUI output region";
    *result=n;return 0;
}
