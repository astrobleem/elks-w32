#ifndef W32_TAB_LAYOUT_H
#define W32_TAB_LAYOUT_H
/* Horizontal tab expansion in the owned identity-mapped raster DC. */
#define TAB_TEXT_CAP 120u
#define TAB_STOP_CAP 16u
/* 120 bytes of alternating glyphs and tabs contain at most 60 text runs. */
#define TAB_RUN_CAP ((TAB_TEXT_CAP+1u)/2u)
struct tab_run { unsigned x,first,count; };
struct tab_plan { unsigned width,nrun; struct tab_run run[TAB_RUN_CAP]; };
typedef int (*tab_measure)(int,char*,unsigned,unsigned*,unsigned*);
int tab_layout(int fixed,char *text,unsigned n,unsigned x,unsigned origin,
                      unsigned bound,unsigned average,unsigned height,
                      const unsigned *stops,unsigned nstop,tab_measure measure,
                      struct tab_plan *plan);
#endif
