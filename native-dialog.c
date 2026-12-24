/* Independently implemented fixed modeless UI on the ordinary shared
 * Nano-X connection. All native window IDs are created here and retained
 * privately. Resource and guest pointers never become native window IDs. */
#include <string.h>
#include "nano-X.h"
#include "dialog-nx.h"
#include "dialog-model.h"
#include "resource-io.h"
#include "window-nx.h"
#include "edit-nx.h"
#define DLG_TOKEN_BASE 0x7000u
#define DLG_TOKEN_LAST 0x7ff8u
#define DLG_CAPTION 22u
#define DLG_COLOR GR_RGB(192,192,192)
static GR_WINDOW_ID dialog,child[W32_DLG_ITEMS];
static GR_GC_ID gc;
static unsigned token,next_token=DLG_TOKEN_BASE,shown,focus_item,last_child;
static unsigned outerw,outerh,basew,baseh;
static struct w32_dialog_template model;
static struct dlg_rect { unsigned x,y,w,h; } childrect[W32_DLG_ITEMS];
static uint8_t resource_blob[W32_DLG_RESOURCE_MAX];
static unsigned scale(unsigned n,unsigned base,unsigned div){return (unsigned)(((uint32_t)n*base+div/2u)/div);}
static void fill(GR_WINDOW_ID w,unsigned x,unsigned y,unsigned width,unsigned height,GR_COLOR color)
{
    GrSetGCForeground(gc,color);GrFillRect(w,gc,(int)x,(int)y,(int)width,(int)height);
}
static void txt(GR_WINDOW_ID w,unsigned x,unsigned y,const char *s,GR_COLOR color)
{
    GrSetGCForeground(gc,color);GrText(w,gc,(int)x,(int)y,(void*)s,(int)strlen(s),GR_TFASCII|GR_TFTOP);
}
static int metrics(const char *s,unsigned *width,unsigned *height)
{
    GR_SIZE x,y,baseline;
    GrGetGCTextSize(gc,(void*)s,(int)strlen(s),GR_TFASCII,&x,&y,&baseline);
    if(x<0||y<=0)return 0;
    *width=(unsigned)x;*height=(unsigned)y;return 1;
}
static void draw_frame(void)
{
    fill(dialog,0,0,outerw,outerh,DLG_COLOR);
    GrSetGCForeground(gc,BLACK);GrRect(dialog,gc,0,0,(int)outerw,(int)outerh);
    fill(dialog,2,2,outerw-4u,19u,GR_RGB(0,0,128));
    txt(dialog,8,5,model.title,WHITE);
    fill(dialog,outerw-20u,3,16,16,DLG_COLOR);
    txt(dialog,outerw-16u,4,"X",BLACK);
}
static int draw_child(unsigned i)
{
    struct dlg_rect *r=&childrect[i];
    struct w32_dialog_item *c=&model.item[i];
    unsigned tw,th,k;
    if(!metrics(c->text,&tw,&th))return 0;
    fill(child[i],0,0,r->w,r->h,DLG_COLOR);
    if(c->kind==W32_DLG_STATIC){
        txt(child[i],0,0,c->text,BLACK);
    }else{
        GrSetGCForeground(gc,BLACK);
        GrRect(child[i],gc,0,0,(int)r->w,(int)r->h);
        if(c->style&1u)GrRect(child[i],gc,1,1,(int)r->w-2,(int)r->h-2);
        GrSetGCForeground(gc,WHITE);
        GrLine(child[i],gc,2,2,(int)r->w-3,2);
        GrLine(child[i],gc,2,2,2,(int)r->h-3);
        txt(child[i],(r->w-tw)/2u,(r->h-th)/2u,c->text,BLACK);
        if(GrGetFocus()==child[i]){
            GrSetGCForeground(gc,BLACK);
            for(k=4;k+4u<r->w;k+=2u){
                GrPoint(child[i],gc,(int)k,4);GrPoint(child[i],gc,(int)k,(int)r->h-5);
            }
            for(k=4;k+4u<r->h;k+=2u){
                GrPoint(child[i],gc,4,(int)k);GrPoint(child[i],gc,(int)r->w-5,(int)k);
            }
        }
    }
    return 1;
}
static int own_info(GR_WINDOW_ID w,GR_WINDOW_ID parent,unsigned x,unsigned y,unsigned width,unsigned height,int mapped)
{
    GR_WINDOW_INFO g;
    GrGetWindowInfo(w,&g);
    return g.wid==w&&g.parent==parent&&!g.bordersize&&!g.inputonly&&g.x==(int)x&&g.y==(int)y&&
           g.width==(int)width&&g.height==(int)height&&(!mapped||(g.mapped&&g.realized));
}
static unsigned child_index(uint32_t handle)
{
    if(token&&handle>token&&handle<=token+model.count)return (unsigned)(handle-token-1u);
    return W32_DLG_ITEMS;
}
static unsigned id_index(uint32_t id)
{
    unsigned i;
    if(token&&id!=65535uL)for(i=0;i<model.count;++i)if(model.item[i].id==id)return i;
    return W32_DLG_ITEMS;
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
    if(i==W32_DLG_ITEMS||model.item[i].kind!=W32_DLG_BUTTON)return 0;
    focus_item=i;
    if(!shown)return 1;
    GrSetFocus(child[i]);GrFlush();if(GrGetFocus()!=child[i])return 0;
    if(!draw_child(i))return 0;
    GrFlush();return 1;
}
int w32_dialog_visible(void){return shown!=0;}
int w32_dialog_wants_show(void){return token&&(model.style&W32_DLG_VISIBLE)!=0;}
void w32_dialog_close(void)
{
    unsigned i,restore=w32_dialog_focus();
    for(i=0;i<W32_DLG_ITEMS;++i){if(child[i])GrDestroyWindow(child[i]);child[i]=0;}
    if(dialog)GrDestroyWindow(dialog);
    if(gc)GrDestroyGC(gc);
    dialog=0;gc=0;shown=token=last_child=0;
    if(restore)w32_window_set_focus(1u);
}
int w32_dialog_open(uint32_t id)
{
    uint32_t at,n;
    unsigned i,tw,th,total=0,x,y,screenw,screenh;
    struct w32_geometry owner;
    GR_FONT_INFO f;
    int k;
    if(dialog||next_token>DLG_TOKEN_LAST)return 0;
    k=w32_resource_data(5u,id,&at,&n);if(k!=1)return k;
    if(!n||n>sizeof resource_blob||(at&3uL)||!w32_resource_read(at,resource_blob,(unsigned)n)||
       !dlg_parse(resource_blob,(unsigned)n,&model))return -1;
    if(!w32_window_geometry(1u,&owner))return 0;
    memset(&f,0,sizeof f);GrGetFontInfo(0,&f);
    if(f.height<=0||f.height>32||f.maxwidth<=0||f.maxwidth>32)return 0;
    for(i='A';i<='Z';++i)total+=f.widths[i];
    for(i='a';i<='z';++i)total+=f.widths[i];
    basew=(total+26u)/52u;baseh=(unsigned)f.height;
    if(!basew||basew>32)return 0;
    x=scale(model.x,basew,4u);y=scale(model.y,baseh,8u);
    if(!(model.style&W32_DLG_ABSOLUTE)){x+=owner.x;y+=owner.y;}
    outerw=scale(model.width,basew,4u)+4u;outerh=scale(model.height,baseh,8u)+24u;
    screenw=w32_system_metric(0);screenh=w32_system_metric(1);
    if(!dlg_inside(x,y,outerw,outerh,screenw,screenh))return 0;
    gc=GrNewGC();if(!gc)return 0;
    GrSetGCFont(gc,0);GrSetGCUseBackground(gc,GR_FALSE);
    if(!metrics(model.title,&tw,&th)||outerw<48u||tw>outerw-48u)goto fail;
    for(i=0;i<model.count;++i){
        struct w32_dialog_item *c=&model.item[i];struct dlg_rect *r=&childrect[i];
        r->x=scale(c->x,basew,4u)+2u;r->y=scale(c->y,baseh,8u)+DLG_CAPTION;
        r->w=scale(c->width,basew,4u);r->h=scale(c->height,baseh,8u);
        if(!dlg_inside(r->x,r->y,r->w,r->h,outerw-2u,outerh-2u)||!metrics(c->text,&tw,&th)||
           tw>r->w||th>r->h||(c->kind==W32_DLG_BUTTON&&(tw+12u>r->w||th+8u>r->h)))goto fail;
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
    token=next_token;next_token+=8u;focus_item=model.first_focus;return 1;
fail:
    w32_dialog_close();return 0;
}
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
    if(!w32_dialog_set_focus(token+1u+focus_item))return 0;
    draw_frame();for(i=0;i<model.count;++i)if(!draw_child(i))return 0;
    GrFlush();return 1;
}
int w32_dialog_hide(void)
{
    GR_WINDOW_INFO g;unsigned restore=w32_dialog_focus();
    if(!token)return 0;
    if(!shown)return 1;
    GrUnmapWindow(dialog);GrFlush();GrGetWindowInfo(dialog,&g);
    if(g.wid!=dialog||g.mapped)return 0;
    shown=0;if(restore)w32_window_set_focus(1u);return 1;
}
uint32_t w32_dialog_control_id(uint32_t handle)
{
    unsigned i=child_index(handle);
    if(i==W32_DLG_ITEMS)return 0;
    return model.item[i].id==65535u?0xffffffffUL:model.item[i].id;
}
const char *w32_dialog_text(uint32_t id)
{
    unsigned i=id_index(id);return i==W32_DLG_ITEMS?0:model.item[i].text;
}
int w32_dialog_set_text(uint32_t id,const char *s)
{
    unsigned i=id_index(id),n,tw,th,j;
    struct dlg_rect *r;
    if(i==W32_DLG_ITEMS)return 0;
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
        if(i==W32_DLG_ITEMS)draw_frame();else if(!draw_child(i))return -1;
        GrFlush();return 1;
    }
    last_child=0;
    if(e->type==GR_EVENT_TYPE_CLOSE_REQ||(i==W32_DLG_ITEMS&&e->type==GR_EVENT_TYPE_BUTTON_UP&&
       (e->button.changebuttons&GR_BUTTON_L)&&e->button.x>=(int)outerw-22&&e->button.y<20)){
        *target=token;*msg=0x0010u;*wp=0;return 2;
    }
    if(i==W32_DLG_ITEMS)return 1;
    if(e->type==GR_EVENT_TYPE_BUTTON_UP&&(e->button.changebuttons&GR_BUTTON_L)){
        if(model.item[i].kind!=W32_DLG_BUTTON)return 1;
        if(e->button.x<0||e->button.y<0||e->button.x>=(int)childrect[i].w||e->button.y>=(int)childrect[i].h)return 1;
        if(!w32_dialog_set_focus(token+1u+i))return -1;
    }else if(e->type==GR_EVENT_TYPE_KEY_DOWN&&model.item[i].kind==W32_DLG_BUTTON&&
             !(e->keystroke.modifiers&(MWKMOD_CTRL|MWKMOD_ALT|MWKMOD_META|MWKMOD_ALTGR))){
        if(e->keystroke.ch==MWKEY_ESCAPE){*target=token;*msg=0x0010u;*wp=0;return 2;}
        if(e->keystroke.ch==MWKEY_TAB){
            j=i;
            do{j=(j+((e->keystroke.modifiers&MWKMOD_SHIFT)?model.count-1u:1u))%model.count;}
            while(j!=i&&model.item[j].kind!=W32_DLG_BUTTON);
            return w32_dialog_set_focus(token+1u+j)?1:-1;
        }
        if(e->keystroke.ch!=MWKEY_ENTER&&e->keystroke.ch!=' ')return 1;
    }else return 1;
    *target=token;*msg=0x0111u;*wp=model.item[i].id;last_child=token+1u+i;return 2;
}
