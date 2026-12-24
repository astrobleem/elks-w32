/* Native ELKS-only delegated file capability implementation, separate
   from the interpreted CPU core to fit ordinary segmented code banks. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include "file-io.h"
#include "file-check.h"
typedef uint8_t U8;
typedef uint32_t U32;
#include "file-model.h"
#include "profile-model.h"
#define FILE_DIR W32_FILE_DIR
#define FILE_FD 3
#define OUTPUT_FD 4
#define PROFILE_FD 5
static struct file_model file_state;
static struct find_model find_state;
static char file_authorized[FILE_NAME_CAP];
static struct stat file_stat;
static int file_ready;
static unsigned file_error=5u;
static struct output_model output_state;
static char output_authorized[FILE_NAME_CAP];
static struct stat output_stat;
static int output_ready,output_print;
static unsigned output_error=5u;
/* An explicitly named process-only temporary document. It is never a
 * pathname or native descriptor and cannot replace either delegation. */
#define SCRATCH_CAP 2048u
#define SCRATCH_BASE 0x68000000uL
static char scratch_name[FILE_NAME_CAP];
static U8 *scratch_data;
static U32 scratch_handle;
static unsigned scratch_serial,scratch_size,scratch_pos,scratch_mode;
static unsigned char profile_source[PROFILE_CAP];
static struct profile_model profile_state;
/* Zero is the deliberately absent/empty profile. A bad explicit
 * delegation is an error, never treated as a successful missing key. */
static U32 profile_error;
/* Validate the same private directory, same-device owned regular entry
 * for every delegated capability. Distinguish a missing name from every
 * other metadata refusal, preserving the callers' original error paths. */
static __attribute__((noinline)) int checked_entry(const char *name,struct stat *entry)
{
    char path[sizeof FILE_DIR+FILE_NAME_CAP+1u];
    struct stat dir;
    if(!w32_file_directory(&dir))return 0;
    strcpy(path,FILE_DIR "/");strcat(path,name);
    if(lstat(path,entry)<0)return errno==ENOENT?-1:0;
    return w32_file_regular(entry)&&entry->st_dev==dir.st_dev;
}
static __attribute__((noinline)) int exact_read(int fd,U8 *buf,unsigned n)
{
    unsigned done=0;
    int got;
    while(done<n){
        got=read(fd,buf+done,n-done);
        if(got<=0||(unsigned)got>n-done)return 0;
        done+=(unsigned)got;
    }
    return 1;
}
/* The operator may supply only read-only descriptor 5 for this fixed
 * guest-system profile. The interpreter never opens a profile pathname. */
