#ifndef W32_KEY_EVENT_H
#define W32_KEY_EVENT_H
static unsigned virtual_key(unsigned ch)
{
    /* ASCII keyboard driver, US-layout character mapping. No invented
       scan codes, modifier flags, or key releases. */
    if(ch>='a'&&ch<='z')return ch-'a'+'A';
    if((ch>='A'&&ch<='Z')||(ch>='0'&&ch<='9')||ch==32||ch==27)return ch;
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    if(ch==MWKEY_BACKSPACE||ch==MWKEY_TAB||ch==MWKEY_ENTER)return ch;
    if(ch>=MWKEY_F1&&ch<=MWKEY_F11)return 0x70u+ch-MWKEY_F1;
    if(ch==MWKEY_F12)return 0x7bu;
#endif
    switch(ch) {
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
    case MWKEY_LEFT:return 0x25;
    case MWKEY_RIGHT:return 0x27;
    case MWKEY_UP:return 0x26;
    case MWKEY_DOWN:return 0x28;
    case MWKEY_HOME:return 0x24;
    case MWKEY_END:return 0x23;
    case MWKEY_INSERT:return 0x2d;
    case MWKEY_DELETE:return 0x2e;
    case MWKEY_PAGEUP:return 0x21;
    case MWKEY_PAGEDOWN:return 0x22;
#endif
    case ';': case ':': return 0xba;
    case '=': case '+': return 0xbb;
    case ',': case '<': return 0xbc;
    case '-': case '_': return 0xbd;
    case '.': case '>': return 0xbe;
    case '/': case '?': return 0xbf;
    case '`': case '~': return 0xc0;
    case '[': case '{': return 0xdb;
    case '\\': case '|': return 0xdc;
    case ']': case '}': return 0xdd;
    case '\'': case '"': return 0xde;
    case ')': return '0'; case '!': return '1'; case '@': return '2';
    case '#': return '3'; case '$': return '4'; case '%': return '5';
    case '^': return '6'; case '&': return '7'; case '*': return '8';
    case '(': return '9';
    default:return 0;
    }
}
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
/* The only origin of a release is an explicit Nano-X KEY_UP event.
 * ASCII events do not supply an invented scan code or modifier state. */
static int translate_key_event(unsigned type,unsigned ch,
                               unsigned *msg,unsigned *key,unsigned *character)
{
    if(type!=GR_EVENT_TYPE_KEY_DOWN&&type!=GR_EVENT_TYPE_KEY_UP)return 0;
    if(ch==MWKEY_ESCAPE)ch=27;
    *key=virtual_key(ch);
    if(!*key)return 0;
    *msg=type==GR_EVENT_TYPE_KEY_UP?0x0101u:0x0100u;
    /* Only actual ASCII key characters (including edit controls) generate
       WM_CHAR; the private-use Nano-X navigation/function keysyms do not. */
    *character=type==GR_EVENT_TYPE_KEY_DOWN&&ch<128u?ch:0;
    return 1;
}
static unsigned reported_system_key(unsigned msg,int reported_alt)
{
    if(!reported_alt)return msg;
    return msg==0x0100u?0x0104u:msg==0x0101u?0x0105u:msg;
}
#endif
#endif
