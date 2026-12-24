/* A bounded multiline, horizontally/vertically scrolling ASCII EDIT
 * buffer. CRLF is one logical caret step, never split during editing. */
#include "edit-nx.h"
static struct w32_edit edit;
static unsigned edit_live,edit_ever;
/* One reversible edit operation, not a multi-operation history. The removed
 * text and inserted byte count describe the inverse splice. */
static struct edit_undo_record {
    unsigned valid,first,removed,inserted;
    char text[EDIT_CAP];
} edit_undo_record;
static void edit_undo_clear(void){edit_undo_record.valid=0;}
static int edit_can_undo(void){return edit_undo_record.valid!=0;}
#define EDIT_STYLE 0x508010c4uL
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EN_MAXTEXT 0x0501u
static int edit_valid_text(const char *s,unsigned n)
{
    unsigned i;
    if(n>=EDIT_CAP)return 0;
    for(i=0;i<n;++i) {
        unsigned ch=(unsigned char)s[i];
        if(ch==13u) {
            if(i+1u>=n||s[i+1u]!=10)return 0;
            ++i;
        } else if(ch<32u||ch>126u)return 0;
    }
    return 1;
}
static unsigned edit_sel_start(void)
{
    return edit.anchor<edit.caret?edit.anchor:edit.caret;
}
static unsigned edit_sel_end(void)
{
    return edit.anchor>edit.caret?edit.anchor:edit.caret;
}
static int edit_set_selection(U32 anchor,U32 active)
{
    if(anchor==0xffffffffuL){edit.anchor=edit.caret;return 1;}
    if(anchor>0x7fffffffuL||(active>0x7fffffffuL&&active!=0xffffffffuL))return 0;
    if(anchor>edit.len)anchor=edit.len;
    if(active>edit.len)active=edit.len;
    /* The modeled CRLF pair is atomic. Do not invent half-newline behavior. */
    if((anchor<edit.len&&edit.text[(unsigned)anchor]=='\n')||
       (active<edit.len&&edit.text[(unsigned)active]=='\n'))return 0;
    edit.anchor=(unsigned)anchor;edit.caret=(unsigned)active;return 1;
}
static int edit_replace(const char *s)
{
    unsigned n=(unsigned)strlen(s);
    if(!edit_valid_text(s,n))return 0;
    memcpy(edit.text,s,n+1u);edit.len=n;edit.anchor=edit.caret=0;edit.modified=0;edit_undo_clear();
    return 1;
}
/* Return 1 changed, 0 no-op, -1 capacity. Input was already validated and
 * must not point into edit.text. Selection endpoints are logical boundaries. */
static int edit_splice_range(const char *s,unsigned n,unsigned first,unsigned last,int remember)
{
    unsigned removed=last-first,kept=edit.len-removed;
    if(n>EDIT_CAP-1u-kept)return -1;
    if(!n&&first==last)return 0;
    if(remember){
        edit_undo_record.first=first;edit_undo_record.removed=removed;edit_undo_record.inserted=n;
        if(removed)memcpy(edit_undo_record.text,edit.text+first,removed);
        edit_undo_record.valid=1;
    }else edit_undo_clear();
    memmove(edit.text+first+n,edit.text+last,edit.len-last+1u);
    if(n)memcpy(edit.text+first,s,n);
    edit.len=kept+n;edit.anchor=edit.caret=first+n;edit.modified=1;
    return 1;
}
static int edit_splice_mode(const char *s,unsigned n,int remember)
{
    return edit_splice_range(s,n,edit_sel_start(),edit_sel_end(),remember);
}
static int edit_splice(const char *s,unsigned n){return edit_splice_mode(s,n,1);}
/* Undo selects the restored text (or leaves a caret at the removed insert).
 * The inverse splice becomes the next single undo record, enabling redo. */
