/* Original PE32 witness for unchanged bounded ordinary ANSI and cdecl
 * decimal formatting across the medium-model source partition. */
#include "win32.h"
static char a[121],b[121];
static void need(int ok,UINT code){if(!ok)ExitProcess(code);}
void entry(void)
{
    need(lstrlenA(NULL)==0&&lstrlenA("Test")==4,10);
    need(lstrcpyA(a,"Alpha")==a&&!lstrcmpA(a,"Alpha"),11);
    need(lstrcmpA(a,"Beta")<0&&lstrcmpA("Z",a)>0,12);
    need(lstrcpyA(b,a)==b&&!lstrcmpA(a,b),13);
    need(wsprintfA(a,"%d %u %ld %%",-2147483647-1,4294967295u,-17L)==28,14);
    need(!lstrcmpA(a,"-2147483648 4294967295 -17 %"),15);
    need(wsprintfA(b,"%u/%d",0u,7)==3&&!lstrcmpA(b,"0/7"),16);
    ExitProcess(91);
}
