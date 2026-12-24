/* Independently implemented fixed modeless UI on the ordinary shared
 * Nano-X connection. All native window IDs are created here and retained
 * privately. Resource and guest pointers never become native window IDs. */
#include <string.h>
#include "nano-X.h"
#include "dialog-nx.h"
#include "dialog-model.h"
#include "dialog-edit.h"
#include "find-io.h"
#include "filepick-io.h"
#include "about-io.h"
#include "icon-paint.h"
#include "resource-io.h"
#include "window-nx.h"
#include "edit-nx.h"
#define DLG_TOKEN_BASE 0x7000u
#define DLG_TOKEN_LAST 0x7ff0u
#define DLG_CAPTION 22u
#define DLG_COLOR GR_RGB(192,192,192)
/* System-owned common Find controls are built here, never accepted as
 * arbitrary resource classes or native window handles from a PE. */
#define FIND_CHECK 0x90u
#define FIND_RADIO 0x91u
#define FIND_WHOLE 0x410u
#define FIND_CASE 0x411u
#define FIND_UP 0x420u
#define FIND_DOWN 0x421u
#define FIND_EDIT 0x480u
#define FILE_CHOICE 0x92u
#define FILE_CHOICE_ID 103u
#define ABOUT_ICON 0x93u
static unsigned about_mode;
static const struct w32_icon *about_icon;
static unsigned find_mode,find_limit,file_mode,control_disabled[W32_DLG_ITEMS];
static struct w32_file_pick file_pick;
static uint32_t find_options;
static GR_WINDOW_ID dialog,child[W32_DLG_ITEMS];
static GR_GC_ID gc;
static unsigned token,next_token=DLG_TOKEN_BASE,shown,focus_item,last_child,last_note;
static unsigned outerw,outerh,basew,baseh;
static struct w32_dialog_template model;
static struct dlg_edit entry;
static unsigned entry_item=W32_DLG_ITEMS;
static uint8_t font_width[95];
static struct dlg_rect { unsigned x,y,w,h; } childrect[W32_DLG_ITEMS];
static uint8_t resource_blob[W32_DLG_RESOURCE_MAX];
static __attribute__((noinline)) unsigned scale(unsigned n,unsigned base,unsigned div){return (unsigned)(((uint32_t)n*base+div/2u)/div);}
enum dlg_ink { DLG_FACE, DLG_BLACK, DLG_WHITE, DLG_BLUE, DLG_DISABLED };
static const GR_COLOR dialog_inks[]={DLG_COLOR,BLACK,WHITE,GR_RGB(0,0,128),GR_RGB(128,128,128)};
static __attribute__((noinline)) void dlg_color(unsigned ink){GrSetGCForeground(gc,dialog_inks[ink]);}
static __attribute__((noinline)) void fill(GR_WINDOW_ID w,unsigned x,unsigned y,unsigned width,unsigned height,unsigned color)
{
    dlg_color(color);GrFillRect(w,gc,(int)x,(int)y,(int)width,(int)height);
}
static __attribute__((noinline)) void txt(GR_WINDOW_ID w,unsigned x,unsigned y,const char *s,unsigned color)
{
    dlg_color(color);GrText(w,gc,(int)x,(int)y,(void*)s,(int)strlen(s),GR_TFASCII|GR_TFTOP);
}
static __attribute__((noinline)) void framed_surface(GR_WINDOW_ID wid,unsigned width,unsigned height,unsigned face)
{
    fill(wid,0,0,width,height,face);
    dlg_color(DLG_BLACK);GrRect(wid,gc,0,0,(int)width,(int)height);
}
static __attribute__((noinline)) void dotted_rows(GR_WINDOW_ID wid,unsigned start,unsigned end,unsigned y1,unsigned y2)
{
    unsigned k;
    for(k=start;k<end;k+=2u){
        GrPoint(wid,gc,(int)k,(int)y1);GrPoint(wid,gc,(int)k,(int)y2);
    }
}
static __attribute__((noinline)) int metrics(const char *s,unsigned *width,unsigned *height)
{
    GR_SIZE x,y,baseline;
    GrGetGCTextSize(gc,(void*)s,(int)strlen(s),GR_TFASCII,&x,&y,&baseline);
    if(x<0||y<=0)return 0;
    *width=(unsigned)x;*height=(unsigned)y;return 1;
}
static void draw_frame(void)
{
    framed_surface(dialog,outerw,outerh,DLG_FACE);
    fill(dialog,2,2,outerw-4u,19u,DLG_BLUE);
    txt(dialog,8,5,model.title,DLG_WHITE);
    fill(dialog,outerw-20u,3,16,16,DLG_FACE);
    txt(dialog,outerw-16u,4,"X",DLG_BLACK);
}
/* A focused pushbutton is the temporary default. When focus is outside
 * the buttons, use the template's designated default (or an actual IDOK). */