static void profile_prepare(int enabled)
{
    const char *opt=getenv("W32PROFILE");
    struct stat entry,fd,after;
    unsigned n=0;
    int found,accepted=0;
    if(!opt||!*opt)return;
    profile_error=5u;
    /* A designated descriptor is never inherited by Nano-X. */
    if(fcntl(PROFILE_FD,F_SETFD,FD_CLOEXEC)<0){close(PROFILE_FD);return;}
    if(!enabled)goto done;
    if(strcmp(opt,"WIN.INI")){profile_error=123u;goto done;}
    found=checked_entry("WIN.INI",&entry);
    if(found<=0){if(found<0)profile_error=2u;goto done;}
    if((U32)entry.st_size>PROFILE_CAP){profile_error=223u;goto done;}
    if(!w32_read_descriptor(PROFILE_FD,&entry,&fd))goto done;
    n=(unsigned)fd.st_size;
    profile_error=30u;
    if(lseek(PROFILE_FD,0,SEEK_SET)!=0)goto done;
    if(!exact_read(PROFILE_FD,profile_source,n))goto done;
    if(!w32_descriptor_matches(PROFILE_FD,&fd,&after))goto done;
    profile_error=13u;
    if(!profile_parse(&profile_state,profile_source,n))goto done;
    accepted=1;profile_error=0;
done:
    if(close(PROFILE_FD)<0){profile_error=30u;accepted=0;}
    if(accepted)printf("W32 PROFILE SNAPSHOT: %u verified bytes, descriptor closed\n",n);
}
const char *w32_profile_api(U32 *a,U32 *result,U32 *last_error)
{
    U8 section[PROFILE_FIELD],key[PROFILE_FIELD],fallback[PROFILE_VALUE],out[PROFILE_VALUE];
    unsigned sn,kn,dn=0,term,n,cap;
    const struct profile_span *value;
    *result=0;
    if(profile_error){*last_error=profile_error;return 0;}
    if(!a[0]||!a[1]||!a[4]||a[4]>PROFILE_VALUE){*last_error=87u;return 0;}
    cap=(unsigned)a[4];
    if(!w32_file_scan(a[0],section,sizeof section,&sn,&term)||!term||
       !profile_name(section,sn)||
       !w32_file_scan(a[1],key,sizeof key,&kn,&term)||!term||!profile_name(key,kn))
        return "invalid bounded profile section or key";
    if(a[2]&&(!w32_file_scan(a[2],fallback,sizeof fallback,&dn,&term)||!term))
        return "invalid bounded profile default";
    if(!w32_file_span(a[3],cap,1))return "invalid bounded profile output";
    value=profile_lookup(&profile_state,profile_source,section,sn,key,kn);
    if(value){n=value->n;if(n>=cap)n=cap-1u;if(n)memcpy(out,profile_source+value->at,n);}
    else{
        n=dn;while(n&&fallback[n-1u]==' ')--n;
        if(n>=cap)n=cap-1u;
        if(n)memcpy(out,fallback,n);
    }
    out[n]=0;
    if(!w32_file_write(a[3],out,n+1u))return "invalid bounded profile output";
    *result=n;return 0;
}
/* The native launcher explicitly provides descriptor 3 with ordinary
   read-only shell redirection. We do not open a pathname supplied by a
   PE. The given directory and pathname are checked only as metadata to
   match that already-opened capability; an invalid capability is never read. */
static void file_prepare(void)
{
    const char *name=getenv("W32FILE");
    struct stat entry,fd;
    int found;
    if(!name||!*name)return;
    /* A designated descriptor must not reach a subsequently launched
       Nano-X child even when the name or capability metadata is rejected. */
    if(fcntl(FILE_FD,F_SETFD,FD_CLOEXEC)<0)return;
    if(!file_name_valid(name)){file_error=123u;return;}
    strcpy(file_authorized,name);
    found=checked_entry(name,&entry);
    if(found<=0){if(found<0)file_error=2u;return;}
    if((U32)entry.st_size>FILE_SIZE_CAP){file_error=223u;return;}
    if(!w32_read_descriptor(FILE_FD,&entry,&fd))return;
    file_stat=fd;file_state.size=(U32)fd.st_size;file_ready=1;
}
static int file_still_valid(void)
{
    struct stat st;
    return file_ready&&w32_descriptor_matches(FILE_FD,&file_stat,&st);
}
/* A second explicit operator-owned capability: an already empty regular
   file, supplied separately using append-only redirection. No native create,
   open, truncate, rename, unlink or overwrite operations occur here. */
