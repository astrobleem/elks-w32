#include <stdint.h>
#include <stdio.h>
#include <assert.h>
typedef uint32_t U32;
#include "font-model.h"
int main(void)
{
    U32 a[14]={0},h[FONT_SLOT_CAP],newh;
    struct font_model m={{{0,0}},0};
    unsigned i;
    assert(requested_font(a,"System")==0&&requested_font(a,"fixedsys")==1&&requested_font(a,"SystemFixed")==1);
    assert(requested_font(a,"")==0&&requested_font(a,"Arial")==-1&&requested_font(a,"C:\\Fonts")==-1);
    a[12]=0x31;assert(requested_font(a,"")==1&&requested_font(a,"System")==-1&&requested_font(a,"Fixedsys")==1);
    a[12]=0x22;assert(requested_font(a,"")==0&&requested_font(a,"Fixedsys")==-1);
    a[12]=0x32;assert(requested_font(a,"")==-1);
    a[12]=0;a[4]=700;assert(requested_font(a,"")==-1);
    a[4]=400;a[5]=1;assert(requested_font(a,"")==-1);
    a[5]=0;a[8]=2;assert(requested_font(a,"")==-1);
    a[8]=1;assert(requested_font(a,"System")==0);
    assert(dimensions_match(a,13,6));a[0]=13;a[1]=6;assert(dimensions_match(a,13,6));
    a[0]=(U32)-13;assert(dimensions_match(a,13,6));
    a[0]=14;assert(!dimensions_match(a,13,6));a[0]=0;a[1]=7;assert(!dimensions_match(a,13,6));
    for(i=0;i<FONT_SLOT_CAP;++i){h[i]=font_claim(&m,i&1u);assert(h[i]&&font_find(&m,h[i])->fixed==(i&1u));}
    assert(!font_available(&m)&&!font_claim(&m,1)&&!font_drop(&m,0x63000001u));
    assert(font_drop(&m,h[1])&&!font_find(&m,h[1]));
    newh=font_claim(&m,0);assert(newh!=h[1]&&newh&&font_find(&m,newh)->fixed==0);
    assert(!font_drop(&m,h[1])&&font_drop(&m,newh));
    m.next=FONT_TOKEN_LIMIT;assert(!font_available(&m)&&!font_claim(&m,0));
    puts("Logical font strict request, dimension, unique handle, stale handle and capacity checks passed");
    return 0;
}