static unsigned effective_default(void)
{
    unsigned i,fallback=W32_DLG_ITEMS;
    GR_WINDOW_ID f=GrGetFocus();
    for(i=0;i<model.count;++i)if(model.item[i].kind==W32_DLG_BUTTON&&!control_disabled[i]){
        if(child[i]==f)return i;
        if(model.item[i].style&1u)fallback=i;
        else if(model.item[i].id==1u&&fallback==W32_DLG_ITEMS)fallback=i;
    }
    return fallback;
}
static __attribute__((noinline)) unsigned entry_width(unsigned first,unsigned last)
{
    unsigned n=0;
    while(first<last)n+=font_width[(unsigned char)entry.text[first++]-32u];
    return n;
}
static void entry_scrolled(unsigned max)
{
    unsigned width;
    if(entry.first>entry.caret)entry.first=entry.caret;
    width=entry_width(entry.first,entry.caret);
    while(entry.first<entry.caret&&width>=max)width-=font_width[(unsigned char)entry.text[entry.first++]-32u];
    while(entry.first){
        unsigned w=font_width[(unsigned char)entry.text[entry.first-1u]-32u];
        if(width+w>=max)break;
        --entry.first;width+=w;
    }
}
static int draw_entry(unsigned i)
{
    GR_WINDOW_ID wid=child[i];
    struct dlg_rect *r=&childrect[i];
    unsigned x=3u,k,n,end,selected,used=0,first=dedit_first(&entry),last=dedit_last(&entry),y=(r->h-baseh)/2u,max=r->w-6u;
    int focus=GrGetFocus()==wid;
    char run[DEDIT_CAP];
    framed_surface(wid,r->w,r->h,DLG_WHITE);
    entry_scrolled(max);
    end=entry.first;
    while(end<entry.len){
        unsigned w=font_width[(unsigned char)entry.text[end]-32u];
        if(used+w>max)break;
        used+=w;++end;
    }
    for(k=entry.first;k<end;){
        selected=focus&&k>=first&&k<last;
        n=k+1u;
        while(n<end&&selected==(unsigned)(focus&&n>=first&&n<last))++n;
        memcpy(run,entry.text+k,n-k);run[n-k]=0;
        if(selected)fill(wid,x,y,entry_width(k,n),baseh,DLG_BLUE);
        txt(wid,x,y,run,selected?DLG_WHITE:DLG_BLACK);
        x+=entry_width(k,n);k=n;
    }
    if(focus&&first==last){
        x=3u+entry_width(entry.first,entry.caret);
        dlg_color(DLG_BLACK);GrLine(wid,gc,(int)x,(int)y,(int)x,(int)(y+baseh-1u));
    }
    return 1;
}
static int find_checked(unsigned id)
{
    if(id==FIND_WHOLE)return (find_options&W32_FR_WHOLEWORD)!=0;
    if(id==FIND_CASE)return (find_options&W32_FR_MATCHCASE)!=0;
    if(id==FIND_UP)return !(find_options&W32_FR_DOWN);
    return (find_options&W32_FR_DOWN)!=0;
}
static void find_toggle(unsigned i)
{
    switch(model.item[i].id){
    case FIND_WHOLE:find_options^=W32_FR_WHOLEWORD;break;
    case FIND_CASE:find_options^=W32_FR_MATCHCASE;break;
    case FIND_UP:find_options&=~W32_FR_DOWN;break;
    case FIND_DOWN:find_options|=W32_FR_DOWN;break;
    }
}
static int draw_option(unsigned i,unsigned tw,unsigned th)
{
    GR_WINDOW_ID wid=child[i];
    struct dlg_rect *r=&childrect[i];struct w32_dialog_item *c=&model.item[i];
    unsigned y=(r->h-12u)/2u,ty=(r->h-th)/2u;
    unsigned mark=control_disabled[i]?DLG_DISABLED:DLG_BLACK;
    if(c->kind==FIND_RADIO){
        dlg_color(DLG_WHITE);GrFillEllipse(wid,gc,7,(int)y+6,6,6);
        dlg_color(mark);GrEllipse(wid,gc,7,(int)y+6,6,6);
        if(find_checked(c->id))GrFillEllipse(wid,gc,7,(int)y+6,2,2);
    }else{
        fill(wid,1,y,12,12,DLG_WHITE);
        dlg_color(mark);GrRect(wid,gc,1,(int)y,12,12);
        if(find_checked(c->id)){
            GrLine(wid,gc,3,(int)y+6,6,(int)y+9);
            GrLine(wid,gc,6,(int)y+9,11,(int)y+2);
        }
    }
    txt(wid,17,ty,c->text,mark);
    if(!control_disabled[i]&&GrGetFocus()==wid){
        dlg_color(DLG_BLACK);
        dotted_rows(wid,16u,18u+tw,ty,ty+th-1u);
    }
    return 1;
}
static __attribute__((noinline)) int passive(unsigned i)
{
    return model.item[i].kind==W32_DLG_STATIC||model.item[i].kind==ABOUT_ICON;
}
static int draw_about_icon(unsigned i)
{
    GR_WINDOW_ID wid=child[i];
    struct dlg_rect *r=&childrect[i];
    unsigned k=r->h<32u||r->w<32u?1u:2u;
    unsigned left=(r->w-k*16u)/2u,top=(r->h-k*16u)/2u;
    if(!about_icon){
        fill(wid,left,top,16u*k,16u*k,DLG_BLUE);
        txt(wid,left+(16u*k-12u)/2u,top+(16u*k-baseh)/2u,"32",DLG_WHITE);
        return 1;
    }
    w32_icon_paint(wid,gc,about_icon,left,top,k,0x00c0c0c0UL);
    return 1;
}
static int draw_child(unsigned i)
{
    GR_WINDOW_ID wid=child[i];
    struct dlg_rect *r=&childrect[i];
    struct w32_dialog_item *c=&model.item[i];
    unsigned tw,th,k;
    if(c->kind==W32_DLG_EDIT)return draw_entry(i);
    if(c->kind==ABOUT_ICON){fill(wid,0,0,r->w,r->h,DLG_FACE);return draw_about_icon(i);}
    if(!metrics(c->text,&tw,&th))return 0;
    fill(wid,0,0,r->w,r->h,DLG_FACE);
    if(c->kind==W32_DLG_STATIC){
        txt(wid,0,0,c->text,DLG_BLACK);
    }else if(c->kind==FIND_CHECK||c->kind==FIND_RADIO){
        return draw_option(i,tw,th);
    }else if(c->kind==FILE_CHOICE){
        int match=w32_filepick_matches(&file_pick,entry.text);
        framed_surface(wid,r->w,r->h,DLG_WHITE);
        if(match)fill(wid,2,2,r->w-4u,r->h-4u,DLG_BLUE);
        txt(wid,4,(r->h-th)/2u,c->text,match?DLG_WHITE:DLG_BLACK);
    }else{
        unsigned mark=control_disabled[i]?DLG_DISABLED:DLG_BLACK;
        dlg_color(mark);
        GrRect(wid,gc,0,0,(int)r->w,(int)r->h);
        if(i==effective_default())GrRect(wid,gc,1,1,(int)r->w-2,(int)r->h-2);
        dlg_color(DLG_WHITE);
        GrLine(wid,gc,2,2,(int)r->w-3,2);
        GrLine(wid,gc,2,2,2,(int)r->h-3);
        txt(wid,(r->w-tw)/2u,(r->h-th)/2u,c->text,mark);
        if(!control_disabled[i]&&GrGetFocus()==wid){
            dlg_color(DLG_BLACK);
            if(r->w>4u)dotted_rows(wid,4u,r->w-4u,4u,r->h-5u);
            for(k=4;k+4u<r->h;k+=2u){
                GrPoint(wid,gc,4,(int)k);GrPoint(wid,gc,(int)r->w-5,(int)k);
            }
        }
    }
    return 1;
}
static __attribute__((noinline)) int own_info(GR_WINDOW_ID w,GR_WINDOW_ID parent,unsigned x,unsigned y,unsigned width,unsigned height,int mapped)
{
    GR_WINDOW_INFO g;
    GrGetWindowInfo(w,&g);
    return g.wid==w&&g.parent==parent&&!g.bordersize&&!g.inputonly&&g.x==(int)x&&g.y==(int)y&&
           g.width==(int)width&&g.height==(int)height&&(!mapped||(g.mapped&&g.realized));
}
static __attribute__((noinline)) unsigned child_index(uint32_t handle)
{
    if(token&&handle>token&&handle<=token+model.count)return (unsigned)(handle-token-1u);
    return W32_DLG_ITEMS;
}
static __attribute__((noinline)) unsigned id_index(uint32_t id)
{
    unsigned i;
    if(token&&id!=65535uL)for(i=0;i<model.count;++i)if(model.item[i].id==id)return i;
    return W32_DLG_ITEMS;
}
static __attribute__((noinline)) int redraw_children(void)
{
    unsigned j;
    for(j=0;j<model.count;++j)if(!draw_child(j))return 0;
    GrFlush();return 1;
}
static __attribute__((noinline)) int dialog_focus_index(unsigned i)
{
    return w32_dialog_set_focus(token+1u+i);
}
/* Same exact owned OK-button refresh for the two mutually exclusive
 * common dialogs, with their original enable criteria. */
