/* Standard terminal alert fallback, not a waveform or sound driver.
 * Only the caller's inherited input terminal and matching writable
 * standard output/error descriptors are eligible. Never open a device. */
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <termios.h>
#include "bell-io.h"
#define BELL_LIMIT 16u
static unsigned bell_count;
static int terminal_fd(int fd,struct stat *st,int output)
{
    struct termios term;
    int flags=fcntl(fd,F_GETFL);
    if(flags<0||fstat(fd,st)<0||!S_ISCHR(st->st_mode))return 0;
    flags&=O_ACCMODE;
    if(output?(flags!=O_WRONLY&&flags!=O_RDWR):(flags!=O_RDONLY&&flags!=O_RDWR))return 0;
    /* Use the actual tty operation, not isatty's ENOSYS fallback. */
    return ioctl(fd,TCGETS,&term)==0;
}
int w32_message_beep(uint32_t type,uint32_t *last_error)
{
    struct stat in,out;
    int fd;
    if(type!=0xffffffffUL&&type!=0u&&type!=0x10u&&type!=0x20u&&type!=0x30u&&type!=0x40u){
        *last_error=87;return 0;
    }
    if(bell_count>=BELL_LIMIT){*last_error=170;return 0;}
    if(!terminal_fd(0,&in,0)){*last_error=5;return 0;}
    for(fd=2;fd>=1;--fd){
        if(terminal_fd(fd,&out,1)&&in.st_dev==out.st_dev&&in.st_ino==out.st_ino){
            /* A single standard BEL request to this exact already-owned tty.
               A successful write accepts the fallback; it does not prove
               audible playback or a configured Windows sound scheme. */
            if(write(fd,"\a",1)!=1){*last_error=31;return 0;}
            ++bell_count;return 1;
        }
    }
    *last_error=5;return 0;
}
