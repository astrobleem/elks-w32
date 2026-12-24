/* Three-level RT_ACCELERATOR resource lookup and ordinary in-process
 * accelerator matching. No host shortcuts, processes, or menu execution. */
#define RT_ACCELERATOR 9u
#define ACCEL_TABLES 2u
#define ACCEL_ENTRIES 32u
#define ACCEL_BASE 0x500uL
#define F_VIRTKEY 1u
#define F_NOINVERT 2u
#define F_SHIFT 4u
#define F_CONTROL 8u
#define F_ALT 16u
#define F_END 128u
#define F_MODS (F_SHIFT|F_CONTROL|F_ALT)
static struct accel_table {
    U32 id;
    unsigned count;
    struct accel_entry { unsigned flags,key,command; } entries[ACCEL_ENTRIES];
} accel_tables[ACCEL_TABLES];
#ifndef W32_ACCEL_MATCH_TEST
static int load_accel(U32 id,U32 *result)
{
    U32 at=0,bytes=0;
    U8 b[8];
    unsigned i,j,count,flags,key,cmd;
    int k;
    *result=0;
    if(!id||id>65535uL)return 0;
    for(i=0;i<ACCEL_TABLES;++i)
        if(accel_tables[i].count&&accel_tables[i].id==id) {
            *result=ACCEL_BASE+i;return 1;
        }
    for(i=0;i<ACCEL_TABLES;++i)if(!accel_tables[i].count)break;
    if(i==ACCEL_TABLES)return 0;
    k=resource_data(RT_ACCELERATOR,id,&at,&bytes);if(k!=1)return k;
    if(!bytes||bytes%8uL||bytes>ACCEL_ENTRIES*8uL)return -1;
    count=(unsigned)(bytes/8uL);
    for(j=0;j<count;++j) {
        if(!resource_read(at+8u*j,b,8))return -1;
        flags=r16(b);key=r16(b+2);cmd=r16(b+4);
        if((flags&~(F_VIRTKEY|F_NOINVERT|F_MODS|F_END))||
           ((flags&F_END)!=0)!=(j+1u==count)||!key||key>255u||
           !cmd||cmd>=0xf000u||r16(b+6))return -1;
        if(!(flags&F_VIRTKEY)&&(key>127u||(flags&(F_SHIFT|F_CONTROL))))return -1;
        accel_tables[i].entries[j].flags=flags;
        accel_tables[i].entries[j].key=key;accel_tables[i].entries[j].command=cmd;
    }
    accel_tables[i].id=id;accel_tables[i].count=count;
    *result=ACCEL_BASE+i;return 1;
}
static struct accel_table *accel_handle(U32 h)
{
    unsigned i;
    if(h<ACCEL_BASE||h>=ACCEL_BASE+ACCEL_TABLES)return 0;
    i=(unsigned)(h-ACCEL_BASE);
    return accel_tables[i].count?&accel_tables[i]:0;
}
#endif
static unsigned accel_match(struct accel_table *t,unsigned key,unsigned character,unsigned mods)
{
    unsigned i;
    if(mods&~F_MODS)return 0; /* Unsupported reported modifier (e.g. Meta). */
    for(i=0;i<t->count;++i) {
        const struct accel_entry *e=&t->entries[i];
        if(e->flags&F_VIRTKEY) {
            if(key!=e->key||(e->flags&F_MODS)!=mods)continue;
        } else {
            /* Exact ANSI character from the server already reflects Shift;
               do not invent Ctrl or Alt state from character values. */
            if(character!=e->key||(mods&F_CONTROL)||((e->flags&F_ALT)!=(mods&F_ALT)))continue;
        }
        return e->command;
    }
    return 0;
}
