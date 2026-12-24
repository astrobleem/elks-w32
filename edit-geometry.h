/* Transaction for one already-owned child. Caller validates bounds and
 * supplies real backend set/query operations; model commits only on match. */
struct edit_move_rect { int x,y,w,h; };
static int edit_rect_equal(const struct edit_move_rect *a,const struct edit_move_rect *b)
{
    return a->x==b->x&&a->y==b->y&&a->w==b->w&&a->h==b->h;
}
/* The verified owned main rectangle must remain in the actual guest
 * screen and within the runtime minimum/maximum dimensions. */
static inline int owner_rect_fits(const struct edit_move_rect *next,int sw,int sh)
{
    return next->x>=0&&next->y>=0&&next->w>=128&&next->w<=1024&&
           next->h>=80&&next->h<=768&&next->w<=sw&&next->h<=sh&&
           next->x<=sw-next->w&&next->y<=sh-next->h;
}
static inline int owner_size_fits(const struct edit_move_rect *old,const struct edit_move_rect *next,
                                  int sw,int sh)
{
    return next->x==old->x&&next->y==old->y&&owner_rect_fits(next,sw,sh);
}
/* A genuine full guest-screen maximum, not a capped imitation. Restore
 * the previously verified owner rectangle, not a guest-supplied address. */
static inline int owner_zoom_rect(unsigned mode,unsigned zoomed,
                    const struct edit_move_rect *saved,int sw,int sh,struct edit_move_rect *next)
{
    if(mode==1u){
        if(zoomed)return 2;
        next->x=next->y=0;next->w=sw;next->h=sh;
    }else if(mode==2u&&zoomed)*next=*saved;
    else return 0;
    return owner_rect_fits(next,sw,sh);
}
/* Exact drawn 16 by 16 box, separated from the existing close box. */
static inline int owner_maxbox_hit(int width,int x,int y)
{
    return x>=width-40&&x<width-24&&y>=3&&y<19;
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
