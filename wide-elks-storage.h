/* Native wide storage. Owned fmemalloc handles only; every
 * transfer is bounded to an allocation and to a validated guest region.
 * No guest address is ever cast to a host pointer or segment selector. */
static int wide_alloc(struct section *a)
{
    U32 left=a->size;
    a->first_chunk=wide_count;a->nchunks=0;
    while(left) {
        unsigned n=(unsigned)(left>WIDE_CHUNK?WIDE_CHUNK:left);
        U8 __far *p;
        if(wide_count>=WIDE_CHUNKS)return 0;
        p=(U8 __far *)fmemalloc(n);
        if(!p)return 0;
        wide_chunks[wide_count++]=p;
        ++a->nchunks;wide_total+=n;
        fmemset(p,0,n);
        left-=n;
    }
    return 1;
}
static struct section *wide_locate(U32 rva,unsigned n,U32 flags,int initial,U32 *rel)
{
    unsigned i;
    for(i=0;i<nsec;++i) {
        struct section *a=&sections[i];
        U32 limit=initial&&a->raw<a->size?a->raw:a->size;
        if(rva<a->rva||(a->flags&flags)!=flags)continue;
        *rel=rva-a->rva;
        if(in_range(*rel,n,limit))return a;
    }
    return 0;
}
static int wide_contains(U32 rva,unsigned n,U32 flags,int initial)
{
    U32 rel;
    return wide_locate(rva,n,flags,initial,&rel)!=0;
}
static int wide_exchange(struct section *a,U32 offset,U8 *buf,unsigned n,int write)
{
    unsigned i;
    if(!in_range(offset,n,a->size))return 0;
    while(n) {
        unsigned bank=(unsigned)(offset/ WIDE_CHUNK);
        unsigned in=(unsigned)(offset%WIDE_CHUNK);
        unsigned count=(unsigned)(WIDE_CHUNK-in);
        U8 __far *p;
        if(bank>=a->nchunks||a->first_chunk+bank>=wide_count)return 0;
        if(count>n)count=n;
        p=wide_chunks[a->first_chunk+bank]+in;
        /* IA16's documented far pointer type; no arithmetic between
           allocated selectors, and no raw physical segment addresses. */
        if(write)for(i=0;i<count;++i)p[i]=buf[i];
        else for(i=0;i<count;++i)buf[i]=p[i];
        buf+=count;offset+=count;n-=count;
    }
    return 1;
}
static int wide_image_read(U32 rva,U8 *buf,unsigned n,U32 flags,int initial)
{
    U32 rel;
    struct section *a=wide_locate(rva,n,flags,initial,&rel);
    return a&&wide_exchange(a,rel,buf,n,0);
}
static int wide_image_write(U32 rva,U8 *buf,unsigned n,U32 flags,int initial)
{
    U32 rel;
    struct section *a=wide_locate(rva,n,flags,initial,&rel);
    return a&&wide_exchange(a,rel,buf,n,1);
}
static U8 *wide_stack_bytes(U32 addr,unsigned n)
{
    if(addr>=STACK_BASE&&in_range(addr-STACK_BASE,n,STACK_SIZE))
        return stack+(unsigned)(addr-STACK_BASE);
    return 0;
}
static int wide_guest_read(U32 addr,U8 *buf,unsigned n)
{
    U8 *s=wide_stack_bytes(addr,n);
    if(s){memcpy(buf,s,n);return 1;}
#ifdef W32_WIDE_GUI
    if(addr>=LOCAL_PTR_BASE&&addr<LOCAL_HANDLE_BASE)return local_exchange(addr,buf,n,0);
    if(addr>=COMMAND_BASE&&in_range(addr-COMMAND_BASE,n,command_length)) {
        memcpy(buf,command_line+(unsigned)(addr-COMMAND_BASE),n);return 1;
    }
    if(addr>=CREATE_BASE&&in_range(addr-CREATE_BASE,n,sizeof create_struct)) {
        memcpy(buf,create_struct+(unsigned)(addr-CREATE_BASE),n);return 1;
    }
#endif
    return addr>=image&&wide_image_read(addr-image,buf,n,P_READ,0);
}
static int wide_guest_write(U32 addr,U8 *buf,unsigned n)
{
    U8 *s=wide_stack_bytes(addr,n);
    if(s){memcpy(s,buf,n);return 1;}
#ifdef W32_WIDE_GUI
    if(addr>=LOCAL_PTR_BASE&&addr<LOCAL_HANDLE_BASE)return local_exchange(addr,buf,n,1);
#endif
    return addr>=image&&wide_image_write(addr-image,buf,n,P_WRITE,0);
}
static int wide_name(U32 rva,const char *name,int fold)
{
    U8 b[32];
    unsigned n=(unsigned)strlen(name)+1,i;
    if(n>sizeof b||!wide_image_read(rva,b,n,P_READ,1))return 0;
    for(i=0;i<n;++i) {
        U8 c=b[i];
        if(fold&&c>='a'&&c<='z')c=(U8)(c-'a'+'A');
        if(c!=(U8)name[i])return 0;
    }
    return 1;
}
#ifdef W32_WIDE_GUI
/* No caller sees a PE pointer. Validate the complete API buffer before
 * a bounded local transfer, allowing one logical region across banks. */
