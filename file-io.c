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
typedef uint8_t U8;
typedef uint32_t U32;
#include "file-model.h"
#include "profile-model.h"
#define FILE_DIR "/w32files"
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
static int output_ready;
static unsigned output_error=5u;
static unsigned char profile_source[PROFILE_CAP];
static struct profile_model profile_state;
/* Zero is the deliberately absent/empty profile. A bad explicit
 * delegation is an error, never treated as a successful missing key. */
static U32 profile_error;
static int file_regular(const struct stat *st)
{
    return S_ISREG(st->st_mode)&&st->st_nlink==1&&st->st_uid==geteuid()&&
           !(st->st_mode&(S_IWGRP|S_IWOTH|S_ISUID|S_ISGID))&&st->st_size>=0;
}
static int file_same_object(const struct stat *a,const struct stat *b)
{
    return a->st_dev==b->st_dev&&a->st_ino==b->st_ino&&a->st_mode==b->st_mode&&
           a->st_uid==b->st_uid&&a->st_nlink==b->st_nlink;
}
static int file_same(const struct stat *a,const struct stat *b)
{
    return file_same_object(a,b)&&a->st_size==b->st_size&&
           a->st_mtime==b->st_mtime&&a->st_ctime==b->st_ctime;
}
/* The operator may supply only read-only descriptor 5 for this fixed
 * guest-system profile. The interpreter never opens a profile pathname. */
