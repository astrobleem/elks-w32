#ifndef W32_MENU_NX_H
#define W32_MENU_NX_H
/* One standard, owned menu bar with two levels at most. */
#define MENU_TOP_MAX 6u
#define MENU_ROW_MAX 12u
#define MENU_LABEL_MAX 24u
#define MENU_HEIGHT 18
#define MENU_FIRST 0x600u
#define MENU_GRAYED 1u
#define MENU_DISABLED 2u
#define MENU_CHECKED 8u
#define MENU_POPUP 16u
#define MENU_END 128u
#define MENU_BYPOSITION 0x400u
struct w32_menu_item { unsigned id, flags; char label[MENU_LABEL_MAX+1u]; };
struct w32_menu_popup {
    struct w32_menu_item caption;
    unsigned count;
    struct w32_menu_item row[MENU_ROW_MAX];
};
struct w32_menu {
    unsigned count;
    struct w32_menu_popup popup[MENU_TOP_MAX];
};
int w32_menu_attach(struct w32_menu *menu);
void w32_menu_refresh(void);
int w32_menu_present(void);
#endif
