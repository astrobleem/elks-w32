/* Original PE32 witness for painted, counted ANSI tab stops. */
#include "win32.h"
typedef struct { LONG cx,cy; } SIZE;
extern LONG WINAPI TabbedTextOutA(HDC,int,int,const char*,int,int,const int*,int);
extern BOOL WINAPI GetTextExtentPoint32A(HDC,const char*,int,SIZE*);
extern BOOL WINAPI PatBlt(HDC,int,int,int,int,DWORD);
extern int WINAPI SetBkMode(HDC,int);
#define PACK(w,h) ((DWORD)(w)|((DWORD)(h)<<16))
static const char counted[5]={'A','\t','B','\t','C'};
static const int repeat=20,wide=60,stops[3]={24,65,95},unsorted[2]={40,39},zero=0;
static SIZE ww,ii;static unsigned phase;
static void need(int b,UINT status){if(!b)ExitProcess(status);}
static LRESULT WINAPI proc(HWND win,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC dc=BeginPaint(win,&ps),mem;
        HGDIOBJ fixed=GetStockObject(SYSTEM_FIXED_FONT),sys=GetStockObject(13),old,oldbmp;
        HBRUSH magenta=CreateSolidBrush(RGB(255,87,255)),green=CreateSolidBrush(RGB(87,255,87));
        HBITMAP bmp;
        DWORD got;
        need(dc&&fixed&&sys&&magenta&&green,40);
        need(SelectObject(dc,fixed)==sys,41);
        SetTextColor(dc,RGB(0,0,0));SetBkColor(dc,RGB(87,255,255));
        need(TabbedTextOutA(dc,12,20,counted,5,0,0,0)==PACK(90,13),42);
        /* Repeated interval with explicit origin and transparent tab gaps. */
        old=SelectObject(dc,magenta);need(old&&PatBlt(dc,12,40,44,13,PATCOPY),43);
        need(SetBkMode(dc,1)==2,44);
        need(TabbedTextOutA(dc,12,40,"AB\tC\tD",6,1,&repeat,10)==PACK(44,13),45);
        need(SelectObject(dc,old)==magenta,46);
        need(SetBkMode(dc,2)==1,47);
        need(TabbedTextOutA(dc,12,60,"A\t\tB\tC",6,3,stops,12)==PACK(101,13),48);
        /* Exact tab boundary and trailing tab both count in opaque extent. */
        need(TabbedTextOutA(dc,48,80,"\tA\t",3,0,0,0)==PACK(96,13),49);
        /* Unsupported geometry or stops must not draw the earlier valid run. */
        need(!TabbedTextOutA(dc,12,100,"A\t\t\t\tB",6,3,stops,12),50);
        need(!TabbedTextOutA(dc,12,100,"A",1,2,unsorted,0),51);
        need(!TabbedTextOutA(dc,12,100,"A",1,1,&zero,0),52);
        need(!TabbedTextOutA(dc,12,100,"A",1,0,&repeat,0),53);
        need(!TabbedTextOutA(dc,12,100,"A",1,-1,0,0),54);
        need(!TabbedTextOutA(dc,12,100,"A",-1,0,0,0),55);
        need(!TabbedTextOutA(dc,277,100,"A",1,0,0,0),56);
        need(!TabbedTextOutA(99,12,100,"A",1,0,0,0),57);
        need(!TabbedTextOutA(dc,12,100,"A\n",2,0,0,0),58);
        need(!TabbedTextOutA(dc,12,100,"A",1,0,0,13),59);
#ifdef BAD_TAB_STRING
        TabbedTextOutA(dc,12,100,(const char*)1,1,0,0,0);ExitProcess(99);
#elif defined(BAD_TAB_STOPS)
        TabbedTextOutA(dc,12,100,"A\t",2,1,(const int*)1,0);ExitProcess(99);
#endif
        /* Perform the same layout in the real color memory DC, then blit. */
        mem=CreateCompatibleDC(dc);bmp=CreateCompatibleBitmap(dc,64,20);
        need(mem&&bmp,60);
        oldbmp=SelectObject(mem,bmp);need(oldbmp!=0,61);
        need(SelectObject(mem,fixed)==sys,62);
        old=SelectObject(mem,green);need(old&&PatBlt(mem,0,0,64,20,PATCOPY),63);
        SetBkColor(mem,RGB(87,255,255));SetTextColor(mem,RGB(0,0,0));
        need(TabbedTextOutA(mem,12,0,"AB\tC\tD",6,1,&repeat,10)==PACK(44,13),64);
        need(BitBlt(dc,12,120,64,20,mem,0,0,SRCCOPY),65);
        need(SelectObject(mem,old)==green,66);
        need(SelectObject(mem,oldbmp)==bmp,67);
        need(DeleteObject(bmp)&&DeleteDC(mem),68);
        if(phase){
            need(SelectObject(dc,sys)==fixed,69);
            need(GetTextExtentPoint32A(dc,"WW",2,&ww),70);
            need(GetTextExtentPoint32A(dc,"I",1,&ii),71);
            need(ww.cx<48&&ii.cx>0&&ww.cy==ii.cy,72);
            got=TabbedTextOutA(dc,12,160,"WW\tI",4,1,&wide,0);
            need(got==PACK(48+ii.cx,ii.cy),73);
            /* Different calls with the same origin retain 48px default grid. */
            need(SelectObject(dc,fixed)==sys,74);
            need(TabbedTextOutA(dc,12,180,"A\t",2,0,0,0)==PACK(36,13),75);
            need(TabbedTextOutA(dc,48,180,"B\tC",3,0,0,0)==PACK(54,13),76);
        }
        need(DeleteObject(green)&&DeleteObject(magenta)&&EndPaint(win,&ps),77);
        return 0;
    }
    if(m==WM_KEYDOWN){if(wp==27){need(phase==1,78);DestroyWindow(win);}
        else if(wp=='A'){phase=1;InvalidateRect(win,NULL,FALSE);}return 0;}
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(win,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"TabText"};
void entry(void)
{
    HWND w; MSG m;
    cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,79);
    w=CreateWindow("TabText","Tabbed text alignment",WS_CAPTION|WS_SYSMENU,88,74,280,250,NULL,NULL,cls.hInstance,NULL);
    need(w!=0,80);ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