static __attribute__((noinline)) int choice_refresh(int file)
{
    unsigned i=id_index(1u);
    if((file?!file_mode:!find_mode)||i==W32_DLG_ITEMS)return 0;
    control_disabled[i]=file?!w32_filepick_matches(&file_pick,entry.text):entry.len==0;
    if(!shown)return 1;
    if(control_disabled[i]&&GrGetFocus()==child[i])return dialog_focus_index(entry_item);
    return redraw_children();
}
static int file_select(void)
{
    if(!dedit_set(&entry,file_pick.name)||!dedit_selection(&entry,0,0xffffffffUL)||
       !dialog_focus_index(entry_item))return 0;
    return choice_refresh(1);
}
unsigned w32_dialog_handle(void){return token;}
unsigned w32_dialog_first_focus(void){return token?token+1u+model.first_focus:0;}
unsigned w32_dialog_focus(void)
{
    unsigned i;GR_WINDOW_ID f;
    if(!token||!shown)return 0;
    f=GrGetFocus();if(f==dialog)return token;
    for(i=0;i<model.count;++i)if(child[i]==f)return token+1u+i;
    return 0;
}
int w32_dialog_set_focus(unsigned handle)
{
    unsigned i=child_index(handle);
    if(i==W32_DLG_ITEMS||passive(i)||control_disabled[i])return 0;
    focus_item=i;
    if(!shown)return 1;
    GrSetFocus(child[i]);GrFlush();if(GrGetFocus()!=child[i])return 0;
    return redraw_children();
}
int w32_dialog_visible(void){return shown!=0;}
int w32_dialog_wants_show(void){return token&&(model.style&W32_DLG_VISIBLE)!=0;}
void w32_dialog_close(void)
{
    unsigned i,restore=w32_dialog_focus();
    for(i=0;i<W32_DLG_ITEMS;++i){if(child[i])GrDestroyWindow(child[i]);child[i]=0;}
    if(dialog)GrDestroyWindow(dialog);
    if(gc)GrDestroyGC(gc);
    dialog=0;gc=0;shown=token=last_child=last_note=0;entry_item=W32_DLG_ITEMS;memset(&entry,0,sizeof entry);find_mode=find_limit=file_mode=about_mode=0;about_icon=0;find_options=0;memset(control_disabled,0,sizeof control_disabled);
    if(restore)w32_window_return_focus();
}
static int open_model(void)
{
    unsigned i,tw,th,total=0,x,y,screenw,screenh;
    struct w32_geometry owner;
    GR_FONT_INFO f;
    if(!w32_window_geometry(1u,&owner))return 0;
    memset(&f,0,sizeof f);GrGetFontInfo(0,&f);
    if(f.height<=0||f.height>32||f.maxwidth<=0||f.maxwidth>32)return 0;
    for(i='A';i<='Z';++i)total+=f.widths[i];
    for(i='a';i<='z';++i)total+=f.widths[i];
    basew=(total+26u)/52u;baseh=(unsigned)f.height;
    if(!basew||basew>32)return 0;
    entry_item=W32_DLG_ITEMS;
    for(i=0;i<95u;++i)font_width[i]=f.widths[i+32u];
    x=scale(model.x,basew,4u);y=scale(model.y,baseh,8u);
    if(!(model.style&W32_DLG_ABSOLUTE)){x+=owner.x;y+=owner.y;}
    outerw=scale(model.width,basew,4u)+4u;outerh=scale(model.height,baseh,8u)+24u;
    screenw=w32_system_metric(0);screenh=w32_system_metric(1);
    if(about_mode){
        if(outerw>screenw||outerh>screenh)return 0;
        x=(screenw-outerw)/2u;y=(screenh-outerh)/2u;
    }
    if(!dlg_inside(x,y,outerw,outerh,screenw,screenh))return 0;
    gc=GrNewGC();if(!gc)return 0;
    GrSetGCFont(gc,0);GrSetGCUseBackground(gc,GR_FALSE);
    if(!metrics(model.title,&tw,&th)||outerw<48u||tw>outerw-48u)goto fail;
    for(i=0;i<model.count;++i){
        struct w32_dialog_item *c=&model.item[i];struct dlg_rect *r=&childrect[i];
        r->x=scale(c->x,basew,4u)+2u;r->y=scale(c->y,baseh,8u)+DLG_CAPTION;
        r->w=scale(c->width,basew,4u);r->h=scale(c->height,baseh,8u);
        if(!dlg_inside(r->x,r->y,r->w,r->h,outerw-2u,outerh-2u))goto fail;
        if(c->kind==W32_DLG_EDIT){
            unsigned j;
            if(r->w<40u||r->h<baseh+4u||!dedit_init(&entry,c->text,find_mode?find_limit:W32_DLG_TEXT))goto fail;
            for(j=0;j<95u;++j)if(!font_width[j]||font_width[j]>32u)goto fail;
            entry_item=i;
        }else if(c->kind==ABOUT_ICON){
            if(r->w<16u||r->h<16u||baseh>16u)goto fail;
        }else if(!metrics(c->text,&tw,&th)||tw>r->w||th>r->h||
            (c->kind==W32_DLG_BUTTON&&(tw+12u>r->w||th+8u>r->h))||
            ((c->kind==FIND_CHECK||c->kind==FIND_RADIO)&&(tw+19u>r->w||r->h<14u)))goto fail;
    }
    dialog=GrNewWindowEx(GR_WM_PROPS_NODECORATE|GR_WM_PROPS_NOMOVE,model.title,GR_ROOT_WINDOW_ID,
                         (int)x,(int)y,(int)outerw,(int)outerh,DLG_COLOR);
    if(!dialog||!own_info(dialog,GR_ROOT_WINDOW_ID,x,y,outerw,outerh,0))goto fail;
    GrSelectEvents(dialog,GR_EVENT_MASK_EXPOSURE|GR_EVENT_MASK_BUTTON_UP|GR_EVENT_MASK_CLOSE_REQ);
    for(i=0;i<model.count;++i){
        struct dlg_rect *r=&childrect[i];
        child[i]=GrNewWindow(dialog,(int)r->x,(int)r->y,(int)r->w,(int)r->h,0,DLG_COLOR,BLACK);
        if(!child[i]||!own_info(child[i],dialog,r->x,r->y,r->w,r->h,0))goto fail;
        GrSelectEvents(child[i],GR_EVENT_MASK_EXPOSURE|GR_EVENT_MASK_BUTTON_UP|
                       GR_EVENT_MASK_FOCUS_IN|GR_EVENT_MASK_FOCUS_OUT|GR_EVENT_MASK_KEY_DOWN|GR_EVENT_MASK_KEY_UP);
    }
    token=next_token;next_token+=16u;focus_item=model.first_focus;return 1;
fail:
    w32_dialog_close();return 0;
}
int w32_dialog_open(uint32_t id)
{
    uint32_t at,n;int k;
    if(dialog||next_token>DLG_TOKEN_LAST)return 0;
    k=w32_resource_data(5u,id,&at,&n);if(k!=1)return k;
    if(!n||n>sizeof resource_blob||(at&3uL)||!w32_resource_read(at,resource_blob,(unsigned)n)||
       !dlg_parse(resource_blob,(unsigned)n,&model))return -1;
    find_mode=file_mode=0;memset(control_disabled,0,sizeof control_disabled);return open_model();
}
static __attribute__((noinline)) void find_item(unsigned kind,unsigned id,unsigned x,unsigned y,unsigned w,unsigned h,const char *text,unsigned style,int disabled)
{
    unsigned i=model.count++;
    struct w32_dialog_item *c=&model.item[i];
    c->kind=kind;c->id=id;c->x=x;c->y=y;c->width=w;c->height=h;c->style=style;
    strcpy(c->text,text);control_disabled[i]=disabled!=0;
}
/* These are native, project-owned widget positions, not guest supplied
 * layout data. Shared compact constants keep both code banks usable. */
