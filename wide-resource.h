/* Bounded read-only PE resource access. Numeric RT_STRING/type/name/lang
 * directory path; language profile is English-US then language-neutral.
 * No guest virtual address or unvalidated directory offset is a native
 * pointer. Format: Microsoft PE/COFF and RT_STRING documentation. */
#define RESOURCE_LIMIT 32768uL
#define RT_STRING 6u
#define RESOURCE_ENTRIES 128u
#define RESOURCE_STRING_MAX 255u
static int resource_read(U32 relative,U8 *out,unsigned n)
{
    return resource_size&&in_range(relative,n,resource_size)&&
        wide_image_read(resource_rva+relative,out,n,P_READ,1);
}
/* Return -1 malformed, 0 absent, 1 found. Named entries are not interpreted
 * by this numeric-ID profile. Every selected edge remains within the
 * read-only directory extent. */
static int resource_child(U32 dir,U32 id,int subdir,U32 *next)
{
    U8 h[16],e[8];
    unsigned named,ids,i,count;
    int found=0;
    if((dir&3uL)||!resource_read(dir,h,sizeof h))return -1;
    named=r16(h+12);ids=r16(h+14);
    if(named>RESOURCE_ENTRIES||ids>RESOURCE_ENTRIES-named)return -1;
    count=named+ids;
    if(!in_range(dir+16uL,(U32)count*8u,resource_size))return -1;
    for(i=0;i<count;++i) {
        U32 name,off;
        if(!resource_read(dir+16uL+8u*i,e,sizeof e))return -1;
        name=r32(e);off=r32(e+4);
        if(i<named) {if(!(name&0x80000000uL))return -1;continue;}
        if(name&0xffff0000uL)return -1;
        if(name!=id)continue;
        if(found||((off&0x80000000uL)!=0)!=subdir)return -1;
        *next=off&0x7fffffffuL;
        if((*next&3uL)||!in_range(*next,16,resource_size))return -1;
        found=1;
    }
    return found;
}
/* Numeric resource type/id, then actual English-US or neutral language. */
static int resource_data(U32 kind,U32 id,U32 *at,U32 *bytes)
{
    U32 type,item,desc,rva;
    U8 meta[16];
    int k;
    if(!resource_size||id>65535uL)return 0;
    k=resource_child(0,kind,1,&type);if(k!=1)return k;
    k=resource_child(type,id,1,&item);if(k!=1)return k;
    k=resource_child(item,0x409u,0,&desc);
    if(!k)k=resource_child(item,0,0,&desc);
    if(k!=1)return k;
    if(!resource_read(desc,meta,sizeof meta)||r32(meta+12))return -1;
    rva=r32(meta);*bytes=r32(meta+4);
    if(rva<resource_rva||!*bytes||!in_range(rva-resource_rva,*bytes,resource_size))return -1;
    *at=rva-resource_rva;return 1;
}
/* Returns present even for a length-zero slot in an existing string
 * bundle; absent block/type/language is distinct from invalid encoding.
 * The caller's ANSI capacity includes the terminator. This profile accepts
 * only ASCII code units (including controls); no silent Unicode conversion. */
static int resource_string(U32 id,U32 capacity,U8 *out,unsigned *copied)
{
    U32 at=0,bytes=0,pos=0,selected=0,span;
    U8 tiny[2];
    unsigned i,want=(unsigned)(id&15u),length=0,n;
    int k;
    if(id>65535uL)return 0;
    k=resource_data(RT_STRING,(id>>4)+1u,&at,&bytes);if(k!=1)return k;
    for(i=0;i<16;++i) {
        if(!in_range(pos,2,bytes)||!resource_read(at+pos,tiny,2))return -1;
        n=r16(tiny);pos+=2;span=2uL*n;
        if(!in_range(pos,span,bytes))return -1;
        if(i==want){selected=pos;length=n;}
        pos+=span;
    }
    if(pos!=bytes||length>RESOURCE_STRING_MAX)return -1;
    n=length;
    if(n>=capacity)n=(unsigned)(capacity-1u);
    for(i=0;i<length;++i) {
        if(!resource_read(at+selected+2u*i,tiny,2)||tiny[1]||tiny[0]>127u)return -1;
        if(i<n)out[i]=tiny[0];
    }
    out[n]=0;*copied=n;return 1;
}
