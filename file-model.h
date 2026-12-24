/* Tiny delegated file capability models. No guest-controlled native path
   or descriptor; names are bare, strict ASCII 8.3 (case-insensitive match). */
#define FILE_NAME_CAP 13u
#define FILE_SLOT_CAP 4u
#define FILE_READ_CAP 512u
#define FILE_SIZE_CAP 32768uL
#define FILE_TOKEN_BASE 0x61000000uL
#define FILE_TOKEN_LIMIT 65535uL
struct file_slot { U32 handle,pos; unsigned exclusive; };
struct file_model { struct file_slot slots[FILE_SLOT_CAP]; U32 size,next; };
static unsigned file_fold(unsigned ch)
{
    return ch>='a'&&ch<='z'?ch-('a'-'A'):ch;
}
static int file_name_valid(const char *s)
{
    unsigned base=0,ext=0,c,dot=0,i;
    char stem[9];
    if(!s)return 0;
    for(i=0;i<FILE_NAME_CAP&&s[i];++i){
        c=file_fold((unsigned char)s[i]);
        if(c=='.'){
            if(dot||!base)return 0;
            dot=1;continue;
        }
        if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return 0;
        if(!dot){if(base==8u)return 0;stem[base++]=(char)c;}
        else if(++ext>3u)return 0;
    }
    if(i==FILE_NAME_CAP||!base||(dot&&!ext))return 0;
    stem[base]=0;
    /* DOS reserved device names, even when written with extensions. */
    if(!strcmp(stem,"CON")||!strcmp(stem,"PRN")||!strcmp(stem,"AUX")||
       !strcmp(stem,"NUL"))return 0;
    if(base==4u&&stem[3]>='1'&&stem[3]<='9'&&
       ((!memcmp(stem,"COM",3))||(!memcmp(stem,"LPT",3))))return 0;
    return 1;
}
static int file_name_equal(const char *a,const char *b)
{
    unsigned i;
    for(i=0;i<FILE_NAME_CAP;++i){
        if(file_fold((unsigned char)a[i])!=file_fold((unsigned char)b[i]))return 0;
        if(!a[i])return 1;
    }
    return 0;
}
static struct file_slot *file_slot_find(struct file_model *m,U32 handle)
{
    unsigned i;
    if(!handle)return 0;
    for(i=0;i<FILE_SLOT_CAP;++i)if(m->slots[i].handle==handle)return &m->slots[i];
    return 0;
}
/* Only process-owned handles participate in this local share policy.
   No native global locks or access beyond the existing delegated file. */
static int file_share_ok(const struct file_model *m,unsigned exclusive)
{
    unsigned i;
    for(i=0;i<FILE_SLOT_CAP;++i)
        if(m->slots[i].handle&&(exclusive||m->slots[i].exclusive))return 0;
    return 1;
}
static U32 file_slot_open_mode(struct file_model *m,unsigned exclusive)
{
    unsigned i;
    if(!file_share_ok(m,exclusive))return 0;
    for(i=0;i<FILE_SLOT_CAP;++i)if(!m->slots[i].handle)break;
    if(i==FILE_SLOT_CAP||m->next>=FILE_TOKEN_LIMIT)return 0;
    m->slots[i].handle=FILE_TOKEN_BASE+ ++m->next;
    m->slots[i].pos=0;m->slots[i].exclusive=exclusive!=0;
    return m->slots[i].handle;
}
static void file_slot_close(struct file_slot *slot)
{
    slot->handle=slot->pos=0;slot->exclusive=0;
}
static int file_slot_seek(struct file_model *m,struct file_slot *slot,U32 offset,U32 origin,U32 *result)
{
    U32 base,mag;
    if(origin>2u)return 0;
    base=origin==0u?0u:origin==1u?slot->pos:m->size;
    if(base>m->size)return 0;
    if(offset&0x80000000uL){
        mag=0uL-offset;
        if(mag>base)return 0;
        base-=mag;
    }else{
        if(offset>m->size-base)return 0;
        base+=offset;
    }
    slot->pos=base;*result=base;return 1;
}

