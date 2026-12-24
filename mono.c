/* Real 1-bit mask fixture. All pixels are authored via ordinary PE32 GDI
 * calls; the test observes the guest framebuffer, not a rendered mock-up. */
#include "win32.h"
#define PATINVERT 0x005a0049u
#define R2_XORPEN 7
static HBITMAP mask;
static unsigned phase;
static void need(UINT ok,UINT code){if(!ok)ExitProcess(code);}
static void line(HDC d,int x,int y,int tx,int ty)
{
    need(MoveTo(d,x,y),30);need(LineTo(d,tx,ty),31);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    PAINTSTRUCT ps;
    HDC d,mem;
    HGDIOBJ old,pen,b;
    HBITMAP tiny;
    static const RECT r={2,2,10,10};
    if(m==WM_PAINT) {
        d=BeginPaint(w,&ps);need(d,1);
        mem=CreateCompatibleDC(d);need(mem,2);
        if(!mask) {
            if(CreateBitmap(65,1,1,1,NULL)||CreateBitmap(4,4,1,4,NULL)||
               CreateBitmap(4,4,1,1,&r))ExitProcess(3);
            tiny=CreateBitmap(0,8,1,1,NULL);need(tiny,4);
            old=SelectObject(mem,tiny);need(old,5);
            need(PatBlt(mem,0,0,1,1,WHITENESS),6);
            if(PatBlt(mem,0,0,2,1,WHITENESS)||DeleteObject(tiny))ExitProcess(7);
            need(SelectObject(mem,old)==tiny&&DeleteObject(tiny),8);
            mask=CreateBitmap(32,24,1,1,NULL);need(mask,9);
            if(CreateBitmap(1,1,1,1,NULL)||SelectObject(d,mask))ExitProcess(10);
            old=SelectObject(mem,mask);need(old,11);
            if(DeleteObject(mask)||PatBlt(mem,31,23,2,1,WHITENESS))ExitProcess(12);
            need(PatBlt(mem,0,0,32,24,BLACKNESS),13);
            need(FillRect(mem,&r,GetStockObject(WHITE_BRUSH)),14);
            pen=SelectObject(mem,GetStockObject(WHITE_PEN));need(pen,15);
            line(mem,0,1,31,1);
            need(SetPixel(mem,31,1,RGB(255,255,255))==RGB(255,255,255),16);
            line(mem,0,0,20,20);
            need(SetROP2(mem,R2_NOT)==R2_COPYPEN,17);
            line(mem,1,20,25,20);line(mem,1,20,25,20); /* restore */
            line(mem,1,22,25,22); /* invert on */
            need(SetROP2(mem,R2_COPYPEN)==R2_NOT,18);
            need(SelectObject(mem,pen)==GetStockObject(WHITE_PEN),19);
            b=SelectObject(mem,GetStockObject(WHITE_BRUSH));need(b,20);
            need(PatBlt(mem,5,5,4,4,PATINVERT),21);
            need(SelectObject(mem,b)==GetStockObject(WHITE_BRUSH),22);
            need(PatBlt(mem,16,8,5,3,DSTINVERT),23);
        } else {old=SelectObject(mem,mask);need(old,24);}
        /* Source DC colors deliberately differ from destination colors. */
        SetTextColor(mem,RGB(255,255,255));SetBkColor(mem,RGB(0,0,0));
        SetTextColor(d,RGB(255,87,255));SetBkColor(d,RGB(87,255,255));
        need(BitBlt(d,12,12,32,24,mem,0,0,SRCCOPY),25);
        need(BitBlt(d,52,12,16,12,mem,4,4,SRCCOPY),26);
        if(BitBlt(d,52,12,16,12,mem,28,4,SRCCOPY))ExitProcess(27);
        b=CreateSolidBrush(RGB(0,0,168));need(b,28);
        pen=SelectObject(d,b);need(pen,29);
        need(PatBlt(d,12,52,32,24,PATCOPY),32);
        need(SelectObject(d,pen)==b&&DeleteObject(b),33);
        SetTextColor(d,RGB(0,0,0));SetBkColor(d,RGB(255,255,255));
        if(phase)need(BitBlt(d,12,52,32,24,mem,0,0,SRCINVERT),34);
        if(phase==2)need(BitBlt(d,12,52,32,24,mem,0,0,SRCINVERT),35);
        need(SelectObject(mem,old)==mask&&DeleteDC(mem),36);
        need(EndPaint(w,&ps),37);return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27){if(phase!=2)ExitProcess(38);DestroyWindow(w);return 0;}
        if(wp=='A'&&phase<2){++phase;InvalidateRect(w,NULL,TRUE);}
        return 0;
    }
    if(m==WM_DESTROY){need(DeleteObject(mask),39);if(DeleteObject(mask))ExitProcess(40);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"MonoWitness"};
void entry(void)
{
    HWND w;
    MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(41);
    w=CreateWindow("MonoWitness","Real monochrome GDI mask",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(42);
    ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
