#ifndef W32_WIDE_EDIT_H
#define W32_WIDE_EDIT_H
/* Bounded multiline ASCII EDIT and process-private clipboard state.
 * Operations stay independent of host files, handles and pointers. */
#include <stdint.h>
#include "edit-nx.h"
extern struct w32_edit edit;
extern unsigned edit_live,edit_ever;
#define EDIT_STYLE 0x508010c4uL
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EN_MAXTEXT 0x0501u
#define CLIP_CF_TEXT 1u
#define CLIP_CUT 0x0300u
#define CLIP_COPY 0x0301u
#define CLIP_PASTE 0x0302u
#define CLIP_CLEAR 0x0303u
void edit_undo_clear(void);
int edit_can_undo(void);
int edit_valid_text(const char *s,unsigned n);
unsigned edit_sel_start(void);
unsigned edit_sel_end(void);
int edit_set_selection(uint32_t anchor,uint32_t active);
int edit_replace(const char *s);
int edit_splice_mode(const char *s,unsigned n,int remember);
int edit_undo(void);
int edit_char(unsigned ch);
unsigned edit_line_count(void);
uint32_t edit_line_index(uint32_t line);
uint32_t edit_line_number(uint32_t at);
unsigned edit_line_length(uint32_t at);
int edit_navigation(unsigned key,unsigned extend);
int clipboard_open(void);
int clipboard_close(void);
int clipboard_available(uint32_t format);
int edit_clipboard(unsigned msg);
#endif