static int wide_guest_contains(U32 addr,unsigned n,U32 flags)
{
    if(wide_stack_bytes(addr,n))return 1;
    if(addr>=LOCAL_PTR_BASE&&addr<LOCAL_HANDLE_BASE)return local_region(addr,n)!=0;
    if(flags==P_READ&&addr>=COMMAND_BASE&&in_range(addr-COMMAND_BASE,n,command_length))return 1;
    if(flags==P_READ&&addr>=CREATE_BASE&&in_range(addr-CREATE_BASE,n,sizeof create_struct))return 1;
    return addr>=image&&wide_contains(addr-image,n,flags,0);
}
static int wide_guest_writable(U32 addr,unsigned n)
{
    return wide_guest_contains(addr,n,P_WRITE);
}
static const char *link_import(U32 at,U32 size,U32 iat,U32 iatsize)
{
    U8 desc[20],lookup[4],slot[4],hint[2];
    U32 slots[API_COUNT]={0},name,ilt,ft,offset,addr;
    unsigned i,j,k,n=0,bytes=0;
    if(size<40||size>MAX_IMPORT_DIR||iatsize<8||iatsize>64u*4u||iatsize%4u)
        return "bad import directory size";
    if(!wide_contains(at,(unsigned)size,P_READ,1)||!wide_contains(iat,(unsigned)iatsize,P_READ,1))
        return "unmapped import directory";
    for(i=0;i<4&&20u*(i+1u)<=size;++i) {
        if(!wide_image_read(at+20u*i,desc,20,P_READ,1))return "unmapped import descriptor";
        for(j=0;j<20&&!desc[j];++j);
        if(j==20)break;
        if(i==3)return "too many import descriptors";
        ilt=r32(desc);ft=r32(desc+16);
        if(r32(desc+4)||r32(desc+8))return "bound imports not supported";
        if(ft<iat||(ft-iat)%4u)return "incompatible import address table";
        for(offset=0;offset<=API_COUNT*4u;offset+=4) {
            if(!in_range(ft-iat,offset+4,iatsize)||!in_range(ilt,offset+4,image_size))
                return "incompatible import address table";
            addr=ft+offset;
            if(!wide_image_read(ilt+offset,lookup,4,P_READ,1)||
               !wide_image_read(addr,slot,4,P_READ,1)||
               overlaps(ilt+offset,4,iat,iatsize)||overlaps(at,20u*(i+2u),addr,4))
                return "unmapped or overlapping import tables";
            name=r32(lookup);
            if(r32(slot)!=name)return "mismatched import tables";
            bytes+=4;
            if(!name)break;
            if(!wide_image_read(name,hint,2,P_READ,1))return "bad import name";
            for(k=0;k<API_COUNT;++k)
                if(wide_name(r32(desc+12),apis[k].dll,1)&&wide_name(name+2,apis[k].name,0))break;
            if(k==API_COUNT) {
                for(k=0;k<API_COUNT;++k)if(wide_name(r32(desc+12),apis[k].dll,1))break;
                return k==API_COUNT?"unsupported import DLL":"unsupported import symbol";
            }
            if(slots[k]||n==API_COUNT)return "duplicate or excess import";
            for(j=0;j<API_COUNT;++j)if(slots[j]==addr)return "duplicate import address";
            slots[k]=addr;apis[k].iat=image+addr;++n;
        }
        if(offset>API_COUNT*4u)return "missing thunk terminator";
    }
    if(!slots[API_EXIT]||bytes!=iatsize||20u*(i+1u)>size||overlaps(at,20u*(i+1u),iat,iatsize))
        return "required ExitProcess import or import terminator missing";
    for(k=0;k<API_COUNT;++k)if(slots[k]) {
        w32(slot,SERVICE_TOKEN+4u*k);
        if(!wide_image_write(slots[k],slot,4,P_READ,1))return "native-wide IAT write failed";
    }
    return 0;
}
#else
/* Deliberately small admission gate for the ordinary native-wide console
 * witness: exactly one KERNEL32 ExitProcess thunk. No GUI/heap claims. */
static const char *link_import(U32 at,U32 size,U32 iat,U32 iatsize)
{
    U8 desc[40],lookup[8],slot[8],hint[2];
    U32 ilt,ft,name;
    unsigned i;
    if(size<40||size>MAX_IMPORT_DIR||iatsize!=8||
       !wide_contains(at,(unsigned)size,P_READ,1)||
       !wide_image_read(at,desc,40,P_READ,1))
        return "native-wide requires one bounded import descriptor";
    for(i=20;i<40;++i)if(desc[i])return "native-wide supports one import DLL";
    ilt=r32(desc);ft=r32(desc+16);
    if(!ilt||r32(desc+4)||r32(desc+8)||ft!=iat||
       !wide_name(r32(desc+12),"KERNEL32.DLL",1)||
       overlaps(ilt,8,iat,8)||overlaps(at,40,iat,8)||
       !wide_image_read(ilt,lookup,8,P_READ,1)||
       !wide_image_read(iat,slot,8,P_READ,1)||
       memcmp(lookup,slot,8)||r32(lookup+4))
        return "native-wide console import tables invalid";
    name=r32(lookup);
    if(!name||!wide_image_read(name,hint,2,P_READ,1)||
       !wide_name(name+2,"ExitProcess",0))
        return "native-wide supports only ExitProcess";
    w32(slot,SERVICE_TOKEN);
    /* The loader alone initializes its validated IAT; guest writes still
       require P_WRITE exactly as in the narrow runner. */
    if(!wide_image_write(iat,slot,4,P_READ,1))return "native-wide IAT write failed";
    apis[API_EXIT].iat=image+iat;return 0;
}
#endif
