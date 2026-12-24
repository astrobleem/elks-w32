/* Ordinary process-owned GlobalAlloc subset. Global and Local handles are
 * not interchangeable, and none of these virtual tokens is a host pointer. */
#define GLOBAL_PTR_BASE 0x93000000uL
#define GLOBAL_HANDLE_BASE 0x94000000uL
#define GLOBAL_SLOTS 4u
#define GLOBAL_CAP 8192u
#define GLOBAL_IDS 128u
#define GMEM_MOVEABLE 2u
#define GMEM_ZEROINIT 64u
#define GMEM_DDESHARE 0x2000u
#define ERROR_DISCARDED 157u
static struct global_block {
    U8 __far *native;
    U32 handle,ptr;
    unsigned live,size,locks,movable;
} globals[GLOBAL_SLOTS];
static unsigned global_id,global_alloc_count,global_freed_count;
static struct global_block *global_handle(U32 handle)
{
    unsigned i;
    for(i=0;i<GLOBAL_SLOTS;++i)if(globals[i].live&&globals[i].handle==handle)return &globals[i];
    return 0;
}
static struct global_block *global_region(U32 addr,unsigned n)
{
    unsigned i;
    for(i=0;i<GLOBAL_SLOTS;++i) {
        struct global_block *b=&globals[i];
        if(b->live&&b->native&&(!b->movable||b->locks)&&addr>=b->ptr&&in_range(addr-b->ptr,n,b->size))return b;
    }
    return 0;
}
static int global_exchange(U32 addr,U8 *buf,unsigned n,int write)
{
    struct global_block *b=global_region(addr,n);
    unsigned i,off;
    if(!b)return 0;
    off=(unsigned)(addr-b->ptr);
    if(write)for(i=0;i<n;++i)b->native[off+i]=buf[i];
    else for(i=0;i<n;++i)buf[i]=b->native[off+i];
    return 1;
}
static U32 global_allocate(U32 flags,U32 bytes)
{
    unsigned i,movable;
    struct global_block *b;
    U8 __far *p=0;
    /* The legacy DDESHARE bit has no sharing effect in Win32. */
    if(flags&~(U32)(GMEM_MOVEABLE|GMEM_ZEROINIT|GMEM_DDESHARE)) {
        local_last_error=ERROR_INVALID_PARAMETER;return 0;
    }
    movable=(flags&GMEM_MOVEABLE)!=0;
    if((!bytes&&!movable)||bytes>GLOBAL_CAP||global_id>=GLOBAL_IDS) {
        local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;
    }
    for(i=0;i<GLOBAL_SLOTS;++i)if(!globals[i].live)break;
    if(i==GLOBAL_SLOTS){local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    if(bytes) {
        p=(U8 __far *)fmemalloc((unsigned)bytes);
        if(!p){local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
        /* Never hand preexisting host contents to the interpreted app. */
        fmemset(p,0,(unsigned)bytes);++global_alloc_count;
    }
    b=&globals[i];b->native=p;b->live=1;b->size=(unsigned)bytes;b->locks=0;b->movable=movable;
    ++global_id;
    b->ptr=GLOBAL_PTR_BASE+((U32)global_id<<16);
    b->handle=movable?GLOBAL_HANDLE_BASE+global_id:b->ptr;
    return b->handle;
}
static U32 global_lock(U32 handle)
{
    struct global_block *b=global_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return 0;}
    if(!b->native){local_last_error=ERROR_DISCARDED;return 0;}
    if(!b->movable)return b->ptr;
    if(b->locks==255u){local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    ++b->locks;return b->ptr;
}
static U32 global_unlock(U32 handle)
{
    struct global_block *b=global_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return 0;}
    if(!b->movable)return 1;
    if(!b->locks){local_last_error=ERROR_NOT_LOCKED;return 0;}
    --b->locks;
    if(!b->locks)local_last_error=0;
    return b->locks!=0;
}
static int global_drop(struct global_block *b)
{
    if(b->native) {
        if(fmemfree(b->native))return 0;
        ++global_freed_count;
    }
    memset(b,0,sizeof *b);return 1;
}
static U32 global_free(U32 handle)
{
    struct global_block *b;
    if(!handle)return 0;
    b=global_handle(handle);
    if(!b||!global_drop(b)){local_last_error=ERROR_INVALID_HANDLE;return handle;}
    return 0;
}
static void global_release_all(void)
{
    unsigned i;
    for(i=0;i<GLOBAL_SLOTS;++i)if(globals[i].live&&!global_drop(&globals[i]))wide_cleanup_ok=0;
    if(global_alloc_count)printf("W32 GLOBAL HEAP FREE: %u/%u allocations\n",global_freed_count,global_alloc_count);
}
