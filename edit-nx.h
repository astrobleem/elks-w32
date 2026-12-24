#ifndef W32_EDIT_NX_H
#define W32_EDIT_NX_H
/* One owned ASCII multiline edit control, never a native PE address. */
#define EDIT_HWND 0x20u
#define EDIT_CAP 256u
struct w32_edit {
    unsigned id,len,caret,anchor,width,height,modified,enabled;
    char text[EDIT_CAP];
};
int w32_edit_open(struct w32_edit *edit,int x,int y,int w,int h);
void w32_edit_redraw(void);
int w32_edit_move(int x,int y,int w,int h);
int w32_edit_enable(int enabled);
void w32_edit_close(void);
unsigned w32_window_focus(void);
int w32_window_set_focus(unsigned wanted);
#endif
