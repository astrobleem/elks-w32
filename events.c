/* Test real initial size, synchronous painting, no-erase invalidation,
 * and character translation from the existing Nano-X ASCII keyboard. */
#include "win32.h"
#define WM_CHAR 0x102
static unsigned created,sized,painted,phase,keycount,charcount;
#ifdef WIDE_EVENT_BUFFERS
/* Guest-owned API buffers deliberately straddle distinct 32KiB backing
 * banks. Adjacent sentinel bytes verify the exact output widths. */
static unsigned char bankdata[164000] __attribute__((section(".wbuf"),aligned(1)))={
    [32759]=0xa1,[32800]=0xb1,[65519]=0xa2,[65584]=0xb2,
    [98301]=0xa3,[98330]=0xb3,[131063]=0xa4,[131080]=0xb4,
    [163834]='E',[163835]='v',[163836]='e',[163837]='n',[163838]='t',[163839]='s',
    [163840]='W',[163841]='i',[163842]='t',[163843]='n',[163844]='e',[163845]='s',[163846]='s'
};
#define BANK_CLASS (*(WNDCLASS *)(bankdata+32760))
#define BANK_PAINT (*(PAINTSTRUCT *)(bankdata+65520))
#define BANK_MSG (*(MSG *)(bankdata+98302))
#define BANK_RECT (*(RECT *)(bankdata+131064))
#define BANK_NAME ((const char *)(bankdata+163834))
static void guards(void)
{
    if(bankdata[32759]!=0xa1||bankdata[32800]!=0xb1||bankdata[65519]!=0xa2||bankdata[65584]!=0xb2||
       bankdata[98301]!=0xa3||bankdata[98330]!=0xb3||bankdata[131063]!=0xa4||bankdata[131080]!=0xb4)
        ExitProcess(21);
}
#endif
static void patch(HDC dc,int x,int y,int w,int h,COLORREF rgb)
{
    HBRUSH b=CreateSolidBrush(rgb);
    HGDIOBJ old;
    if(!b)ExitProcess(11);
    old=SelectObject(dc,b);
    if(!old||!PatBlt(dc,x,y,w,h,PATCOPY)||SelectObject(dc,old)!=b||
       !DeleteObject(b))ExitProcess(12);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
#ifdef WIDE_EVENT_BUFFERS
#define ps BANK_PAINT
#define rc BANK_RECT
#else
    PAINTSTRUCT ps;
    RECT rc;
#endif
    HDC d;
    unsigned before;
    if(m==WM_CREATE){if(created||sized)ExitProcess(1);created=1;return 0;}
    if(m==WM_SIZE) {
        if(!created||sized||wp!=0||LOWORD(lp)!=236||HIWORD(lp)!=136)ExitProcess(2);
        if(!GetClientRect(w,&rc)||rc.left||rc.top||rc.right!=236||rc.bottom!=136)ExitProcess(3);
        sized=1;
        if(!InvalidateRect(w,NULL,FALSE))ExitProcess(4);
        return 0;
    }
    if(m==WM_PAINT) {
        if(!sized)ExitProcess(5);
        d=BeginPaint(w,&ps);
        if(!d)ExitProcess(6);
#ifdef WIDE_EVENT_BUFFERS
        if(ps.hdc!=d||ps.rcPaint.left||ps.rcPaint.top||ps.rcPaint.right!=236||
           ps.rcPaint.bottom!=136)ExitProcess(22);
        guards();
#endif
        if(!phase)patch(d,12,94,80,24,RGB(255,255,87)); /* must survive no-erase paint */
        patch(d,35,28,70,60,phase==0?RGB(255,87,87):phase==1?RGB(87,255,255):RGB(255,87,255));
        if(!EndPaint(w,&ps))ExitProcess(7);
        ++painted;
        return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27){if(phase!=2||charcount!=2||keycount!=2)ExitProcess(8);DestroyWindow(w);return 0;}
        if(wp!='A'||keycount!=charcount||keycount>=2||lp!=1)ExitProcess(9);
        ++keycount;return 0;
    }
    if(m==WM_KEYUP)ExitProcess(10); /* no manufactured releases */
    if(m==WM_CHAR) {
        if(keycount!=charcount+1||lp!=1||wp!=(charcount?'A':'a'))ExitProcess(13);
        ++charcount;phase=charcount;before=painted;
        if(!InvalidateRect(w,NULL,FALSE)||!UpdateWindow(w)||painted!=before+1)ExitProcess(14);
        if(!UpdateWindow(w)||painted!=before+1)ExitProcess(15);
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
#ifdef WIDE_EVENT_BUFFERS
#undef ps
#undef rc
#define cls BANK_CLASS
#else
static WNDCLASS cls={0,proc,0,0,0,0,0,0,0,"EventsWitness"};
#endif
void entry(void)
{
    HWND w;
#ifdef WIDE_EVENT_BUFFERS
#define m BANK_MSG
    cls.lpfnWndProc=proc;cls.lpszClassName=BANK_NAME;
    guards();
#else
    MSG m;
#endif
    cls.hInstance=GetModuleHandleA(NULL);
    cls.hbrBackground=GetStockObject(BLACK_BRUSH);
    if(!RegisterClass(&cls))ExitProcess(16);
#ifdef WIDE_EVENT_BUFFERS
    w=CreateWindow(BANK_NAME,"Ordered Win32 events",WS_CAPTION|WS_SYSMENU,
#else
    w=CreateWindow("EventsWitness","Ordered Win32 events",WS_CAPTION|WS_SYSMENU,
#endif
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w||!created||!sized||painted)ExitProcess(17);
    ShowWindow(w,5);
    if(!UpdateWindow(w)||painted!=1||!UpdateWindow(w)||painted!=1)ExitProcess(18);
    while(GetMessage(&m,NULL,0,0)>0) {
        BOOL translated=TranslateMessage(&m);
        if(m.message==WM_KEYDOWN) {
            if(!translated||TranslateMessage(&m))ExitProcess(19);
        } else if(translated)ExitProcess(20);
        DispatchMessage(&m);
    }
#ifdef WIDE_EVENT_BUFFERS
    guards();
#endif
    ExitProcess((UINT)m.wParam);
}
