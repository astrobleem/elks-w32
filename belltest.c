/* Original PE32: terminal alert requests and their bounded errors. */
#include "win32.h"
extern BOOL WINAPI MessageBeep(UINT);
extern DWORD WINAPI GetLastError(void);
extern void WINAPI SetLastError(DWORD);
static void need(int b,UINT code){if(!b)ExitProcess(code);}
void entry(void)
{
    need(!MessageBeep(1)&&GetLastError()==87,50);
    need(!MessageBeep(0xffff0040u)&&GetLastError()==87,51);
#ifdef NO_TERMINAL
    need(!MessageBeep(0)&&GetLastError()==5,52);
    need(!MessageBeep(0xffffffffu)&&GetLastError()==5,53);
#else
    unsigned i;
    static const UINT types[]={0,0x10,0x20,0x30,0x40,0xffffffffu};
    for(i=0;i<16;++i){
        SetLastError(1234);
        need(MessageBeep(types[i%6u])&&GetLastError()==1234,54);
    }
    need(!MessageBeep(0)&&GetLastError()==170,55);
    need(!MessageBeep(0x100)&&GetLastError()==87,56);
#endif
    ExitProcess(0);
}
