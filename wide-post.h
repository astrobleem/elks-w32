/* An entirely guest-owned FIFO. Opaque parameters are passed only to the
 * interpreted parent window procedure, never to a native event queue. */
#define POST_CAP 8u
struct post_item { U32 message,wp,lp; };
struct post_queue { struct post_item item[POST_CAP]; unsigned head,count; };
static int post_allowed(U32 m,U32 wp,U32 lp)
{
    if(m>=0x0400uL&&m<=0xbfffuL)return 1; /* WM_USER / WM_APP */
    if(m==0x0010uL)return !wp&&!lp; /* WM_CLOSE */
    if(m==0x0111uL)return !lp&&(wp&65535uL)!=0&&(wp>>16)<=1u; /* scalar WM_COMMAND */
    return 0;
}
static int post_push(struct post_queue *q,U32 m,U32 wp,U32 lp)
{
    unsigned slot;
    if(q->count>=POST_CAP||!post_allowed(m,wp,lp))return 0;
    slot=(q->head+q->count)%POST_CAP;
    q->item[slot].message=m;q->item[slot].wp=wp;q->item[slot].lp=lp;
    ++q->count;return 1;
}
static int post_pop(struct post_queue *q,struct post_item *item)
{
    if(!q->count)return 0;
    *item=q->item[q->head];q->head=(q->head+1u)%POST_CAP;--q->count;
    return 1;
}
