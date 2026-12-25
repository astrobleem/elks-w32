/* Keep the related tab text layout and rendering routines together with
 * the interpreter's compiler-managed text group, freeing the second bank.
 * Host and other builds still compile the separate source files. */
#include "w32.c"
#include "tab-draw.c"
#include "tab-layout.c"
