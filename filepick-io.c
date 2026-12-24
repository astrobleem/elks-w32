/* Bounded OPENFILENAMEA copy-in/out with one exact guest capability.
 * The native modal widget returns only a selection decision, never a path. */
#include <stdint.h>
#include <string.h>
#include "filepick-io.h"
#include "file-io.h"
#include "find-io.h"
#include "text-api.h"
typedef uint8_t U8;
typedef uint32_t U32;
#define PICK_FILE_CAP 260u
#define PICK_FILTER_CAP 256u
#define PICK_STRUCT_OLD 76u
#define PICK_STRUCT_NEW 88u
#define PICK_INVALIDNAME 0x3002UL
#define PICK_SMALL 0x3003UL
#define OFN_READONLY 1UL
#define OFN_OVERWRITEPROMPT 2UL
#define OFN_HIDEREADONLY 4UL
#define OFN_NOCHANGEDIR 8UL
#define OFN_EXTENSIONDIFFERENT 0x400UL
#define OFN_PATHMUSTEXIST 0x800UL
#define OFN_FILEMUSTEXIST 0x1000UL
#define OFN_CREATEPROMPT 0x2000UL
#define OFN_NOREADONLYRETURN 0x8000UL
#define OFN_NOTESTFILECREATE 0x10000UL
#define OFN_NONETWORKBUTTON 0x20000UL
#define OFN_NOLONGNAMES 0x40000UL
#define OFN_EXPLORER 0x80000UL
#define OFN_NODEREFERENCELINKS 0x100000UL
#define OFN_SUPPORTED (OFN_READONLY|OFN_OVERWRITEPROMPT|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_EXTENSIONDIFFERENT|OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST|OFN_CREATEPROMPT|OFN_NOREADONLYRETURN|OFN_NOTESTFILECREATE|OFN_NONETWORKBUTTON|OFN_NOLONGNAMES|OFN_EXPLORER|OFN_NODEREFERENCELINKS)
static U32 rd32(const U8 *p){return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);}
static void wr32(U8 *p,U32 n){unsigned i;for(i=0;i<4u;++i,n>>=8)p[i]=(U8)n;}
static unsigned fold(unsigned ch){return ch>='a'&&ch<='z'?ch-('a'-'A'):ch;}
int w32_filepick_equal(const char *a,const char *b)
{
    unsigned n=0;
    while(n<W32_PICK_INITIAL&&fold((unsigned char)a[n])==fold((unsigned char)b[n])){
        if(!a[n])return 1;
        ++n;
    }
    return 0;
}
int w32_filepick_matches(const struct w32_file_pick *pick,const char *text)
{
    char full[W32_PICK_NAME];
    unsigned n=(unsigned)strlen(text),e=(unsigned)strlen(pick->extension);
    if(w32_filepick_equal(pick->name,text))return 1;
    if(!n||!e||n+e+2u>sizeof full||strchr(text,'.'))return 0;
    memcpy(full,text,n);full[n++]='.';memcpy(full+n,pick->extension,e+1u);
    return w32_filepick_equal(pick->name,full);
}
static int read_ascii(U32 addr,unsigned limit,char *out,unsigned cap)
{
    unsigned i;
    if(!addr||!limit||!cap)return 0;
    for(i=0;i<limit&&i<cap;++i){
        U8 c;
        if(!w32_guest_span(addr,i+1u,0)||!w32_guest_read(addr+i,&c,1))return 0;
        out[i]=(char)c;
        if(!c)return 1;
        if(c<32u||c>126u)return 0;
    }
    return 0;
}
/* Bounded DOS-style filename pattern. No directories or namespace syntax. */
static int pattern_ok(const char *p,unsigned n)
{
    unsigned i;
    if(!n)return 0;
    for(i=0;i<n;++i){
        unsigned c=fold((unsigned char)p[i]);
        if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='*'||c=='?'||c=='.'||c=='_'||c=='-'||c=='$'||c=='~'))return 0;
    }
    return 1;
}
static int pattern_match(const char *p,unsigned n,const char *s)
{
    unsigned a=0,b=0,star=0xffffu,retry=0,len=(unsigned)strlen(s);
    if(n==3&&p[0]=='*'&&p[1]=='.'&&p[2]=='*')return 1;
    while(b<len){
        if(a<n&&(p[a]=='?'||fold((unsigned char)p[a])==fold((unsigned char)s[b]))){++a;++b;}
        else if(a<n&&p[a]=='*'){star=a++;retry=b;}
        else if(star!=0xffffu){a=star+1u;b=++retry;}
        else return 0;
    }
    while(a<n&&p[a]=='*')++a;
    return a==n;
}
static int filter_pair(const char *pattern,unsigned n,const char *name,int *matches)
{
    unsigned first=0,i;
    int yes=0;
    for(i=0;i<=n;++i)if(i==n||pattern[i]==';'){
        if(!pattern_ok(pattern+first,i-first))return 0;
        if(pattern_match(pattern+first,i-first,name))yes=1;
        first=i+1u;
    }
    *matches=yes;return 1;
}
static int filter_select(U32 addr,U32 requested,struct w32_file_pick *pick,U32 *selected)
{
    char item[PICK_FILTER_CAP];
    unsigned pos=0,n,index=0,got=0,desc_len=0;
    int matches;
    if(!addr){strcpy(pick->filter,"Authorized file");pick->matching=1;*selected=requested;return 1;}
    if(!requested)requested=1;
    if(requested>8u)return 0;
    for(;;){
        if(pos>=PICK_FILTER_CAP||addr>0xffffffffUL-pos||!read_ascii(addr+pos,PICK_FILTER_CAP-pos,item,sizeof item))return 0;
        n=(unsigned)strlen(item);pos+=n+1u;
        if(!n){if(!got)return 0;*selected=requested;return 1;}
        if(++index>8u)return 0;
        if(index==requested){
            desc_len=n;if(desc_len>=sizeof pick->filter)desc_len=sizeof pick->filter-1u;
            memcpy(pick->filter,item,desc_len);pick->filter[desc_len]=0;
        }
        if(pos>=PICK_FILTER_CAP||addr>0xffffffffUL-pos||!read_ascii(addr+pos,PICK_FILTER_CAP-pos,item,sizeof item))return 0;
        n=(unsigned)strlen(item);pos+=n+1u;
        if(!filter_pair(item,n,pick->name,&matches))return 0;
        if(index==requested){pick->matching=matches!=0;got=1;}
    }
}
static int span(U32 addr,U32 n,U32 structure,unsigned size)
{
    return addr&&n&&n<=PICK_FILE_CAP&&!w32_guest_overlaps(addr,n,structure,size)&&
           w32_guest_span(addr,(unsigned)n,0)&&w32_guest_span(addr,(unsigned)n,1);
}
const char *w32_filepick_api(unsigned save,U32 address,U32 owner,U32 *result)
{
    U8 b[PICK_STRUCT_NEW],out[8];
    U32 size,flags,filename,filecap,titleptr,titlecap,index,initialdir,title,extension;
    struct w32_file_pick pick;
    char current[W32_PICK_NAME],dir[2];
    unsigned n,ext=0,i;
    int choice;
    *result=0;w32_find_error_set(0);
    if(!address||!w32_guest_span(address,4,0)||!w32_guest_read(address,b,4)){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    size=rd32(b);
    if(size!=PICK_STRUCT_OLD&&size!=PICK_STRUCT_NEW){w32_find_error_set(W32_FIND_STRUCTSIZE);return 0;}
    if(!w32_guest_span(address,(unsigned)size,1)||!w32_guest_read(address,b,(unsigned)size)){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    flags=rd32(b+52);filename=rd32(b+28);filecap=rd32(b+32);
    titleptr=rd32(b+36);titlecap=rd32(b+40);initialdir=rd32(b+44);title=rd32(b+48);extension=rd32(b+60);
    if(!owner||rd32(b+4)!=owner||rd32(b+16)||rd32(b+20)||(flags&~OFN_SUPPORTED)||
       (save&&(flags&OFN_READONLY))||(!save&&(flags&OFN_NOREADONLYRETURN))||
       (size==PICK_STRUCT_NEW&&(rd32(b+76)||rd32(b+80)||rd32(b+84)))){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    if(!span(filename,filecap,address,(unsigned)size)||
       (titleptr&&(!span(titleptr,titlecap,address,(unsigned)size)||
        w32_guest_overlaps(filename,filecap,titleptr,titlecap)))){
        w32_find_error_set(PICK_SMALL);return 0;
    }
    memset(&pick,0,sizeof pick);pick.save=save!=0;
    if(!w32_file_dialog_name(save,pick.name,sizeof pick.name)){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    if(!read_ascii(filename,(unsigned)filecap,pick.initial,sizeof pick.initial)||
       (initialdir&&(!read_ascii(initialdir,sizeof dir,dir,sizeof dir)||(dir[0]&&strcmp(dir,"."))))){
        w32_find_error_set(PICK_INVALIDNAME);return 0;
    }
    if(title){
        if(!read_ascii(title,sizeof pick.title,pick.title,sizeof pick.title)){w32_find_error_set(W32_FIND_INITIALIZATION);return 0;}
    }
    if(!pick.title[0])strcpy(pick.title,save?"Save As":"Open");
    if(extension){
        if(!read_ascii(extension,sizeof pick.extension,pick.extension,sizeof pick.extension)){w32_find_error_set(PICK_INVALIDNAME);return 0;}
        for(i=0;pick.extension[i];++i){
            unsigned c=fold((unsigned char)pick.extension[i]);
            if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9'))){w32_find_error_set(PICK_INVALIDNAME);return 0;}
        }
    }
    if(!filter_select(rd32(b+12),rd32(b+24),&pick,&index)){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    choice=w32_dialog_file_pick(&pick);
    if(choice<=0){if(choice<0)w32_find_error_set(W32_FIND_INITIALIZATION);return 0;}
    /* Confirm the exact same delegated capability after the modal choice. */
    if(!w32_file_dialog_name(save,current,sizeof current)||!w32_filepick_equal(current,pick.name)){
        w32_find_error_set(W32_FIND_INITIALIZATION);return 0;
    }
    n=(unsigned)strlen(pick.name);
    if(filecap<n+1u||(titleptr&&titlecap<n+1u)){
        if(filecap<n+1u&&filecap>=2u){out[0]=(U8)(n+1u);out[1]=0;if(!w32_guest_write(filename,out,2))return "invalid OPENFILENAME size output";}
        w32_find_error_set(PICK_SMALL);return 0;
    }
    for(i=0;i<n;++i)if(pick.name[i]=='.')ext=i+1u;
    flags&=~OFN_EXTENSIONDIFFERENT;
    if(pick.extension[0]&&(!ext||!w32_filepick_equal(pick.name+ext,pick.extension)))flags|=OFN_EXTENSIONDIFFERENT;
    if(!w32_guest_write(filename,(U8*)pick.name,n+1u)||
       (titleptr&&!w32_guest_write(titleptr,(U8*)pick.name,n+1u)))return "invalid OPENFILENAME name output";
    wr32(out,index);if(!w32_guest_write(address+24u,out,4))return "invalid OPENFILENAME filter output";
    wr32(out,flags);wr32(out+4,(U32)ext<<16); /* zero nFileOffset for exact bare capability */
    if(!w32_guest_write(address+52u,out,8))return "invalid OPENFILENAME result output";
    *result=1;return 0;
}
