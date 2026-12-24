/* Host checks of the copied ShellAboutA strings, not native dialog pixels. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "about-io.h"
#include "text-api.h"
static unsigned calls,accepted=1;
static uint8_t bytes[512];
static struct w32_icon icon;
static struct w32_about seen;
int w32_guest_scan(uint32_t a,uint8_t *out,unsigned cap,unsigned *n,unsigned *t)
{
    unsigned i;*t=0;
    for(i=0;i<cap;++i){
        if(!a||a>=sizeof bytes||i>=sizeof bytes-a||bytes[a+i]>127u)return 0;
        out[i]=bytes[a+i];if(!out[i]){*n=i;*t=1;return 1;}
    }
    *n=cap;return 1;
}
const struct w32_icon *w32_icon_get(uint32_t token){return token==0x440u?&icon:0;}
int w32_dialog_about(const struct w32_about *a){seen=*a;++calls;return accepted;}
static void put(unsigned address,const char *s){strcpy((char*)bytes+address,s);}
int main(void)
{
    uint32_t a[]={1,1,120,0x440};
    char longtext[100];unsigned i;
    put(1,"Custom title#Original application");put(120,"Line one\r\nLine two\nLine three");
    assert(w32_about_api(a,1)==1&&calls==1&&seen.icon==&icon&&!strcmp(seen.title,"Custom title")&&
           !strcmp(seen.app,"Original application")&&seen.lines==3&&!strcmp(seen.other[0],"Line one")&&
           !strcmp(seen.other[1],"Line two")&&!strcmp(seen.other[2],"Line three"));
    assert(!strcmp((char*)bytes+1,"Custom title#Original application"));
    assert(!strcmp((char*)bytes+120,"Line one\r\nLine two\nLine three"));
    put(1,"Plain");a[2]=120;a[3]=0;put(120,"");assert(w32_about_api(a,1)==1&&calls==2&&
        !strcmp(seen.title,"About Plain")&&!strcmp(seen.app,"Plain")&&!seen.icon&&!seen.lines);
    a[2]=0;accepted=0;assert(w32_about_api(a,1)==0&&calls==3);accepted=1;
    assert(!w32_about_api(a,0)&&!w32_about_api(a,2)&&calls==3);
    a[0]=0;assert(!w32_about_api(a,1));a[0]=1;
    a[1]=0;assert(!w32_about_api(a,1));a[1]=1;
    put(1,"");assert(!w32_about_api(a,1));
    put(1,"Title#");assert(!w32_about_api(a,1));
    put(1,"#Name");assert(!w32_about_api(a,1));
    put(1,"A#B#C");assert(!w32_about_api(a,1));
    put(1,"A\nB");assert(!w32_about_api(a,1));
    memset(longtext,'x',sizeof longtext-1);longtext[sizeof longtext-1]=0;put(1,longtext);assert(!w32_about_api(a,1));
    longtext[42]=0;put(1,longtext);assert(w32_about_api(a,1)==1&&calls==4&&strlen(seen.title)==48);
    longtext[42]='x';longtext[43]=0;put(1,longtext);assert(!w32_about_api(a,1));
    longtext[43]='x';longtext[48]='#';for(i=49;i<97;++i)longtext[i]='y';longtext[97]=0;put(1,longtext);
    assert(w32_about_api(a,1)==1&&calls==5&&strlen(seen.title)==48&&strlen(seen.app)==48);
    put(1,"Plain");a[2]=120;a[3]=123;assert(!w32_about_api(a,1));a[3]=0;
    put(120,"a\rb");assert(!w32_about_api(a,1));
    put(120,"a\n\n\nb");assert(!w32_about_api(a,1));
    put(120,"a\x7f");assert(!w32_about_api(a,1));
    longtext[48]='x';longtext[49]=0;put(120,longtext);assert(!w32_about_api(a,1));
    longtext[48]=0;put(120,longtext);
    assert(w32_about_api(a,1)==1&&calls==6&&strlen(seen.other[0])==48);
    a[1]=511;bytes[511]='x';assert(!w32_about_api(a,1));a[1]=1;
    a[2]=511;assert(!w32_about_api(a,1)&&calls==6);
    puts("ShellAbout bounded text, icon and owner checks passed");return 0;
}
