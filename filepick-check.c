/* Host-only check of the exact bounded OPENFILENAME wire contract. The
 * modal decision is a unit-test stub; actual rendering/input has its own PE. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "filepick-io.h"
#include "file-io.h"
#include "find-io.h"
#include "text-api.h"
#define STRUCT 64u
#define FILEBUF 256u
#define TITLEBUF 600u
#define FILTER 800u
#define EXT 950u
#define DIR 960u
static uint8_t guest[2048],before[2048];
static uint32_t error;
static unsigned writes,dialogs,available=1,after_choice;
static int decision=1;
static struct w32_file_pick observed;
static void put(unsigned at,uint32_t v)
{unsigned i;for(i=0;i<4;++i,v>>=8)guest[at+i]=(uint8_t)v;}
static uint32_t get(unsigned at)
{return (uint32_t)guest[at]|((uint32_t)guest[at+1]<<8)|((uint32_t)guest[at+2]<<16)|((uint32_t)guest[at+3]<<24);}
int w32_guest_span(uint32_t a,unsigned n,int write)
{(void)write;return a<=sizeof guest&&n<=sizeof guest-a;}
int w32_guest_read(uint32_t a,uint8_t *out,unsigned n)
{if(!w32_guest_span(a,n,0))return 0;memcpy(out,guest+a,n);return 1;}
int w32_guest_write(uint32_t a,uint8_t *b,unsigned n)
{if(!w32_guest_span(a,n,1))return 0;++writes;memcpy(guest+a,b,n);return 1;}
int w32_guest_overlaps(uint32_t a,uint32_t na,uint32_t b,uint32_t nb)
{return na&&nb&&(a<=b?b-a<na:a-b<nb);}
void w32_find_error_set(uint32_t e){error=e;}
int w32_file_dialog_name(unsigned save,char *out,unsigned cap)
{
    const char *name=save?"OUT.TXT":"NOTE.TXT";
    if(!available||strlen(name)+1u>cap)return 0;
    strcpy(out,name);return 1;
}
int w32_dialog_file_pick(const struct w32_file_pick *pick)
{
    observed=*pick;++dialogs;if(after_choice)available=0;return decision;
}
static void init(unsigned size)
{
    static const char filters[]="Text files\0*.TXT\0Binary files\0*.BIN\0\0";
    memset(guest,0xa7,sizeof guest);memset(guest+STRUCT,0,88);
    put(STRUCT,size);put(STRUCT+4,1);put(STRUCT+12,FILTER);put(STRUCT+24,1);
    put(STRUCT+28,FILEBUF);put(STRUCT+32,260);put(STRUCT+36,TITLEBUF);put(STRUCT+40,13);
    put(STRUCT+52,0x8080cu);put(STRUCT+60,EXT);
    guest[FILEBUF]=0;guest[TITLEBUF]=0;memcpy(guest+FILTER,filters,sizeof filters);
    memcpy(guest+EXT,"TXT",4);guest[DIR]=0;
    writes=dialogs=after_choice=0;available=1;decision=1;
}
static unsigned call(unsigned save)
{
    uint32_t r=9;assert(!w32_filepick_api(save,STRUCT,1,&r));return (unsigned)r;
}
int main(void)
{
    init(76);
    assert(call(0)==1&&!error&&dialogs==1&&writes==4);
    assert(observed.matching&&!strcmp(observed.name,"NOTE.TXT")&&!strcmp(observed.filter,"Text files"));
    assert(!strcmp((char*)guest+FILEBUF,"NOTE.TXT")&&!strcmp((char*)guest+TITLEBUF,"NOTE.TXT")&&
           get(STRUCT+24)==1&&get(STRUCT+56)==(5u<<16)&&get(STRUCT+52)==0x8080cu);
    assert(guest[FILEBUF+9]==0xa7&&guest[TITLEBUF+9]==0xa7&&get(STRUCT+32)==260);
    assert(w32_filepick_matches(&observed,"note.txt")&&w32_filepick_matches(&observed,"NOTE")&&
           !w32_filepick_matches(&observed,"OTHER.TXT")&&!w32_filepick_matches(&observed,"../NOTE.TXT"));
    init(76);decision=0;memcpy(before,guest,sizeof guest);
    assert(!call(0)&&!error&&!writes&&dialogs==1&&!memcmp(before,guest,sizeof guest));
    init(75);assert(!call(0)&&error==1&&!dialogs&&!writes);
    init(76);put(STRUCT+4,77);assert(!call(0)&&error==2&&!dialogs&&!writes);
    init(76);put(STRUCT+52,0x20);assert(!call(0)&&error==2&&!dialogs&&!writes);
    init(76);put(STRUCT+52,0x200);assert(!call(0)&&error==2&&!dialogs&&!writes);
    init(76);put(STRUCT+32,0);assert(!call(0)&&error==0x3003&&!dialogs&&!writes);
    init(76);put(STRUCT+36,FILEBUF+4);assert(!call(0)&&error==0x3003&&!dialogs&&!writes);
    init(76);put(STRUCT+44,DIR);memcpy(guest+DIR,"C:\\",4);assert(!call(0)&&error==0x3002&&!dialogs&&!writes);
    init(76);put(STRUCT+12,FILTER);memcpy(guest+FILTER,"Bad\0../*\0\0",11);assert(!call(0)&&error==2&&!dialogs&&!writes);
    init(76);put(STRUCT+24,2);decision=0;assert(!call(0)&&!error&&dialogs==1&&!writes&&!observed.matching);
    init(76);put(STRUCT+32,2);assert(!call(0)&&error==0x3003&&dialogs==1&&writes==1&&guest[FILEBUF]==9&&guest[FILEBUF+1]==0);
    init(76);available=0;assert(!call(0)&&error==2&&!dialogs&&!writes);
    init(76);after_choice=1;assert(!call(0)&&error==2&&dialogs==1&&!writes);
    init(88);put(STRUCT+52,0x80806u);put(STRUCT+60,EXT);memcpy(guest+EXT,"BIN",4);
    assert(call(1)==1&&!error&&dialogs==1&&writes==4&&!strcmp((char*)guest+FILEBUF,"OUT.TXT")&&
           !strcmp((char*)guest+TITLEBUF,"OUT.TXT")&&get(STRUCT+56)==(4u<<16)&&get(STRUCT+52)==0x80c06u);
    init(88);put(STRUCT+76,1);assert(!call(1)&&error==2&&!dialogs&&!writes);
    puts("OPENFILENAMEA 76/88-byte structure, exact capability/filter, cancellation, result offsets and bounded errors passed");
    return 0;
}
