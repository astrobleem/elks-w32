#ifndef W32_DIALOG_EDIT_H
#define W32_DIALOG_EDIT_H
/* Ordinary bounded single-line ASCII EDIT state, independent of the
 * interpreter's main multiline EDIT and of all native window handles. */
#include <stdint.h>
#include <string.h>
#define DEDIT_CAP 256u
struct dlg_edit { unsigned len,caret,anchor,first,limit; char text[DEDIT_CAP]; };
static unsigned dedit_first(const struct dlg_edit *e)
{return e->caret<e->anchor?e->caret:e->anchor;}
static unsigned dedit_last(const struct dlg_edit *e)
{return e->caret>e->anchor?e->caret:e->anchor;}
static int dedit_set(struct dlg_edit *e,const char *s)
{
    unsigned i,n=(unsigned)strlen(s);
    if(n>e->limit||n>=DEDIT_CAP)return 0;
    for(i=0;i<n;++i)if((unsigned char)s[i]<32u||(unsigned char)s[i]>126u)return 0;
    memcpy(e->text,s,n+1u);e->len=n;e->caret=e->anchor=e->first=0;return 1;
}
static int dedit_init(struct dlg_edit *e,const char *s,unsigned limit)
{
    if(limit>=DEDIT_CAP)return 0;
    e->limit=limit;return dedit_set(e,s);
}
static int dedit_selection(struct dlg_edit *e,uint32_t start,uint32_t end)
{
    if(start==0xffffffffUL){e->anchor=e->caret;return 1;}
    if(start>0x7fffffffUL||(end>0x7fffffffUL&&end!=0xffffffffUL))return 0;
    e->anchor=start>e->len?e->len:(unsigned)start;
    e->caret=end>e->len?e->len:(unsigned)end;return 1;
}
/* Returns changed, unchanged or full. All positions are ordinary bounded
 * character indices. A failed capacity test preserves the exact selection. */
static int dedit_char(struct dlg_edit *e,unsigned ch)
{
    unsigned a=dedit_first(e),b=dedit_last(e),n;
    if(ch==8u){if(a==b){if(!a)return 0;--a;}n=0;}
    else if(ch>=32u&&ch<=126u)n=1;
    else return 0;
    if(n>e->limit-(e->len-(b-a)))return -1;
    memmove(e->text+a+n,e->text+b,e->len-b+1u);
    if(n)e->text[a]=(char)ch;
    e->len=e->len-(b-a)+n;e->caret=e->anchor=a+n;
    if(e->first>e->caret)e->first=e->caret;
    return 1;
}
static int dedit_nav(struct dlg_edit *e,unsigned key,unsigned extend)
{
    unsigned p=e->caret,a=e->anchor;
    if(key==0x25u){if(!extend&&p!=a)p=dedit_first(e);else if(p)--p;}
    else if(key==0x27u){if(!extend&&p!=a)p=dedit_last(e);else if(p<e->len)++p;}
    else if(key==0x24u)p=0;
    else if(key==0x23u)p=e->len;
    else return 0;
    e->caret=p;if(!extend)e->anchor=p;return 1;
}
#endif
