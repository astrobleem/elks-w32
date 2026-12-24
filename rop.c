/* Original PE32 reversible raster-operation fixture. */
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
extern I32 API SetROP2(U32,I32);
extern I32 API PatBlt(U32,I32,I32,I32,I32,U32);
extern I32 API TextOutA(U32,I32,I32,const char *,I32);
extern I32 API InvalidateRect(U32,const struct RECT *,I32);
extern I32 API DestroyWindow(U32);
extern I32 API DefWindowProcA(U32,U32,U32,I32);
extern void API PostQuitMessage(I32);
extern void API __attribute__((noreturn)) ExitProcess(U32);




#define RGB(r,g,b) ((U32)(r)|((U32)(g)<<8)|((U32)(b)<<16))
#define SRCCOPY 0x00cc0020u
#define PATCOPY 0x00f00021u
#define PATINVERT 0x005a0049u
#define DSTINVERT 0x00550009u
#define BLACKNESS 0x00000042u
#define WHITENESS 0x00ff0062u
static struct PAINTSTRUCT ps;
static struct MSG msg;
static U32 bitmap,phase,applied,blue,red,cyan,whitebrush,nullbrush,blackpen,cpen;
static void __attribute__((noinline)) need(U32 ok,U32 err)
{
    if(!ok)ExitProcess(err);
}
static void __attribute__((noinline)) base(U32 dc,I32 x,I32 y)
{
    if(SetROP2(dc,7)!=13 || SelectObject(dc,blue)!=whitebrush)ExitProcess(20);
    need(PatBlt(dc,x,y,32,64,PATCOPY),21);
    if(SelectObject(dc,red)!=blue)ExitProcess(22);
    need(PatBlt(dc,x+32,y,32,64,PATCOPY),23);
    if(SelectObject(dc,nullbrush)!=red)ExitProcess(24);
    /* These ignore both the selected brush and the binary pen ROP. */
    need(PatBlt(dc,x+4,y+56,8,6,BLACKNESS),25);
    need(PatBlt(dc,x+14,y+56,8,6,WHITENESS),26);
    if(SelectObject(dc,cyan)!=nullbrush)ExitProcess(27);
    need(PatBlt(dc,x+24,y+56,12,6,PATCOPY),28);
    if(SelectObject(dc,whitebrush)!=cyan||SetROP2(dc,13)!=7)ExitProcess(29);
}
static void __attribute__((noinline)) segment(U32 dc,I32 x,I32 y,I32 r,I32 b)
{
    need(MoveToEx(dc,x,y,0),30);
    need(LineTo(dc,r,b),31);
}
static void __attribute__((noinline)) overlay(U32 dc,I32 x,I32 y)
{
    if(SetROP2(dc,7)!=13 || SelectObject(dc,cpen)!=blackpen)ExitProcess(32);
    segment(dc,x+4,y+5,x+22,y+5);
    segment(dc,x+24,y+8,x+38,y+22);
    if(SetROP2(dc,6)!=7 || SetROP2(dc,16)!=0 || SelectObject(dc,blackpen)!=cpen)
        ExitProcess(33);
    /* R2_NOT ignores the black pen color and inverts destination planes. */
    segment(dc,x+58,y+6,x+44,y+6);
    if(SelectObject(dc,cyan)!=whitebrush)ExitProcess(34);
    need(PatBlt(dc,x+22,y+28,20,8,PATINVERT),35);
    if(SelectObject(dc,nullbrush)!=cyan)ExitProcess(36);
    need(PatBlt(dc,x+28,y+40,16,10,DSTINVERT),37);
    need(PatBlt(dc,x,y+22,4,4,PATINVERT),38); /* NULL brush makes no mark */
    need(PatBlt(dc,x,y,0,5,PATCOPY),39);      /* empty rectangle */
    if(PatBlt(dc,x+48,y+44,8,8,0x12345678u))ExitProcess(40);
    if(Rectangle(dc,x+50,y+44,x+60,y+50))ExitProcess(41);
    if(SelectObject(dc,whitebrush)!=nullbrush || SetROP2(dc,13)!=6)ExitProcess(42);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    U32 dc,mem,oldbmp;
    if(m==1) {
        blue=CreateSolidBrush(RGB(0,0,128));need(blue,43);
        red=CreateSolidBrush(RGB(128,0,0));need(red,44);
        cyan=CreateSolidBrush(RGB(0,255,255));need(cyan,45);
        cpen=CreatePen(0,1,RGB(0,255,255));need(cpen,46);
        whitebrush=GetStockObject(0);need(whitebrush,47);
        nullbrush=GetStockObject(5);need(nullbrush,48);
        blackpen=GetStockObject(7);need(blackpen,49);
        return 0;
    }
    if(m==15) {
        dc=BeginPaint(hwnd,&ps);
        mem=CreateCompatibleDC(dc);need(mem,50);
        if(!bitmap){
            bitmap=CreateCompatibleBitmap(dc,64,64);need(bitmap,51);
            oldbmp=SelectObject(mem,bitmap);need(oldbmp,52);
            base(mem,0,0);
        } else {oldbmp=SelectObject(mem,bitmap);need(oldbmp,53);}
        if(applied!=phase) {
            overlay(mem,0,0);++applied; /* redraw on same persistent bitmap */
        }
        if(PatBlt(mem,62,62,4,4,PATCOPY))ExitProcess(54);
        base(dc,130,36);
        if(phase)overlay(dc,130,36);
        if(phase==2)overlay(dc,130,36); /* apply twice on actual screen */
        need(BitBlt(dc,24,36,64,64,mem,0,0,SRCCOPY),55);
        if(SelectObject(mem,oldbmp)!=bitmap||!DeleteDC(mem))ExitProcess(56);
        TextOutA(dc,14,12,"Reversible indexed GDI raster",29);
        TextOutA(dc,24,108,"Memory bitmap",13);
        TextOutA(dc,130,108,"Direct screen",13);
        if(phase==0)TextOutA(dc,14,134,"BASE - A draws",14);
        else if(phase==1)TextOutA(dc,14,134,"DRAW - A erases",15);
        else TextOutA(dc,14,134,"RESTORED - Esc exits",20);
        EndPaint(hwnd,&ps);return 0;
    }
    if(m==0x100) {
        if(wp==27) {
            if(phase!=2||applied!=2)ExitProcess(57);
            DestroyWindow(hwnd);
        } else if(wp=='A'&&phase<2) {
            ++phase;InvalidateRect(hwnd,0,1);
        }
        return 0;
    }
    if(m==0x10){DestroyWindow(hwnd);return 0;}
    if(m==2) {
        need(DeleteObject(bitmap),58);need(DeleteObject(blue),59);
        need(DeleteObject(red),60);need(DeleteObject(cyan),61);
        need(DeleteObject(cpen),62);PostQuitMessage(0);return 0;
    }
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls={0,wndproc,0,0,0,0,0,6,0,"W32Rop"};
void entry(void)
{
    U32 window;
    cls.instance=GetModuleHandleA(0);
    if(!RegisterClassA(&cls))ExitProcess(10);
    window=CreateWindowExA(0,"W32Rop","W32 GDI - Reversible raster",0x00c80000u,
                          120,80,360,210,0,0,cls.instance,0);
    if(!window)ExitProcess(11);
    ShowWindow(window,5);
    while(GetMessageA(&msg,0,0,0)>0)DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
