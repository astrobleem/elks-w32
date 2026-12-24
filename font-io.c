/* Ordinary logical font mapping. The cached Nano-X physical stock fonts
   already provide the actual measured raster glyphs and are display-owned. */
#include <stdint.h>
#include <stdio.h>
#include "font-io.h"
#include "text-api.h"
#include "window-nx.h"
typedef uint8_t U8;
typedef uint32_t U32;
#include "font-model.h"
static struct font_model fonts;
const char *w32_font_create(const U32 *a,U32 *result)
{
    U8 face[FONT_FACE_CAP];unsigned n,terminated;
    struct w32_text_metrics m;
    int fixed;
    *result=0;face[0]=0;
    if(a[13]){
        if(!w32_guest_scan(a[13],face,sizeof face,&n,&terminated))
            return "invalid CreateFontA counted face name";
        if(!terminated)return 0;
    }
    fixed=requested_font(a,(const char *)face);
    if(fixed<0||!font_available(&fonts))return 0;
    if(!w32_display_open()||!w32_gdi_text_metrics(fixed,&m)||
       (int)m.fixed!=fixed||!dimensions_match(a,m.height,m.average))return 0;
    *result=font_claim(&fonts,(unsigned)fixed);
    return 0;
}
int w32_font_kind(U32 handle)
{
    struct font_slot *slot=font_find(&fonts,handle);
    return slot?(int)slot->fixed:-1;
}
int w32_font_delete(U32 handle){return font_drop(&fonts,handle);}
void w32_font_release_all(void)
{
    unsigned i,remaining=0;
    if(!fonts.next)return;
    for(i=0;i<FONT_SLOT_CAP;++i)if(fonts.slots[i].handle){
        ++remaining;font_drop(&fonts,fonts.slots[i].handle);
    }
    printf("W32 FONT OBJECTS CLOSED: %lu created, %u remaining logical handles released\n",
           (unsigned long)fonts.next,remaining);
}
