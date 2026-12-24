#ifndef W32_DIALOG_NX_H
#define W32_DIALOG_NX_H
#include <stdint.h>
/* One ordinary, owned modeless dialog and bounded standard controls.
 * Numeric guest tokens are separate from all actual Nano-X window IDs. */
int w32_dialog_open(uint32_t resource);
unsigned w32_dialog_handle(void);
unsigned w32_dialog_first_focus(void);
unsigned w32_dialog_focus(void);
int w32_dialog_set_focus(unsigned handle);
int w32_dialog_visible(void);
int w32_dialog_wants_show(void);
int w32_dialog_show(void);
int w32_dialog_hide(void);
void w32_dialog_close(void);
uint32_t w32_dialog_control_id(uint32_t handle);
const char *w32_dialog_text(uint32_t id);
int w32_dialog_set_text(uint32_t id,const char *text);
unsigned w32_dialog_event_child(void);
#ifdef _NANO_X_H
/* 0 unrelated event, 1 consumed by the ordinary native widget, 2 genuine
 * message ready for the interpreted dialog procedure, -1 native failure. */
int w32_dialog_event(const GR_EVENT *event,unsigned *msg,unsigned *wp,unsigned *target);
#endif
#endif
