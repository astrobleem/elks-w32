#ifndef W32_FILE_IO_H
#define W32_FILE_IO_H
#include <stdint.h>
/* Ordinary ELKS file capability bridge. All guest buffer operations return
   through the interpreter's existing checked copy interface. */
enum w32_file_api_id {
    W32_FILE_OPEN,W32_FILE_READ,W32_FILE_CLOSE,W32_FILE_SEEK,
    W32_FILE_CREATE,W32_FILE_WRITE,W32_FILE_FIND,W32_FILE_FIND_CLOSE
};
void w32_files_prepare(int read_enabled,int write_enabled,int profile_enabled);
const char *w32_profile_api(uint32_t *args,uint32_t *result,uint32_t *last_error);
int w32_files_release(void);
/* Query only the already verified input or unused empty output capability. */
int w32_file_dialog_name(unsigned save,char *out,unsigned cap);
const char *w32_scratch_delete(uint32_t address,uint32_t *result,uint32_t *last_error);
const char *w32_createfile_api(uint32_t *args,uint32_t *result,uint32_t *last_error);
const char *w32_files_api(unsigned api,uint32_t *args,uint32_t *result,uint32_t *last_error);
int w32_file_span(uint32_t addr,unsigned n,int writable);
int w32_file_read(uint32_t addr,uint8_t *buf,unsigned n);
int w32_file_write(uint32_t addr,uint8_t *buf,unsigned n);
int w32_file_scan(uint32_t addr,uint8_t *buf,unsigned cap,unsigned *len,unsigned *terminated);
#endif
