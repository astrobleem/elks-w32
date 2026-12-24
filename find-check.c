/* Independent host check of bounded FINDREPLACEA guest memory only. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "find-io.h"
#include "text-api.h"
static uint8_t guest[1024];
static unsigned writes;
static unsigned readonly;
static void put(unsigned at,uint32_t v)
{unsigned i;for(i=0;i<4;++i,v>>=8)guest[at+i]=(uint8_t)v;}
static uint32_t get(unsigned at)
{return (uint32_t)guest[at]|((uint32_t)guest[at+1]<<8)|((uint32_t)guest[at+2]<<16)|((uint32_t)guest[at+3]<<24);}
int w32_guest_span(uint32_t a,unsigned n,int write)
{return a<=sizeof guest&&n<=sizeof guest-a&&(!write||!readonly);}
int w32_guest_read(uint32_t a,uint8_t *out,unsigned n)
{if(!w32_guest_span(a,n,0))return 0;memcpy(out,guest+a,n);return 1;}
int w32_guest_write(uint32_t a,uint8_t *b,unsigned n)
{if(!w32_guest_span(a,n,1))return 0;++writes;memcpy(guest+a,b,n);return 1;}
int w32_guest_overlaps(uint32_t a,uint32_t na,uint32_t b,uint32_t nb)
{return na&&nb&&(a<=b?b-a<na:a-b<nb);}
int main(void)
{
    char text[W32_FIND_CAP],old[W32_FIND_CAP];unsigned cap;
    uint32_t flags;
    memset(guest,0xa7,sizeof guest);put(64,40);put(68,1);put(76,W32_FR_DOWN|W32_FR_HIDEWHOLEWORD);
    put(80,256);put(88,80);memcpy(guest+256,"Seed",5);
    assert(w32_find_prepare(64,1,text,&cap,&flags)&&cap==80&&!strcmp(text,"Seed")&&flags==(W32_FR_DOWN|W32_FR_HIDEWHOLEWORD));
    assert(w32_find_address()==64&&!writes&&!w32_find_error());
    assert(!w32_find_prepare(64,1,text,&cap,&flags)&&!writes);
    w32_find_set_message(0xc003);
    assert(w32_find_message()==0xc003&&w32_find_notify("needle",W32_FR_MATCHCASE,W32_FR_FINDNEXT)&&writes==2);
    assert(!strcmp((char*)guest+256,"needle")&&guest[263]==0xa7&&get(76)==(W32_FR_HIDEWHOLEWORD|W32_FR_MATCHCASE|W32_FR_FINDNEXT));
    assert(get(64)==40&&get(68)==1&&get(80)==256&&get(88)==80);
    memcpy(old,guest+256,80);put(80,257);
    assert(!w32_find_notify("changed",W32_FR_DOWN,W32_FR_FINDNEXT)&&writes==2&&!memcmp(old,guest+256,80));put(80,256);
    readonly=1;assert(!w32_find_notify("changed",0,W32_FR_FINDNEXT)&&writes==2);readonly=0;
    assert(!w32_find_notify("",0,W32_FR_FINDNEXT)&&writes==2);
    assert(w32_find_notify("",0,W32_FR_DIALOGTERM)&&writes==4&&!guest[256]&&get(76)==(W32_FR_HIDEWHOLEWORD|W32_FR_DIALOGTERM));
    w32_find_clear();assert(!w32_find_address()&&!w32_find_message());
    assert(w32_find_prepare(64,1,text,&cap,&flags)&&!text[0]&&flags==W32_FR_HIDEWHOLEWORD);w32_find_clear();
    put(64,39);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_STRUCTSIZE);put(64,40);
    put(68,2);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_INITIALIZATION);put(68,1);
    put(76,0x100);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_INITIALIZATION);put(76,0);
    put(88,0);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_BUFFER);
    put(88,257);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_BUFFER);
    put(88,80);put(80,60);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_BUFFER);put(80,256);
    memset(guest+256,'a',80);assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_BUFFER);
    guest[256]='\n';guest[257]=0;assert(!w32_find_prepare(64,1,text,&cap,&flags)&&w32_find_error()==W32_FIND_BUFFER);
    assert(writes==4&&!w32_find_address());
    puts("FINDREPLACEA exact structure/buffer, input flags, lifetime, bounds and notification writes passed");
    return 0;
}