static int output_flags_ok(void)
{
    int flags=fcntl(OUTPUT_FD,F_GETFL);
    return flags>=0&&(flags&O_ACCMODE)==O_WRONLY&&(flags&O_APPEND)&&!(flags&O_TRUNC);
}
static void output_prepare(void)
{
    const char *name=getenv("W32OUT"),*input=getenv("W32FILE");
    struct stat entry,fd;
    int found;
    if(!name||!*name)return;
    if(fcntl(OUTPUT_FD,F_SETFD,FD_CLOEXEC)<0)return;
    if(!file_name_valid(name)){output_error=123u;return;}
    strcpy(output_authorized,name);
    if(file_name_valid(input)&&file_name_equal(name,input))return;
    found=checked_entry(name,&entry);
    if(found<=0){if(found<0)output_error=2u;return;}
    if(entry.st_size){output_error=80u;return;} /* Never truncate an existing nonempty file. */
    if(!output_flags_ok()||!w32_descriptor_matches(OUTPUT_FD,&entry,&fd))return;
    if(file_ready&&w32_file_same_object(&file_stat,&fd))return;
    output_stat=fd;output_ready=1;
}
static int output_still_valid(void)
{
    struct stat st;
    return output_ready&&!output_state.failed&&output_flags_ok()&&
           w32_descriptor_matches(OUTPUT_FD,&output_stat,&st)&&(U32)st.st_size==output_state.size;
}
int w32_file_dialog_name(unsigned save,char *out,unsigned cap)
{
    const char *name;unsigned n;
    if(save){
        if(output_print||!output_ready||output_state.claimed||output_state.size||!output_still_valid())return 0;
        name=output_authorized;
    }else{
        if(!file_still_valid())return 0;
        name=file_authorized;
    }
    n=(unsigned)strlen(name)+1u;if(!cap||n>cap)return 0;
    memcpy(out,name,n);return 1;
}
static int output_release(void)
{
    unsigned remaining=output_state.active;
    if(!output_ready)return 1;
    output_ready=0;output_close(&output_state);
    if(close(OUTPUT_FD)<0)return 0;
    printf("W32 OUTPUT CAPABILITY CLOSED: %lu verified bytes, %u remaining guest handles released\n",
           (unsigned long)output_state.size,remaining);
    return 1;
}
/* Counted path checking is identical for read, append and metadata.
 * -1 means invalid guest storage; 0 is a valid call denied with the
 * same Win32 error; 1 names only the existing delegated capability. */
