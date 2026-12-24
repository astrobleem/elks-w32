#ifndef W32_DEFAULT_WINDOW_H
#define W32_DEFAULT_WINDOW_H
#include <stdint.h>
#define W32_CW_DEFAULT 0x80000000UL
/* A single ordinary fixed overlapped owner, on the actual guest screen.
 * Default origin uses a modest margin, clamped to fit the requested or
 * minimum size. Default dimensions use the available screen to right and
 * bottom, capped at the runtime's existing fixed-window bounds.
 * X and width are the only default sentinels; their paired fields are
 * ignored. No WS_VISIBLE immediate show, child default, or cascade.
 * All four resolved words are committed only after the rectangle fits. */
static inline int default_window_geometry(uint32_t *g,unsigned sw,unsigned sh)
{
    unsigned x,y,w,h;
    int auto_pos=g[0]==W32_CW_DEFAULT,auto_size=g[2]==W32_CW_DEFAULT;
    if(sw<128u||sh<80u)return 0;
    if(auto_size){w=128u;h=80u;}
    else{
        if(g[2]<128u||g[2]>1024u||g[3]<80u||g[3]>768u)return 0;
        w=(unsigned)g[2];h=(unsigned)g[3];
    }
    if(w>sw||h>sh)return 0;
    if(auto_pos){
        x=sw/8u;y=sh/8u;
        if(x>1024u)x=1024u;
        if(y>1024u)y=1024u;
        if(x>sw-w)x=sw-w;
        if(y>sh-h)y=sh-h;
    }else{
        if(g[0]>1024u||g[1]>1024u)return 0;
        x=(unsigned)g[0];y=(unsigned)g[1];
        if(x>sw-w||y>sh-h)return 0;
    }
    if(auto_size){
        w=sw-x;h=sh-y;
        if(w>1024u)w=1024u;
        if(h>768u)h=768u;
    }
    g[0]=x;g[1]=y;g[2]=w;g[3]=h;
    return 1;
}
#endif