#define FILE_MODERN_READ 1u
#define FILE_MODERN_APPEND 2u
static unsigned file_modern_mode(const U32 *a,U32 *error)
{
    if(a[2]>1u||a[3]||a[4]!=3u||(a[5]&&a[5]!=0x80u)||a[6]){
        *error=87u;return 0;
    }
    if(a[1]==0x80000000uL)return FILE_MODERN_READ; /* GENERIC_READ */
    if(a[1]==4u)return FILE_MODERN_APPEND; /* FILE_APPEND_DATA only */
    *error=5u;return 0;
}

/* Separate one-use append-only output handle. Never recycled or positioned
   before the already verified output end. */
#define FILE_OUTPUT_HANDLE 0x62000001uL
struct output_model { U32 size; unsigned claimed,active,failed; };
static U32 output_claim(struct output_model *m)
{
    if(m->claimed||m->active||m->failed||m->size)return 0;
    m->claimed=m->active=1;return FILE_OUTPUT_HANDLE;
}
static int output_accepts(const struct output_model *m,U32 n)
{
    return m->active&&!m->failed&&n&&n<=FILE_READ_CAP&&
           m->size<=FILE_SIZE_CAP&&n<=FILE_SIZE_CAP-m->size;
}
static int output_commit(struct output_model *m,U32 requested,U32 actual)
{
    if(!output_accepts(m,requested)||!actual||actual>requested)return 0;
    m->size+=actual;return 1;
}
static int output_query(const struct output_model *m,U32 offset,U32 origin,U32 *result)
{
    if(!m->active||m->failed||origin>2u||
       (origin==0u?offset!=m->size:offset!=0u))return 0;
    *result=m->size;return 1;
}
static void output_close(struct output_model *m)
{
    m->active=0;
}


/* One exact-name metadata search is independent of the four HFILE slots.
   A different token is issued for each lifetime. No enumeration state. */
#define FILE_FIND_BASE 0x63000000uL
#define FIND_DATA_SIZE 320u
struct find_model { U32 handle,next; };
static int find_available(const struct find_model *m)
{
    return !m->handle&&m->next<FILE_TOKEN_LIMIT;
}
static U32 find_claim(struct find_model *m)
{
    if(!find_available(m))return 0;
    return m->handle=FILE_FIND_BASE+ ++m->next;
}
static int find_close(struct find_model *m,U32 handle)
{
    if(!handle||m->handle!=handle)return 0;
    m->handle=0;return 1;
}
static void find_put32(unsigned char *p,U32 n)
{
    unsigned i;
    for(i=0;i<4u;++i){p[i]=(unsigned char)n;n>>=8;}
}
/* Convert unsigned ELKS Unix seconds to UTC FILETIME, using only bounded
   32-bit limbs. The fixed base represents 1970-01-01 since 1601-01-01. */
static void find_filetime(unsigned char *p,U32 seconds)
{
    U32 lo=0xd53e8000uL,hi=0x019db1deuL,m=10000000uL;
    U32 plo=seconds,phi=0,old;
    while(m){
        if(m&1u){old=lo;lo+=plo;hi+=phi+(lo<old);}
        phi=(phi<<1)|(plo>>31);plo<<=1;m>>=1;
    }
    find_put32(p,lo);find_put32(p+4,hi);
}
/* Minix v1 doesn't separately persist birth and access times. Leave those
   fields zero; don't substitute inode change time or fabricated timestamps.
   The actual persisted modification time is converted even if epoch zero. */
static void find_data(unsigned char *p,const char *name,U32 size,U32 mtime,int writable)
{
    memset(p,0,FIND_DATA_SIZE);
    find_put32(p,writable?0x80uL:1uL);
    find_filetime(p+20,mtime);
    find_put32(p+32,size);
    memcpy(p+44,name,strlen(name)+1u);
}