static __attribute__((noinline)) int checked_name(U32 address,const char *authorized,U32 *last_error)
{
    U8 name[FILE_NAME_CAP];
    unsigned n,terminated;
    if(!w32_file_scan(address,name,sizeof name,&n,&terminated))return -1;
    if(!terminated||!file_name_valid((const char *)name)){*last_error=123u;return 0;}
    if(!authorized[0]||!file_name_equal((const char *)name,authorized)){*last_error=5u;return 0;}
    return 1;
}
static __attribute__((noinline)) const char *file_fail(U32 *last_error,unsigned code)
{
    *last_error=code;return 0;
}
static void scratch_prepare(void)
{
    const char *name=getenv("W32SCRATCH"),*in=getenv("W32FILE"),*out=getenv("W32OUT");
    const char *ext;
    if(!file_name_valid(name))return;
    ext=strchr(name,'.');
    if(!ext||file_fold(ext[1])!='T'||file_fold(ext[2])!='M'||file_fold(ext[3])!='P')return;
    if((file_name_valid(in)&&file_name_equal(name,in))||
       (file_name_valid(out)&&file_name_equal(name,out)))return;
    strcpy(scratch_name,name);
}
static void scratch_discard(void)
{
    free(scratch_data);scratch_data=0;scratch_size=scratch_pos=0;
    scratch_handle=0;scratch_mode=0;
}
const char *w32_scratch_delete(U32 address,U32 *result,U32 *last_error)
{
    int valid=checked_name(address,scratch_name,last_error);
    *result=0;
    if(valid<0)return "invalid DeleteFileA counted path";
    if(!valid)return 0;
    if(!scratch_data)return file_fail(last_error,2u);
    if(scratch_handle)return file_fail(last_error,32u);
    scratch_discard();*result=1;return 0;
}
static const char *scratch_acquire(unsigned api,U32 flags,U32 *result,U32 *last_error)
{
    unsigned mode;
    *result=0xffffffffuL;
    if(api==W32_FILE_CREATE){
        if(flags)return file_fail(last_error,87u);
        mode=2;
    }else{
        if(flags>0xffffuL||(flags&~0x43uL)||((flags&3u)==3u))
            return file_fail(last_error,87u);
        mode=(unsigned)flags&3u;
        if(!scratch_data)return file_fail(last_error,2u);
    }
    if(scratch_handle)return file_fail(last_error,32u);
    if(scratch_serial==65535u)return file_fail(last_error,4u);
    if(api==W32_FILE_CREATE){
        if(!scratch_data)scratch_data=malloc(SCRATCH_CAP);
        if(!scratch_data)return file_fail(last_error,8u);
        scratch_size=0;
    }
    scratch_pos=0;scratch_mode=mode;scratch_handle=SCRATCH_BASE+ ++scratch_serial;
    *result=scratch_handle;return 0;
}
static const char *scratch_io(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    unsigned n,remain;
    U32 base;
    *result=0xffffffffuL;
    if(!scratch_handle||a[0]!=scratch_handle)return file_fail(last_error,6u);
    if(api==W32_FILE_CLOSE){scratch_handle=0;*result=0;return 0;}
    if(api==W32_FILE_SEEK){
        if(a[2]>2u)return file_fail(last_error,87u);
        base=a[2]==0u?0u:a[2]==1u?scratch_pos:scratch_size;
        if(a[1]&0x80000000uL){
            if(0uL-a[1]>base)return file_fail(last_error,87u);
        }else if(a[1]>(U32)scratch_size-base)return file_fail(last_error,87u);
        scratch_pos=(unsigned)(base+a[1]);*result=scratch_pos;return 0;
    }
    if(a[2]>FILE_READ_CAP)return file_fail(last_error,87u);
    n=(unsigned)a[2];
    if(api==W32_FILE_READ){
        if(scratch_mode==1)return file_fail(last_error,5u);
        if(n&&!w32_file_span(a[1],n,1))return "invalid scratch _lread destination";
        remain=scratch_size-scratch_pos;if(n>remain)n=remain;
        if(n&&!w32_file_write(a[1],scratch_data+scratch_pos,n))return "invalid scratch _lread destination";
    }else if(api==W32_FILE_WRITE){
        U8 buf[FILE_READ_CAP];
        if(!scratch_mode)return file_fail(last_error,5u);
        if(!n){scratch_size=scratch_pos;*result=0;return 0;}
        if(n>SCRATCH_CAP-scratch_pos)return file_fail(last_error,112u);
        if(!w32_file_read(a[1],buf,n))return "invalid scratch _lwrite source";
        memcpy(scratch_data+scratch_pos,buf,n);
        if(scratch_pos+n>scratch_size)scratch_size=scratch_pos+n;
    }else return file_fail(last_error,87u);
    scratch_pos+=n;*result=n;return 0;
}
static const char *output_acquire(U32 address,unsigned modern,U32 *result,U32 *last_error)
{
    int valid;
    U32 h;
    *result=0xffffffffuL;
    valid=checked_name(address,output_authorized,last_error);
    if(valid<0)return modern?"invalid CreateFileA counted path":"invalid _lcreat counted path";
    if(!valid)return 0;
    if(output_print)return file_fail(last_error,5u);
    if(output_state.claimed){*last_error=modern?(output_state.active?32u:5u):80u;return 0;}
    if(!output_ready){*last_error=modern&&output_error==80u?5u:output_error;return 0;}
    if(!output_still_valid()){return file_fail(last_error,29u);}
    h=output_claim(&output_state);
    if(!h){*last_error=modern?5u:80u;return 0;}
    *result=h;return 0;
}
static const char *output_write_bytes(U8 *buf,unsigned n,U32 *result,U32 *last_error)
{
    struct stat st;
    int got,error;
    got=write(OUTPUT_FD,buf,n);error=errno;
    if(got<=0||(unsigned)got>n){
        output_state.failed=1;*last_error=got<0&&error==ENOSPC?112u:29u;return 0;
    }
    /* Report only verified appended bytes, including an actual short write.
       A changed or unverifiable output poisons the capability; never repair
       it by truncating, retrying blindly or rewriting earlier bytes. */
    if(fstat(OUTPUT_FD,&st)<0||!w32_file_regular(&st)||!w32_file_same_object(&output_stat,&st)||
       (U32)st.st_size!=output_state.size+(unsigned)got||
       !output_commit(&output_state,n,(unsigned)got)){
        output_state.failed=1;return file_fail(last_error,29u);
    }
    output_stat=st;*result=(unsigned)got;return 0;
}
static const char *legacy_output_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    U8 buf[FILE_READ_CAP];
    unsigned n;
    *result=0xffffffffuL;
    if(api==W32_FILE_CREATE){
        if(a[1]){return file_fail(last_error,87u);}
        return output_acquire(a[0],0,result,last_error);
    }
    if(!output_ready||!output_state.active){return file_fail(last_error,6u);}
    if(api==W32_FILE_CLOSE){
        output_close(&output_state);
        if(!output_release()){return file_fail(last_error,29u);}
        *result=0;return 0;
    }
    if(api==W32_FILE_READ){return file_fail(last_error,5u);}
    if(!output_still_valid()){output_state.failed=1;return file_fail(last_error,29u);}
    if(api==W32_FILE_SEEK){
        if(!output_query(&output_state,a[1],a[2],result))return file_fail(last_error,87u);
        return 0;
    }
    /* Zero-byte _lwrite may truncate in legacy APIs; exclude it and all
       rewinds. The entire bounded source is copied before a native write. */
    if(!output_accepts(&output_state,a[2])){return file_fail(last_error,87u);}
    n=(unsigned)a[2];
    if(!w32_file_span(a[1],n,0)||!w32_file_read(a[1],buf,n))
        return "invalid _lwrite guest source";
    return output_write_bytes(buf,n,result,last_error);
}
int w32_files_release(void)
{
    unsigned i,remaining=0;
    int ok=1;
    if(file_ready){
        for(i=0;i<FILE_SLOT_CAP;++i)if(file_state.slots[i].handle){
            ++remaining;file_slot_close(&file_state.slots[i]);
        }
        if(find_state.next){
            printf("W32 FIND CAPABILITY CLOSED: %u remaining guest searches released\n",find_state.handle?1u:0u);
            find_state.handle=0;
        }
        file_ready=0;
        if(close(FILE_FD)<0)ok=0;
        else printf("W32 FILE CAPABILITY CLOSED: %u remaining guest handles released\n",remaining);
    }
    if(!output_release())ok=0;
    if(scratch_data)scratch_discard();
    return ok;
}
static const char *read_acquire(U32 address,unsigned modern,unsigned exclusive,U32 *result,U32 *last_error)
{
    int valid;
    U32 h;
    *result=0xffffffffuL;
    valid=checked_name(address,file_authorized,last_error);
    if(valid<0)return modern?"invalid CreateFileA counted path":"invalid _lopen counted path";
    if(!valid)return 0;
    if(!file_ready){*last_error=file_error;return 0;}
    if(!file_still_valid()){return file_fail(last_error,30u);}
    if(!file_share_ok(&file_state,exclusive)){return file_fail(last_error,32u);}
    h=file_slot_open_mode(&file_state,exclusive);
    if(!h){return file_fail(last_error,4u);}
    *result=h;return 0;
}
const char *w32_createfile_api(U32 *a,U32 *result,U32 *last_error)
{
    unsigned mode=file_modern_mode(a,last_error);
    *result=0xffffffffuL;
    if(mode==FILE_MODERN_READ)return read_acquire(a[0],1,a[2]==0,result,last_error);
    if(mode==FILE_MODERN_APPEND)return output_acquire(a[0],1,result,last_error);
    return 0;
}
static const char *legacy_read_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    struct file_slot *slot;
    unsigned n;
    U8 buf[FILE_READ_CAP];
    *result=0xffffffffuL; /* HFILE_ERROR / unsigned UINT error */
    if(api==W32_FILE_OPEN){
        if(a[1]!=0u&&a[1]!=0x40u){return file_fail(last_error,5u);}
        return read_acquire(a[0],0,0,result,last_error);
    }
    slot=file_slot_find(&file_state,a[0]);
    if(!file_ready||!slot){return file_fail(last_error,6u);}
    if(api==W32_FILE_CLOSE){file_slot_close(slot);*result=0;return 0;}
    if(api==W32_FILE_WRITE){return file_fail(last_error,5u);}
    if(!file_still_valid()){return file_fail(last_error,30u);}
    if(api==W32_FILE_SEEK){
        if(!file_slot_seek(&file_state,slot,a[1],a[2],result))return file_fail(last_error,87u);
        return 0;
    }
    if(a[2]>FILE_READ_CAP){return file_fail(last_error,87u);}
    if(!a[2]){*result=0;return 0;}
    n=(unsigned)a[2];
    if(!w32_file_span(a[1],n,1))return "invalid _lread guest destination";
    if((U32)n>file_state.size-slot->pos)n=(unsigned)(file_state.size-slot->pos);
    if(!n){*result=0;return 0;}
    if(lseek(FILE_FD,(off_t)slot->pos,SEEK_SET)!=(off_t)slot->pos){return file_fail(last_error,30u);}
    /* Only commit the exact bytes after a complete bounded native read. */
    if(!exact_read(FILE_FD,buf,n)){return file_fail(last_error,30u);}
    if(!file_still_valid()){return file_fail(last_error,30u);}
    if(!w32_file_write(a[1],buf,n))return "invalid _lread guest destination";
    slot->pos+=n;*result=n;return 0;
}

