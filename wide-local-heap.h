/* Private process-local Win32 movable heap subset. Uses only normal
 * ELKS-owned far allocations; guest handles and address ranges are
 * deliberately unrelated to native pointers. */
#define LOCAL_PTR_BASE 0x91000000uL
#define LOCAL_HANDLE_BASE 0x92000000uL
#define LOCAL_SLOTS 4u
#define LOCAL_CAP 8192u
#define LOCAL_IDS 128u
#define LMEM_MOVEABLE 2u
#define LMEM_ZEROINIT 64u
#define ERROR_INVALID_HANDLE 6u
#define ERROR_NOT_ENOUGH_MEMORY 8u
#define ERROR_INVALID_PARAMETER 87u
#define ERROR_NOT_LOCKED 158u
static struct local_block {
    U8 __far *native;
    U32 handle,ptr;
    unsigned capacity,size,locks;
} locals[LOCAL_SLOTS];
static unsigned local_id,local_alloc_count,local_freed_count;
static unsigned local_last_error;
static struct local_block *local_handle(U32 handle)
{
    unsigned i;
    for(i=0;i<LOCAL_SLOTS;++i)if(locals[i].native&&locals[i].handle==handle)return &locals[i];
    return 0;
}
static struct local_block *local_region(U32 addr,unsigned n)
{
    unsigned i;
    for(i=0;i<LOCAL_SLOTS;++i) {
        struct local_block *b=&locals[i];
        if(b->native&&b->locks&&addr>=b->ptr&&in_range(addr-b->ptr,n,b->size))return b;
    }
    return 0;
}
static int local_exchange(U32 addr,U8 *buf,unsigned n,int write)
{
    struct local_block *b=local_region(addr,n);
    unsigned i,off;
    if(!b)return 0;
    off=(unsigned)(addr-b->ptr);
    if(write)for(i=0;i<n;++i)b->native[off+i]=buf[i];
    else for(i=0;i<n;++i)buf[i]=b->native[off+i];
    return 1;
}
static U32 local_allocate(U32 flags,U32 bytes)
{
    unsigned i;
    U8 __far *p;
    struct local_block *b;
    if(flags!=LMEM_MOVEABLE&&flags!=(LMEM_MOVEABLE|LMEM_ZEROINIT)) {
        local_last_error=ERROR_INVALID_PARAMETER;return 0;
    }
    if(!bytes||bytes>LOCAL_CAP||local_id>=LOCAL_IDS) {
        local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;
    }
    for(i=0;i<LOCAL_SLOTS;++i)if(!locals[i].native)break;
    if(i==LOCAL_SLOTS) {local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    p=(U8 __far *)fmemalloc((unsigned)bytes);
    if(!p){local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    /* Even uninitialized Win32 memory may legally contain zeros; never
       expose prior host allocation contents in the guest image. */
    fmemset(p,0,(unsigned)bytes);
    b=&locals[i];b->native=p;b->capacity=b->size=(unsigned)bytes;b->locks=0;
    ++local_id;++local_alloc_count;
    b->handle=LOCAL_HANDLE_BASE+local_id;b->ptr=LOCAL_PTR_BASE+((U32)local_id<<16);
    return b->handle;
}
static U32 local_lock(U32 handle)
{
    struct local_block *b=local_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return 0;}
    if(b->locks==255u){local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    ++b->locks;return b->ptr;
}
static U32 local_unlock(U32 handle)
{
    struct local_block *b=local_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return 0;}
    if(!b->locks){local_last_error=ERROR_NOT_LOCKED;return 0;}
    --b->locks;
    if(!b->locks)local_last_error=0;
    return b->locks!=0;
}
static U32 local_reallocate(U32 handle,U32 bytes,U32 flags)
{
    struct local_block *b=local_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return 0;}
    if(flags!=0&&flags!=LMEM_MOVEABLE&&flags!=LMEM_ZEROINIT&&flags!=(LMEM_MOVEABLE|LMEM_ZEROINIT)) {
        local_last_error=ERROR_INVALID_PARAMETER;return 0;
    }
    /* Supported in-place case: shrink or regrow only within capacity.
       A failed expansion must leave the original object intact. */
    if(!bytes||bytes>b->capacity) {local_last_error=ERROR_NOT_ENOUGH_MEMORY;return 0;}
    if(bytes>b->size)fmemset(b->native+b->size,0,(unsigned)bytes-b->size);
    b->size=(unsigned)bytes;
    return b->handle;
}
static int local_drop(struct local_block *b)
{
    if(fmemfree(b->native))return 0;
    ++local_freed_count;
    memset(b,0,sizeof *b);return 1;
}
static U32 local_free(U32 handle)
{
    struct local_block *b;
    if(!handle)return 0;
    b=local_handle(handle);
    if(!b){local_last_error=ERROR_INVALID_HANDLE;return handle;}
    /* LocalFree also frees valid locked objects. */
    if(!local_drop(b)){local_last_error=ERROR_INVALID_HANDLE;return handle;}
    return 0;
}
static void local_release_all(void)
{
    unsigned i;
    for(i=0;i<LOCAL_SLOTS;++i)if(locals[i].native&&!local_drop(&locals[i]))wide_cleanup_ok=0;
    if(local_alloc_count)
        printf("W32 LOCAL HEAP FREE: %u/%u allocations\n",local_freed_count,local_alloc_count);
}
