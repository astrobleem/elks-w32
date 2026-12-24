/* USER32 MessageBoxA's intentionally tiny unowned MB_OK backend.
 * https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-messageboxa
 * The caller already translates the guest ANSI pointers into bounded strings.
 */
#include <stdio.h>
#include <string.h>
#include "nano-X.h"

#define W32_FACE GR_RGB(192,192,192)
#define W32_WHITE GR_RGB(255,255,255)
#define W32_BLACK GR_RGB(0,0,0)
#define W32_SHADOW GR_RGB(128,128,128)
#define W32_CAPTION GR_RGB(0,0,128)

static void write_text(GR_WINDOW_ID w, GR_GC_ID gc, int x, int y,
                       const char *text, GR_COLOR color)
{
    GrSetGCForeground(gc, color);
    GrText(w, gc, x, y, (void *)text, strlen(text), GR_TFASCII | GR_TFTOP);
}

static void paint(GR_WINDOW_ID w, GR_GC_ID gc, int width, int height,
                  int msgwidth, int fontheight, const char *message,
                  const char *title, int pressed)
{
    int bx = (width - 76) / 2, by = height - 33;
    GrSetGCForeground(gc, W32_FACE);
    GrFillRect(w, gc, 0, 0, width, height);
    GrSetGCForeground(gc, W32_BLACK);
    GrRect(w, gc, 0, 0, width, height);
    GrSetGCForeground(gc, W32_WHITE);
    GrLine(w, gc, 1, 1, width - 2, 1);
    GrLine(w, gc, 1, 1, 1, height - 2);
    GrSetGCForeground(gc, W32_SHADOW);
    GrLine(w, gc, 2, height - 2, width - 2, height - 2);
    GrLine(w, gc, width - 2, 2, width - 2, height - 2);
    GrSetGCForeground(gc, W32_CAPTION);
    GrFillRect(w, gc, 3, 3, width - 6, fontheight + 6);
    write_text(w, gc, 8, 6, title, W32_WHITE);
    write_text(w, gc, (width - msgwidth) / 2, 30 + fontheight, message, W32_BLACK);

    GrSetGCForeground(gc, W32_BLACK);
    GrRect(w, gc, bx, by, 76, 23);
    GrSetGCForeground(gc, pressed ? W32_SHADOW : W32_WHITE);
    GrLine(w, gc, bx + 1, by + 1, bx + 74, by + 1);
    GrLine(w, gc, bx + 1, by + 1, bx + 1, by + 21);
    GrSetGCForeground(gc, pressed ? W32_WHITE : W32_SHADOW);
    GrLine(w, gc, bx + 2, by + 21, bx + 74, by + 21);
    GrLine(w, gc, bx + 74, by + 2, bx + 74, by + 21);
    /* Center the actual glyphs, not an assumed fixed-width font. */
    {
        GR_SIZE ow, oh, ob;
        GrGetGCTextSize(gc, "OK", 2, GR_TFASCII, &ow, &oh, &ob);
        write_text(w, gc, bx + (76 - ow) / 2 + pressed,
                   by + (23 - oh) / 2 + pressed, "OK", W32_BLACK);
    }
    GrFlush();
}

static int inside_button(int width, int height, int x, int y)
{
    int bx = (width - 76) / 2, by = height - 33;
    return x >= bx && x < bx + 76 && y >= by && y < by + 23;
}

int w32_message_box(const char *message, const char *title)
{
    GR_SCREEN_INFO si;
    GR_WINDOW_ID w;
    GR_GC_ID gc;
    GR_EVENT ev;
    GR_SIZE mw, mh, tw, th, base;
    int width, height, pressed = 0, ready = 0, answer = 0, done = 0;

    if (GrOpen() < 0) return 0;
    GrGetScreenInfo(&si);
    gc = GrNewGC();
    if (!gc) { GrClose(); return 0; }
    GrSetGCUseBackground(gc, GR_FALSE);
    GrGetGCTextSize(gc, (void *)message, strlen(message), GR_TFASCII,
                    &mw, &mh, &base);
    GrGetGCTextSize(gc, (void *)title, strlen(title), GR_TFASCII,
                    &tw, &th, &base);
    width = (mw > tw ? mw : tw) + 46;
    if (width < 256) width = 256;
    if (mh < th) mh = th;
    height = mh * 3 + 68;
    if (width > si.cols - 16 || height > si.rows - 16) {
        GrDestroyGC(gc);
        GrClose();
        return 0;
    }
    w = GrNewWindowEx(GR_WM_PROPS_NODECORATE | GR_WM_PROPS_NOMOVE,
                      title, GR_ROOT_WINDOW_ID, (si.cols-width)/2,
                      (si.rows-height)/2, width, height, W32_FACE);
    if (!w) { GrDestroyGC(gc); GrClose(); return 0; }
    GrSelectEvents(w, GR_EVENT_MASK_EXPOSURE | GR_EVENT_MASK_KEY_DOWN |
                      GR_EVENT_MASK_BUTTON_DOWN | GR_EVENT_MASK_BUTTON_UP |
                      GR_EVENT_MASK_CLOSE_REQ);
    GrMapWindow(w);
    GrSetFocus(w);
    GrFlush();
    while (!done) {
        GrGetNextEvent(&ev);
        switch (ev.type) {
        case GR_EVENT_TYPE_EXPOSURE:
            if (ev.exposure.wid != w) break;
            paint(w, gc, width, height, mw, mh, message, title, pressed);
            if (!ready) {
                GrGetScreenInfo(&si); /* confirmation round trip */
                puts("W32 MESSAGEBOX READY");
                fflush(stdout);
                ready = 1;
            }
            break;
        case GR_EVENT_TYPE_KEY_DOWN:
            if (ev.keystroke.wid == w &&
                (ev.keystroke.ch == MWKEY_ENTER ||
                 ev.keystroke.ch == MWKEY_ESCAPE || ev.keystroke.ch == ' ')) {
                answer = 1; /* IDOK */
                done = 1;
            }
            break;
        case GR_EVENT_TYPE_BUTTON_DOWN:
            if (ev.button.wid == w && ev.button.changebuttons & GR_BUTTON_L) {
                pressed = inside_button(width, height, ev.button.x, ev.button.y);
                paint(w, gc, width, height, mw, mh, message, title, pressed);
            }
            break;
        case GR_EVENT_TYPE_BUTTON_UP:
            if (ev.button.wid == w && ev.button.changebuttons & GR_BUTTON_L) {
                if (pressed && inside_button(width, height, ev.button.x, ev.button.y)) {
                    answer = 1;
                    done = 1;
                }
                pressed = 0;
                if (!done) paint(w, gc, width, height, mw, mh, message, title, pressed);
            }
            break;
        case GR_EVENT_TYPE_CLOSE_REQ:
            if (ev.general.wid == w) { answer = 1; done = 1; }
            break;
        case GR_EVENT_TYPE_ERROR:
        case GR_EVENT_TYPE_NONE:
            done = 1;
            break;
        default:
            break;
        }
    }
    GrDestroyWindow(w);
    GrDestroyGC(gc);
    GrClose();
    return answer;
}
