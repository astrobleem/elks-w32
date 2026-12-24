/* Two-phase, known-name PE32 import resolution, including the original
 * timestamp/forwarder-chain binding format. A bound IAT value is never
 * interpreted as an address, only discarded in favor of a checked abstract
 * service token. No DLLs are opened and no native code is called. */
#define LINK_DLL_LIMIT 8u
#define LINK_THUNK_LIMIT 160u
static struct import_table {
    U32 ilt,iat,span,dll;
    unsigned dll_bytes,bound;
} import_tables[LINK_DLL_LIMIT];
static struct import_ref {
    U32 slot,name;
} import_refs[API_COUNT];
static int data_table(U32 rva,U32 size)
{
    return size<=MAX_IMPORT_DIR&&wide_contains(rva,(unsigned)size,P_READ,1)&&
           !wide_contains(rva,(unsigned)size,P_EXEC,1);
}
static const char *link_import(U32 at,U32 size,U32 iat,U32 iatsize)
{
    U8 desc[20],lookup[4],slot[4],hint[2];
    U32 name,offset,addr,stamp,chain,descspan,old;
    unsigned nt,i,j,k,total=0,bytes=0,terminated=0;
    struct import_table *t,*other;
    if(size<40||size>MAX_IMPORT_DIR||(!iat)!=(!iatsize)||
       (iat&&((iat&3uL)||iatsize<8||iatsize>LINK_THUNK_LIMIT*4u||iatsize%4u)))
        return "bad import directory size";
    if(!data_table(at,size)||(iat&&!data_table(iat,iatsize)))
        return "unmapped import directory";
    /* Phase one: inspect descriptors, then every ILT/IAT span. Old images
       without an IAT directory are admitted only via these checked spans. */
    for(nt=0;nt<=LINK_DLL_LIMIT&&20u*(nt+1u)<=size;++nt) {
        if(!wide_image_read(at+20u*nt,desc,20,P_READ,1))return "unmapped import descriptor";
        for(j=0;j<20&&!desc[j];++j);
        if(j==20){terminated=1;break;}
        if(nt==LINK_DLL_LIMIT)return "too many import descriptors";
        t=&import_tables[nt];
        t->ilt=r32(desc);t->iat=r32(desc+16);t->dll=r32(desc+12);
        stamp=r32(desc+4);chain=r32(desc+8);
        if(!t->ilt||!t->iat||(t->ilt&3uL)||(t->iat&3uL)||!t->dll)
            return "invalid import descriptor tables";
        if(stamp) {
            /* Original binding: timestamp of referenced DLL, no forwarders.
               New-style bound directory/forwarder chains remain unsupported. */
            if(stamp==0xffffffffuL||chain!=0xffffffffuL)
                return "unsupported bound import metadata";
            t->bound=1;
        } else if(chain)return "unsupported unbound forwarder chain";
    }
    if(!terminated||!nt)return "required import descriptor terminator missing";
    descspan=20u*(nt+1u);
    for(i=0;i<nt;++i) {
        t=&import_tables[i];
        for(offset=0;offset<LINK_THUNK_LIMIT*4u;offset+=4) {
            if(total==LINK_THUNK_LIMIT||
               !in_range(t->ilt,offset+4,image_size)||
               !in_range(t->iat,offset+4,image_size))
                return "import thunk limit or range exceeded";
            addr=t->iat+offset;
            if(!wide_image_read(t->ilt+offset,lookup,4,P_READ,1)||
               !wide_image_read(addr,slot,4,P_READ,1))
                return "unmapped import thunk";
            name=r32(lookup);old=r32(slot);
            ++total;bytes+=4;
            if(!name) {
                if(old||!offset)return "invalid or empty import thunk terminator";
                t->span=offset+4;break;
            }
            if(t->bound?!old:old!=name)return "mismatched import tables";
            if((name&0x80000000uL)||!wide_image_read(name,hint,2,P_READ,1))
                return "unsupported ordinal or invalid import name";
            for(k=0;k<API_COUNT;++k)
                if(wide_name(t->dll,apis[k].dll,1)&&wide_name(name+2,apis[k].name,0))break;
            if(k==API_COUNT) {
                for(k=0;k<API_COUNT;++k)if(wide_name(t->dll,apis[k].dll,1))break;
                return k==API_COUNT?"unsupported import DLL":"unsupported import symbol";
            }
            if(import_refs[k].slot)return "duplicate import symbol";
            import_refs[k].slot=addr;import_refs[k].name=name;
            t->dll_bytes=(unsigned)strlen(apis[k].dll)+1u;
        }
        if(!t->span)return "missing import thunk terminator";
        if(!data_table(t->ilt,t->span)||!data_table(t->iat,t->span)||
           overlaps(t->ilt,t->span,t->iat,t->span)||
           overlaps(at,descspan,t->ilt,t->span)||overlaps(at,descspan,t->iat,t->span)||
           overlaps(resource_rva,resource_size,t->iat,t->span)||
           overlaps(reloc_rva,reloc_size,t->iat,t->span))
            return "unmapped or overlapping import tables";
        if(iat&&(t->iat<iat||!in_range(t->iat-iat,t->span,iatsize)))
            return "incompatible import address table";
    }
    if(!import_refs[API_EXIT].slot||(iat&&bytes!=iatsize))
        return "required ExitProcess import or IAT extent missing";
    /* Phase two: cross-check every full table extent and all resolved
       metadata. Do not initialize a single slot until everything agrees. */
    for(i=0;i<nt;++i) {
        t=&import_tables[i];
        for(j=0;j<nt;++j) {
            other=&import_tables[j];
            if(i!=j&&(overlaps(t->ilt,t->span,other->ilt,other->span)||
               overlaps(t->ilt,t->span,other->iat,other->span)||
               overlaps(t->iat,t->span,other->ilt,other->span)||
               overlaps(t->iat,t->span,other->iat,other->span)))
                return "overlapping import table extents";
            if(overlaps(t->iat,t->span,other->dll,other->dll_bytes))
                return "IAT overlaps DLL name";
        }
        for(k=0;k<API_COUNT;++k)if(import_refs[k].slot&&
           overlaps(t->iat,t->span,import_refs[k].name,(unsigned)strlen(apis[k].name)+3u))
            return "IAT overlaps import name";
    }
    for(k=0;k<API_COUNT;++k)if(import_refs[k].slot) {
        w32(slot,SERVICE_TOKEN+4u*k);
        if(!wide_image_write(import_refs[k].slot,slot,4,P_READ,1))
            return "native-wide IAT write failed";
        apis[k].iat=image+import_refs[k].slot;
    }
    return 0;
}
