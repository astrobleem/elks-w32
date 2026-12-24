/* Original PE32 polygon and polyline fixture for table artwork. */
typedef unsigned U32;
typedef int I32;
typedef I32 (__attribute__((stdcall)) *WNDPROC)(U32,U32,U32,I32);
struct WNDCLASSA { U32 style; WNDPROC proc; I32 cls_extra, wnd_extra;
                   U32 instance, icon, cursor, background; const char *menu, *name; };
struct RECT { I32 l, t, r, b; };
struct PAINTSTRUCT { U32 dc; I32 erase; struct RECT rect; I32 restore, update;
                     unsigned char reserved[32]; };
struct MSG { U32 hwnd, message, wp; I32 lp; U32 time; I32 x, y; U32 lprivate; };
#define API __attribute__((stdcall))
extern U32 API GetModuleHandleA(const char *);
extern U32 API RegisterClassA(const struct WNDCLASSA *);
extern U32 API CreateWindowExA(U32, const char *, const char *, U32, I32, I32,
                              I32, I32, U32,U32,U32,U32);
extern I32 API ShowWindow(U32,I32);
extern I32 API GetMessageA(struct MSG *, U32,U32,U32);
extern I32 API DispatchMessageA(const struct MSG *);
extern U32 API BeginPaint(U32,struct PAINTSTRUCT *);
extern I32 API EndPaint(U32,const struct PAINTSTRUCT *);
extern U32 API CreateCompatibleDC(U32);
extern U32 API CreateCompatibleBitmap(U32,I32,I32);
extern U32 API SelectObject(U32,U32);
extern I32 API DeleteDC(U32);
extern I32 API BitBlt(U32,I32,I32,I32,I32,U32,I32,I32,U32);
extern U32 API CreateSolidBrush(U32);
extern I32 API DeleteObject(U32);
extern I32 API FillRect(U32,const struct RECT*,U32);
extern U32 API CreatePen(I32,I32,U32);
extern U32 API GetStockObject(I32);
struct POINT { I32 x,y; };
extern I32 API MoveToEx(U32,I32,I32,struct POINT*);
extern I32 API LineTo(U32,I32,I32);
extern I32 API Rectangle(U32,I32,I32,I32,I32);
extern I32 API Ellipse(U32,I32,I32,I32,I32);
extern I32 API Polygon(U32,const struct POINT*,I32);
extern I32 API Polyline(U32,const struct POINT*,I32);
extern I32 API TextOutA(U32,I32,I32,const char *,I32);
extern I32 API InvalidateRect(U32,const struct RECT *,I32);
extern I32 API DestroyWindow(U32);
extern I32 API DefWindowProcA(U32,U32,U32,I32);
extern void API PostQuitMessage(I32);
extern void API __attribute__((noreturn)) ExitProcess(U32);



