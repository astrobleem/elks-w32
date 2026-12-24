/* Transaction for one already-owned child. Caller validates bounds and
 * supplies real backend set/query operations; model commits only on match. */
struct edit_move_rect { int x,y,w,h; };
static int edit_rect_equal(const struct edit_move_rect *a,const struct edit_move_rect *b)
{
    return a->x==b->x&&a->y==b->y&&a->w==b->w&&a->h==b->h;
}
/* 1 applied; 0 restored; -1 rollback could not be verified. */
static int edit_move_transaction(const struct edit_move_rect *old,const struct edit_move_rect *next,
                void (*apply)(const struct edit_move_rect *),int (*query)(struct edit_move_rect *))
{
    struct edit_move_rect actual;
    if(edit_rect_equal(old,next))return 1;
    apply(next);
    if(query(&actual)&&edit_rect_equal(next,&actual))return 1;
    apply(old);
    return query(&actual)&&edit_rect_equal(old,&actual)?0:-1;
}
