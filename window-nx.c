/* Ordinary Nano-X client for a single owned Win32 window. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "nano-X.h"
#include "window-nx.h"

static GR_WINDOW_ID win, bitmap;
static GR_GC_ID gc;
static GR_CURSOR_ID transparent_cursor;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
static GR_CURSOR_ID ibeam_cursor,wait_cursor;
#include "menu-nx.h"
#include "edit-nx.h"
#include "edit-geometry.h"
#include "default-window.h"
#include "dialog-nx.h"
#include "icon-io.h"
#include "icon-paint.h"
#include "drop-io.h"
static const struct w32_icon *active_icon;
static struct w32_menu *active_menu;
static struct w32_edit *active_edit;
static GR_WINDOW_ID edit_window;
static unsigned edit_cols,edit_rows,edit_cellw,edit_cellh,edit_viewx,edit_viewy;
static unsigned focus_before_popup,close_disabled,main_disabled,disabled_focus,owner_zoomed;
static struct edit_move_rect owner_restore;
static unsigned maximize_box,zoom_armed;
#define OWNER_INPUT (GR_EVENT_MASK_KEY_DOWN|GR_EVENT_MASK_KEY_UP|GR_EVENT_MASK_BUTTON_UP|GR_EVENT_MASK_CLOSE_REQ)
#define EDIT_INPUT (GR_EVENT_MASK_BUTTON_DOWN|GR_EVENT_MASK_BUTTON_UP|GR_EVENT_MASK_KEY_DOWN|GR_EVENT_MASK_KEY_UP)
#define EDIT_PAINT (GR_EVENT_MASK_EXPOSURE|GR_EVENT_MASK_FOCUS_IN|GR_EVENT_MASK_FOCUS_OUT)
static GR_WINDOW_ID popup_window;
static int popup_index=-1,pending_popup=-1,menu_x[MENU_TOP_MAX+1u],popup_w[MENU_TOP_MAX];
static int client_top=22;
#define CLIENT_TOP client_top
static void menu_close_popup(void);
static void draw_close_button(void);
static void draw_zoom_button(void);
#else
#define CLIENT_TOP 22
#endif
static int display_open, held_valid;
static GR_EVENT held_event;
static GR_FONT_ID fixed_font, active_font;
static struct w32_text_metrics font_metrics[2];
static unsigned long text_bg;
static int text_bg_valid, text_opaque, screen_width, screen_height;
static unsigned long screen_colors;
static int palette_valid,pixel_valid;
static unsigned long palette_rgb[16],pixel_request,pixel_result;
static GR_PIXELVAL last_pixel;
static int ww, wh;
static char caption[49];
static unsigned period;
static unsigned long deadline;
/* ELKS exposes wall time rather than clock_gettime. Use wrap-safe low
 * milliseconds and coalesce delays; a backwards adjustment resets the timer. */
static int now_ms(unsigned long *value)
{
    struct timeval tv;
    if (gettimeofday(&tv,0)<0) return 0;
    *value = (unsigned long)tv.tv_sec*1000UL+(unsigned long)tv.tv_usec/1000UL;
    return 1;
}
int w32_window_settimer(unsigned ms)
{
    unsigned long now;
    if (!ms) { period=0; return 1; }
    if (!now_ms(&now)) return 0;
    period=ms; deadline=now+ms;
    return 1;
}

static void color(GR_COLOR c)
{
    GrSetGCForeground(gc, c);
}
/* Shared pairs retain the exact foreground change followed by the
 * original Nano-X primitive, without duplicating the call setup. */
