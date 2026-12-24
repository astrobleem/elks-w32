/* A process-private CF_TEXT clipboard for the single owned EDIT control.
   Never contacts the operating system, Nano-X clipboard or another process.
   The explicit open state locks this local clipboard until CloseClipboard. */
#define CLIP_CF_TEXT 1u
#define CLIP_CUT 0x0300u
#define CLIP_COPY 0x0301u
#define CLIP_PASTE 0x0302u
#define CLIP_CLEAR 0x0303u
static struct edit_clipboard_state {
    unsigned open,len;
    char text[EDIT_CAP];
} clipboard;
static int clipboard_open(void)
{
    if(clipboard.open)return 0;
    clipboard.open=1;return 1;
}
static int clipboard_close(void)
{
    if(!clipboard.open)return 0;
    clipboard.open=0;return 1;
}
static int clipboard_available(U32 format)
{
    return format==CLIP_CF_TEXT&&clipboard.len!=0;
}
/* Like edit_splice, return 1 changed, 0 no change, -1 capacity.
   Copy never changes EDIT or its modified/selection state. Paste checks
   the complete capacity before touching EDIT. All stored text consists
   solely of selected proven canonical CRLF/printable ASCII bytes. */
static int edit_clipboard(unsigned msg)
{
    unsigned first,last,len;
    if(msg==CLIP_CLEAR)return edit_splice("",0);
    if(clipboard.open)return 0;
    if(msg==CLIP_PASTE)
        return clipboard.len?edit_splice(clipboard.text,clipboard.len):0;
    if(msg!=CLIP_COPY&&msg!=CLIP_CUT)return 0;
    first=edit_sel_start();last=edit_sel_end();len=last-first;
    if(!len)return 0;
    memcpy(clipboard.text,edit.text+first,len);
    clipboard.text[len]=0;clipboard.len=len;
    if(msg==CLIP_CUT)return edit_splice("",0);
    return 0;
}
