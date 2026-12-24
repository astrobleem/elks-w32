/* Original pure-geometry boundary witness; no native or guest pointers. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "default-window.h"
static void one(unsigned sw,unsigned sh,uint32_t x,uint32_t y,uint32_t w,uint32_t h,
                int accept,unsigned ex,unsigned ey,unsigned ew,unsigned eh)
{
    uint32_t g[4]={x,y,w,h},old[4];
    memcpy(old,g,sizeof g);
    assert(default_window_geometry(g,sw,sh)==accept);
    if(accept)assert(g[0]==ex&&g[1]==ey&&g[2]==ew&&g[3]==eh);
    else assert(!memcmp(old,g,sizeof g));
}
int main(void)
{
    unsigned sw,sh;
    one(640,480,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,1,80,60,560,420);
    one(320,200,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,1,40,25,280,175);
    one(160,200,W32_CW_DEFAULT,0xffffffffUL,W32_CW_DEFAULT,0xffffffffUL,1,20,25,140,175);
    one(128,80,W32_CW_DEFAULT,123,W32_CW_DEFAULT,456,1,0,0,128,80);
    one(640,480,W32_CW_DEFAULT,0xffffffffUL,640,480,1,0,0,640,480);
    one(640,480,W32_CW_DEFAULT,0xffffffffUL,280,220,1,80,60,280,220);
    one(640,480,37,53,W32_CW_DEFAULT,0xffffffffUL,1,37,53,603,427);
    one(2048,1536,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,1,256,192,1024,768);
    one(65535,65535,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,1,1024,1024,1024,768);
    one(640,480,12,34,280,220,1,12,34,280,220);
    one(640,480,12,W32_CW_DEFAULT,280,220,0,0,0,0,0);
    one(640,480,12,34,280,W32_CW_DEFAULT,0,0,0,0,0);
    one(640,480,W32_CW_DEFAULT,0,127,220,0,0,0,0,0);
    one(640,480,W32_CW_DEFAULT,0,280,79,0,0,0,0,0);
    one(640,480,513,0,W32_CW_DEFAULT,0,0,0,0,0,0);
    one(640,480,0,401,W32_CW_DEFAULT,0,0,0,0,0,0);
    one(127,80,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,0,0,0,0,0);
    one(128,79,W32_CW_DEFAULT,0,W32_CW_DEFAULT,0,0,0,0,0,0);
    one(640,480,0xffffffffUL,0,W32_CW_DEFAULT,0,0,0,0,0,0);
    one(640,480,W32_CW_DEFAULT,0,1025,100,0,0,0,0,0);
    one(640,480,W32_CW_DEFAULT,0,200,769,0,0,0,0,0);
    /* Every modest screen in a grid admits a bounded default rectangle,
       with no wrap or smaller-than-supported window. */
    for(sw=128;sw<=1200;sw+=3)for(sh=80;sh<=900;sh+=5){
        uint32_t g[4]={W32_CW_DEFAULT,0xffffffffUL,W32_CW_DEFAULT,0xffffffffUL};
        assert(default_window_geometry(g,sw,sh));
        assert(g[0]+g[2]<=sw&&g[1]+g[3]<=sh&&g[2]>=128&&g[2]<=1024&&g[3]>=80&&g[3]<=768);
        assert(g[0]<=1024&&g[1]<=1024);
    }
    puts("Bounded fixed-owner default geometry, paired fields, actual-screen fit, caps and atomic failure passed");
    return 0;
}