struct choice_item {
    unsigned id;
    uint8_t kind,x,y,w,h,style;
    const char *text;
    uint8_t hide,disable;
};
static const struct choice_item find_items[]={
    {101,W32_DLG_STATIC,6,6,124,10,0,"Find what:",0,0},
    {FIND_EDIT,W32_DLG_EDIT,6,19,124,14,0,"",0,0},
    {FIND_WHOLE,FIND_CHECK,6,39,124,10,0,"Match whole word",W32_FR_HIDEWHOLEWORD>>10,W32_FR_NOWHOLEWORD>>10},
    {FIND_CASE,FIND_CHECK,6,51,124,10,0,"Match case",W32_FR_HIDEMATCHCASE>>10,W32_FR_NOMATCHCASE>>10},
    {FIND_UP,FIND_RADIO,6,63,48,12,0,"Up",W32_FR_HIDEUPDOWN>>10,W32_FR_NOUPDOWN>>10},
    {FIND_DOWN,FIND_RADIO,58,63,50,12,0,"Down",W32_FR_HIDEUPDOWN>>10,W32_FR_NOUPDOWN>>10},
    {1,W32_DLG_BUTTON,140,19,54,16,1,"Find Next",0,0},
    {2,W32_DLG_BUTTON,140,39,54,16,0,"Cancel",0,0}
};
static const struct choice_item file_items[]={
    {101,W32_DLG_STATIC,6,6,124,10,0,"File name:",0,0},
    {FIND_EDIT,W32_DLG_EDIT,6,19,124,14,0,"",0,0},
    {102,W32_DLG_STATIC,6,38,124,10,0,"Authorized file:",0,0},
    {FILE_CHOICE_ID,W32_DLG_STATIC,6,50,124,15,0,"",0,0},
    {104,W32_DLG_STATIC,6,68,124,10,0,"",0,0},
    {1,W32_DLG_BUTTON,140,19,54,16,1,"",0,0},
    {2,W32_DLG_BUTTON,140,39,54,16,0,"Cancel",0,0}
};
static const struct choice_item about_items[]={
    {101,ABOUT_ICON,6,5,25,24,0,"",0,0},
    {102,W32_DLG_STATIC,36,6,210,10,0,"",0,0},
    {103,W32_DLG_STATIC,36,18,210,10,0,"W32 on ELKS",0,0}
};
static __attribute__((noinline)) void choice_load(const struct choice_item *p,unsigned count,unsigned flags)
{
    while(count--){
        if(!(flags&p->hide))find_item(p->kind,p->id,p->x,p->y,p->w,p->h,p->text,p->style,(flags&p->disable)!=0);
        ++p;
    }
}
static __attribute__((noinline)) void choice_model(const char *title)
{
    memset(&model,0,sizeof model);memset(control_disabled,0,sizeof control_disabled);
    model.style=0x80c80001UL;model.x=184;model.y=50;model.width=200;model.height=80;
    strcpy(model.title,title);model.first_focus=1;
}
/* Shared cold common-dialog initialization, preserving each original
 * control-validation, selection and visibility step in the same order. */
