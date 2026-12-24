/* A bounded multiline, horizontally/vertically scrolling ASCII EDIT
 * buffer. CRLF is one logical caret step, never split during editing. */
#include "edit-nx.h"
static struct w32_edit edit;
static unsigned edit_live,edit_ever;
#define EDIT_STYLE 0x508010c4uL
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EN_MAXTEXT 0x0501u
static int edit_replace(const char *s)
{
    unsigned i,n=(unsigned)strlen(s);
    if(n>=EDIT_CAP)return 0;
    for(i=0;i<n;++i) {
        unsigned ch=(unsigned char)s[i];
        if(ch==13u) {
            if(i+1u>=n||s[i+1u]!=10)return 0;
            ++i;
        } else if(ch<32u||ch>126u)return 0;
    }
    memcpy(edit.text,s,n+1u);edit.len=n;edit.caret=0;edit.modified=0;
    return 1;
}
/* Return 1 changed, 0 ordinary ignored/boundary, -1 limit reached. */
static int edit_char(unsigned ch)
{
    unsigned n=1,i=edit.caret;
    if(ch==8u) {
        if(!i)return 0;
        n=edit.text[i-1u]==10?2u:1u;
        memmove(edit.text+i-n,edit.text+i,edit.len-i+1u);
        edit.caret-=n;edit.len-=n;edit.modified=1;return 1;
    }
    if(ch==13u)n=2;
    else if(ch<32u||ch>126u)return 0;
    if(n>EDIT_CAP-1u-edit.len)return -1;
    memmove(edit.text+i+n,edit.text+i,edit.len-i+1u);
    edit.text[i]=(char)ch;
    if(n==2u)edit.text[i+1u]='\n';
    edit.caret+=n;edit.len+=n;edit.modified=1;return 1;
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
/* The current style has no wrapping or selection. ANSI character indices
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
    if(at==0xffffffffuL)at=edit.caret;
    if(at>edit.len)return 0xffffffffuL;
    for(i=0;i<(unsigned)at;++i)if(edit.text[i]=='\n')++n;
    return n;
}
static unsigned edit_line_length(U32 at)
{
    unsigned start;
    if(at==0xffffffffuL)at=edit.caret;
    if(at>edit.len)return 0;
    start=edit_line_start((unsigned)at);
    return edit_line_end(start)-start;
}
static int edit_navigation(unsigned key)
{
    unsigned i=edit.caret,start,end,col,p;
    switch(key) {
    case 0x25: /* Left */
        if(i)i-=edit.text[i-1u]==10?2u:1u;
        break;
    case 0x27: /* Right */
        if(i<edit.len)i+=edit.text[i]==13?2u:1u;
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
    if(i==edit.caret)return 0;
    edit.caret=i;return 1;
}
