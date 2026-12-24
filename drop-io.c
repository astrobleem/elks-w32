/* A bounded drag source in the runtime's own window chrome. Stock ELKS
 * Nano-X has no client-data transfer service. Only a real left-button
 * gesture from this visible tile to the owned client can issue HDROP.
 * The existing operator-delegated read capability is never enlarged. */
#include <stdint.h>
#include <string.h>
#include "drop-io.h"
#include "file-io.h"
#include "text-api.h"
#define TILE_W 116
#define TILE_H 16
#define TILE_INPUT (GR_EVENT_MASK_BUTTON_DOWN|GR_EVENT_MASK_BUTTON_UP)
static GR_WINDOW_ID tile;
static GR_GC_ID tile_gc;
static unsigned tile_x,armed;
static char tile_name[13];

static void draw(void)
{
    GrSetGCForeground(tile_gc,armed?GR_RGB(255,255,87):GR_RGB(192,192,192));
    GrFillRect(tile,tile_gc,0,0,TILE_W,TILE_H);
    GrSetGCForeground(tile_gc,BLACK);
    GrRect(tile,tile_gc,0,0,TILE_W,TILE_H);
    GrText(tile,tile_gc,3,1,"Drag",4,GR_TFASCII|GR_TFTOP);
    GrText(tile,tile_gc,29,1,tile_name,-1,GR_TFASCII|GR_TFTOP);
    GrFlush();
}
static void remove_tile(void)
{
    armed=0;
    if(tile)GrDestroyWindow(tile);
    if(tile_gc)GrDestroyGC(tile_gc);
    tile=tile_gc=0;
}
unsigned w32_drop_accept(GR_WINDOW_ID parent,unsigned width,int accept)
{
    GR_WINDOW_INFO info;
    remove_tile();
    if(!accept)return 1;
    /* No authorized file = nothing to drag. Registration is void in Win32;
       it does not assert a file source exists. */
    if(width<220u||!w32_file_dialog_name(0,tile_name,sizeof tile_name))return 1;
    tile_x=width-TILE_W-24u;
    tile_gc=GrNewGC();
    if(!tile_gc)return 0;
    GrSetGCUseBackground(tile_gc,GR_FALSE);
    tile=GrNewWindow(parent,tile_x,3,TILE_W,TILE_H,0,WHITE,BLACK);
    if(!tile){remove_tile();return 0;}
    GrSelectEvents(tile,GR_EVENT_MASK_EXPOSURE|TILE_INPUT);
    GrMapWindow(tile);GrFlush();GrGetWindowInfo(tile,&info);
    if(info.wid!=tile||info.parent!=parent||!info.mapped||info.width!=TILE_W||info.height!=TILE_H){
        remove_tile();return 0;
    }
    return 1;
}
void w32_drop_close(void){remove_tile();w32_drop_reset();}
void w32_drop_cancel(void){if(armed){armed=0;draw();}}
int w32_drop_input(int enabled)
{
    GR_WINDOW_INFO info;
    GR_EVENT_MASK mask=GR_EVENT_MASK_EXPOSURE|(enabled?TILE_INPUT:0);
    if(!tile)return 1;
    if(!enabled)w32_drop_cancel();
    GrSelectEvents(tile,mask);GrFlush();GrGetWindowInfo(tile,&info);
    return info.wid==tile&&info.eventmask==mask;
}
unsigned w32_drop_title_limit(void){return tile?tile_x:0;}
int w32_drop_event(const GR_EVENT *ev,GR_WINDOW_ID parent,GR_WINDOW_ID edit,
                   unsigned top,unsigned blocked,unsigned *serial)
{
    const GR_EVENT_BUTTON *b=&ev->button;
    GR_WINDOW_INFO info;
    char name[13];
    unsigned started;
    if(!tile)return 0;
    if(ev->type==GR_EVENT_TYPE_EXPOSURE&&ev->exposure.wid==tile){draw();return 1;}
    if((ev->type!=GR_EVENT_TYPE_BUTTON_DOWN&&ev->type!=GR_EVENT_TYPE_BUTTON_UP)||b->wid!=tile)return 0;
    if(ev->type==GR_EVENT_TYPE_BUTTON_DOWN){
        armed=!blocked&&w32_drop_available()&&b->subwid==tile&&
              b->changebuttons==GR_BUTTON_L&&b->buttons==GR_BUTTON_L&&
              b->x>=0&&b->x<TILE_W&&b->y>=0&&b->y<TILE_H;
        draw();return 1;
    }
    started=armed;armed=0;draw();
    if(!blocked&&GrGetFocus()==tile){GrSetFocus(parent);GrFlush();}
    if(!started||blocked||b->changebuttons!=GR_BUTTON_L||b->buttons||
       (b->subwid!=parent&&(!edit||b->subwid!=edit)))return 1;
    /* The server reports the real destination subwindow despite its
       implicit pointer grab. Also require actual mapped owned client bounds. */
    GrGetWindowInfo(parent,&info);
    if(info.wid!=parent||!info.realized||b->rootx<info.x+2||
       b->rootx>=info.x+info.width-2||b->rooty<info.y+(int)top||
       b->rooty>=info.y+info.height-2)return 1;
    if(!w32_file_dialog_name(0,name,sizeof name)||strcmp(name,tile_name))return 1;
    *serial=w32_drop_claim(name);return *serial?2:1;
}
