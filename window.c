/* Original PE32 GUI fixture with a real class, message loop and callback. */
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

static struct PAINTSTRUCT ps;
static struct MSG msg;
static U32 pressed;
static I32 API wndproc(U32 hwnd, U32 message, U32 wp, I32 lp)
{
    U32 dc;
    if (message == 0x000f) { /* WM_PAINT */
        dc = BeginPaint(hwnd, &ps);
        TextOutA(dc, 24, 24, "Hello from W32!", 15);
        if (pressed)
            TextOutA(dc, 24, 52, "Key received - repaint OK!", 26);
        else
            TextOutA(dc, 24, 52, "Press a key to repaint.", 23);
        TextOutA(dc, 24, 82, "Esc closes the window.", 22);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (message == 0x0100) { /* WM_KEYDOWN */
        if (wp == 27) DestroyWindow(hwnd);
        else {
            pressed = 1;
            InvalidateRect(hwnd, 0, 1);
        }
        return 0;
    }
    if (message == 0x0010) { /* WM_CLOSE */
        DestroyWindow(hwnd);
        return 0;
    }
    if (message == 0x0002) { /* WM_DESTROY */
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, message, wp, lp);
}

static struct WNDCLASSA cls = { 0, wndproc, 0, 0, 0, 0, 0, 6, 0, "W32Demo" };
void entry(void)
{
    U32 window;
    cls.instance = GetModuleHandleA(0);
    if (!RegisterClassA(&cls)) ExitProcess(10);
    window = CreateWindowExA(0, "W32Demo", "W32 Window", 0x00c80000u,
                            120, 100, 400, 170, 0, 0, cls.instance, 0);
    if (!window) ExitProcess(11);
    ShowWindow(window, 5);
    while (GetMessageA(&msg, 0, 0, 0) > 0)
        DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
