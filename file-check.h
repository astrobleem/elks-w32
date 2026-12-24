#ifndef W32_FILE_CHECK_H
#define W32_FILE_CHECK_H
#include <sys/stat.h>
#define W32_FILE_DIR "/w32files"
int w32_file_regular(const struct stat *st);
int w32_file_same_object(const struct stat *a,const struct stat *b);
int w32_file_directory(struct stat *dir);
int w32_descriptor_matches(int fd,const struct stat *expected,struct stat *actual);
int w32_read_descriptor(int fd,const struct stat *expected,struct stat *actual);
#endif
