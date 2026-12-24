/* Original PE32 GDI geometry fixture. */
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
static struct POINT point;
static void __attribute__((noinline)) need(U32 ok,U32 error)
{
    if (!ok) ExitProcess(error);
}
static void __attribute__((noinline)) move(U32 dc,I32 x,I32 y)
{
    need(MoveToEx(dc,x,y,0),40);
}
static void __attribute__((noinline)) line(U32 dc,I32 x,I32 y)
{
    need(LineTo(dc,x,y),41);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    U32 dc,mem,bmp,oldbmp,ink,pink,pen3,pen4,blue,yellow;
    U32 blackpen,whitebrush,nullpen,nullbrush;
    static const struct RECT bounds={0,0,64,64};
    if (m==15) {
        dc=BeginPaint(hwnd,&ps);
        mem=CreateCompatibleDC(dc);
        need(mem,20);
        bmp=CreateCompatibleBitmap(dc,64,64);
        need(bmp,21);
        oldbmp=SelectObject(mem,bmp);
        need(oldbmp,22);
        ink=CreatePen(0,1,RGB(0,255,255));
        pink=CreatePen(0,0,RGB(255,0,255));
        pen3=CreatePen(0,1,RGB(0,0,0));
        pen4=CreatePen(0,1,RGB(255,255,255));
        need(ink,23);need(pink,24);need(pen3,25);need(pen4,26);
        if (CreatePen(0,1,RGB(255,0,0))) ExitProcess(27);
        need(DeleteObject(pen3),28);
        need(DeleteObject(pen4),29);
        if (CreatePen(1,1,0) || CreatePen(0,2,0)) ExitProcess(30);
        blue=CreateSolidBrush(RGB(0,0,128));
        yellow=CreateSolidBrush(RGB(255,255,0));
        blackpen=GetStockObject(7);
        whitebrush=GetStockObject(0);
        nullpen=GetStockObject(8);
        nullbrush=GetStockObject(5);
        need(blue,31);need(yellow,32);need(blackpen,33);
        need(whitebrush,34);need(nullpen,35);need(nullbrush,36);
        if (GetStockObject(99)) ExitProcess(37);
        need(FillRect(mem,&bounds,blue),38);
        if (SelectObject(mem,ink)!=blackpen || DeleteObject(ink)) ExitProcess(39);
        need(MoveToEx(mem,5,5,&point),40);
        if (point.x || point.y) ExitProcess(42);
        line(mem,19,5);line(mem,19,14);
        need(MoveToEx(mem,30,5,&point),43);
        if (point.x!=19 || point.y!=14) ExitProcess(44);
        line(mem,20,5);
        move(mem,6,10);line(mem,12,16);
        move(mem,15,16);line(mem,12,13);
        move(mem,36,9);line(mem,46,13);
        move(mem,60,19);line(mem,56,9);
        move(mem,8,18);line(mem,8,18); /* same point must draw nothing */
        if (SelectObject(mem,nullpen)!=ink) ExitProcess(45);
        move(mem,2,20);line(mem,10,20); /* no drawing, but position advances */
        if (SelectObject(mem,pink)!=nullpen || SelectObject(mem,yellow)!=whitebrush ||
            DeleteObject(yellow)) ExitProcess(46);
        need(Rectangle(mem,5,23,24,39),47);
        if (SelectObject(mem,nullbrush)!=yellow) ExitProcess(48);
        need(Rectangle(mem,30,23,48,39),49);
        if (SelectObject(mem,nullpen)!=pink || SelectObject(mem,yellow)!=nullbrush)
            ExitProcess(50);
        need(Rectangle(mem,50,25,58,35),51);
        if (SelectObject(mem,ink)!=nullpen) ExitProcess(52);
        need(Ellipse(mem,5,43,25,61),53); /* even x even */
        if (SelectObject(mem,nullbrush)!=yellow) ExitProcess(54);
        need(Ellipse(mem,29,43,46,60),55); /* odd x odd */
        if (SelectObject(mem,nullpen)!=ink || SelectObject(mem,yellow)!=nullbrush)
            ExitProcess(56);
        need(Ellipse(mem,50,43,60,57),57);
        if (Rectangle(mem,62,62,65,65) || Ellipse(mem,5,5,5,10)) ExitProcess(58);
        need(MoveToEx(mem,1,1,&point),59);
        if (point.x!=10 || point.y!=20) ExitProcess(60);
        /* Direct drawing on independent window DC. Its current point starts
         * at (0,0), independent of the preceding memory DC calls. */
        if (SelectObject(dc,pink)!=blackpen) ExitProcess(61);
        need(MoveToEx(dc,130,40,&point),62);
        if (point.x || point.y) ExitProcess(63);
        line(dc,150,40);
        move(dc,130,80);line(dc,230,120); /* four bounded point batches */
        if (SelectObject(dc,blackpen)!=pink) ExitProcess(64);
        need(BitBlt(dc,24,36,64,64,mem,0,0,SRCCOPY),65);
        if (SelectObject(mem,whitebrush)!=yellow || SelectObject(mem,blackpen)!=nullpen ||
            SelectObject(mem,oldbmp)!=bmp) ExitProcess(66);
        need(DeleteDC(mem),67);
        need(DeleteObject(bmp),68);
        need(DeleteObject(blue),69);
        need(DeleteObject(yellow),70);
        need(DeleteObject(ink),71);
        need(DeleteObject(pink),72);
        if (DeleteObject(ink)) ExitProcess(73);
        TextOutA(dc,14,12,"GDI geometry",12);
        TextOutA(dc,24,110,"Pen, brush, ellipse",19);
        TextOutA(dc,114,56,"LineTo excludes end",19);
        TextOutA(dc,14,134,"Esc exits",9);
        EndPaint(hwnd,&ps);
        return 0;
    }
    if (m==0x100 && wp==27) { DestroyWindow(hwnd);return 0; }
    if (m==0x10) { DestroyWindow(hwnd);return 0; }
    if (m==2) { PostQuitMessage(0);return 0; }
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls={0,wndproc,0,0,0,0,0,6,0,"W32Geometry"};
void entry(void)
{
    U32 window;
    cls.instance=GetModuleHandleA(0);
    if (!RegisterClassA(&cls)) ExitProcess(10);
    window=CreateWindowExA(0,"W32Geometry","W32 GDI - Geometry",0x00c80000u,
                          120,80,330,198,0,0,cls.instance,0);
    if (!window) ExitProcess(11);
    ShowWindow(window,5);
    while (GetMessageA(&msg,0,0,0)>0) DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
