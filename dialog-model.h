#ifndef W32_DIALOG_MODEL_H
#define W32_DIALOG_MODEL_H
#include <stdint.h>
#define W32_DLG_RESOURCE_MAX 1024u
#define W32_DLG_ITEMS 8u
#define W32_DLG_TEMPLATE_ITEMS 6u
#define W32_DLG_TEXT 48u
#define W32_DLG_STATIC 0x82u
#define W32_DLG_BUTTON 0x80u
#define W32_DLG_EDIT 0x81u
#define W32_DLG_VISIBLE 0x10000000UL
#define W32_DLG_ABSOLUTE 1u
#define W32_DLG_TABSTOP 0x00010000UL
struct w32_dialog_item {
    unsigned kind,id,x,y,width,height;
    uint32_t style;
    char text[W32_DLG_TEXT+1u];
};
struct w32_dialog_template {
    uint32_t style;
    unsigned x,y,width,height,count,first_focus;
    char title[W32_DLG_TEXT+1u];
    struct w32_dialog_item item[W32_DLG_ITEMS];
};
/* Standard DLGTEMPLATE, only a fixed owned modeless caption, static text
 * and pushbuttons, plus one standard single-line EDIT; no custom classes,
 * fonts, creation data or unrelated styles.
 * Decodes only an independently checked, bounded read-only resource copy. */
static unsigned dlg16(const uint8_t *p){return (unsigned)p[0]|((unsigned)p[1]<<8);}
static uint32_t dlg32(const uint8_t *p){return (uint32_t)dlg16(p)|((uint32_t)dlg16(p+2)<<16);}
static int dlg_word(const uint8_t *b,unsigned size,unsigned *pos,unsigned *v)
{
    if(*pos>size||2u>size-*pos)return 0;
    *v=dlg16(b+*pos);*pos+=2u;return 1;
}
static int dlg_text(const uint8_t *b,unsigned size,unsigned *pos,char *out,int literal)
{
    unsigned c,n=0;
    while(dlg_word(b,size,pos,&c)){
        if(!c){out[n]=0;return 1;}
        if(c<32u||c>126u||(!literal&&c=='&')||n==W32_DLG_TEXT)return 0;
        out[n++]=(char)c;
    }
    return 0;
}
static int dlg_inside(unsigned x,unsigned y,unsigned w,unsigned h,unsigned width,unsigned height)
{
    return w&&h&&x<=width&&w<=width-x&&y<=height&&h<=height-y;
}
static int dlg_overlap(const struct w32_dialog_item *a,const struct w32_dialog_item *b)
{
    return a->x<b->x+b->width&&b->x<a->x+a->width&&
           a->y<b->y+b->height&&b->y<a->y+a->height;
}
static int dlg_parse(const uint8_t *b,unsigned size,struct w32_dialog_template *d)
{
    unsigned i,j,pos=18u,v,focus=W32_DLG_ITEMS,default_count=0,buttons=0,edits=0;
    struct w32_dialog_item *c;
    uint32_t mandatory=0x80c80000UL,allowed=mandatory|W32_DLG_VISIBLE|0x81UL;
    if(size<24u||size>W32_DLG_RESOURCE_MAX)return 0;
    d->style=dlg32(b);
    if((d->style&mandatory)!=mandatory||(d->style&~allowed)||dlg32(b+4))return 0;
    d->count=dlg16(b+8);d->x=dlg16(b+10);d->y=dlg16(b+12);
    d->width=dlg16(b+14);d->height=dlg16(b+16);
    if(!d->count||d->count>W32_DLG_TEMPLATE_ITEMS||d->x>320u||d->y>240u||
       d->width<48u||d->width>320u||d->height<24u||d->height>240u)return 0;
    if(!dlg_word(b,size,&pos,&v)||v||!dlg_word(b,size,&pos,&v)||v||
       !dlg_text(b,size,&pos,d->title,0)||!d->title[0])return 0;
    for(i=0;i<d->count;++i){
        while(pos&3u){if(pos==size||b[pos++])return 0;}
        if(pos>size||18u>size-pos)return 0;
        c=&d->item[i];c->style=dlg32(b+pos);
        if(dlg32(b+pos+4))return 0;
        c->x=dlg16(b+pos+8);c->y=dlg16(b+pos+10);
        c->width=dlg16(b+pos+12);c->height=dlg16(b+pos+14);c->id=dlg16(b+pos+16);
        pos+=18u;
        if(!dlg_inside(c->x,c->y,c->width,c->height,d->width,d->height)||
           !dlg_word(b,size,&pos,&v)||v!=65535u||!dlg_word(b,size,&pos,&c->kind))return 0;
        if(c->kind==W32_DLG_BUTTON){
            uint32_t button_style=0x50010000UL;
            if((c->style&button_style)!=button_style||(c->style&~(button_style|1u))||
               !c->id||c->id>=0xf000u||c->width<20u||c->height<10u)return 0;
            if(focus==W32_DLG_ITEMS)focus=i;
            if((c->style&1u)&&++default_count>1u)return 0;
            ++buttons;
        }else if(c->kind==W32_DLG_EDIT){
            /* Single-line bordered EDIT with automatic horizontal scroll;
               no password, multiline, owner-draw or unsupported edit styles. */
            if(c->style!=0x50810080UL||!c->id||c->id>=0xf000u||
               c->width<24u||c->height<10u||++edits>1u)return 0;
            if(focus==W32_DLG_ITEMS)focus=i;
        }else if(c->kind==W32_DLG_STATIC){
            if(c->style!=0x50000000UL||!c->id||c->height<8u)return 0;
        }else return 0;
        for(j=0;j<i;++j)
            if((c->id!=65535u&&c->id==d->item[j].id)||dlg_overlap(c,&d->item[j]))return 0;
        if(!dlg_text(b,size,&pos,c->text,c->kind==W32_DLG_EDIT)||(!c->text[0]&&c->kind!=W32_DLG_EDIT)||!dlg_word(b,size,&pos,&v)||v)return 0;
    }
    if(!buttons||focus==W32_DLG_ITEMS||size-pos>3u)return 0;
    while(pos<size)if(b[pos++])return 0;
    d->first_focus=focus;return 1;
}
#endif
