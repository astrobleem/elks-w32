/* Transaction for one already-owned child. Caller validates bounds and
 * supplies real backend set/query operations; model commits only on match. */
struct edit_move_rect { int x,y,w,h; };
static int edit_rect_equal(const struct edit_move_rect *a,const struct edit_move_rect *b)
{
    return a->x==b->x&&a->y==b->y&&a->w==b->w&&a->h==b->h;
}
/* Fixed-origin programmatic owned main resize, not general movement.
 * Its known screen/margins and minimum/maximum bound stay unchanged. */
static inline int owner_size_fits(const struct edit_move_rect *old,const struct edit_move_rect *next,
                                  int sw,int sh)
{
    return next->x==old->x&&next->y==old->y&&next->x>=0&&next->y>=0&&
           next->w>=128&&next->w<=1024&&next->h>=80&&next->h<=768&&
           next->w<=sw&&next->h<=sh&&next->x<=sw-next->w&&next->y<=sh-next->h;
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
