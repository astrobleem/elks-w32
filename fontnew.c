/* Original PE32 logical font request, selection, actual raster/metric
   equivalence and owned object lifetime witness. */
#include "win32.h"
typedef struct { LONG cx,cy; } SIZE;
extern HFONT WINAPI CreateFontA(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,const char*);
extern HDC WINAPI GetDC(HWND);
extern int WINAPI ReleaseDC(HWND,HDC);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern BOOL WINAPI GetTextExtentPointA(HDC,const char*,int,SIZE*);
extern BOOL WINAPI GetTextExtentPoint32A(HDC,const char*,int,SIZE*);
extern int WINAPI GetTextCharset(HDC);
extern LONG WINAPI TabbedTextOutA(HDC,int,int,const char*,int,int,const int*,int);
extern BOOL WINAPI PatBlt(HDC,int,int,int,int,DWORD);
extern int WINAPI SetBkMode(HDC,int);
#define PACK(w,h) ((DWORD)(w)|((DWORD)(h)<<16))
static HFONT fixeda,fixedb,variable,stale,spare;
static HGDIOBJ sys,stockfixed;
static unsigned phase;
static SIZE size,other;
static TEXTMETRIC tm;
static const char noend[32]="AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static HFONT font(int h,int w,int weight,DWORD pitch,const char *face)
{
    return CreateFontA(h,w,0,0,weight,0,0,0,0,0,0,0,pitch,face);
}
static void measure(HDC dc,int fixed)
{
    volatile unsigned pitch;
    need(GetTextExtentPointA(dc,"IWWi",4,&size)&&GetTextExtentPoint32A(dc,"IWWi",4,&other)&&
         size.cx==other.cx&&size.cy==other.cy&&GetTextMetricsA(dc,&tm)&&GetTextCharset(dc)==0,10);
    need(tm.tmHeight==size.cy&&tm.tmWeight==400&&tm.tmCharSet==0&&tm.tmHeight==13,11);
    pitch=tm.tmPitchAndFamily;
    if(fixed)need(pitch==0&&size.cx==24&&tm.tmAveCharWidth==6,12);
    else need(pitch==1,44);
}
static LRESULT WINAPI proc(HWND win,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC dc=BeginPaint(win,&ps),mem;
        HBITMAP bmp;HGDIOBJ oldbmp;
        LONG variable_width;
        need(dc&&SelectObject(dc,fixeda)==sys,13);
        need(!SelectObject(dc,stale)&&!DeleteObject(fixeda),14);
        measure(dc,1);
        SetBkColor(dc,RGB(87,255,255));SetTextColor(dc,RGB(0,0,0));
        need(TextOutA(dc,12,20,"Font",4),15);
        need(SelectObject(dc,variable)==fixeda,16);measure(dc,0);variable_width=size.cx;
        SetBkColor(dc,RGB(255,255,87));need(TextOutA(dc,12,40,"IWWi",4),17);
        need(SelectObject(dc,sys)==variable,18);measure(dc,0);need(size.cx==variable_width,19);
        need(TextOutA(dc,12,60,"IWWi",4),20);
        need(SelectObject(dc,fixeda)==sys,21);SetBkColor(dc,RGB(87,255,255));
        need(TabbedTextOutA(dc,12,80,"A\tB",3,0,0,0)==PACK(42,13),22);
        mem=CreateCompatibleDC(dc);bmp=CreateCompatibleBitmap(dc,32,16);
        need(mem&&bmp&&(oldbmp=SelectObject(mem,bmp))!=0,23);
        need(SelectObject(mem,fixedb)==sys,24);measure(mem,1);measure(dc,1);
        need(!DeleteObject(fixedb)&&!DeleteObject(fixeda),25);
        SetBkColor(mem,RGB(87,255,255));SetTextColor(mem,RGB(0,0,0));
        need(TextOutA(mem,0,0,"Font",4)&&BitBlt(dc,12,100,24,13,mem,0,0,SRCCOPY),26);
        need(SelectObject(mem,oldbmp)==bmp&&DeleteObject(bmp)&&DeleteDC(mem),27);
        need(SelectObject(dc,sys)==fixeda&&EndPaint(win,&ps),28);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'&&!phase){phase=1;InvalidateRect(win,NULL,TRUE);return 0;}
        if(wp==27&&phase){DestroyWindow(win);return 0;}
        ExitProcess(29);
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(win,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"NewFont"};
void entry(void)
{
    HWND w;MSG msg;HDC display;
#ifdef BAD_FACE
    font(0,0,400,0,(const char*)1);ExitProcess(99);
#endif
    need(!font(14,0,400,0,"Fixedsys")&&!font(13,7,400,0,"Fixedsys")&&
         !font(0,0,700,0,"Fixedsys")&&!font(0,0,400,0,"Arial")&&
         !font(0,0,400,2,"Fixedsys")&&!font(0,0,400,0,noend),30);
    need(!CreateFontA(0,0,1,0,400,0,0,0,0,0,0,0,0,"System")&&
         !CreateFontA(0,0,0,0,400,1,0,0,0,0,0,0,0,"System"),31);
    fixeda=font(0,0,400,0x31,"Fixedsys");
    fixedb=font(-13,6,400,1,"SystemFixed");
    variable=font(13,0,0,0x22,"System");
    stale=font(0,0,0,2,NULL);
    need(fixeda&&fixedb&&variable&&stale&&fixeda!=fixedb&&fixedb!=variable&&variable!=stale,32);
    need(!font(0,0,0,0,"System")&&DeleteObject(stale)&&!DeleteObject(stale),33);
    spare=font(0,0,0,0x22,NULL);
    need(spare&&spare!=stale&&!font(0,0,0,0,"System"),34);
    sys=GetStockObject(13);stockfixed=GetStockObject(SYSTEM_FIXED_FONT);
    need(sys&&stockfixed&&fixeda!=stockfixed&&variable!=sys,35);
    display=GetDC(NULL);need(display!=0&&SelectObject(display,fixeda)==sys,36);
    measure(display,1);need(!DeleteObject(fixeda),37);
    need(SelectObject(display,variable)==fixeda,38);measure(display,0);
    need(SelectObject(display,sys)==variable&&ReleaseDC(NULL,display),39);
    need(!SelectObject(display,fixeda),40);
    cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,41);
    w=CreateWindow("NewFont","Owned logical raster fonts",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(w!=0,42);ShowWindow(w,5);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    need(DeleteObject(fixeda)&&DeleteObject(fixedb)&&DeleteObject(variable)&&!DeleteObject(stale),43);
    /* The fifth live logical object is deliberately left to process cleanup. */
    ExitProcess((UINT)msg.wParam);
}