static __attribute__((noinline)) int choice_open(const char *text,int file)
{
    return open_model()&&dedit_set(&entry,text)&&choice_refresh(file)&&
           dedit_selection(&entry,0,0xffffffffUL)&&w32_dialog_show();
}
int w32_dialog_open_find(const char *text,unsigned cap,uint32_t flags)
{
    if(dialog||next_token>DLG_TOKEN_LAST||!cap||cap>DEDIT_CAP)return 0;
    choice_model("Find");
    file_mode=0;find_mode=1;find_limit=cap-1u;find_options=flags&7uL;
    choice_load(find_items,sizeof find_items/sizeof find_items[0],(unsigned)(flags>>10));
    if(!choice_open(text,0)){
        w32_dialog_close();return 0;
    }
    return 1;
}
uint32_t w32_dialog_find_options(void){return find_options;}
int w32_dialog_show(void)
{
    unsigned i;GR_WINDOW_INFO g;
    if(!token)return 0;
    if(!shown){
        GrMapWindow(dialog);
        for(i=0;i<model.count;++i)GrMapWindow(child[i]);
        GrFlush();GrGetWindowInfo(dialog,&g);
        if(g.wid!=dialog||!g.mapped||!g.realized)return 0;
        for(i=0;i<model.count;++i){
            struct dlg_rect *r=&childrect[i];
            if(!own_info(child[i],dialog,r->x,r->y,r->w,r->h,1))return 0;
        }
        shown=1;
    }
    GrRaiseWindow(dialog);
    if(!dialog_focus_index(focus_item))return 0;
    draw_frame();return redraw_children();
}
int w32_dialog_hide(void)
{
    GR_WINDOW_INFO g;unsigned restore=w32_dialog_focus();
    if(!token)return 0;
    if(!shown)return 1;
    GrUnmapWindow(dialog);GrFlush();GrGetWindowInfo(dialog,&g);
    if(g.wid!=dialog||g.mapped)return 0;
    shown=0;if(restore)w32_window_return_focus();return 1;
}
/* Common cold modal event retrieval. The three existing loops differ
 * only in when an ignored event triggers their original focus policy.
 * No other window token, external callback or guest address is admitted. */
