/* Independent host exercise of the same rectangle-transaction helper. */
#include <assert.h>
#include <stdio.h>
#include "edit-geometry.h"
static struct edit_move_rect screen;
static unsigned calls,mode,queries;
static void apply(const struct edit_move_rect *r)
{
    ++calls;
    if(mode==0||(mode==1&&calls==2)||mode==3||mode==4||(mode==5&&calls==1))screen=*r;
    else screen.x=r->x; /* partial application; preserve the mismatch */
}
static int query(struct edit_move_rect *r)
{
    ++queries;*r=screen;
    return (mode!=3||queries>1)&&(mode!=5||queries>1); /* unavailable first query */
}
int main(void)
{
    const struct edit_move_rect old={12,20,220,96},next={80,42,96,48};
    screen=old;calls=queries=mode=0;
    assert(edit_move_transaction(&old,&next,apply,query)==1&&calls==1&&queries==1&&edit_rect_equal(&screen,&next));
    screen=old;calls=queries=0;mode=1;
    assert(edit_move_transaction(&old,&next,apply,query)==0&&calls==2&&queries==2&&edit_rect_equal(&screen,&old));
    screen=old;calls=queries=0;mode=2;
    /* First query sees a mismatched size; rollback restores original x. */
    assert(edit_move_transaction(&old,&next,apply,query)==0&&calls==2&&queries==2&&edit_rect_equal(&screen,&old));
    screen=old;calls=queries=0;mode=3;
    assert(edit_move_transaction(&old,&next,apply,query)==0&&calls==2&&queries==2&&edit_rect_equal(&screen,&old));
    screen=old;calls=queries=0;mode=4;
    assert(edit_move_transaction(&old,&old,apply,query)==1&&!calls&&!queries);
    screen=old;calls=queries=0;mode=5;
    assert(edit_move_transaction(&old,&next,apply,query)==-1&&calls==2&&queries==2&&!edit_rect_equal(&screen,&old));
    {
        const struct edit_move_rect base={88,74,280,220};
        struct edit_move_rect q={88,74,360,260};
        int w,h;
        assert(owner_size_fits(&base,&q,640,480));
        for(w=0;w<1100;++w)for(h=0;h<820;h+=13){
            q.w=w;q.h=h;
            assert(owner_size_fits(&base,&q,640,480)==
                   (w>=128&&w<=552&&h>=80&&h<=406));
        }
        q.w=128;q.h=80;q.x=89;assert(!owner_size_fits(&base,&q,640,480));
        q.x=88;q.y=75;assert(!owner_size_fits(&base,&q,640,480));
        q.y=74;assert(!owner_size_fits(&base,&q,100,80));
        q.w=-1;assert(!owner_size_fits(&base,&q,640,480));
        puts("70,400 bounded same-origin owner size cases and invalid origins passed");
    }
    {
        const struct edit_move_rect saved={88,74,280,220},full={0,0,640,480};
        const struct edit_move_rect misplaced={600,70,280,220};
        struct edit_move_rect q;
        assert(owner_zoom_rect(1,0,&saved,640,480,&q)==1&&edit_rect_equal(&q,&full));
        assert(owner_zoom_rect(1,1,&saved,640,480,&q)==2&&edit_rect_equal(&q,&full));
        assert(owner_zoom_rect(2,1,&saved,640,480,&q)==1&&edit_rect_equal(&q,&saved));
        assert(!owner_zoom_rect(2,0,&saved,640,480,&q));
        assert(!owner_zoom_rect(1,0,&saved,127,480,&q));
        assert(!owner_zoom_rect(1,0,&saved,1280,480,&q));
        assert(!owner_zoom_rect(1,0,&saved,640,769,&q));
        assert(owner_zoom_rect(1,0,&saved,1024,768,&q)==1&&q.w==1024&&q.h==768);
        assert(!owner_zoom_rect(2,1,&misplaced,640,480,&q));
        assert(!owner_zoom_rect(3,0,&saved,640,480,&q));
        screen=saved;calls=queries=0;mode=1;
        assert(edit_move_transaction(&saved,&full,apply,query)==0&&edit_rect_equal(&screen,&saved));
        screen=full;calls=queries=0;mode=1;
        assert(edit_move_transaction(&full,&saved,apply,query)==0&&edit_rect_equal(&screen,&full));
        puts("Exact full-screen targets, saved restore, state refusals and both partial rollbacks passed");
    }
    {
        int w,x,y;
        for(w=128;w<=1024;w+=128)for(x=w-44;x<=w-20;++x)for(y=-1;y<22;++y)
            assert(owner_maxbox_hit(w,x,y)==(x>=w-40&&x<w-24&&y>=3&&y<19));
        puts("Caption maximize box exact rectangle, border and separation passed");
    }
    puts("Owned rectangle transaction exact success, partial rollback, query rollback, and failed rollback passed");
    return 0;
}
