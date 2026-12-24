/* Standard numeric RT_MENU, checked read-only PE data; one bar with
 * single-level dropdowns. Classic header (version 0, offset 0).
 * Microsoft MENUITEMTEMPLATE and MENUITEMTEMPLATEHEADER. */
#include "menu-nx.h"
#define RT_MENU 4u
#define MENU_RESOURCE_MAX 4096uL
static struct w32_menu class_menu;
static unsigned class_menu_id;

static int menu_word(U32 at,U32 bytes,U32 *pos,unsigned *out)
{
    U8 b[2];
    if(!in_range(*pos,2,bytes)||!resource_read(at+*pos,b,2))return 0;
    *pos+=2;*out=r16(b);return 1;
}
static int menu_label(U32 at,U32 bytes,U32 *pos,char *label)
{
    unsigned i=0,c;
    while(menu_word(at,bytes,pos,&c)) {
        if(!c){label[i]=0;return 1;}
        if(i==MENU_LABEL_MAX||c>126u||(c<32u&&c!=9u))return 0;
        label[i++]=(char)c;
    }
    return 0;
}
static int menu_load(unsigned id)
{
    U32 at=0,bytes=0,pos=0;
    unsigned flags,topflags,i,j,k,l,version,off;
    struct w32_menu_popup *p;
    struct w32_menu_item *row;
    class_menu.count=0;
    if(!id)return 1;
    if(resource_data(RT_MENU,id,&at,&bytes)!=1||bytes>MENU_RESOURCE_MAX||
       !menu_word(at,bytes,&pos,&version)||version||
       !menu_word(at,bytes,&pos,&off)||off)return 0;
    for(i=0;i<MENU_TOP_MAX;++i) {
        p=&class_menu.popup[i];p->count=0;
        if(!menu_word(at,bytes,&pos,&topflags)||
           (topflags&~(MENU_POPUP|MENU_END))||!(topflags&MENU_POPUP)||
           !menu_label(at,bytes,&pos,p->caption.label)||!p->caption.label[0])return 0;
        for(j=0;j<MENU_ROW_MAX;++j) {
            row=&p->row[j];
            if(!menu_word(at,bytes,&pos,&flags)||
               (flags&~(MENU_GRAYED|MENU_DISABLED|MENU_CHECKED|MENU_END))||
               !menu_word(at,bytes,&pos,&row->id)||row->id>=0xf000u||
               !menu_label(at,bytes,&pos,row->label)||(!row->id)!=(!row->label[0])||
               (!row->id&&(flags&~MENU_END)))return 0;
            if(row->id) {
                /* No ambiguous ID resolution through the parent menu. */
                for(k=0;k<=i;++k)
                    for(l=0;l<(k==i?j:class_menu.popup[k].count);++l)
                        if(class_menu.popup[k].row[l].id==row->id)return 0;
            }
            row->flags=flags&(MENU_GRAYED|MENU_DISABLED|MENU_CHECKED);
            if(flags&MENU_END)break;
        }
        if(j==MENU_ROW_MAX)return 0;
        p->count=j+1u;
        if(topflags&MENU_END)break;
    }
    if(i==MENU_TOP_MAX||pos!=bytes)return 0;
    class_menu.count=i+1u;return 1;
}
static struct w32_menu_item *menu_item(U32 h,U32 value,unsigned flags)
{
    unsigned i,j,first,last;
    struct w32_menu_popup *p;
    if(!class_menu.count||value>65535uL||h<MENU_FIRST||h>MENU_FIRST+class_menu.count)return 0;
    if(h==MENU_FIRST) {
        if(flags&MENU_BYPOSITION)return 0; /* no bar-state API yet */
        first=0;last=class_menu.count;
    } else {
        first=(unsigned)(h-MENU_FIRST-1u);last=first+1u;
        if(flags&MENU_BYPOSITION) {
            p=&class_menu.popup[first];
            return value<p->count&&p->row[(unsigned)value].id?&p->row[(unsigned)value]:0;
        }
    }
    for(i=first;i<last;++i) {
        p=&class_menu.popup[i];
        for(j=0;j<p->count;++j)
            if(p->row[j].id&&p->row[j].id==value)return &p->row[j];
    }
    return 0;
}