#define DLG_WAIT_FILE 0u
#define DLG_WAIT_ABOUT 1u
#define DLG_WAIT_GUEST 2u
static __attribute__((noinline)) int modal_wait(unsigned policy,unsigned *msg,unsigned *wp)
{
    GR_EVENT ev;
    unsigned target;
    int k;
    for(;;){
        GrGetNextEvent(&ev);
        if(ev.type==GR_EVENT_TYPE_ERROR||ev.type==GR_EVENT_TYPE_NONE)return 0;
        k=w32_dialog_event(&ev,msg,wp,&target);
        if(k<0)return 0;
        if(k==2)return target==token;
        if(!k&&((policy==DLG_WAIT_ABOUT&&!w32_dialog_focus())||
                (policy==DLG_WAIT_GUEST&&w32_window_focus()))&&
           !dialog_focus_index(focus_item))return 0;
    }
}
static __attribute__((noinline)) int modal_close(unsigned previous,int answer)
{
    w32_dialog_close();
    if(previous==1u||previous==EDIT_HWND)w32_window_set_focus(previous);
    return answer;
}
/* A real synchronous owned modal selection on the existing Nano-X
 * server. Owner events are ignored during this modal interaction; the
 * interpreter requests a normal parent redraw on return. */
int w32_dialog_file_pick(const struct w32_file_pick *pick)
{
    unsigned msg,wp,previous=w32_window_focus();
    int answer=-1;
    if(dialog||next_token>DLG_TOKEN_LAST)return -1;
    choice_model(pick->title);
    file_pick=*pick;file_mode=1;find_mode=0;
    choice_load(file_items,sizeof file_items/sizeof file_items[0],0);
    model.item[3].kind=pick->matching?FILE_CHOICE:W32_DLG_STATIC;
    strcpy(model.item[3].text,pick->matching?pick->name:"No matching file");
    strcpy(model.item[4].text,pick->filter);
    strcpy(model.item[5].text,pick->save?"Save":"Open");
    if(choice_open(pick->initial,1)&&modal_wait(DLG_WAIT_FILE,&msg,&wp)){
        if(msg==0x0010u||(msg==0x0111u&&wp==2u))answer=0;
        else if(msg==0x0111u&&wp==1u&&last_child==w32_dialog_item(1u)&&w32_filepick_matches(&file_pick,entry.text))answer=1;
    }
    return modal_close(previous,answer);
}
/* Actual synchronous native About. No guest callback or outside window
 * control is performed while this owned dialog is visible. */