static __attribute__((noinline)) void paint_fill(GR_DRAW_ID target,GR_COORD x,GR_COORD y,GR_SIZE w,GR_SIZE h,GR_COLOR c)
{
    color(c);GrFillRect(target,gc,x,y,w,h);
}
static __attribute__((noinline)) void paint_rect(GR_DRAW_ID target,GR_COORD x,GR_COORD y,GR_SIZE w,GR_SIZE h,GR_COLOR c)
{
    color(c);GrRect(target,gc,x,y,w,h);
}
static __attribute__((noinline)) void paint_text(GR_DRAW_ID target,GR_COORD x,GR_COORD y,const char *s,int n,GR_COLOR c)
{
    color(c);GrText(target,gc,x,y,(void*)s,n,GR_TFASCII|GR_TFTOP);
}
static void use_background(int opaque)
{
    if (opaque!=text_opaque) { GrSetGCUseBackground(gc,opaque?GR_TRUE:GR_FALSE);text_opaque=opaque; }
}
static void text(int x, int y, const char *s, unsigned n)
{
    GrText(win, gc, x, y, (void *)s, n, GR_TFASCII | GR_TFTOP);
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
#define MENU_ROW_HEIGHT 16
/* Mnemonic markers are omitted from this mouse-only renderer. Preserve
   escaped literal ampersands; a tab is rendered as ordinary spacing. */
static unsigned menu_text(const char *in,char *out)
{
    unsigned n=0,i;
    for(i=0;in[i];++i) {
        if(in[i]=='&'){if(in[i+1]!='&')continue;++i;}
        out[n++]=in[i]=='\t'?' ':in[i];
    }
    out[n]=0;return n;
}
static void menu_draw_bar(void)
{
    unsigned i,n;
    char label[MENU_LABEL_MAX+1u];
    if(!active_menu)return;
    w32_gdi_font(0);use_background(0);
    paint_fill(win,2,22,ww-4,MENU_HEIGHT,GR_RGB(192,192,192));
    for(i=0;i<active_menu->count;++i) {
        if((int)i==popup_index) {
            paint_fill(win,menu_x[i],22,menu_x[i+1]-menu_x[i],MENU_HEIGHT-1,GR_RGB(0,0,128));
            color(WHITE);
        } else color(BLACK);
        n=menu_text(active_menu->popup[i].caption.label,label);
        text(menu_x[i]+7,24,label,n);
    }
    paint_fill(win,2,22+MENU_HEIGHT-1,ww-4,1,BLACK);
}
static void menu_draw_popup(void)
{
    unsigned i,n;
    int y,w;
    struct w32_menu_popup *p;
    char label[MENU_LABEL_MAX+1u];
    if(!popup_window||popup_index<0)return;
    p=&active_menu->popup[popup_index];w=popup_w[popup_index];
    w32_gdi_font(0);use_background(0);
    paint_fill(popup_window,0,0,w,p->count*MENU_ROW_HEIGHT+2,GR_RGB(192,192,192));
    paint_rect(popup_window,0,0,w,p->count*MENU_ROW_HEIGHT+2,BLACK);
    for(i=0;i<p->count;++i) {
        struct w32_menu_item *r=&p->row[i];
        y=1+(int)i*MENU_ROW_HEIGHT;
        if(!r->id) {
            paint_fill(popup_window,4,y+7,w-8,1,GR_RGB(128,128,128));
            paint_fill(popup_window,4,y+8,w-8,1,WHITE);
            continue;
        }
        color(r->flags&MENU_GRAYED?GR_RGB(128,128,128):BLACK);
        if(r->flags&MENU_CHECKED) {
            GrLine(popup_window,gc,5,y+8,8,y+11);
            GrLine(popup_window,gc,8,y+11,13,y+5);
        }
        n=menu_text(r->label,label);
        GrText(popup_window,gc,18,y+1,label,n,GR_TFASCII|GR_TFTOP);
    }
}
void w32_menu_refresh(void)
{
    if(!popup_window)return;
    menu_draw_popup();w32_window_flush();
}
static void menu_close_popup(void)
{
    pending_popup=-1;
    if(!popup_window)return;
    GrDestroyWindow(popup_window);popup_window=0;popup_index=-1;
    if(focus_before_popup==EDIT_HWND&&edit_window&&active_edit&&active_edit->enabled)
        GrSetFocus(edit_window);
    else GrSetFocus(win);
    menu_draw_bar();w32_edit_redraw();w32_window_flush();
}
static int menu_open_popup(unsigned i)
{
    GR_WINDOW_INFO info;
    int x=menu_x[i],w=popup_w[i],h=2+MENU_ROW_HEIGHT*active_menu->popup[i].count;
    menu_close_popup();focus_before_popup=w32_window_focus();
    if(x+w>ww-2)x=ww-2-w;
    popup_window=GrNewWindow(win,x,CLIENT_TOP,w,h,0,GR_RGB(192,192,192),BLACK);
    if(!popup_window)return 0;
    popup_index=(int)i;
    GrSelectEvents(popup_window,GR_EVENT_MASK_EXPOSURE|GR_EVENT_MASK_BUTTON_DOWN|GR_EVENT_MASK_BUTTON_UP|
                                 GR_EVENT_MASK_KEY_DOWN|GR_EVENT_MASK_KEY_UP);
    GrMapWindow(popup_window);menu_draw_bar();menu_draw_popup();
    GrFlush();GrGetWindowInfo(popup_window,&info);
    if(info.wid!=popup_window||!info.mapped){menu_close_popup();return 0;}
    return 1;
}
int w32_menu_present(void)
{
    int i=pending_popup;
    pending_popup=-1;
    if(i<0)return 1;
    return win&&active_menu&&(unsigned)i<active_menu->count&&menu_open_popup((unsigned)i);
}
int w32_menu_attach(struct w32_menu *menu)
{
    unsigned i,j,n,w,h,wide;
    char label[MENU_LABEL_MAX+1u];
    if(!win||!menu||!menu->count||menu->count>MENU_TOP_MAX)return 0;
    menu_x[0]=2;
    for(i=0;i<menu->count;++i) {
        struct w32_menu_popup *p=&menu->popup[i];
        n=menu_text(p->caption.label,label);
        if(!n||!w32_gdi_text_size(0,label,n,&w,&h)||h>MENU_ROW_HEIGHT)return 0;
        menu_x[i+1]=menu_x[i]+(int)w+14;
        if(menu_x[i+1]>ww-2||!p->count||p->count>MENU_ROW_MAX||
           (int)p->count*MENU_ROW_HEIGHT+2>wh-24-MENU_HEIGHT)return 0;
        wide=72;
        for(j=0;j<p->count;++j) {
            n=menu_text(p->row[j].label,label);if(!n)continue;
            if(!w32_gdi_text_size(0,label,n,&w,&h)||h>MENU_ROW_HEIGHT)return 0;
            if(w+24u>wide)wide=w+24u;
        }
        if(wide>(unsigned)(ww-4))return 0;
        popup_w[i]=(int)wide;
    }
    active_menu=menu;client_top=22+MENU_HEIGHT;return 1;
}
#endif
int w32_display_open(void)
{
    GR_SCREEN_INFO si;
    if(display_open)return 1;
    if(GrOpen()<0)return 0;
    GrGetScreenInfo(&si);
    screen_width=si.cols;screen_height=si.rows;
    screen_colors=si.ncolors<=256uL?si.ncolors:0xffffffffuL;
    gc=GrNewGC();
    if(!gc){GrClose();return 0;}
    GrSetGCUseBackground(gc,GR_FALSE);
    text_opaque=0;text_bg_valid=0;active_font=0;fixed_font=0;held_valid=0;transparent_cursor=0;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    ibeam_cursor=wait_cursor=0;popup_window=0;popup_index=pending_popup=-1;
    active_menu=0;active_icon=0;client_top=22;active_edit=0;edit_window=0;focus_before_popup=0;close_disabled=owner_zoomed=maximize_box=zoom_armed=0;
#endif
    palette_valid=pixel_valid=0;
    memset(font_metrics,0,sizeof font_metrics);
    display_open=1;
    return 1;
}
unsigned w32_system_metric(unsigned index)
{
    if(!display_open)return 0;
    if(index==0)return (unsigned)screen_width;
    if(index==1)return (unsigned)screen_height;
    /* The runtime's own fixed 20-pixel caption; client excludes 22 top
       pixels and two bottom border pixels. */
    if(index==4)return 20u;
    return 0;
}
int w32_window_open(const char *title, int x, int y, int w, int h, unsigned long background,unsigned maxbox)
{
    GR_WINDOW_INFO info;
    GR_EVENT_MASK mask;
    if(win||!w32_display_open())return 0;
    if(w<128||h<80||x<0||y<0||x>screen_width-w||y>screen_height-h)return 0;
    win = GrNewWindowEx(GR_WM_PROPS_NODECORATE | GR_WM_PROPS_NOMOVE | GR_WM_PROPS_NORESIZE,
                        title, GR_ROOT_WINDOW_ID, x, y, w, h,
                        GR_RGB(background&255u,(background>>8)&255u,(background>>16)&255u));
    if (!win) return 0;
    GrFlush();GrGetWindowInfo(win,&info);
    if(info.wid!=win||info.parent!=GR_ROOT_WINDOW_ID||info.inputonly||
       info.bordersize||info.x!=x||info.y!=y||info.width!=w||info.height!=h){
        GrDestroyWindow(win);win=0;return 0;
    }
    ww = w; wh = h;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    maximize_box=maxbox;
#else
    (void)maxbox;
#endif
    strcpy(caption, title);
    mask=GR_EVENT_MASK_EXPOSURE | GR_EVENT_MASK_KEY_DOWN |
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
                         GR_EVENT_MASK_KEY_UP | (maximize_box?GR_EVENT_MASK_BUTTON_DOWN:0) |
#endif
                         GR_EVENT_MASK_BUTTON_UP | GR_EVENT_MASK_CLOSE_REQ;
    GrSelectEvents(win,mask);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    if(maximize_box){
        GrFlush();GrGetWindowInfo(win,&info);
        if(info.wid!=win||info.eventmask!=mask){GrDestroyWindow(win);win=0;maximize_box=0;return 0;}
    }
#endif
    return 1;
}
int w32_window_show(void)
{
    GR_WINDOW_INFO info;
    if(!win)return 0;
    GrMapWindow(win);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    if(!main_disabled)
#endif
    GrSetFocus(win);
    GrFlush();GrGetWindowInfo(win,&info);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    if(info.wid==win&&info.mapped)w32_edit_redraw();
#endif
    return info.wid==win&&info.mapped;
}
int w32_window_minimize(void)
{
    GR_WINDOW_INFO info;
    if(!win)return 0;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    menu_close_popup();w32_drop_cancel();zoom_armed=0;
#endif
    GrUnmapWindow(win);
    GrFlush();GrGetWindowInfo(win,&info);
    return info.wid==win&&!info.mapped;
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
/* Independently drawn sixteen-pixel I-beam and hourglass silhouettes.
 * Nano-X owns real cursor resources and updates the actual display. */
static GR_BITMAP ibeam_bits[16]={
    0,0x0ff0,0x0180,0x0180,0x0180,0x0180,0x0180,0x0180,
    0x0180,0x0180,0x0180,0x0180,0x0180,0x0180,0x0ff0,0
};
static GR_BITMAP wait_bits[16]={
    0,0x7ffe,0x4002,0x2004,0x1008,0x0810,0x0420,0x0240,
      0x0240,0x0420,0x0810,0x1008,0x2004,0x4002,0x7ffe,0
};
int w32_window_cursor_kind(unsigned kind)
{
    GR_WINDOW_INFO info;
    GR_CURSOR_ID wanted=0;
    GR_BITMAP zero[1]={0};
    if(!win||kind>3)return 0;
    if(kind==1) {
        if(!transparent_cursor)transparent_cursor=GrNewCursor(1,1,0,0,WHITE,BLACK,zero,zero);
        wanted=transparent_cursor;
    } else if(kind==2) {
        if(!ibeam_cursor)ibeam_cursor=GrNewCursor(16,16,7,7,WHITE,BLACK,ibeam_bits,ibeam_bits);
        wanted=ibeam_cursor;
    } else if(kind==3) {
        if(!wait_cursor)wait_cursor=GrNewCursor(16,16,7,7,WHITE,BLACK,wait_bits,wait_bits);
        wanted=wait_cursor;
    }
    if(kind&&!wanted)return 0;
    GrSetWindowCursor(win,wanted);
    GrFlush();GrGetWindowInfo(win,&info);
    return info.wid==win&&info.cursor==wanted;
}
/* The built-in child owns only this Nano-X window. Guest text stays
 * in the fixed runtime model. The caret follows actual focus; no OS-wide
 * focus, process creation, input hook or external window discovery. */
unsigned w32_window_focus(void)
{
    GR_WINDOW_ID focused;
    if(!win||main_disabled)return 0;
    focused=GrGetFocus();
    if(edit_window&&focused==edit_window){
        if(active_edit&&active_edit->enabled)return EDIT_HWND;
        /* Nano-X can focus a clicked child before our control handles it.
           Reclaim only our own disabled child focus, verify actual parent. */
        GrSetFocus(win);GrFlush();focused=GrGetFocus();
    }
    return focused==win?1u:0;
}
/* Foreground only the live owned top-level. The root's first child is the
   server's highest sibling; check equality only, never inspect or expose
   any unrelated window ID. Preserve genuine focus on our enabled EDIT. */
int w32_window_foreground(void)
{
    GR_WINDOW_INFO own,root;
    GR_WINDOW_ID focus,wanted;
    if(!win||main_disabled||popup_window||pending_popup>=0)return 0;
    GrGetWindowInfo(win,&own);
    if(own.wid!=win||own.parent!=GR_ROOT_WINDOW_ID||!own.mapped||
       !own.realized||own.inputonly)return 0;
    focus=GrGetFocus();
    wanted=active_edit&&active_edit->enabled&&edit_window&&focus==edit_window?edit_window:win;
    GrRaiseWindow(win);GrSetFocus(wanted);GrFlush();
    GrGetWindowInfo(GR_ROOT_WINDOW_ID,&root);
    GrGetWindowInfo(win,&own);
    if(root.wid!=GR_ROOT_WINDOW_ID||root.child!=win||own.wid!=win||
       !own.mapped||!own.realized||GrGetFocus()!=wanted)return 0;
    w32_edit_redraw();return 1;
}
/* GetScreenInfo includes the live server mouse hotspot (xpos/ypos).
   Query it, rather than guessing from the last delivered event. Only an
   active owned window/control may observe the isolated guest's position. */
int w32_window_cursor_position(int *x,int *y)
{
    GR_WINDOW_ID focus;
    GR_SCREEN_INFO si;
    if(!win||main_disabled||popup_window||pending_popup>=0)return 0;
    focus=GrGetFocus();
    if(focus!=win&&(!edit_window||focus!=edit_window||!active_edit||!active_edit->enabled))return 0;
    si.cols=si.rows=0;si.xpos=si.ypos=-1;
    GrGetScreenInfo(&si);
    if(si.cols!=screen_width||si.rows!=screen_height||
       si.xpos<0||si.ypos<0||si.xpos>=si.cols||si.ypos>=si.rows)return 0;
    *x=si.xpos;*y=si.ypos;return 1;
}
/* Use actual Nano-X parent-relative geometry, not the caller's requested
   x/y alone. The runtime's own frame/menu and EDIT border define client
   origins. No unrelated drawable IDs are accepted or enumerated. */
int w32_window_geometry(unsigned wanted,struct w32_geometry *g)
{
    GR_WINDOW_INFO parent,child;
    if(!win||!g||(wanted!=1u&&(wanted!=EDIT_HWND||!edit_window)))return 0;
    GrFlush();GrGetWindowInfo(win,&parent);
    if(parent.wid!=win||parent.parent!=GR_ROOT_WINDOW_ID||parent.bordersize||
       parent.x<0||parent.y<0||parent.width!=ww||parent.height!=wh||
       parent.x>screen_width-ww||parent.y>screen_height-wh)return 0;
    g->outer_x=(unsigned)parent.x;g->outer_y=(unsigned)parent.y;
    g->outer_width=(unsigned)ww;g->outer_height=(unsigned)wh;
    g->x=g->outer_x+2u;g->y=g->outer_y+(unsigned)CLIENT_TOP;
    g->width=(unsigned)(ww-4);g->height=(unsigned)(wh-2-CLIENT_TOP);
    if(wanted==1u)return 1;
    GrGetWindowInfo(edit_window,&child);
    if(child.wid!=edit_window||child.parent!=win||child.bordersize||
       !active_edit||child.width!=(int)active_edit->width||child.height!=(int)active_edit->height||
       child.x<2||child.y<CLIENT_TOP||child.width<2||child.height<2||
       child.x>ww-2-child.width||child.y>wh-2-child.height)return 0;
    g->outer_x+=(unsigned)child.x;g->outer_y+=(unsigned)child.y;
    g->outer_width=(unsigned)child.width;g->outer_height=(unsigned)child.height;
    g->x=g->outer_x+1u;g->y=g->outer_y+1u;
    g->width=g->outer_width-2u;g->height=g->outer_height-2u;
    return 1;
}
static int owner_resize_query(struct edit_move_rect *r)
{
    GR_WINDOW_INFO info;
    GrFlush();GrGetWindowInfo(win,&info);
    if(info.wid!=win||info.parent!=GR_ROOT_WINDOW_ID||info.inputonly||
       info.bordersize||!info.mapped||!info.realized)return 0;
    r->x=info.x;r->y=info.y;r->w=info.width;r->h=info.height;return 1;
}
static void owner_resize_apply(const struct edit_move_rect *r)
{
    GrResizeWindow(win,r->w,r->h);
}
/* Move to the top-left before enlarging; shrink before restoring the
 * nonzero origin. Both requests target only our own window. The same
 * ordering keeps intermediate rectangles contained during rollback. */
static void owner_zoom_apply(const struct edit_move_rect *r)
{
    if(!r->x&&!r->y)GrMoveWindow(win,0,0);
    GrResizeWindow(win,r->w,r->h);
    if(r->x||r->y)GrMoveWindow(win,r->x,r->y);
}
int w32_window_default_geometry(uint32_t *g)
{
    if(!w32_display_open())return -1;
    return default_window_geometry(g,(unsigned)screen_width,(unsigned)screen_height);
}
int w32_window_zoomed(void){return win&&owner_zoomed;}
int w32_window_maxbox(void){return maximize_box;}
/* Only the actual single mapped owner; ordinary size keeps its origin.
 * Maximize/restore resolve internal rectangles, not arbitrary positions. */
int w32_window_size(unsigned mode,const uint32_t *rect,unsigned *cw,unsigned *ch)
{
    struct edit_move_rect old,next;
    struct w32_geometry child,after;
    unsigned focus,i;
    int result;
    if(!win||main_disabled||popup_window||pending_popup>=0||w32_dialog_handle()||
       w32_drop_title_limit()||!(focus=w32_window_focus())||
       !owner_resize_query(&old)||old.w!=ww||old.h!=wh||
       !owner_rect_fits(&old,screen_width,screen_height))return 0;
    if(owner_zoomed&&(old.x||old.y||old.w!=screen_width||old.h!=screen_height))return 0;
    if(mode){
        result=owner_zoom_rect(mode,owner_zoomed,&owner_restore,screen_width,screen_height,&next);
        if(result!=1)return result;
    }else{
        if(owner_zoomed||rect[0]>1024u||rect[1]>1024u||rect[2]>1024u||rect[3]>768u)return 0;
        next.x=(int)rect[0];next.y=(int)rect[1];next.w=(int)rect[2];next.h=(int)rect[3];
        if(!owner_size_fits(&old,&next,screen_width,screen_height))return 0;
        if(edit_rect_equal(&old,&next))return 2;
    }
    if(active_menu){
        if(menu_x[active_menu->count]>next.w-2)return 0;
        for(i=0;i<active_menu->count;++i)
            if(popup_w[i]>next.w-4||
               (int)active_menu->popup[i].count*MENU_ROW_HEIGHT+2>next.h-2-CLIENT_TOP)return 0;
    }
    if(edit_window&&(!w32_window_geometry(EDIT_HWND,&child)||
       child.outer_x+child.outer_width-(unsigned)old.x>(unsigned)(next.w-2)||
       child.outer_y+child.outer_height-(unsigned)old.y>(unsigned)(next.h-2)))return 0;
    result=edit_move_transaction(&old,&next,mode?owner_zoom_apply:owner_resize_apply,owner_resize_query);
    if(result<0)return -1;
    if(result){
        zoom_armed=0;ww=next.w;wh=next.h;
        if(edit_window){
            child.outer_x+=(unsigned)(next.x-old.x);child.x+=(unsigned)(next.x-old.x);
            child.outer_y+=(unsigned)(next.y-old.y);child.y+=(unsigned)(next.y-old.y);
        }
    }
    if(edit_window&&(!w32_window_geometry(EDIT_HWND,&after)||
       memcmp(&child,&after,sizeof child)))return -1;
    if(w32_window_focus()!=focus&&!w32_window_set_focus(focus))return -1;
    if(result){
        if(mode==1){owner_restore=old;owner_zoomed=1;}
        else if(mode==2)owner_zoomed=0;
        *cw=(unsigned)(ww-4);*ch=(unsigned)(wh-2-CLIENT_TOP);
    }
    w32_edit_redraw();return result;
}
static void edit_click(int x,int y)
{
    unsigned row=edit_viewy,col=edit_viewx,start=0,end;
    if(!active_edit||!active_edit->enabled)return;
    if(y>2)row+=(unsigned)(y-2)/edit_cellh;
    if(x>3)col+=((unsigned)(x-3)+edit_cellw/2u)/edit_cellw;
    while(row&&start<active_edit->len) {
        while(start<active_edit->len&&active_edit->text[start]!='\r')++start;
        if(start<active_edit->len){start+=2u;--row;}
    }
    end=start;
    while(end<active_edit->len&&active_edit->text[end]!='\r')++end;
    active_edit->anchor=active_edit->caret=start+(col<end-start?col:end-start);
}
int w32_window_set_focus(unsigned wanted)
{
    GR_WINDOW_ID w;
    if(!win||main_disabled||(wanted!=1u&&(wanted!=EDIT_HWND||!edit_window||!active_edit||!active_edit->enabled)))return 0;
    w=wanted==EDIT_HWND?edit_window:win;
    GrSetFocus(w);GrFlush();
    if(GrGetFocus()!=w)return 0;
    disabled_focus=0;w32_edit_redraw();return 1;
}
/* Only the exact Nano-X resources created by this runtime. Retain all
 * other window properties, set the actual no-focus bit and input event
 * selection, and verify both through the server before reporting success. */
static int owner_input(GR_WINDOW_ID wid,GR_EVENT_MASK paint,GR_EVENT_MASK input,int enabled)
{
    GR_WINDOW_INFO info;
    GR_WM_PROPERTIES prop;
    if(!wid)return 1;
    GrGetWindowInfo(wid,&info);if(info.wid!=wid)return 0;
    memset(&prop,0,sizeof prop);prop.flags=GR_WM_FLAGS_PROPS;
    prop.props=enabled?info.props&~GR_WM_PROPS_NOFOCUS:info.props|GR_WM_PROPS_NOFOCUS;
    GrSetWMProperties(wid,&prop);
    GrSelectEvents(wid,paint|(enabled?input:0));
    GrFlush();GrGetWindowInfo(wid,&info);
    return info.wid==wid&&info.props==prop.props&&info.eventmask==(paint|(enabled?input:0));
}
static int owned_input(int enabled)
{
    /* Evaluate all three even if one fails, so a rollback checks every
       owned resource instead of leaving an ambiguous partial transition. */
    int a=owner_input(win,GR_EVENT_MASK_EXPOSURE,OWNER_INPUT|(maximize_box?GR_EVENT_MASK_BUTTON_DOWN:0),enabled);
    int b=owner_input(edit_window,EDIT_PAINT,EDIT_INPUT,enabled);
    int d=w32_drop_input(enabled);
    return a&&b&&d;
}
int w32_window_input_enabled(void){return win&&!main_disabled;}
int w32_window_return_focus(void)
{
    unsigned wanted=disabled_focus;
    if(main_disabled)return 1;
    return w32_window_set_focus(wanted==EDIT_HWND&&active_edit&&active_edit->enabled?EDIT_HWND:1u);
}
int w32_window_enable(int enabled)
{
    unsigned before=0;
    if(!win)return 0;
    enabled=enabled!=0;
    if(enabled==!main_disabled)return 1;
    if(!enabled){
        menu_close_popup();w32_drop_cancel();zoom_armed=0;before=w32_window_focus();
    }
    if(!owned_input(enabled)){
        if(!owned_input(!enabled))return -1;
        return 0;
    }
    if(!enabled&&before){
        GrSetFocus(GR_ROOT_WINDOW_ID);GrFlush();
        if(GrGetFocus()!=GR_ROOT_WINDOW_ID){
            if(!owned_input(1)||!w32_window_set_focus(before))return -1;
            return 0;
        }
    }
    main_disabled=!enabled;
    if(!enabled)disabled_focus=before;
    else if(!w32_dialog_visible()){
        if(disabled_focus&&GrGetFocus()==GR_ROOT_WINDOW_ID){
            if(!w32_window_return_focus())return -1;
        }else disabled_focus=0;
    }
    /* Repaint only the owned client chrome and caret; independent child
       enabled state and contents are intentionally not changed. */
    w32_gdi_font(0);use_background(0);draw_close_button();
    w32_edit_redraw();GrFlush();return 1;
}
void w32_edit_redraw(void)
{
    unsigned i,cr=0,cc=0,row=0,start=0,end,n,focused,sel_lo,sel_hi,lo,hi,first,last;
    int x,y;
    if(!edit_window||!active_edit)return;
    /* Derive logical line and column from canonical CRLF text. */
    for(i=0;i<active_edit->caret;++i) {
        if(active_edit->text[i]=='\r'){++cr;cc=0;++i;}
        else ++cc;
    }
    if(cc<edit_viewx)edit_viewx=cc;
    else if(cc>=edit_viewx+edit_cols)edit_viewx=cc-edit_cols+1u;
    if(cr<edit_viewy)edit_viewy=cr;
    else if(cr>=edit_viewy+edit_rows)edit_viewy=cr-edit_rows+1u;
    if(!w32_gdi_font(1))return;
    use_background(0);
    paint_fill(edit_window,0,0,active_edit->width,active_edit->height,active_edit->enabled?WHITE:GR_RGB(168,168,168));
    paint_rect(edit_window,0,0,active_edit->width,active_edit->height,BLACK);
    focused=active_edit->enabled?w32_window_focus():0;
    sel_lo=active_edit->anchor<active_edit->caret?active_edit->anchor:active_edit->caret;
    sel_hi=active_edit->anchor>active_edit->caret?active_edit->anchor:active_edit->caret;
    while(start<=active_edit->len) {
        end=start;
        while(end<active_edit->len&&active_edit->text[end]!='\r')++end;
        if(row>=edit_viewy&&row<edit_viewy+edit_rows) {
            first=start+edit_viewx;last=first+edit_cols;
            y=2+(int)(row-edit_viewy)*edit_cellh;
            if(end>first) {
                n=end-first;if(n>edit_cols)n=edit_cols;
                paint_text(edit_window,3,y,active_edit->text+first,n,active_edit->enabled?BLACK:GR_RGB(87,87,87));
            }
            if(focused==EDIT_HWND&&sel_lo<sel_hi) {
                lo=sel_lo>first?sel_lo:first;
                hi=end+(end<active_edit->len?1u:0u);
                if(hi>sel_hi)hi=sel_hi;
                if(hi>last)hi=last;
                if(hi>lo) {
                    x=3+(int)(lo-first)*edit_cellw;
                    paint_fill(edit_window,x,y,(hi-lo)*edit_cellw,edit_cellh,GR_RGB(0,0,128));
                    if(hi>end)hi=end;
                    if(hi>lo){paint_text(edit_window,x,y,active_edit->text+lo,hi-lo,WHITE);}
                }
            }
        }
        if(end>=active_edit->len||row+1u>=edit_viewy+edit_rows)break;
        start=end+2u;++row;
    }
    color(BLACK);
    if(focused==EDIT_HWND&&cr>=edit_viewy&&cr<edit_viewy+edit_rows&&
       cc>=edit_viewx&&cc<edit_viewx+edit_cols) {
        x=3+(int)(cc-edit_viewx)*edit_cellw;
        y=2+(int)(cr-edit_viewy)*edit_cellh;
        GrFillRect(edit_window,gc,x,y,1,edit_cellh);
    }
    w32_window_flush();
}
int w32_edit_open(struct w32_edit *model,int x,int y,int w,int h)
{
    struct w32_text_metrics m;
    GR_WINDOW_INFO info;
    if(edit_window||!win||main_disabled||!model||x<0||y<0||w<48||h<22||
       x+w>ww-4||y+h>wh-2-CLIENT_TOP||!w32_gdi_text_metrics(1,&m)||
       !m.maximum||!m.height)return 0;
    edit_cellw=m.maximum;edit_cellh=m.height;
    edit_cols=(unsigned)(w-6)/edit_cellw;
    edit_rows=(unsigned)(h-4)/edit_cellh;
    if(!edit_cols||!edit_rows)return 0;
    edit_window=GrNewWindow(win,x+2,y+CLIENT_TOP,w,h,0,WHITE,BLACK);
    if(!edit_window)return 0;
    active_edit=model;model->enabled=1;edit_viewx=edit_viewy=0;
    if(!ibeam_cursor)ibeam_cursor=GrNewCursor(16,16,7,7,WHITE,BLACK,ibeam_bits,ibeam_bits);
    if(!ibeam_cursor){w32_edit_close();return 0;}
    GrSetWindowCursor(edit_window,ibeam_cursor);
    GrSelectEvents(edit_window,EDIT_PAINT|EDIT_INPUT);
    GrMapWindow(edit_window);GrFlush();GrGetWindowInfo(edit_window,&info);
    if(info.wid!=edit_window||!info.mapped){w32_edit_close();return 0;}
    return 1;
}
static int edit_cursor_verify(GR_CURSOR_ID cursor)
{
    GR_WINDOW_INFO i;
    GrSetWindowCursor(edit_window,cursor);GrFlush();GrGetWindowInfo(edit_window,&i);
    return i.wid==edit_window&&i.parent==win&&i.cursor==cursor;
}
/* Input state for the existing built-in EDIT only. There is no guest
   subclass or separate guest procedure to receive WM_ENABLE. */
int w32_edit_enable(int enabled)
{
    unsigned before;
    if(!win||!edit_window||!active_edit)return 0;
    enabled=enabled!=0;
    if(active_edit->enabled==(unsigned)enabled)return 1;
    before=w32_window_focus();
    if(!enabled&&before==EDIT_HWND&&!w32_window_set_focus(1u))return 0;
    if(!edit_cursor_verify(enabled?ibeam_cursor:0)){
        if(!edit_cursor_verify(active_edit->enabled?ibeam_cursor:0))return -1;
        if(before==EDIT_HWND&&!w32_window_set_focus(before))return -1;
        return 0;
    }
    active_edit->enabled=(unsigned)enabled;
    if(!enabled&&focus_before_popup==EDIT_HWND)focus_before_popup=1u;
    w32_edit_redraw();return 1;
}
static int edit_move_query(struct edit_move_rect *r)
{
    GR_WINDOW_INFO i;
    GrFlush();GrGetWindowInfo(edit_window,&i);
    if(!edit_window||i.wid!=edit_window||i.parent!=win||i.bordersize||
       i.x<2||i.y<CLIENT_TOP||i.width<48||i.height<22||
       i.x>ww-2-i.width||i.y>wh-2-i.height)return 0;
    r->x=i.x;r->y=i.y;r->w=i.width;r->h=i.height;return 1;
}
static void edit_move_apply(const struct edit_move_rect *r)
{
    /* Both calls target only the one known EDIT server resource. Query
       afterward synchronizes the ordinary requests before committing. */
    GrMoveWindow(edit_window,r->x,r->y);
    GrResizeWindow(edit_window,r->w,r->h);
}
int w32_edit_move(int x,int y,int w,int h)
{
    struct edit_move_rect old,next;
    struct w32_geometry parent;
    unsigned cols,rows,focus,i,len=0,longest=0,lines=1,maxx,maxy;
    int result;
    if(!edit_window||!active_edit||!w32_window_geometry(1,&parent)||
       x<0||y<0||w<48||h<22||w>(int)parent.width||h>(int)parent.height||
       x>(int)parent.width-w||y>(int)parent.height-h||!edit_cellw||!edit_cellh)return 0;
    cols=(unsigned)(w-6)/edit_cellw;rows=(unsigned)(h-4)/edit_cellh;
    if(!cols||!rows||!edit_move_query(&old)||old.w!=(int)active_edit->width||
       old.h!=(int)active_edit->height)return 0;
    next.x=x+2;next.y=y+CLIENT_TOP;next.w=w;next.h=h;focus=w32_window_focus();
    result=edit_move_transaction(&old,&next,edit_move_apply,edit_move_query);
    if(result<0)return result;
    if(result>0){
        /* Only update layout after the requested server rectangle is verified.
           Text, caret/anchor, notification and modified state stay intact. */
        active_edit->width=(unsigned)w;active_edit->height=(unsigned)h;
        edit_cols=cols;edit_rows=rows;
        for(i=0;i<active_edit->len;++i){
            if(active_edit->text[i]=='\r'){
                if(len>longest)longest=len;
                len=0;++lines;++i;
            } else ++len;
        }
        if(len>longest)longest=len;
        maxx=longest+1u>cols?longest+1u-cols:0;
        maxy=lines>rows?lines-rows:0;
        if(edit_viewx>maxx)edit_viewx=maxx;
        if(edit_viewy>maxy)edit_viewy=maxy;
    }
    /* An ELKS move can unrealize/re-realize the child. Reassert only the
       previously owned focus, not any unrelated window. */
    if(focus&&w32_window_focus()!=focus&&!w32_window_set_focus(focus))return -1;
    w32_edit_redraw();
    return result;
}
void w32_edit_close(void)
{
    unsigned focused;
    if(!edit_window)return;
    focused=w32_window_focus();
    GrDestroyWindow(edit_window);edit_window=0;active_edit=0;
    if(focused==EDIT_HWND&&win)GrSetFocus(win);
    w32_window_flush();
}
#else
int w32_window_cursor(int hide)
{
    GR_WINDOW_INFO info;
    GR_CURSOR_ID wanted;
    GR_BITMAP zero[1]={0};
    if(!win)return 0;
    if(hide&&!transparent_cursor)
        transparent_cursor=GrNewCursor(1,1,0,0,WHITE,BLACK,zero,zero);
    if(hide&&!transparent_cursor)return 0;
    wanted=hide?transparent_cursor:0;
    GrSetWindowCursor(win,wanted);
    GrFlush();GrGetWindowInfo(win,&info);
    return info.wid==win&&info.cursor==wanted;
}
#endif
/* Only queued exposure events for our window are coalesced. A real key
 * or close event stays in the Nano-X queue. */
int w32_window_take_exposure(void)
{
    GR_EVENT ev;
    unsigned n=0;
    w32_window_flush();
    /* This archived client supports poll, not GrPeekEvent. Retain the
       first non-exposure event exactly for ordinary GetMessage delivery. */
    while(n<16&&!held_valid) {
        GrGetNextEventTimeout(&ev,GR_TIMEOUT_POLL);
        if(ev.type==GR_EVENT_TYPE_TIMEOUT||ev.type==GR_EVENT_TYPE_NONE)break;
        if(ev.type==GR_EVENT_TYPE_EXPOSURE&&ev.exposure.wid==win)++n;
        else {held_event=ev;held_valid=1;}
    }
    return n!=0;
}
#include "key-event.h"
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
int w32_window_event(unsigned *msg, unsigned *key, unsigned *character,unsigned *mods,unsigned *target,int poll)
#else
int w32_window_event(unsigned *msg, unsigned *key, unsigned *character)
#endif
{
    GR_EVENT ev;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    unsigned poll_budget=32u;
#endif
    *character=0;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    *mods=0;*target=1u;
#endif
    for (;;) {
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
        if(poll&&!poll_budget--)return 2;
#endif
        if(held_valid){ev=held_event;held_valid=0;}
        else if (period) {
            unsigned long now, remaining;
            if (!now_ms(&now)) return 0;
            remaining=deadline-now;
            if ((long)remaining>0 && remaining>period) {
                deadline=now+period;
                remaining=period;
            }
            GrGetNextEventTimeout(&ev,
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
                poll ? GR_TIMEOUT_POLL :
#endif
                (long)remaining<=0 ? GR_TIMEOUT_POLL : GR_TIMEOUT_MSECS(remaining));
            if (ev.type == GR_EVENT_TYPE_TIMEOUT
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
                ||(poll&&ev.type==GR_EVENT_TYPE_NONE)
#endif
            ) {
                if (!now_ms(&now)) return 0;
                if ((long)(now-deadline)>=0) {
                    deadline=now+period; /* never flood a delayed application */
                    *msg=0x0113; *key=1;
                    return 1;
                }
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
                if(poll)return 2;
#endif
                continue;
            }
        }
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
        else if(poll){
            GrGetNextEventTimeout(&ev,GR_TIMEOUT_POLL);
            if(ev.type==GR_EVENT_TYPE_TIMEOUT||ev.type==GR_EVENT_TYPE_NONE)return 2;
        }
#endif
        else GrGetNextEvent(&ev);
        *key = 0;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
        {
            int dropped=w32_drop_event(&ev,win,edit_window,CLIENT_TOP,
                        main_disabled||popup_window||pending_popup>=0||w32_dialog_handle(),key);
            if(dropped){
                if(dropped==2){*msg=0x0233u;return 1;}
                continue;
            }
        }
        {
            int dlg_event=w32_dialog_event(&ev,msg,key,target);
            if(dlg_event<0)return 0;
            if(dlg_event==2)return 1;
            if(dlg_event==1)continue;
        }
#endif
        if (ev.type == GR_EVENT_TYPE_EXPOSURE && ev.exposure.wid == win) {
            *msg = 0x000f;
            return 1;
        }
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
        if(edit_window&&ev.type==GR_EVENT_TYPE_EXPOSURE&&ev.exposure.wid==edit_window) {
            w32_edit_redraw();continue;
        }
        if(edit_window&&(ev.type==GR_EVENT_TYPE_FOCUS_IN||ev.type==GR_EVENT_TYPE_FOCUS_OUT)&&
           ev.general.wid==edit_window) {
            if(!main_disabled&&!active_edit->enabled&&GrGetFocus()==edit_window&&!w32_window_set_focus(1u))return 0;
            w32_edit_redraw();continue;
        }
        if(main_disabled){
            if((ev.type==GR_EVENT_TYPE_BUTTON_DOWN||ev.type==GR_EVENT_TYPE_BUTTON_UP)&&
               (ev.button.wid==win||ev.button.wid==edit_window))continue;
            if((ev.type==GR_EVENT_TYPE_KEY_DOWN||ev.type==GR_EVENT_TYPE_KEY_UP)&&
               (ev.keystroke.wid==win||ev.keystroke.wid==edit_window))continue;
            if(ev.type==GR_EVENT_TYPE_CLOSE_REQ&&ev.general.wid==win)continue;
        }
        if(edit_window&&!active_edit->enabled&&
           ((ev.type==GR_EVENT_TYPE_BUTTON_DOWN||ev.type==GR_EVENT_TYPE_BUTTON_UP)&&ev.button.wid==edit_window)) {
            /* Never let a disabled child's real click move its caret or
               activate it; close chrome popups via the ordinary path. */
            if(ev.type==GR_EVENT_TYPE_BUTTON_UP)menu_close_popup();
            if(GrGetFocus()==edit_window&&!w32_window_set_focus(1u))return 0;
            continue;
        }
        if(edit_window&&ev.type==GR_EVENT_TYPE_BUTTON_UP&&ev.button.wid==edit_window&&
           (ev.button.changebuttons&GR_BUTTON_L)) {
            menu_close_popup();
            if(ev.button.x<0||ev.button.y<0||
               ev.button.x>=(int)active_edit->width||ev.button.y>=(int)active_edit->height)continue;
            edit_click(ev.button.x,ev.button.y);
            if(!w32_window_set_focus(EDIT_HWND))return 0;
            continue;
        }
        /* The caption box is a real press/release gesture on the exact
           owned title resource. A drag out, right click, disabled owner
           or existing popup/drop/dialog cannot send a system command. */
        if(maximize_box&&(ev.type==GR_EVENT_TYPE_BUTTON_DOWN||ev.type==GR_EVENT_TYPE_BUTTON_UP)&&
           ev.button.wid==win){
            int inside=ev.button.subwid==win&&owner_maxbox_hit(ww,ev.button.x,ev.button.y);
            int ready=!popup_window&&pending_popup<0&&!w32_dialog_handle()&&!w32_drop_title_limit();
            unsigned was=zoom_armed;
            zoom_armed=ev.type==GR_EVENT_TYPE_BUTTON_DOWN&&inside&&ready&&
                ev.button.changebuttons==GR_BUTTON_L&&ev.button.buttons==GR_BUTTON_L;
            if(inside||was){
                if(ev.type==GR_EVENT_TYPE_BUTTON_UP&&popup_window)menu_close_popup();
                if(ev.type==GR_EVENT_TYPE_BUTTON_UP&&inside&&was&&ready&&
                   ev.button.changebuttons==GR_BUTTON_L&&!ev.button.buttons){
                    *msg=0x0112;*key=owner_zoomed?0xf120u:0xf030u;
                    /* System-command mouse coordinates, not character/modifier data. */
                    *character=(unsigned)ev.button.rootx;*mods=(unsigned)ev.button.rooty;
                    return 1;
                }
                continue;
            }
        }
        if(active_menu) {
            if(popup_window&&ev.type==GR_EVENT_TYPE_EXPOSURE&&ev.exposure.wid==popup_window) {
                menu_draw_popup();w32_window_flush();continue;
            }
            if(popup_window&&(ev.type==GR_EVENT_TYPE_KEY_DOWN||ev.type==GR_EVENT_TYPE_KEY_UP)&&
               (ev.keystroke.wid==win||ev.keystroke.wid==popup_window||
                (edit_window&&ev.keystroke.wid==edit_window))) {
                /* The supported mouse-only menu consumes keys while open;
                   Escape cancels. Do not route them into the client. */
                if(ev.type==GR_EVENT_TYPE_KEY_DOWN&&ev.keystroke.ch==MWKEY_ESCAPE)
                    menu_close_popup();
                continue;
            }
            if(ev.type==GR_EVENT_TYPE_BUTTON_UP&&(ev.button.changebuttons&GR_BUTTON_L)) {
                if(popup_window&&ev.button.wid==popup_window) {
                    int y=ev.button.y-1;
                    struct w32_menu_popup *p=&active_menu->popup[popup_index];
                    if(ev.button.x<0||ev.button.x>=popup_w[popup_index]||
                       y<0||y>=(int)p->count*MENU_ROW_HEIGHT) {
                        menu_close_popup();continue;
                    }
                    if((unsigned)(y/MENU_ROW_HEIGHT)<p->count) {
                        struct w32_menu_item *r=&p->row[y/MENU_ROW_HEIGHT];
                        if(r->id&&!(r->flags&(MENU_GRAYED|MENU_DISABLED))) {
                            *key=r->id;*msg=0x0111;menu_close_popup();return 1;
                        }
                    }
                    continue;
                }
                if(ev.button.wid==win) {
                    unsigned i;
                    if(ev.button.y>=22&&ev.button.y<CLIENT_TOP) {
                        for(i=0;i<active_menu->count;++i)
                            if(ev.button.x>=menu_x[i]&&ev.button.x<menu_x[i+1])break;
                        if(i<active_menu->count&&(int)i!=popup_index) {
                            /* Give the owner WM_INITMENUPOPUP before mapping
                               the child, so dynamic item state is visible at first paint. */
                            menu_close_popup();pending_popup=(int)i;
                            *msg=0x0117;*key=MENU_FIRST+1u+i;return 1;
                        }
                        menu_close_popup();continue;
                    }
                    menu_close_popup();
                }
            }
        }
        if(edit_window&&!active_edit->enabled&&
           (ev.type==GR_EVENT_TYPE_KEY_DOWN||ev.type==GR_EVENT_TYPE_KEY_UP)&&ev.keystroke.wid==edit_window){
            if(GrGetFocus()==edit_window&&!w32_window_set_focus(1u))return 0;
            continue;
        }
        if((ev.type==GR_EVENT_TYPE_KEY_DOWN||ev.type==GR_EVENT_TYPE_KEY_UP)&&
           (ev.keystroke.wid==win||(edit_window&&ev.keystroke.wid==edit_window))&&translate_key_event((unsigned)ev.type,ev.keystroke.ch,msg,key,character)) {
            /* Only server-reported modifier flags, never inferred from the
               printable character. Internal bits match ACCEL flags. */
            unsigned kmod=ev.keystroke.modifiers;
            if(edit_window&&ev.keystroke.wid==edit_window)*target=EDIT_HWND;
            if(kmod&MWKMOD_SHIFT)*mods|=4u;
            if(kmod&MWKMOD_CTRL)*mods|=8u;
            if(kmod&MWKMOD_ALT)*mods|=16u;
            *msg=reported_system_key(*msg,(kmod&MWKMOD_ALT)!=0);
            if(kmod&(MWKMOD_META|MWKMOD_ALTGR))*mods|=0x8000u;
            return 1;
        }
#else
        if (ev.type == GR_EVENT_TYPE_KEY_DOWN && ev.keystroke.wid == win) {
            unsigned ch = ev.keystroke.ch;
            if(ch==MWKEY_ESCAPE)ch=27;
            *key=virtual_key(ch);
            if(*key) {
                *msg=0x0100;*character=ch;
                return 1;
            }
        }
#endif
        if(ev.type==GR_EVENT_TYPE_CLOSE_REQ&&ev.general.wid==win) {
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
            if(close_disabled)continue;
#endif
            *msg=0x0010;return 1;
        }
        /* A genuine button release in our caption's close box follows
           normal SC_CLOSE -> WM_CLOSE, never synthesizes a keyboard key. */
        if(ev.type==GR_EVENT_TYPE_BUTTON_UP&&ev.button.wid==win&&
           (ev.button.changebuttons&GR_BUTTON_L)&&ev.button.x>=ww-22&&ev.button.y<20) {
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
            if(close_disabled)continue;
#endif
            *msg=0x0112;*key=0xf060;return 1;
        }
        if (ev.type == GR_EVENT_TYPE_ERROR || ev.type == GR_EVENT_TYPE_NONE) return 0;
    }
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
int w32_window_accept_drop(int accept)
{
    int ok;
    if(main_disabled)return 0;
    ok=w32_drop_accept(win,(unsigned)ww-(maximize_box?20u:0u),accept);
    if(maximize_box){zoom_armed=0;draw_zoom_button();GrFlush();}
    return ok;
}
void w32_window_set_icon(const struct w32_icon *icon){active_icon=icon;}
/* Classic AND/XOR is composed over our already-painted solid titlebar;
   identical-color runs avoid individual draw requests. */
static void draw_title(void)
{
    unsigned n=(unsigned)strlen(caption),tw,th,limit=w32_drop_title_limit(),reserve=maximize_box?20u:0u;
    if(!active_icon){
        limit=limit?limit-10u:(unsigned)(ww-30)-reserve;
        while(n&&(!w32_gdi_text_size(0,caption,n,&tw,&th)||tw>limit))--n;
        if(n)paint_text(win,8,5,caption,n,WHITE);
        return;
    }
    w32_icon_paint(win,gc,active_icon,5,3,1,0x00800000UL);
    limit=limit?limit-28u:(unsigned)(ww-50)-reserve;
    while(n&&(!w32_gdi_text_size(0,caption,n,&tw,&th)||tw>limit))--n;
    if(n){paint_text(win,26,5,caption,n,WHITE);}
}
static void draw_zoom_button(void)
{
    int x=ww-40;
    GR_COLOR ink;
    if(!maximize_box)return;
    ink=main_disabled||w32_drop_title_limit()?GR_RGB(87,87,87):BLACK;
    paint_fill(win,x,3,16,16,GR_RGB(192,192,192));
    if(owner_zoomed){
        paint_rect(win,x+6,6,7,7,ink);
        paint_fill(win,x+3,9,7,7,GR_RGB(192,192,192));
        paint_rect(win,x+3,9,7,7,ink);
    }else{
        paint_rect(win,x+3,6,10,10,ink);
        paint_fill(win,x+3,7,10,1,ink);
    }
}
#endif
static void draw_close_button(void)
{
    paint_fill(win,ww-20,3,16,16,GR_RGB(192,192,192));
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    color(close_disabled||main_disabled?GR_RGB(87,87,87):BLACK);
#else
    color(BLACK);
#endif
    text(ww-16,4,"X",1);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    draw_zoom_button();
#endif
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
const char *w32_window_caption(void){return win?caption:0;}
static int server_caption(const char *title)
{
    GR_WM_PROPERTIES props;
    int ok;
    memset(&props,0,sizeof props);props.flags=GR_WM_FLAGS_TITLE;
    props.title=(char *)title;
    GrSetWMProperties(win,&props);GrFlush();
    /* Read back only this runtime's one known server resource. Never
       return a server pointer, and release the allocated title copy. */
    memset(&props,0,sizeof props);GrGetWMProperties(win,&props);
    /* Nano-X canonically stores an explicitly empty title as NULL. */
    ok=(props.flags&GR_WM_FLAGS_TITLE)&&
       (props.title?!strcmp(props.title,title):!title[0]);
    free(props.title);return ok;
}
int w32_window_set_caption(const char *title)
{
    GR_WINDOW_INFO info;
    if(!win||!title||strlen(title)>=sizeof caption)return 0;
    GrGetWindowInfo(win,&info);
    if(info.wid!=win||info.parent!=GR_ROOT_WINDOW_ID)return 0;
    if(info.realized&&!w32_gdi_font(0))return 0;
    if(!server_caption(title)){
        if(!server_caption(caption))return -1;
        return 0;
    }
    strcpy(caption,title);
    if(info.realized){
        /* Same owned titlebar, icon, drop tile and close chrome as paint.
           No full client invalidation or changes to EDIT text/focus. */
        use_background(0);paint_fill(win,2,2,ww-4,19,GR_RGB(0,0,128));
        draw_title();draw_close_button();GrFlush();
    }
    return 1;
}
void w32_window_close_enabled(unsigned enabled)
{
    unsigned disabled=!enabled;
    if(close_disabled==disabled)return;
    close_disabled=disabled;
    if(win){w32_gdi_font(0);use_background(0);draw_close_button();GrFlush();}
}
#endif
void w32_window_beginpaint(int erase,unsigned long background)
{
    /* Chrome always uses the original system font and transparent text. */
    w32_gdi_font(0);use_background(0);
    color(WHITE);
    /* Repaint chrome, never erase the client on an explicit no-erase
     * invalidation. Full exposure/initial paints use the class brush. */
    GrFillRect(win,gc,0,0,ww,22);
    GrFillRect(win,gc,0,wh-2,ww,2);
    GrFillRect(win,gc,0,22,2,wh-24);
    GrFillRect(win,gc,ww-2,22,2,wh-24);
    if(erase) {
        paint_fill(win,2,CLIENT_TOP,ww-4,wh-2-CLIENT_TOP,GR_RGB(background&255u,(background>>8)&255u,(background>>16)&255u));
    }
    paint_rect(win,0,0,ww,wh,BLACK);
    paint_fill(win,2,2,ww-4,19,GR_RGB(0,0,128));
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    draw_title();
#else
    paint_text(win,8,5,caption,strlen(caption),WHITE);
#endif
    draw_close_button();
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    menu_draw_bar();
#endif
}
void w32_window_fill(int l,int t,int r,int b,unsigned long cref)
{
    paint_fill(win,l+2,t+CLIENT_TOP,r-l,b-t,GR_RGB(cref&255u,(cref>>8)&255u,(cref>>16)&255u));
}
int w32_bitmap_create(int w,int h)
{
    if (!win || bitmap) return 0;
    bitmap=GrNewPixmap(w,h,NULL);
    return bitmap!=0;
}
void w32_bitmap_fill(int l,int t,int r,int b,unsigned long cref)
{
    paint_fill(bitmap,l,t,r-l,b-t,GR_RGB(cref&255u,(cref>>8)&255u,(cref>>16)&255u));
}
void w32_bitmap_blt(int x,int y,int w,int h,int sx,int sy)
{
    GrCopyArea(win,gc,x+2,y+CLIENT_TOP,w,h,bitmap,sx,sy,GR_MODE_COPY);
}
void w32_bitmap_destroy(void)
{
    if (bitmap) GrDestroyWindow(bitmap);
    bitmap=0;
}
void w32_window_flush(void)
{
    GR_SCREEN_INFO si;
    GrFlush();GrGetScreenInfo(&si);
}
void w32_window_endpaint(void)
{
    w32_window_flush();
    puts("W32 WINDOW PAINTED");
    fflush(stdout);
}
void w32_window_close(void)
{
    if (!display_open) return;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    w32_dialog_close();w32_drop_close();
    if(popup_window)GrDestroyWindow(popup_window);
    popup_window=0;popup_index=pending_popup=-1;active_menu=0;active_icon=0;client_top=22;
    if(edit_window)GrDestroyWindow(edit_window);
    edit_window=0;active_edit=0;focus_before_popup=main_disabled=disabled_focus=owner_zoomed=maximize_box=zoom_armed=0;
#endif
    if(win)GrDestroyWindow(win);
    if(transparent_cursor)GrDestroyCursor(transparent_cursor);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    if(ibeam_cursor)GrDestroyCursor(ibeam_cursor);
    if(wait_cursor)GrDestroyCursor(wait_cursor);
    ibeam_cursor=wait_cursor=0;
#endif
    transparent_cursor=0;GrDestroyGC(gc);
    if (fixed_font) GrDestroyFont(fixed_font);
    fixed_font=active_font=0;
    GrClose();
    win = 0; period=0;display_open=0;gc=0;held_valid=0;
}

/* Draw into the currently selected target, offsetting only window clients. */
static GR_DRAW_ID shape_target(int mem) { return mem?bitmap:win; }
static GR_COLOR gdi_rgb(unsigned long cref)
{
    return GR_RGB(cref&255u,(cref>>8)&255u,(cref>>16)&255u);
}
static void line_pixels(int mem,int x,int y,int tx,int ty,unsigned long pc)
{
    int ox=mem?0:2,oy=mem?0:CLIENT_TOP;
    GR_DRAW_ID target=shape_target(mem);
    int dx=tx>x?tx-x:x-tx,dy=ty>y?ty-y:y-ty;
    int sx=x<tx?1:-1,sy=y<ty?1:-1,err=dx-dy,e2,from;
    GR_POINT pt[32];
    unsigned count=0;
    if (!dx&&!dy) return;
    color(gdi_rgb(pc));
    /* Exact start-inclusive/end-exclusive horizontal and vertical spans. */
    if (!dy) {
        from=x<tx?x:tx+1;
        GrFillRect(target,gc,ox+from,oy+y,dx,1);
        return;
    }
    if (!dx) {
        from=y<ty?y:ty+1;
        GrFillRect(target,gc,ox+x,oy+from,1,dy);
        return;
    }
    /* The archived server includes diagonal endpoints despite its flag.
     * Draw ordinary integer line samples in bounded batches instead of
     * drawing an endpoint and trying to undo it. */
    while (x!=tx || y!=ty) {
        pt[count].x=ox+x;pt[count].y=oy+y;
        if (++count==32u) { GrPoints(target,gc,count,pt);count=0; }
        e2=2*err;
        if (e2 > -dy) { err-=dy;x+=sx; }
        if (e2 < dx) { err+=dx;y+=sy; }
    }
    if (count) GrPoints(target,gc,count,pt);
    return;
}
/* The tested VGA device and its compatible pixmaps use 16-color
 * palette indices. XOR with the palette's white index is all-plane NOT.
 * Restore COPY after each operation; the shared Nano-X GC cannot leak ROP2
 * between logical memory/screen DCs or into text, paint, and SRCCOPY. */
int w32_gdi_xor_supported(void) { return screen_colors==16uL; }
void w32_gdi_line(int mem,int x,int y,int tx,int ty,unsigned long pc,int xormode)
{
    if(xormode)GrSetGCMode(gc,GR_MODE_XOR);
    line_pixels(mem,x,y,tx,ty,pc);
    if(xormode)GrSetGCMode(gc,GR_MODE_COPY);
}
void w32_gdi_patblt(int mem,int x,int y,int w,int h,unsigned long cref,int xormode)
{
    if(xormode)GrSetGCMode(gc,GR_MODE_XOR);
    paint_fill(shape_target(mem),x+(mem?0:2),y+(mem?0:CLIENT_TOP),w,h,gdi_rgb(cref));
    if(xormode)GrSetGCMode(gc,GR_MODE_COPY);
}
void w32_gdi_rect(int mem,int l,int t,int r,int b,int pen,unsigned long pc,
                  int brush,unsigned long bc)
{
    int ox=mem?0:2, oy=mem?0:CLIENT_TOP;
    GR_DRAW_ID target=shape_target(mem);
    if (brush) {
        paint_fill(target,l+ox,t+oy,r-l,b-t,gdi_rgb(bc));
    }
    if (pen) {
        paint_rect(target,l+ox,t+oy,r-l,b-t,gdi_rgb(pc));
    }
}

/* Pixel-center ellipse within right/bottom-exclusive bounds, for both even
 * and odd boxes. A one-pixel outline is the interior side of its boundary.
 * Caller bounds width/height at 128, keeping 32-bit products safe. */
void w32_gdi_ellipse(int mem,int l,int t,int r,int b,int pen,unsigned long pc,
                     int brush,unsigned long bc)
{
    unsigned w=(unsigned)(r-l),h=(unsigned)(b-t),x,y,left[128];
    unsigned long ww2=(unsigned long)w*w,hh2=(unsigned long)h*h,area=ww2*hh2;
    unsigned long yy,xx,limit;
    int ox=mem?0:2,oy=mem?0:CLIENT_TOP;
    GR_DRAW_ID target=shape_target(mem);
    unsigned edge,interior,edge0,edge1;
    if (!pen&&!brush) return;
    for (y=0;y<h;++y) {
        int dy=2*(int)y+1-(int)h;
        yy=(unsigned long)(dy*dy)*ww2;
        limit=area-yy;
        for (x=0;x<(w+1u)/2u;++x) {
            int dx=2*(int)x+1-(int)w;
            xx=(unsigned long)(dx*dx)*hh2;
            if (xx<=limit) break;
        }
        left[y]=x; /* x == ceil(w/2) means empty row */
    }
    if (brush) {
        color(gdi_rgb(bc));
        for(y=0;y<h;++y) if(left[y]<(w+1u)/2u)
            GrFillRect(target,gc,l+ox+left[y],t+oy+y,w-2u*left[y],1);
    }
    if (pen) {
        color(gdi_rgb(pc));
        for (y=0;y<h;++y) {
            edge=left[y];
            if (edge>=(w+1u)/2u) continue;
            interior=edge+1;
            edge0=(y?left[y-1]:(w+1u)/2u);
            edge1=(y+1<h?left[y+1]:(w+1u)/2u);
            if (edge0>interior) interior=edge0;
            if (edge1>interior) interior=edge1;
            if (2u*interior>=w) {
                GrFillRect(target,gc,l+ox+edge,t+oy+y,w-2u*edge,1);
            } else {
                GrFillRect(target,gc,l+ox+edge,t+oy+y,interior-edge,1);
                GrFillRect(target,gc,l+ox+w-interior,t+oy+y,interior-edge,1);
            }
        }
    }
}

/* Use the server's actual built-in fixed raster font, not a fabricated
 * width or an approximation of the Windows System font glyph artwork. */
static int load_metrics(int fixed)
{
    GR_FONT_INFO info;
    struct w32_text_metrics *m=&font_metrics[fixed!=0];
    unsigned i,total=0;
    if (m->height) return 1;
    if (fixed && !fixed_font) {
        fixed_font=GrCreateFontEx(GR_FONT_SYSTEM_FIXED,0,0,NULL);
        if (!fixed_font) return 0;
    }
    memset(&info,0,sizeof info);
    GrGetFontInfo(fixed?fixed_font:0,&info);
    if (info.height<=0 || info.height>64 || info.maxwidth<=0 ||
        info.maxwidth>64 || info.baseline<0 || info.baseline>info.height ||
        (fixed&&!info.fixed)) return 0;
    m->height=(unsigned)info.height;m->ascent=(unsigned)info.baseline;
    m->leading=info.linespacing>info.height?(unsigned)(info.linespacing-info.height):0;
    m->maximum=(unsigned)info.maxwidth;m->fixed=info.fixed!=0;
    if (m->fixed)m->average=m->maximum;
    else {
        for(i=32;i<=126;++i) total+=info.widths[i];
        m->average=(total+47u)/95u;
        if (!m->average)m->average=m->maximum;
    }
    return 1;
}
int w32_gdi_font(int fixed)
{
    GR_FONT_ID next=0;
    if (fixed) {
        if (!load_metrics(1)) return 0;
        next=fixed_font;
    }
    if (active_font!=next) { GrSetGCFont(gc,next);active_font=next; }
    return 1;
}
int w32_gdi_text_metrics(int fixed,struct w32_text_metrics *m)
{
    if (!load_metrics(fixed)) return 0;
    *m=font_metrics[fixed!=0];return 1;
}
int w32_gdi_text_size(int fixed,char *s,unsigned n,unsigned *w,unsigned *h)
{
    GR_SIZE tw,th,base;
    if (!w32_gdi_font(fixed)) return 0;
    if (fixed) {
        *w=font_metrics[1].maximum*n;*h=font_metrics[1].height;
        return 1;
    }
    GrGetGCTextSize(gc,s,n,GR_TFASCII,&tw,&th,&base);
    if (tw<0||th<=0) return 0;
    *w=(unsigned)tw;*h=(unsigned)th;return 1;
}
int w32_gdi_text(int mem,int fixed,int x,int y,char *s,unsigned n,
                 unsigned long fg,unsigned long bg,int opaque)
{
    GR_DRAW_ID target=shape_target(mem);
    int ox=mem?0:2,oy=mem?0:CLIENT_TOP;
    if (!w32_gdi_font(fixed)) return 0;
    if (opaque && fixed) {
        /* Opaque fixed text fills the complete measured character cells,
         * including whitespace, prior to transparent glyph rendering. */
        paint_fill(target,x+ox,y+oy,n*font_metrics[1].maximum,font_metrics[1].height,gdi_rgb(bg));
        opaque=0;
    }
    if (opaque && (!text_bg_valid || bg!=text_bg)) {
        GrSetGCBackground(gc,gdi_rgb(bg));text_bg=bg;text_bg_valid=1;
    }
    use_background(opaque);
    paint_text(target,x+ox,y+oy,s,n,gdi_rgb(fg));
    return 1;
}
unsigned long w32_gdi_caps(unsigned index)
{
    if (index==8)return (unsigned)screen_width; /* HORZRES */
    if (index==10)return (unsigned)screen_height; /* VERTRES */
    if (index==24)return screen_colors; /* NUMCOLORS */
    return 0;
}

/* ALTERNATE (even/odd) polygon fill at pixel centers. Scanline y+1/2 never
 * coincides with a vertex; horizontal edges do not contribute a crossing.
 * The caller has already validated bounded, in-drawable points and n<=32. */
static unsigned polygon_crossings(const struct w32_point *p,unsigned n,int y,int *cross)
{
    unsigned i,j,count=0,k;
    int x,ax,ay,bx,by;
    long den,num,dy;
    for(i=0,j=n-1;i<n;j=i++) {
        ay=p[j].y;by=p[i].y;
        if (ay==by)continue;
        if(ay<by){ax=p[j].x;bx=p[i].x;}
        else {ay=p[i].y;by=p[j].y;ax=p[i].x;bx=p[j].x;}
        if(y<ay||y>=by)continue;
        dy=(long)by-ay;
        den=2L*dy;
        /* ceil(crossing - 1/2) is the first pixel center on/right of it. */
        num=2L*ax*dy+(2L*(y-ay)+1L)*(bx-ax)-dy;
        x=(int)(num>0?(num+den-1)/den:num/den);
        k=count++;
        while(k&&cross[k-1]>x){cross[k]=cross[k-1];--k;}
        cross[k]=x;
    }
    return count;
}
void w32_gdi_polygon(int mem,const struct w32_point *p,unsigned n,int closed,
                     int pen,unsigned long pc,int brush,unsigned long bc)
{
    int lo=p[0].y,hi=p[0].y,y,offsetx=mem?0:2,offsety=mem?0:CLIENT_TOP;
    int cross[32],previous[32],begin=0;
    unsigned i,count,old=0;
    GR_DRAW_ID target=shape_target(mem);
    if(closed&&brush) {
        for(i=1;i<n;++i){if(p[i].y<lo)lo=p[i].y;if(p[i].y>hi)hi=p[i].y;}
        color(gdi_rgb(bc));
        for(y=lo;y<=hi;++y) {
            count=y==hi?0:polygon_crossings(p,n,y,cross);
            if(count==old && (!count||!memcmp(cross,previous,count*sizeof cross[0])))
                continue;
            /* Equal adjacent rows become a single rectangle per span. */
            for(i=0;i+1<old;i+=2) if(previous[i+1]>previous[i])
                GrFillRect(target,gc,offsetx+previous[i],offsety+begin,
                           previous[i+1]-previous[i],y-begin);
            old=count;begin=y;
            if(count)memcpy(previous,cross,count*sizeof cross[0]);
        }
    }
    /* Each shared vertex is the next edge's included start. For open
     * polylines the final endpoint remains excluded, and no fill is drawn. */
    if(pen) {
        for(i=1;i<n;++i)w32_gdi_line(mem,p[i-1].x,p[i-1].y,p[i].x,p[i].y,pc,0);
        if(closed)w32_gdi_line(mem,p[n-1].x,p[n-1].y,p[0].x,p[0].y,pc,0);
    }
}

unsigned long w32_gdi_pixel(int mem,int x,int y,unsigned long cref)
{
    unsigned i;
    if(screen_colors!=16uL)return 0xffffffffuL;
    if(!palette_valid) {
        GR_PALETTE p;
        memset(&p,0,sizeof p);
        GrGetSystemPalette(&p);
        if(p.count!=16)return 0xffffffffuL;
        for(i=0;i<16;++i)palette_rgb[i]=(unsigned long)p.palette[i].r|
            ((unsigned long)p.palette[i].g<<8)|((unsigned long)p.palette[i].b<<16);
        palette_valid=1;
    }
    if(!pixel_valid||pixel_request!=cref) {
        GrFindColor(gdi_rgb(cref),&last_pixel);
        if(last_pixel>=16u)return 0xffffffffuL;
        pixel_result=palette_rgb[last_pixel];pixel_request=cref;pixel_valid=1;
    }
    GrSetGCForegroundPixelVal(gc,last_pixel);
    GrPoint(shape_target(mem),gc,x+(mem?0:2),y+(mem?0:CLIENT_TOP));
    return pixel_result;
}
