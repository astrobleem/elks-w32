#ifndef W32_WIDE_POST_H
#define W32_WIDE_POST_H
#include <stdint.h>
/* Process-private registered names and owned scalar message FIFO. */
#define REGMSG_BASE 0xc000uL
#define REGMSG_CAP 8u
#define REGMSG_NAME 256u
#define POST_CAP 8u
struct post_item { uint32_t message,wp,lp; };
struct post_queue { struct post_item item[POST_CAP]; unsigned head,count; };
uint32_t regmsg_register(const char *name,uint32_t *error);
int post_allowed(uint32_t m,uint32_t wp,uint32_t lp);
int post_push(struct post_queue *q,uint32_t m,uint32_t wp,uint32_t lp);
int post_pop(struct post_queue *q,struct post_item *item);
#endif