static const char *file_find_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    U8 data[FIND_DATA_SIZE];
    int valid;
    struct stat st;
    if(api==W32_FILE_FIND_CLOSE){
        *result=find_close(&find_state,a[0]);
        if(!*result)return file_fail(last_error,6u);
        return 0;
    }
    *result=0xffffffffuL;
    valid=checked_name(a[0],file_authorized,last_error);
    if(valid<0)return "invalid FindFirstFileA counted name";
    if(!valid)return 0;
    if(!file_ready){*last_error=file_error;return 0;}
    if(!w32_descriptor_matches(FILE_FD,&file_stat,&st)){
        return file_fail(last_error,30u);
    }
    if(!find_available(&find_state)){return file_fail(last_error,4u);}
    if(!w32_file_span(a[1],FIND_DATA_SIZE,1))return "invalid FindFirstFileA guest destination";
    find_data(data,file_authorized,(U32)st.st_size,(U32)st.st_mtime,(st.st_mode&S_IWUSR)!=0);
    if(!w32_file_write(a[1],data,FIND_DATA_SIZE))return "invalid FindFirstFileA guest destination";
    *result=find_claim(&find_state);return 0;
}

void w32_files_prepare(int read_enabled,int write_enabled,int profile_enabled)
{
    if(read_enabled)file_prepare();
    if(write_enabled){
        const char *mode=getenv("W32PRINT");
        output_print=mode&&*mode?(!strcmp(mode,"1")?1:2):0;
        output_prepare();
    }
    profile_prepare(profile_enabled);
    scratch_prepare();
}
/* Only a fully staged document can claim the explicitly print-designated
 * empty descriptor. Ordinary save calls never claim it. */
