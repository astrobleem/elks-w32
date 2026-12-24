/* Only the current owned top-level window's SC_CLOSE system-menu command.
 * Opaque copy handles are never recycled after revert or window destruction. */
#define SYSMENU_BASE 0x65000000uL
#define SYSMENU_LIMIT 0xffffuL
#define SYSMENU_CLOSE 0xf060uL
#define SYSMENU_FLAGS 3u
static struct system_menu_state {
    U32 serial,handle;
    unsigned flags;
} sysmenu;
static void sysmenu_reset(void){sysmenu.handle=0;sysmenu.flags=0;}
static U32 sysmenu_get(int revert)
{
    if(revert){sysmenu_reset();return 0;}
    if(!sysmenu.handle){
        if(sysmenu.serial==SYSMENU_LIMIT)return 0;
        sysmenu.handle=SYSMENU_BASE+(++sysmenu.serial);
    }
    return sysmenu.handle;
}
static U32 sysmenu_enable(U32 handle,U32 command,U32 flags)
{
    unsigned old;
    if(!sysmenu.handle||handle!=sysmenu.handle||command!=SYSMENU_CLOSE||
       (flags&~(U32)SYSMENU_FLAGS))return 0xffffffffuL;
    old=sysmenu.flags;sysmenu.flags=(unsigned)flags;return old;
}
