/* Independent standard RT_DIALOG fixture parser checks, no window source. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "dialog-model.h"
static uint8_t b[W32_DLG_RESOURCE_MAX],good[W32_DLG_RESOURCE_MAX];
static unsigned n;
static struct w32_dialog_template d;
static void w16(unsigned a){b[n++]=(uint8_t)a;b[n++]=(uint8_t)(a>>8);}
static void w32(uint32_t a){w16((unsigned)(a&65535u));w16((unsigned)(a>>16));}
static void str16(const char *s){while(*s)w16((unsigned char)*s++);w16(0);}
static void item(uint32_t style,unsigned id,unsigned kind,unsigned x,unsigned y,unsigned w,unsigned h,const char *s)
{
    while(n&3) b[n++]=0;
    w32(style);w32(0);w16(x);w16(y);w16(w);w16(h);w16(id);w16(65535u);w16(kind);str16(s);w16(0);
}
int main(void)
{
    unsigned i,first_item,second_item;
    w32(0x80c80001UL);w32(0);w16(2);w16(100);w16(50);w16(132);w16(66);
    w16(0);w16(0);str16("Find demo");
    first_item=(n+3u)&~3u;
    item(0x50000000UL,101,W32_DLG_STATIC,6,6,108,10,"Actual label");
    second_item=(n+3u)&~3u;
    item(0x50010001UL,1,W32_DLG_BUTTON,68,42,52,16,"OK");
    memcpy(good,b,n);
    assert(dlg_parse(b,n,&d)&&d.count==2&&d.first_focus==1&&d.width==132&&d.height==66);
    assert(d.item[0].kind==W32_DLG_STATIC&&d.item[1].kind==W32_DLG_BUTTON&&d.item[1].id==1&&
           !strcmp(d.title,"Find demo")&&!strcmp(d.item[0].text,"Actual label"));
    for(i=0;i<n;++i)assert(!dlg_parse(b,i,&d));
    b[0]|=0x40;assert(!dlg_parse(b,n,&d));memcpy(b,good,n); /* no DS_SETFONT */
    b[8]=7;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[first_item+12]=255;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[second_item+16]=101;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[second_item+20]=0x81;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[second_item+8]=8;b[second_item+10]=6;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[n-2]=1;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    b[n]=1;assert(!dlg_parse(b,n+1,&d));b[n]=0;assert(dlg_parse(b,n+1,&d));
    n=0;w32(0x80c80001UL);w32(0);w16(2);w16(100);w16(50);w16(132);w16(70);
    w16(0);w16(0);str16("Find demo");
    first_item=(n+3u)&~3u;
    item(0x50810080UL,102,W32_DLG_EDIT,6,20,120,14,"");
    second_item=(n+3u)&~3u;
    item(0x50010001UL,1,W32_DLG_BUTTON,68,46,52,16,"Find");
    memcpy(good,b,n);
    assert(dlg_parse(b,n,&d)&&d.first_focus==0&&d.item[0].kind==W32_DLG_EDIT&&!d.item[0].text[0]);
    for(i=0;i<n;++i)assert(!dlg_parse(b,i,&d));
    b[first_item]|=4;assert(!dlg_parse(b,n,&d));memcpy(b,good,n); /* multiline rejected */
    b[first_item]|=0x20;assert(!dlg_parse(b,n,&d));memcpy(b,good,n); /* password rejected */
    b[second_item+20]=W32_DLG_EDIT;assert(!dlg_parse(b,n,&d));memcpy(b,good,n);
    puts("Standard bounded RT_DIALOG template, exact item/text decoding, truncated/malformed, bounds and style checks passed");
    return 0;
}