int w32_dialog_about(const struct w32_about *about)
{
    unsigned i,msg,wp,previous=w32_window_focus();
    int answer=0;
    if(dialog||next_token>DLG_TOKEN_LAST)return 0;
    memset(&model,0,sizeof model);memset(control_disabled,0,sizeof control_disabled);
    about_mode=1;about_icon=about->icon;
    model.style=0x80c80001UL;model.width=252;model.height=66u+10u*about->lines;
    strcpy(model.title,about->title);
    choice_load(about_items,sizeof about_items/sizeof about_items[0],0);
    strcpy(model.item[1].text,about->app);
    for(i=0;i<about->lines;++i)
        if(about->other[i][0])find_item(W32_DLG_STATIC,104u+i,8,34u+10u*i,236,10,about->other[i],0,0);
    model.first_focus=model.count;
    find_item(W32_DLG_BUTTON,1,99,model.height-22u,54,16,"OK",1,0);
    if(open_model()&&w32_dialog_show()&&modal_wait(DLG_WAIT_ABOUT,&msg,&wp)&&
       (msg==0x0010u||(msg==0x0111u&&(wp==1u||wp==2u))))answer=1;
    return modal_close(previous,answer);
}
uint32_t w32_dialog_control_id(uint32_t handle)
{
    unsigned i=child_index(handle);
    if(i==W32_DLG_ITEMS)return 0;
    return model.item[i].id==65535u?0xffffffffUL:model.item[i].id;
}
unsigned w32_dialog_item(uint32_t id)
{
    unsigned i=id_index(id);return i==W32_DLG_ITEMS?0:token+1u+i;
}
unsigned w32_dialog_cancel_item(void)
{
    unsigned i=id_index(2u);
    return i<W32_DLG_ITEMS&&model.item[i].kind==W32_DLG_BUTTON&&!control_disabled[i]?token+1u+i:0;
}
unsigned w32_dialog_is_edit(uint32_t handle)
{
    return token&&entry_item<W32_DLG_ITEMS&&handle==token+1u+entry_item;
}
const char *w32_dialog_text(uint32_t id)
{
    unsigned i=id_index(id);
    if(i==W32_DLG_ITEMS)return 0;
    return i==entry_item?entry.text:model.item[i].text;
}
int w32_dialog_edit_redraw(void)
{
    if(!token||entry_item==W32_DLG_ITEMS)return 0;
    if(!shown)return 1;
    if(!draw_entry(entry_item))return 0;
    GrFlush();return 1;
}
int w32_dialog_set_selection(uint32_t handle,uint32_t first,uint32_t last)
{
    if(!w32_dialog_is_edit(handle)||!dedit_selection(&entry,first,last))return 0;
    return w32_dialog_edit_redraw();
}
int w32_dialog_get_selection(uint32_t handle,unsigned *first,unsigned *last)
{
    if(!w32_dialog_is_edit(handle))return 0;
    *first=dedit_first(&entry);*last=dedit_last(&entry);return 1;
}
int w32_dialog_set_text(uint32_t id,const char *s)
{
    unsigned i=id_index(id),n,tw,th,j;
    struct dlg_rect *r;
    if(i==W32_DLG_ITEMS)return 0;
    if(i==entry_item){
        if(!dedit_set(&entry,s))return 0;
        return (file_mode||find_mode)?(choice_refresh(file_mode!=0)?1:0):2;
    }
    n=(unsigned)strlen(s);if(!n||n>W32_DLG_TEXT)return 0;
    for(j=0;j<n;++j)if((unsigned char)s[j]<32u||(unsigned char)s[j]>126u||s[j]=='&')return 0;
    r=&childrect[i];
    if(!metrics(s,&tw,&th)||tw>r->w||th>r->h||
       (model.item[i].kind==W32_DLG_BUTTON&&(tw+12u>r->w||th+8u>r->h)))return 0;
    strcpy(model.item[i].text,s);
    if(shown){if(!draw_child(i))return 0;GrFlush();}
    return 1;
}
unsigned w32_dialog_event_child(void){return last_child;}
unsigned w32_dialog_event_notification(void){return last_note;}
int w32_dialog_event(const GR_EVENT *e,unsigned *msg,unsigned *wp,unsigned *target)
{
    unsigned i,j;GR_WINDOW_ID w;
    if(!token)return 0;
    if(e->type==GR_EVENT_TYPE_EXPOSURE)w=e->exposure.wid;
    else if(e->type==GR_EVENT_TYPE_BUTTON_UP)w=e->button.wid;
    else if(e->type==GR_EVENT_TYPE_KEY_DOWN||e->type==GR_EVENT_TYPE_KEY_UP)w=e->keystroke.wid;
    else if(e->type==GR_EVENT_TYPE_CLOSE_REQ||e->type==GR_EVENT_TYPE_FOCUS_IN||e->type==GR_EVENT_TYPE_FOCUS_OUT)w=e->general.wid;
    else return 0;
    if(w==dialog)i=W32_DLG_ITEMS;
    else{for(i=0;i<model.count&&w!=child[i];++i){}if(i==model.count)return 0;}
    if(!shown)return 1;
    if(e->type==GR_EVENT_TYPE_EXPOSURE||e->type==GR_EVENT_TYPE_FOCUS_IN||e->type==GR_EVENT_TYPE_FOCUS_OUT){
        if(i!=W32_DLG_ITEMS&&e->type==GR_EVENT_TYPE_FOCUS_IN&&(control_disabled[i]||(about_mode&&passive(i)))&&GrGetFocus()==child[i])
            return dialog_focus_index(focus_item)?1:-1;
        if(i==W32_DLG_ITEMS)draw_frame();
        else if(e->type==GR_EVENT_TYPE_EXPOSURE){if(!draw_child(i))return -1;}
        else return redraw_children()?1:-1;
        GrFlush();return 1;
    }
    last_child=last_note=0;
    if(e->type==GR_EVENT_TYPE_CLOSE_REQ||(i==W32_DLG_ITEMS&&e->type==GR_EVENT_TYPE_BUTTON_UP&&
       (e->button.changebuttons&GR_BUTTON_L)&&e->button.x>=(int)outerw-22&&e->button.y<20)){
        *target=token;*msg=0x0010u;*wp=0;return 2;
    }
    if(i==W32_DLG_ITEMS)return 1;
    if(e->type==GR_EVENT_TYPE_BUTTON_UP&&(e->button.changebuttons&GR_BUTTON_L)){
        if(passive(i)||control_disabled[i])return 1;
        if(e->button.x<0||e->button.y<0||e->button.x>=(int)childrect[i].w||e->button.y>=(int)childrect[i].h)return 1;
        if(model.item[i].kind==FILE_CHOICE)return file_select()?1:-1;
        if(i==entry_item){
            unsigned x=3u;
            for(j=entry.first;j<entry.len;++j){
                unsigned w=font_width[(unsigned char)entry.text[j]-32u];
                if(e->button.x<(int)(x+(w+1u)/2u)||x+w>childrect[i].w-3u)break;
                x+=w;
            }
            entry.anchor=entry.caret=j;
            return dialog_focus_index(i)?1:-1;
        }
        if(!dialog_focus_index(i))return -1;
        if(model.item[i].kind==FIND_CHECK||model.item[i].kind==FIND_RADIO){
            find_toggle(i);return redraw_children()?1:-1;
        }
    }else if(e->type==GR_EVENT_TYPE_KEY_DOWN&&!passive(i)&&!control_disabled[i]&&
             !(e->keystroke.modifiers&(MWKMOD_CTRL|MWKMOD_ALT|MWKMOD_META|MWKMOD_ALTGR))){
        if(e->keystroke.ch==MWKEY_ESCAPE){
            /* IDCANCEL is the dialog keyboard command, not a window close.
             * It identifies the real cancel control, if present, without
             * moving focus or actually closing the dialog on its own. */
            j=id_index(2u);*target=token;*msg=0x0111u;*wp=2u;
            if(j!=W32_DLG_ITEMS&&model.item[j].kind==W32_DLG_BUTTON)last_child=token+1u+j;
            return 2;
        }
        if(e->keystroke.ch==MWKEY_TAB){
            j=i;
            do{j=(j+((e->keystroke.modifiers&MWKMOD_SHIFT)?model.count-1u:1u))%model.count;}
            while(j!=i&&(passive(j)||control_disabled[j]));
            return dialog_focus_index(j)?1:-1;
        }
        if(i==entry_item&&e->keystroke.ch!=MWKEY_ENTER){
            unsigned k=0;
            int changed;
            switch(e->keystroke.ch){
            case MWKEY_LEFT:k=0x25u;break;
            case MWKEY_RIGHT:k=0x27u;break;
            case MWKEY_HOME:k=0x24u;break;
            case MWKEY_END:k=0x23u;break;
            }
            if(k){
                dedit_nav(&entry,k,e->keystroke.modifiers&MWKMOD_SHIFT);
                return w32_dialog_edit_redraw()?1:-1;
            }
            changed=dedit_char(&entry,e->keystroke.ch);
            if(!changed)return 1;
            if(file_mode||find_mode)return changed>0?(choice_refresh(file_mode!=0)?1:-1):1;
            last_note=changed>0?0x0400u:0x0501u;
        }else{
            if(model.item[i].kind==FILE_CHOICE&&e->keystroke.ch==' ')return file_select()?1:-1;
            if(model.item[i].kind==FIND_CHECK||model.item[i].kind==FIND_RADIO){
                if(e->keystroke.ch==' '){find_toggle(i);return redraw_children()?1:-1;}
                if(model.item[i].kind==FIND_RADIO&&(e->keystroke.ch==MWKEY_LEFT||e->keystroke.ch==MWKEY_RIGHT||
                   e->keystroke.ch==MWKEY_UP||e->keystroke.ch==MWKEY_DOWN)){
                    j=id_index(model.item[i].id==FIND_UP?FIND_DOWN:FIND_UP);
                    if(j!=W32_DLG_ITEMS&&!control_disabled[j]){
                        find_toggle(j);return dialog_focus_index(j)?1:-1;
                    }
                    return 1;
                }
            }
            if(e->keystroke.ch==MWKEY_ENTER){
                i=effective_default();if(i==W32_DLG_ITEMS)return 1;
            }else if(e->keystroke.ch!=' ')return 1;
        }
    }else return 1;
    *target=token;*msg=0x0111u;*wp=model.item[i].id;last_child=token+1u+i;return 2;
}

/* Same owned widget events as the modeless path, but the synchronous
 * modal loop never delivers input to the parent. Reclaim keyboard focus
 * only from our own parent/EDIT, not from unrelated native windows. */
int w32_dialog_modal_event(uint32_t *msg,uint32_t *wp,uint32_t *lp)
{
    unsigned m,w;
    if(!token||!shown||!modal_wait(DLG_WAIT_GUEST,&m,&w))return 0;
    *msg=m;*wp=w;*lp=0;
    if(m==0x0111u){*wp|=(uint32_t)last_note<<16;*lp=last_child;}
    return 1;
}
