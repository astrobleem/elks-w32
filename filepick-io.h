#ifndef W32_FILEPICK_IO_H
#define W32_FILEPICK_IO_H
#include <stdint.h>
/* Exactly one already-delegated regular guest basename per direction.
 * A picker never opens, creates, truncates, deletes or enumerates files. */
#define W32_PICK_NAME 13u
#define W32_PICK_INITIAL 49u
#define W32_PICK_TITLE 33u
#define W32_PICK_FILTER 21u
struct w32_file_pick {
    char name[W32_PICK_NAME],initial[W32_PICK_INITIAL],title[W32_PICK_TITLE];
    char filter[W32_PICK_FILTER],extension[4];
    unsigned save,matching;
};
int w32_dialog_file_pick(const struct w32_file_pick *pick);
const char *w32_filepick_api(unsigned save,uint32_t address,uint32_t owner,uint32_t *result);
int w32_filepick_equal(const char *a,const char *b);
int w32_filepick_matches(const struct w32_file_pick *pick,const char *text);
#endif
