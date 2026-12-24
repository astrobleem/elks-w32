/* Original PE32 arcade game: a timer-driven, silent paddle rally. */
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
extern I32 API TextOutA(U32,I32,I32,const char *,I32);
extern I32 API InvalidateRect(U32,const struct RECT *,I32);
extern I32 API DestroyWindow(U32);
extern I32 API DefWindowProcA(U32,U32,U32,I32);
extern void API PostQuitMessage(I32);
extern void API __attribute__((noreturn)) ExitProcess(U32);

extern U32 API SetTimer(U32,U32,U32,U32);
extern I32 API KillTimer(U32,U32);
extern U32 API CreateSolidBrush(U32);
extern I32 API DeleteObject(U32);
extern I32 API FillRect(U32,const struct RECT*,U32);
#define RGB(r,g,b) ((U32)(r)|((U32)(g)<<8)|((U32)(b)<<16))

static struct PAINTSTRUCT ps;
static struct MSG msg;
static U32 field, rails, paddlebrush, light, white;
static I32 paddle = 144, bx = 172, by = 251, dx = 0, dy = -10;
static unsigned active, hits, missed;
static const char *const scores[] = {
    "Score: 000","Score: 010","Score: 020","Score: 030","Score: 040",
    "Score: 050","Score: 060","Score: 070","Score: 080","Score: 090"
};
static void __attribute__((noinline))
box(U32 dc,I32 l,I32 t,I32 r,I32 b,U32 brush)
{
    struct RECT rc;
    rc.l=l; rc.t=t; rc.r=r; rc.b=b;
    FillRect(dc,&rc,brush);
}
static void __attribute__((noinline))
draw(U32 hwnd)
{
    U32 dc=BeginPaint(hwnd,&ps);
    box(dc,20,25,326,296,field);
    box(dc,20,25,326,29,rails);
    box(dc,20,25,24,296,rails);
    box(dc,322,25,326,296,rails);
    /* Three decorative stripes near the top, not collision targets. */
    box(dc,55,44,111,48,light);
    box(dc,145,44,201,48,light);
    box(dc,235,44,291,48,light);
    box(dc,paddle,277,paddle+56,286,paddlebrush);
    /* A small pixel-art ball, composed of three filled spans. */
    box(dc,bx-3,by-5,bx+3,by+5,white);
    box(dc,bx-5,by-3,bx+5,by+3,white);
    TextOutA(dc,342,25,"PADDLE RALLY",12);
    TextOutA(dc,342,50,scores[hits],10);
    TextOutA(dc,342,82,"A/L   Move",10);
    TextOutA(dc,342,100,"Space Serve",11);
    TextOutA(dc,342,118,"Esc   Exit",10);
    if (active) TextOutA(dc,342,170,"IN PLAY",7);
    else if (missed) TextOutA(dc,342,170,"BALL LOST",9);
    else TextOutA(dc,342,170,"READY",5);
    TextOutA(dc,20,6,"W32 Arcade  -  Silent GDI",24);
    EndPaint(hwnd,&ps);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    if (m==1) {
        field=CreateSolidBrush(RGB(0,0,128));
        rails=CreateSolidBrush(RGB(0,255,255));
        paddlebrush=CreateSolidBrush(RGB(255,255,0));
        light=CreateSolidBrush(RGB(255,0,255));
        white=CreateSolidBrush(RGB(255,255,255));
        if (!field || !rails || !paddlebrush || !light || !white) return -1;
        if (!SetTimer(hwnd,1,90,0)) return -1;
        return 0;
    }
    if (m==0x000f) {
        draw(hwnd);
        return 0;
    }
    if (m==0x0113) {
        if (wp!=1 || !active) return 0;
        bx+=dx; by+=dy;
        if (bx<31) { bx=31; dx=4; }
        if (bx>315) { bx=315; dx=-4; }
        if (by<36) { by=36; dy=10; }
        if (by>=272) {
            if (bx>=paddle-5 && bx<=paddle+61) {
                by=272; dy=-10;
                dx = bx < paddle+28 ? -4 : 4;
                if (hits<9) ++hits;
            } else {
                active=0; missed=1; bx=paddle+28; by=251;
            }
        }
        InvalidateRect(hwnd,0,1);
        return 0;
    }
    if (m==0x0100) {
        if (wp==27) DestroyWindow(hwnd);
        else {
            if (wp=='A' && paddle>36) paddle-=16;
            if (wp=='L' && paddle<244) paddle+=16;
            if (!active) {
                bx=paddle+28; by=251;
                if (wp==' ') { active=1; missed=0; dx=0; dy=-10; }
            }
            InvalidateRect(hwnd,0,1);
        }
        return 0;
    }
    if (m==0x0010) { DestroyWindow(hwnd); return 0; }
    if (m==0x0002) {
        KillTimer(hwnd,1);
        DeleteObject(field);DeleteObject(rails);DeleteObject(paddlebrush);
        DeleteObject(light);DeleteObject(white);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls = { 0, wndproc, 0, 0, 0, 0, 0, 6, 0, "W32Rally" };
void entry(void)
{
    U32 window;
    cls.instance = GetModuleHandleA(0);
    if (!RegisterClassA(&cls)) ExitProcess(10);
    window = CreateWindowExA(0, "W32Rally", "Paddle Rally - W32", 0x00c80000u,
                            70, 60, 500, 350, 0, 0, cls.instance, 0);
    if (!window) ExitProcess(11);
    ShowWindow(window, 5);
    while (GetMessageA(&msg, 0, 0, 0) > 0)
        DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
