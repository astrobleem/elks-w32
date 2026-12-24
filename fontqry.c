/* Independently authored PE32 witness: legacy ANSI stock-font queries. */
#include "win32.h"
typedef struct { LONG cx,cy; } SIZE;
extern BOOL WINAPI GetTextExtentPointA(HDC,const char*,int,SIZE*);
extern BOOL WINAPI GetTextExtentPoint32A(HDC,const char*,int,SIZE*);
extern int WINAPI GetTextCharset(HDC);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern int WINAPI SetBkMode(HDC,int);
static struct {
    SIZE old,newer;
    DWORD guard;
} result;
static TEXTMETRIC tm;
static unsigned phase;
static const char counted[4]={'A',' ','9','W'};
static void need(int truth,UINT status){if(!truth)ExitProcess(status);}
static void measure(HDC dc,const char *s,unsigned n)
{
    result.guard=0x1257abcdu;
    need(GetTextExtentPointA(dc,s,n,&result.old)&&GetTextExtentPoint32A(dc,s,n,&result.newer)&&
         result.old.cx==result.newer.cx&&result.old.cy==result.newer.cy&&result.guard==0x1257abcdu,30);
    need(GetTextMetricsA(dc,&tm)&&GetTextCharset(dc)==0&&tm.tmCharSet==GetTextCharset(dc)&&
         tm.tmHeight==result.old.cy&&tm.tmFirstChar==32&&tm.tmLastChar==126,31);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps),mem;
        HGDIOBJ fixed=GetStockObject(SYSTEM_FIXED_FONT),sys=GetStockObject(13);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        LONG width;
        need(dc&&fixed&&sys&&b,32);
        if(!phase) {
            measure(dc,"II",2);width=result.old.cx;
            measure(dc,"WW",2);need(result.old.cx>width,33);
            need(GetTextCharset(0)==1&&GetTextCharset(99)==1,34);
            result.old.cx=123;result.old.cy=456;
            need(!GetTextExtentPointA(99,"W",1,&result.old)&&!GetTextExtentPointA(dc,"W",-1,&result.old)&&
                 !GetTextExtentPointA(dc,"W",121,&result.old)&&result.old.cx==123&&result.old.cy==456,35);
            mem=CreateCompatibleDC(dc);need(!!mem,36);
            need(SelectObject(mem,fixed)==sys,37);
            measure(mem,counted,3);need(result.old.cx==18&&result.old.cy==13&&tm.tmAveCharWidth==6,38);
            measure(dc,"WW",2);need(result.old.cx>width,39);
            need(SelectObject(mem,sys)==fixed&&DeleteDC(mem),40);
            need(GetTextCharset(mem)==1,41);
#ifdef BAD_METRIC_OUTPUT
            GetTextExtentPointA(dc,"ABC",3,(SIZE*)1);ExitProcess(99);
#elif defined(BAD_METRIC_TEXT)
            GetTextExtentPointA(dc,"\n",1,&result.old);ExitProcess(99);
#endif
        }
        need(SelectObject(dc,fixed)==sys,42);
        measure(dc,counted,4);need(result.old.cx==24&&result.old.cy==13,43);
        old=SelectObject(dc,b);
        need(old&&SetBkMode(dc,1)==2&&PatBlt(dc,12,20,result.old.cx,result.old.cy,PATCOPY)&&
             TextOutA(dc,12,20,counted,4),44);
        if(phase){
            measure(dc,"Wide query",10);
            need(result.old.cx==60&&result.old.cy==13&&PatBlt(dc,12,40,result.old.cx,result.old.cy,PATCOPY)&&
                 TextOutA(dc,12,40,"Wide query",10),45);
        }
        need(SelectObject(dc,old)==b&&SelectObject(dc,sys)==fixed&&DeleteObject(b)&&EndPaint(w,&ps),46);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp==27){need(phase==1,47);DestroyWindow(w);}
        else if(wp=='A'){phase=1;InvalidateRect(w,NULL,FALSE);}
        return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"FontQuery"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,48);
    w=CreateWindow("FontQuery","Stock-font legacy extent",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(!!w,49);ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
