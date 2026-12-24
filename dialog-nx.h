#ifndef W32_DIALOG_NX_H
#define W32_DIALOG_NX_H
#include <stdint.h>
/* One ordinary, owned modeless dialog and bounded standard controls.
 * Numeric guest tokens are separate from all actual Nano-X window IDs. */
int w32_dialog_open(uint32_t resource);
int w32_dialog_open_find(const char *text,unsigned cap,uint32_t flags);
uint32_t w32_dialog_find_options(void);
unsigned w32_dialog_handle(void);
unsigned w32_dialog_first_focus(void);
unsigned w32_dialog_focus(void);
int w32_dialog_set_focus(unsigned handle);
int w32_dialog_visible(void);
int w32_dialog_wants_show(void);
int w32_dialog_show(void);
/* Modal loop returns a genuine owned control event only. */
int w32_dialog_modal_event(uint32_t *msg,uint32_t *wp,uint32_t *lp);
int w32_dialog_hide(void);
void w32_dialog_close(void);
uint32_t w32_dialog_control_id(uint32_t handle);
unsigned w32_dialog_item(uint32_t id);
unsigned w32_dialog_cancel_item(void);
unsigned w32_dialog_is_edit(uint32_t handle);
int w32_dialog_set_selection(uint32_t handle,uint32_t first,uint32_t last);
int w32_dialog_get_selection(uint32_t handle,unsigned *first,unsigned *last);
int w32_dialog_edit_redraw(void);
const char *w32_dialog_text(uint32_t id);
/* Return 1 for static/button text, 2 for valid EDIT text (caller
 * delivers ordinary EN_UPDATE/EN_CHANGE, then redraws), 0 on refusal. */
int w32_dialog_set_text(uint32_t id,const char *text);
unsigned w32_dialog_event_child(void);
unsigned w32_dialog_event_notification(void);
#ifdef _NANO_X_H
/* 0 unrelated event, 1 consumed by the ordinary native widget, 2 genuine
 * message ready for the interpreted dialog procedure, -1 native failure. */
int w32_dialog_event(const GR_EVENT *event,unsigned *msg,unsigned *wp,unsigned *target);
#endif
#endif
