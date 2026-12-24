/* Horizontal tab expansion in the owned identity-mapped raster DC. */
#define TAB_TEXT_CAP 120u
#define TAB_STOP_CAP 16u
/* 120 bytes of alternating glyphs and tabs contain at most 60 text runs. */
#define TAB_RUN_CAP ((TAB_TEXT_CAP+1u)/2u)
struct tab_run { unsigned x,first,count; };
struct tab_plan { unsigned width,nrun; struct tab_run run[TAB_RUN_CAP]; };
typedef int (*tab_measure)(int,char*,unsigned,unsigned*,unsigned*);
static int tab_layout(int fixed,char *text,unsigned n,unsigned x,unsigned origin,
                      unsigned bound,unsigned average,unsigned height,
                      const unsigned *stops,unsigned nstop,tab_measure measure,
                      struct tab_plan *plan)
{
    unsigned i,j,k,end=x,relative,step,interval=0,w,h;
    plan->width=plan->nrun=0;
    if(!n||n>TAB_TEXT_CAP||nstop>TAB_STOP_CAP||origin>x||x>=bound||!height||
       !average||(nstop&&!stops)||average>4095u)return 0;
    for(i=0;i<nstop;++i)
        if(!stops[i]||stops[i]>32767u||(i&&stops[i]<=stops[i-1u]))return 0;
    if(nstop<2u)interval=nstop?stops[0]:8u*average;
    /* Validate the complete counted input before measuring or painting. */
    for(i=0;i<n;++i)
        if(text[i]!='\t'&&(text[i]<32||text[i]>126))return 0;
    for(i=0;i<n;) {
        if(text[i]=='\t') {
            relative=end-origin;
            if(interval)step=interval-relative%interval;
            else {
                for(k=0;k<nstop&&stops[k]<=relative;++k);
                /* No extrapolation beyond a finite supplied list. */
                if(k==nstop)return 0;
                step=stops[k]-relative;
            }
            if(step>bound-end)return 0;
            end+=step;++i;
        } else {
            j=i;
            while(i<n&&text[i]!='\t')++i;
            if(plan->nrun==TAB_RUN_CAP||
               !measure(fixed,text+j,i-j,&w,&h)||h!=height||!w||w>bound-end)return 0;
            plan->run[plan->nrun].x=end;
            plan->run[plan->nrun].first=j;
            plan->run[plan->nrun].count=i-j;
            ++plan->nrun;end+=w;
        }
    }
    plan->width=end-x;
    return plan->width!=0;
}
