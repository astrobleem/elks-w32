/* Preferred-base metadata validation only. The interpreter already uses
 * the declared image base in its own virtual address space. It never
 * relocates native pointers, writes to these targets, or uses another base. */
#define RELOC_LIMIT 32768uL
static U32 reloc_rva,reloc_size;
static int reloc_read(U32 offset,U8 *p,unsigned n)
{
    return in_range(offset,n,reloc_size)&&wide_image_read(reloc_rva+offset,p,n,P_READ,1);
}
static int validate_preferred_relocations(void)
{
    U8 h[8],e[2];
    U32 offset=0,page,previous=0,block,i,target;
    unsigned type,raw;
    if(!reloc_size)return 1;
    if(!wide_contains(reloc_rva,(unsigned)reloc_size,P_READ,1)||
       wide_contains(reloc_rva,(unsigned)reloc_size,P_WRITE,1)||
       wide_contains(reloc_rva,(unsigned)reloc_size,P_EXEC,1))return 0;
    while(offset<reloc_size) {
        if(!reloc_read(offset,h,8))return 0;
        page=r32(h);block=r32(h+4);
        if((page&4095uL)||page>=image_size||(offset&&page<=previous)||
           block<8||block%4u||!in_range(offset,block,reloc_size))return 0;
        previous=page;
        for(i=8;i<block;i+=2) {
            if(!reloc_read(offset+i,e,2))return 0;
            raw=r16(e);type=raw>>12;
            if(!type)continue; /* ABSOLUTE (padding), no relocation */
            if(type!=3)return 0; /* only PE32 HIGHLOW */
            target=page+(raw&4095u);
            if(!in_range(target,4,image_size)||
               !wide_contains(target,4,P_READ,1))return 0;
        }
        offset+=block;
    }
    return offset==reloc_size;
}
