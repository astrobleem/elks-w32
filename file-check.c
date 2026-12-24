/* Exact ordinary metadata checks for the explicitly delegated guest
 * directory and regular-file descriptors. No native path is opened. */
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "file-check.h"
int w32_file_regular(const struct stat *st)
{
    return S_ISREG(st->st_mode)&&st->st_nlink==1&&st->st_uid==geteuid()&&
           !(st->st_mode&(S_IWGRP|S_IWOTH|S_ISUID|S_ISGID))&&st->st_size>=0;
}
int w32_file_same_object(const struct stat *a,const struct stat *b)
{
    return a->st_dev==b->st_dev&&a->st_ino==b->st_ino&&a->st_mode==b->st_mode&&
           a->st_uid==b->st_uid&&a->st_nlink==b->st_nlink;
}
static int w32_file_same(const struct stat *a,const struct stat *b)
{
    return w32_file_same_object(a,b)&&a->st_size==b->st_size&&
           a->st_mtime==b->st_mtime&&a->st_ctime==b->st_ctime;
}
/* Reuse the same exact owned-directory and descriptor checks; callers
 * still perform their original path, access-mode and state validations. */
int w32_file_directory(struct stat *dir)
{
    return lstat(W32_FILE_DIR,dir)>=0&&S_ISDIR(dir->st_mode)&&
           dir->st_uid==geteuid()&&(dir->st_mode&0777u)==0700u;
}
int w32_descriptor_matches(int fd,const struct stat *expected,struct stat *actual)
{
    return fstat(fd,actual)>=0&&w32_file_regular(actual)&&w32_file_same(expected,actual);
}
int w32_read_descriptor(int fd,const struct stat *expected,struct stat *actual)
{
    int flags=fcntl(fd,F_GETFL);
    return flags>=0&&(flags&O_ACCMODE)==O_RDONLY&&w32_descriptor_matches(fd,expected,actual);
}