int w32_print_ready(void)
{
    return output_print==1&&!output_state.claimed&&!output_state.size&&output_still_valid();
}
int w32_print_commit(U8 *buf,unsigned n)
{
    U32 written,error;
    unsigned k;
    if(!n||!w32_print_ready()||!output_claim(&output_state))return 0;
    while(n){
        k=n>FILE_READ_CAP?FILE_READ_CAP:n;
        if(!output_still_valid()||!output_accepts(&output_state,k))return 0;
        written=0;
        output_write_bytes(buf,k,&written,&error);
        if(written!=k)return 0;
        n-=k;buf+=k;
    }
    return output_release();
}
const char *w32_files_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    if(api==W32_FILE_FIND||api==W32_FILE_FIND_CLOSE)
        return file_find_api(api,a,result,last_error);
    if(scratch_name[0]&&(api==W32_FILE_CREATE||api==W32_FILE_OPEN)){
        U32 ignored;
        if(checked_name(a[0],scratch_name,&ignored)==1)
            return scratch_acquire(api,a[1],result,last_error);
    }
    if(api!=W32_FILE_OPEN&&api!=W32_FILE_CREATE&&
       (a[0]&0xffff0000uL)==SCRATCH_BASE)
        return scratch_io(api,a,result,last_error);
    if(api==W32_FILE_CREATE||(api!=W32_FILE_OPEN&&a[0]==FILE_OUTPUT_HANDLE))
        return legacy_output_api(api,a,result,last_error);
    return legacy_read_api(api,a,result,last_error);
}
