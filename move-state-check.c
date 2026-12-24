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
    puts("Owned rectangle transaction exact success, partial rollback, query rollback, and failed rollback passed");
    return 0;
}
