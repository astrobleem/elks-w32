/* An entirely guest-owned FIFO. Opaque parameters are passed only to the
 * interpreted parent window procedure, never to a native event queue. */
/* The registered names belong to this one interpreter process. They
 * survive owned-window lifetimes and never enter the real Nano-X queue. */
#define REGMSG_BASE 0xc000uL
#define REGMSG_CAP 8u
#define REGMSG_NAME 256u
static unsigned regmsg_count;
static char regmsg_names[REGMSG_CAP][REGMSG_NAME];
static unsigned regmsg_fold(unsigned ch)
{
    return ch>='A'&&ch<='Z'?ch+('a'-'A'):ch;
}
static U32 regmsg_register(const char *name,U32 *error)
{
    unsigned i,n,j;
    for(n=0;n<REGMSG_NAME&&name[n];++n)
        if((unsigned char)name[n]<32u||(unsigned char)name[n]>126u){*error=87;return 0;}
    if(!n||n==REGMSG_NAME||name[0]=='#'){*error=87;return 0;}
    for(i=0;i<regmsg_count;++i){
        for(j=0;j<n&&(unsigned char)regmsg_names[i][j]==regmsg_fold((unsigned char)name[j]);++j){}
        if(j==n&&!regmsg_names[i][j])return REGMSG_BASE+i;
    }
    if(regmsg_count==REGMSG_CAP){*error=8;return 0;}
    i=regmsg_count++;
    for(j=0;j<n;++j)regmsg_names[i][j]=(char)regmsg_fold((unsigned char)name[j]);
    regmsg_names[i][n]=0;return REGMSG_BASE+i;
}
static int regmsg_known(U32 m){return m>=REGMSG_BASE&&m<REGMSG_BASE+regmsg_count;}
#define POST_CAP 8u
struct post_item { U32 message,wp,lp; };
struct post_queue { struct post_item item[POST_CAP]; unsigned head,count; };
static int post_allowed(U32 m,U32 wp,U32 lp)
{
    if((m>=0x0400uL&&m<=0xbfffuL)||regmsg_known(m))return 1; /* WM_USER / WM_APP */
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