static void profile_prepare(int enabled)
{
    const char *opt=getenv("W32PROFILE");
    struct stat dir,entry,fd,after;
    unsigned n,done=0;
    int flags,got,accepted=0;
    if(!opt||!*opt)return;
    profile_error=5u;
    /* A designated descriptor is never inherited by Nano-X. */
    if(fcntl(PROFILE_FD,F_SETFD,FD_CLOEXEC)<0){close(PROFILE_FD);return;}
    if(!enabled)goto done;
    if(strcmp(opt,"WIN.INI")){profile_error=123u;goto done;}
    if(lstat(FILE_DIR,&dir)<0||!S_ISDIR(dir.st_mode)||dir.st_uid!=geteuid()||
       (dir.st_mode&0777u)!=0700u)goto done;
    if(lstat(FILE_DIR "/WIN.INI",&entry)<0){
        if(errno==ENOENT)profile_error=2u;
        goto done;
    }
    if(!file_regular(&entry)||entry.st_dev!=dir.st_dev)goto done;
    if((U32)entry.st_size>PROFILE_CAP){profile_error=223u;goto done;}
    flags=fcntl(PROFILE_FD,F_GETFL);
    if(flags<0||(flags&O_ACCMODE)!=O_RDONLY||fstat(PROFILE_FD,&fd)<0||
       !file_regular(&fd)||!file_same(&entry,&fd))goto done;
    n=(unsigned)fd.st_size;
    profile_error=30u;
    if(lseek(PROFILE_FD,0,SEEK_SET)!=0)goto done;
    while(done<n){
        got=read(PROFILE_FD,profile_source+done,n-done);
        if(got<=0||(unsigned)got>n-done)goto done;
        done+=(unsigned)got;
    }
    if(fstat(PROFILE_FD,&after)<0||!file_regular(&after)||!file_same(&fd,&after))goto done;
    profile_error=13u;
    if(!profile_parse(&profile_state,profile_source,n))goto done;
    accepted=1;profile_error=0;
done:
    if(close(PROFILE_FD)<0){profile_error=30u;accepted=0;}
    if(accepted)printf("W32 PROFILE SNAPSHOT: %u verified bytes, descriptor closed\n",done);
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
    char path[sizeof FILE_DIR+FILE_NAME_CAP+1u];
    struct stat dir,entry,fd;
    int flags;
    if(!name||!*name)return;
    /* A designated descriptor must not reach a subsequently launched
       Nano-X child even when the name or capability metadata is rejected. */
    if(fcntl(FILE_FD,F_SETFD,FD_CLOEXEC)<0)return;
    if(!file_name_valid(name)){file_error=123u;return;}
    strcpy(file_authorized,name);
    if(lstat(FILE_DIR,&dir)<0||!S_ISDIR(dir.st_mode)||dir.st_uid!=geteuid()||
       (dir.st_mode&0777u)!=0700u)return;
    strcpy(path,FILE_DIR "/");strcat(path,name);
    if(lstat(path,&entry)<0){if(errno==ENOENT)file_error=2u;return;}
    if(!file_regular(&entry)||entry.st_dev!=dir.st_dev)return;
    if((U32)entry.st_size>FILE_SIZE_CAP){file_error=223u;return;}
    flags=fcntl(FILE_FD,F_GETFL);
    if(flags<0||(flags&O_ACCMODE)!=O_RDONLY||fstat(FILE_FD,&fd)<0||
       !file_regular(&fd)||!file_same(&entry,&fd))return;
    file_stat=fd;file_state.size=(U32)fd.st_size;file_ready=1;
}
static int file_still_valid(void)
{
    struct stat st;
    return file_ready&&fstat(FILE_FD,&st)>=0&&file_regular(&st)&&file_same(&file_stat,&st);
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
    char path[sizeof FILE_DIR+FILE_NAME_CAP+1u];
    struct stat dir,entry,fd;
    if(!name||!*name)return;
    if(fcntl(OUTPUT_FD,F_SETFD,FD_CLOEXEC)<0)return;
    if(!file_name_valid(name)){output_error=123u;return;}
    strcpy(output_authorized,name);
    if(file_name_valid(input)&&file_name_equal(name,input))return;
    if(lstat(FILE_DIR,&dir)<0||!S_ISDIR(dir.st_mode)||dir.st_uid!=geteuid()||
       (dir.st_mode&0777u)!=0700u)return;
    strcpy(path,FILE_DIR "/");strcat(path,name);
    if(lstat(path,&entry)<0){if(errno==ENOENT)output_error=2u;return;}
    if(!file_regular(&entry)||entry.st_dev!=dir.st_dev)return;
    if(entry.st_size){output_error=80u;return;} /* Never truncate an existing nonempty file. */
    if(!output_flags_ok()||fstat(OUTPUT_FD,&fd)<0||!file_regular(&fd)||
       !file_same(&entry,&fd))return;
    if(file_ready&&file_same_object(&file_stat,&fd))return;
    output_stat=fd;output_ready=1;
}
static int output_still_valid(void)
{
    struct stat st;
    return output_ready&&!output_state.failed&&output_flags_ok()&&
           fstat(OUTPUT_FD,&st)>=0&&file_regular(&st)&&
           file_same(&output_stat,&st)&&(U32)st.st_size==output_state.size;
}
int w32_file_dialog_name(unsigned save,char *out,unsigned cap)
{
    const char *name;unsigned n;
    if(save){
        if(!output_ready||output_state.claimed||output_state.size||!output_still_valid())return 0;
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
static const char *output_acquire(U32 address,unsigned modern,U32 *result,U32 *last_error)
{
    U8 name[FILE_NAME_CAP];
    unsigned n,terminated;
    U32 h;
    *result=0xffffffffuL;
    if(!w32_file_scan(address,name,sizeof name,&n,&terminated))
        return modern?"invalid CreateFileA counted path":"invalid _lcreat counted path";
    if(!terminated||!file_name_valid((const char *)name)){*last_error=123u;return 0;}
    if(!output_authorized[0]||!file_name_equal((const char *)name,output_authorized)){
        *last_error=5u;return 0;
    }
    if(output_state.claimed){*last_error=modern?(output_state.active?32u:5u):80u;return 0;}
    if(!output_ready){*last_error=modern&&output_error==80u?5u:output_error;return 0;}
    if(!output_still_valid()){*last_error=29u;return 0;}
    h=output_claim(&output_state);
    if(!h){*last_error=modern?5u:80u;return 0;}
    *result=h;return 0;
}
static const char *legacy_output_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    U8 buf[FILE_READ_CAP];
    struct stat st;
    unsigned n;
    int got,error;
    *result=0xffffffffuL;
    if(api==W32_FILE_CREATE){
        if(a[1]){*last_error=87u;return 0;}
        return output_acquire(a[0],0,result,last_error);
    }
    if(!output_ready||!output_state.active){*last_error=6u;return 0;}
    if(api==W32_FILE_CLOSE){
        output_close(&output_state);
        if(!output_release()){*last_error=29u;return 0;}
        *result=0;return 0;
    }
    if(api==W32_FILE_READ){*last_error=5u;return 0;}
    if(!output_still_valid()){output_state.failed=1;*last_error=29u;return 0;}
    if(api==W32_FILE_SEEK){
        if(!output_query(&output_state,a[1],a[2],result))*last_error=87u;
        return 0;
    }
    /* Zero-byte _lwrite may truncate in legacy APIs; exclude it and all
       rewinds. The entire bounded source is copied before a native write. */
    if(!output_accepts(&output_state,a[2])){*last_error=87u;return 0;}
    n=(unsigned)a[2];
    if(!w32_file_span(a[1],n,0)||!w32_file_read(a[1],buf,n))
        return "invalid _lwrite guest source";
    got=write(OUTPUT_FD,buf,n);error=errno;
    if(got<=0||(unsigned)got>n){
        output_state.failed=1;*last_error=got<0&&error==ENOSPC?112u:29u;return 0;
    }
    /* Report only verified appended bytes, including an actual short write.
       A changed or unverifiable output poisons the capability; never repair
       it by truncating, retrying blindly or rewriting earlier bytes. */
    if(fstat(OUTPUT_FD,&st)<0||!file_regular(&st)||!file_same_object(&output_stat,&st)||
       (U32)st.st_size!=output_state.size+(unsigned)got||
       !output_commit(&output_state,n,(unsigned)got)){
        output_state.failed=1;*last_error=29u;return 0;
    }
    output_stat=st;*result=(unsigned)got;return 0;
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
    return ok;
}
static const char *read_acquire(U32 address,unsigned modern,unsigned exclusive,U32 *result,U32 *last_error)
{
    U8 name[FILE_NAME_CAP];
    unsigned n,terminated;
    U32 h;
    *result=0xffffffffuL;
    if(!w32_file_scan(address,name,sizeof name,&n,&terminated))
        return modern?"invalid CreateFileA counted path":"invalid _lopen counted path";
    if(!terminated||!file_name_valid((const char *)name)){*last_error=123u;return 0;}
    if(!file_authorized[0]||!file_name_equal((const char *)name,file_authorized)){
        *last_error=5u;return 0;
    }
    if(!file_ready){*last_error=file_error;return 0;}
    if(!file_still_valid()){*last_error=30u;return 0;}
    if(!file_share_ok(&file_state,exclusive)){*last_error=32u;return 0;}
    h=file_slot_open_mode(&file_state,exclusive);
    if(!h){*last_error=4u;return 0;}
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
    unsigned n,done;
    U8 buf[FILE_READ_CAP];
    int got;
    *result=0xffffffffuL; /* HFILE_ERROR / unsigned UINT error */
    if(api==W32_FILE_OPEN){
        if(a[1]!=0u&&a[1]!=0x40u){*last_error=5u;return 0;}
        return read_acquire(a[0],0,0,result,last_error);
    }
    slot=file_slot_find(&file_state,a[0]);
    if(!file_ready||!slot){*last_error=6u;return 0;}
    if(api==W32_FILE_CLOSE){file_slot_close(slot);*result=0;return 0;}
    if(api==W32_FILE_WRITE){*last_error=5u;return 0;}
    if(!file_still_valid()){*last_error=30u;return 0;}
    if(api==W32_FILE_SEEK){
        if(!file_slot_seek(&file_state,slot,a[1],a[2],result))*last_error=87u;
        return 0;
    }
    if(a[2]>FILE_READ_CAP){*last_error=87u;return 0;}
    if(!a[2]){*result=0;return 0;}
    n=(unsigned)a[2];
    if(!w32_file_span(a[1],n,1))return "invalid _lread guest destination";
    if((U32)n>file_state.size-slot->pos)n=(unsigned)(file_state.size-slot->pos);
    if(!n){*result=0;return 0;}
    if(lseek(FILE_FD,(off_t)slot->pos,SEEK_SET)!=(off_t)slot->pos){*last_error=30u;return 0;}
    /* Only commit the exact bytes after a complete bounded native read. */
    for(done=0;done<n;done+=(unsigned)got){
        got=read(FILE_FD,buf+done,n-done);
        if(got<=0||(unsigned)got>n-done){*last_error=30u;return 0;}
    }
    if(!file_still_valid()){*last_error=30u;return 0;}
    if(!w32_file_write(a[1],buf,n))return "invalid _lread guest destination";
    slot->pos+=n;*result=n;return 0;
}

static const char *file_find_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    U8 name[FILE_NAME_CAP],data[FIND_DATA_SIZE];
    unsigned n,terminated;
    struct stat st;
    if(api==W32_FILE_FIND_CLOSE){
        *result=find_close(&find_state,a[0]);
        if(!*result)*last_error=6u;
        return 0;
    }
    *result=0xffffffffuL;
    if(!w32_file_scan(a[0],name,FILE_NAME_CAP,&n,&terminated))
        return "invalid FindFirstFileA counted name";
    if(!terminated||!file_name_valid((const char *)name)){*last_error=123u;return 0;}
    if(!file_authorized[0]||!file_name_equal((const char *)name,file_authorized)){
        *last_error=5u;return 0;
    }
    if(!file_ready){*last_error=file_error;return 0;}
    if(fstat(FILE_FD,&st)<0||!file_regular(&st)||!file_same(&file_stat,&st)){
        *last_error=30u;return 0;
    }
    if(!find_available(&find_state)){*last_error=4u;return 0;}
    if(!w32_file_span(a[1],FIND_DATA_SIZE,1))return "invalid FindFirstFileA guest destination";
    find_data(data,file_authorized,(U32)st.st_size,(U32)st.st_mtime,(st.st_mode&S_IWUSR)!=0);
    if(!w32_file_write(a[1],data,FIND_DATA_SIZE))return "invalid FindFirstFileA guest destination";
    *result=find_claim(&find_state);return 0;
}

void w32_files_prepare(int read_enabled,int write_enabled,int profile_enabled)
{
    if(read_enabled)file_prepare();
    if(write_enabled)output_prepare();
    profile_prepare(profile_enabled);
}
const char *w32_files_api(unsigned api,U32 *a,U32 *result,U32 *last_error)
{
    if(api==W32_FILE_FIND||api==W32_FILE_FIND_CLOSE)
        return file_find_api(api,a,result,last_error);
    if(api==W32_FILE_CREATE||(api!=W32_FILE_OPEN&&a[0]==FILE_OUTPUT_HANDLE))
        return legacy_output_api(api,a,result,last_error);
    return legacy_read_api(api,a,result,last_error);
}