static int edit_undo(void)
{
    unsigned first,n,last;
    char restored[EDIT_CAP];
    if(!edit_can_undo())return 0;
    first=edit_undo_record.first;n=edit_undo_record.removed;
    last=first+edit_undo_record.inserted;
    if(n)memcpy(restored,edit_undo_record.text,n);
    if(edit_splice_range(restored,n,first,last,1)!=1)return 0;
    edit.anchor=first;return 1;
}
/* Return 1 changed, 0 ordinary ignored/boundary, -1 limit reached. */
static int edit_char(unsigned ch)
{
    char text[2];unsigned n=1,i=edit.caret;
    if(ch==8u) {
        if(edit.anchor==i) {
            if(!i)return 0;
            return edit_splice_range("",0,i-(edit.text[i-1u]==10?2u:1u),i,1);
        }
        return edit_splice("",0);
    }
    if(ch==13u)n=2;
    else if(ch<32u||ch>126u)return 0;
    text[0]=(char)ch;text[1]='\n';return edit_splice(text,n);
}
static unsigned edit_line_start(unsigned i)
{
    while(i&&edit.text[i-1u]!=10)--i;
    return i;
}
static unsigned edit_line_end(unsigned i)
{
    while(i<edit.len&&edit.text[i]!=13)++i;
    return i;
}
/* The current style has no wrapping. ANSI character indices
 * count CRLF bytes, while line lengths leave both newline bytes out. */
static unsigned edit_line_count(void)
{
    unsigned i,n=1;
    for(i=0;i<edit.len;++i)if(edit.text[i]=='\n')++n;
    return n;
}
static U32 edit_line_index(U32 line)
{
    unsigned i;
    if(line==0xffffffffuL)return edit_line_start(edit.caret);
    if(!line)return 0;
    for(i=0;i<edit.len;++i)if(edit.text[i]=='\n'&&!--line)return i+1u;
    return 0xffffffffuL;
}
static U32 edit_line_number(U32 at)
{
    unsigned i,n=0;
    if(at==0xffffffffuL)at=edit_sel_start();
    if(at>edit.len)return 0xffffffffuL;
    for(i=0;i<(unsigned)at;++i)if(edit.text[i]=='\n')++n;
    return n;
}
static unsigned edit_line_length(U32 at)
{
    unsigned start,first,last,end;
    if(at==0xffffffffuL) {
        first=edit_sel_start();last=edit_sel_end();
        if(first!=last) {
            start=edit_line_start(first);
            end=edit_line_end(edit_line_start(last-1u));
            return first-start+(end>last?end-last:0u);
        }
        at=edit.caret;
    }
    if(at>edit.len)return 0;
    start=edit_line_start((unsigned)at);
    return edit_line_end(start)-start;
}
static int edit_navigation(unsigned key,unsigned extend)
{
    unsigned i=edit.caret,start,end,col,p,old_anchor=edit.anchor;
    switch(key) {
    case 0x25: /* Left */
        if(!extend&&edit.anchor!=i)i=edit_sel_start();
        else if(i)i-=edit.text[i-1u]==10?2u:1u;
        break;
    case 0x27: /* Right */
        if(!extend&&edit.anchor!=i)i=edit_sel_end();
        else if(i<edit.len)i+=edit.text[i]==13?2u:1u;
        break;
    case 0x24:i=edit_line_start(i);break; /* Home */
    case 0x23:i=edit_line_end(i);break; /* End */
    case 0x26: /* Up */
        start=edit_line_start(i);
        if(start) {
            col=i-start;end=start-2u;p=edit_line_start(end);
            i=p+(col<end-p?col:end-p);
        }
        break;
    case 0x28: /* Down */
        start=edit_line_start(i);end=edit_line_end(i);
        if(end<edit.len) {
            col=i-start;p=end+2u;end=edit_line_end(p);
            i=p+(col<end-p?col:end-p);
        }
        break;
    default:return 0;
    }
    if(!extend)edit.anchor=i;
    if(i==edit.caret&&old_anchor==edit.anchor)return 0;
    edit.caret=i;return 1;
}