#define RGB(r,g,b) ((U32)(r)|((U32)(g)<<8)|((U32)(b)<<16))
#define SRCCOPY 0x00cc0020u
static struct PAINTSTRUCT ps;
static struct MSG msg;
static struct POINT oldpoint;
static const struct RECT whole={0,0,64,64};
static const struct POINT concave[]={{4,4},{25,4},{25,9},{12,9},{12,23},{4,23}};
static const struct POINT tri[]={{34,4},{57,18},{34,25}};
static const struct POINT crossed[]={{6,30},{26,50},{6,50},{26,30}};
static const struct POINT path[]={{36,32},{54,32},{54,46},{44,56}};
static const struct POINT empty[]={{2,56},{9,56},{9,63}};
static const struct POINT invalid[]={{0,0},{10,10},{64,10}};
static const struct POINT tower[]={
    {130,96},{130,62},{136,62},{136,52},{144,52},{144,62},{152,62},{152,47},
    {160,39},{168,47},{168,62},{176,62},{176,52},{184,52},{184,96}
};
static void __attribute__((noinline)) need(U32 ok,U32 error)
{
    if(!ok)ExitProcess(error);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    U32 dc,mem,bmp,oldbmp,blackpen,whitebrush,nullpen,nullbrush;
    U32 navy,yellow,pink,cyan,cpen,ypen;
    if(m==15) {
        dc=BeginPaint(hwnd,&ps);
        mem=CreateCompatibleDC(dc);need(mem,20);
        bmp=CreateCompatibleBitmap(dc,64,64);need(bmp,21);
        oldbmp=SelectObject(mem,bmp);need(oldbmp,22);
        navy=CreateSolidBrush(RGB(0,0,128));need(navy,23);
        yellow=CreateSolidBrush(RGB(255,255,0));need(yellow,24);
        pink=CreateSolidBrush(RGB(255,0,255));need(pink,25);
        cyan=CreateSolidBrush(RGB(0,255,255));need(cyan,26);
        cpen=CreatePen(0,1,RGB(0,255,255));need(cpen,27);
        ypen=CreatePen(0,0,RGB(255,255,0));need(ypen,28);
        blackpen=GetStockObject(7);whitebrush=GetStockObject(0);
        nullpen=GetStockObject(8);nullbrush=GetStockObject(5);
        need(blackpen,29);need(whitebrush,30);need(nullpen,31);need(nullbrush,32);
        need(FillRect(mem,&whole,navy),33);
        need(MoveToEx(mem,32,30,&oldpoint),34);
        if(oldpoint.x||oldpoint.y)ExitProcess(35);
        if(SelectObject(mem,nullpen)!=blackpen||SelectObject(mem,yellow)!=whitebrush)
            ExitProcess(36);
        need(Polygon(mem,concave,6),37);
        if(SelectObject(mem,cpen)!=nullpen||SelectObject(mem,pink)!=yellow)
            ExitProcess(38);
        need(Polygon(mem,tri,3),39);
        if(SelectObject(mem,nullpen)!=cpen||SelectObject(mem,cyan)!=pink)
            ExitProcess(40);
        need(Polygon(mem,crossed,4),41);
        if(SelectObject(mem,ypen)!=nullpen||SelectObject(mem,pink)!=cyan)
            ExitProcess(42);
        need(Polyline(mem,path,4),43);
        if(SelectObject(mem,nullpen)!=ypen||SelectObject(mem,nullbrush)!=pink)
            ExitProcess(44);
        need(Polygon(mem,empty,3),45);
        /* Count and coordinate failures cannot draw anything. */
        if(Polygon(mem,concave,2)||Polyline(mem,concave,1)||
           Polygon(mem,concave,33)||Polygon(mem,invalid,3)) ExitProcess(46);
        need(MoveToEx(mem,1,1,&oldpoint),47);
        if(oldpoint.x!=32||oldpoint.y!=30)ExitProcess(48);
        if(SelectObject(dc,nullpen)!=blackpen||SelectObject(dc,pink)!=whitebrush)
            ExitProcess(49);
        need(Polygon(dc,tower,15),50);
        if(SelectObject(dc,blackpen)!=nullpen||SelectObject(dc,whitebrush)!=pink)
            ExitProcess(51);
        need(BitBlt(dc,24,36,64,64,mem,0,0,SRCCOPY),52);
        if(SelectObject(mem,blackpen)!=nullpen||SelectObject(mem,whitebrush)!=nullbrush||
            SelectObject(mem,oldbmp)!=bmp) ExitProcess(53);
        need(DeleteDC(mem),54);need(DeleteObject(bmp),55);
        need(DeleteObject(navy),56);need(DeleteObject(yellow),57);
        need(DeleteObject(pink),58);need(DeleteObject(cyan),59);
        need(DeleteObject(cpen),60);need(DeleteObject(ypen),61);
        TextOutA(dc,14,12,"Polygon and polyline",20);
        TextOutA(dc,20,108,"Even/odd fill",13);
        TextOutA(dc,120,108,"15-point silhouette",19);
        TextOutA(dc,14,138,"Esc exits",9);
        EndPaint(hwnd,&ps);return 0;
    }
    if(m==0x100&&wp==27){DestroyWindow(hwnd);return 0;}
    if(m==0x10){DestroyWindow(hwnd);return 0;}
    if(m==2){PostQuitMessage(0);return 0;}
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls={0,wndproc,0,0,0,0,0,6,0,"W32Polygon"};
void entry(void)
{
    U32 window;
    cls.instance=GetModuleHandleA(0);
    if(!RegisterClassA(&cls))ExitProcess(10);
    window=CreateWindowExA(0,"W32Polygon","W32 GDI - Shapes",0x00c80000u,
                          120,80,330,210,0,0,cls.instance,0);
    if(!window)ExitProcess(11);
    ShowWindow(window,5);
    while(GetMessageA(&msg,0,0,0)>0)DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
