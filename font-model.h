/* Owned logical fonts: a bounded independent handle lifetime, no reused
   tokens, and only the two real resident raster profiles. */
#define FONT_SLOT_CAP 4u
#define FONT_TOKEN_BASE 0x64000000uL
#define FONT_TOKEN_LIMIT 65535uL
#define FONT_FACE_CAP 32u
struct font_slot { U32 handle; unsigned fixed; };
struct font_model { struct font_slot slots[FONT_SLOT_CAP]; U32 next; };
static unsigned font_fold(unsigned b){return b>='A'&&b<='Z'?b+('a'-'A'):b;}
static int font_name(const char *a,const char *b)
{
    unsigned i;
    for(i=0;i<FONT_FACE_CAP;++i){
        if(font_fold((unsigned char)a[i])!=font_fold((unsigned char)b[i]))return 0;
        if(!a[i])return 1;
    }
    return 0;
}
/* No synthetic styles, transforms, external face/path names or unknown
   character sets. Identity-height and natural-width matching comes after
   the actual physical profile has been measured. */
static int requested_font(const U32 *a,const char *face)
{
    unsigned pitch,family;
    int fixed=-1,preferred=-1;
    if(a[2]||a[3]||(a[4]&&a[4]!=400u)||a[5]||a[6]||a[7]||
       a[8]>1u||a[9]||a[10]||a[11]||a[12]>255u||(a[12]&12u))return -1;
    pitch=(unsigned)(a[12]&3u);family=(unsigned)(a[12]&0xf0u);
    if(pitch==3u||(family&&family!=0x20u&&family!=0x30u))return -1;
    if(pitch)preferred=pitch==1u?1:0;
    if(family){
        fixed=family==0x30u?1:0;
        if(preferred>=0&&preferred!=fixed)return -1;
        preferred=fixed;
    }
    if(!*face)return preferred>=0?preferred:0;
    if(font_name(face,"System"))fixed=0;
    else if(font_name(face,"SystemFixed")||font_name(face,"Fixedsys"))fixed=1;
    else return -1;
    if(preferred>=0&&preferred!=fixed)return -1;
    return fixed;
}
static int dimensions_match(const U32 *a,unsigned height,unsigned average)
{
    /* Existing raster TEXTMETRIC has no internal leading. Positive cell
       height and negative character height therefore have the same size. */
    return height&&average&&(!a[0]||a[0]==height||a[0]==(U32)(0uL-height))&&
           (!a[1]||a[1]==average);
}
static struct font_slot *font_find(struct font_model *m,U32 handle)
{
    unsigned i;
    if(!handle)return 0;
    for(i=0;i<FONT_SLOT_CAP;++i)if(m->slots[i].handle==handle)return &m->slots[i];
    return 0;
}
static int font_available(const struct font_model *m)
{
    unsigned i;
    if(m->next>=FONT_TOKEN_LIMIT)return 0;
    for(i=0;i<FONT_SLOT_CAP;++i)if(!m->slots[i].handle)return 1;
    return 0;
}
static U32 font_claim(struct font_model *m,unsigned fixed)
{
    unsigned i;
    if(fixed>1u||!font_available(m))return 0;
    for(i=0;i<FONT_SLOT_CAP&&m->slots[i].handle;++i){}
    m->slots[i].fixed=fixed;
    return m->slots[i].handle=FONT_TOKEN_BASE+ ++m->next;
}
static int font_drop(struct font_model *m,U32 handle)
{
    struct font_slot *slot=font_find(m,handle);
    if(!slot)return 0;
    slot->handle=0;slot->fixed=0;return 1;
}
