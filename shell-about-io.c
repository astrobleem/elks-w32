/* Actual owned ShellAbout text, bounded and copied from the interpreter.
 * Platform identity is W32 on ELKS, never a fabricated Windows version. */
#include <string.h>
#include "about-io.h"
#include "text-api.h"
static int line_ok(const char *s,unsigned n)
{
    unsigned i;
    for(i=0;i<n;++i)if((unsigned char)s[i]<32u||(unsigned char)s[i]>126u)return 0;
    return 1;
}
uint32_t w32_about_api(uint32_t *a,uint32_t owner)
{
    struct w32_about q;
    uint8_t buf[W32_ABOUT_LINE*W32_ABOUT_LINES+6u];
    unsigned n,term,i,first,end,at;
    char *hash;
    if(!owner||a[0]!=owner||!a[1]||
       !w32_guest_scan(a[1],buf,2u*W32_ABOUT_LINE,&n,&term)||!term||!n||!line_ok((const char*)buf,n))return 0;
    memset(&q,0,sizeof q);
    hash=strchr((char*)buf,'#');
    if(hash){
        unsigned left=(unsigned)(hash-(char*)buf),right=n-left-1u;
        if(!left||left>=W32_ABOUT_LINE||!right||right>=W32_ABOUT_LINE||strchr(hash+1,'#'))return 0;
        memcpy(q.title,buf,left);q.title[left]=0;memcpy(q.app,hash+1,right+1u);
    }else{
        if(n>=W32_ABOUT_LINE-6u)return 0;
        strcpy(q.title,"About ");memcpy(q.title+6,buf,n+1u);memcpy(q.app,buf,n+1u);
    }
    if(a[3]){q.icon=w32_icon_get(a[3]);if(!q.icon)return 0;}
    if(a[2]){
        if(!w32_guest_scan(a[2],buf,sizeof buf,&n,&term)||!term)return 0;
        for(i=0;i<n;){
            first=i;while(i<n&&buf[i]!='\r'&&buf[i]!='\n')++i;
            end=i;
            if(q.lines==W32_ABOUT_LINES||end-first>=W32_ABOUT_LINE||!line_ok((const char*)buf+first,end-first))return 0;
            at=q.lines++;memcpy(q.other[at],buf+first,end-first);q.other[at][end-first]=0;
            if(i<n&&buf[i]=='\r'){++i;if(i==n||buf[i]!='\n')return 0;}
            if(i<n)++i;
        }
    }
    return w32_dialog_about(&q)>0?1u:0u;
}
