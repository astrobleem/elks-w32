#ifndef W32_ABOUT_IO_H
#define W32_ABOUT_IO_H
#include <stdint.h>
#include "icon-io.h"
#define W32_ABOUT_LINE 49u
#define W32_ABOUT_LINES 3u
struct w32_about {
    char title[W32_ABOUT_LINE],app[W32_ABOUT_LINE],other[W32_ABOUT_LINES][W32_ABOUT_LINE];
    unsigned lines;
    const struct w32_icon *icon;
};
int w32_dialog_about(const struct w32_about *about);
uint32_t w32_about_api(uint32_t *a,uint32_t owner);
#endif
