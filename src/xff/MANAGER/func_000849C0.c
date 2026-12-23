#include "manager/window.h"

/* The "memiinfo" debug window: how much memory each kind of binary file uses, against its budget. Its WindowDesc is at
 * 0x13FF90 in .rodata, with these two functions as the update and draw callbacks. */

typedef struct {
    unsigned int size;
    unsigned int pad4;
    unsigned int next;
    unsigned char padC[3];
    signed char flags;
} MemBlock;

typedef struct {
    int pad0[2];
    unsigned int first;
} Ptn;

#define BLOCK(w) ((MemBlock *)(((w) & 0xFFFFFF) << 2))

extern Ptn *gbPtn;
extern unsigned int B_001498C0[]; /* bytes loaded per file type */
extern unsigned int B_001498F0[]; /* bytes used per row */
extern char *D_00136C18[];        /* row names, Japanese */
extern char *D_00136C50[];        /* row names, short */
extern unsigned int D_00136C88[]; /* budget per row */
extern int D_00136CC0;            /* warning level a row needs to be listed */
extern int D_00136CC4;            /* light display */
extern FontColor D_00136CD0[];    /* colour per warning level */

extern Mouse *windowGetMouseStatus(void);
extern void windowFontColor(Window *w, FontColor *font);
extern void windowPrintf(Window *w, float x, float y, const char *fmt, ...);
extern int GetExecModuleSize(void);
extern void createBinaryMemoryInfoWindow(void);
extern int func_00084838(unsigned int *used, unsigned int *base);
extern unsigned int strlen(const char *);
extern int iosSPrintf(char *, const char *, ...);
extern void glEnable(int cap);
extern void glDisable(int cap);
extern void glBegin(int mode);
extern void glEnd(void);
extern void glBlendFunc(int sfactor, int dfactor);
extern void glColor4f(float r, float g, float b, float a);
extern void glVertex2f(float x, float y);

/* Percentage at which each warning level starts. */
static const unsigned int RO_0013FEE0[4] = { 0, 0, 90, 100 };

/* Update: sums the sizes per row, handles the mouse buttons and fits the window to the rows listed. */
static void func_000849C0(int obj, Window *win)
{
    Mouse *mouse;
    int width = 0;
    int rows;
    int i;

    mouse = windowGetMouseStatus();
    for (i = 0; i < 14; i++)
        B_001498F0[i] = 0;
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0: B_001498F0[0] += B_001498C0[i]; break;
        case 1: B_001498F0[1] += B_001498C0[i]; break;
        case 2: B_001498F0[2] += B_001498C0[i]; break;
        case 3: B_001498F0[3] += B_001498C0[i]; break;
        case 4: B_001498F0[4] += B_001498C0[i]; break;
        case 5:
        case 6:
        case 10: B_001498F0[6] += B_001498C0[i]; break;
        case 7: B_001498F0[8] += B_001498C0[i]; break;
        case 8: B_001498F0[5] += B_001498C0[i]; break;
        case 9: B_001498F0[9] += B_001498C0[i]; break;
        case 11: B_001498F0[7] += B_001498C0[i]; break;
        }
    }
    B_001498F0[10] = GetExecModuleSize();
    B_001498F0[11] = func_00084838(&B_001498F0[12], &B_001498F0[13]);
    D_00136C88[12] = (unsigned int)BLOCK(((MemBlock **)gbPtn)[-1]->size);
    D_00136C88[13] = 0x2000000 - D_00136C88[12];
    if (win->flags.b.target) {
        if (mouse->trig[1]) {
            if ((unsigned int)++D_00136CC0 >= 4)
                D_00136CC0 = 0;
            createBinaryMemoryInfoWindow();
        }
        if (mouse->trig[0])
            D_00136CC4 ^= 1;
    }
    for (i = 0, rows = 0; i < 14; i++) {
        if (B_001498F0[i] * 100 / D_00136C88[i] >= RO_0013FEE0[D_00136CC0]) {
            int len = strlen(D_00136CC4 ? D_00136C50[i] : D_00136C18[i]);
            if (width < len)
                width = len;
            rows++;
        }
    }
    win->flags.b.visible = rows > 0;
    if (D_00136CC4)
        win->rect.w = width * 7.5f + 40.0f;
    else
        win->rect.w = (int)(width * 7.5f + 152.0f);
    win->rect.w += 64.0f;
    win->rect.h = rows * 16 + 2;
}

/* Draw: one line per row at or over the warning level, with a bar unless the light display is on. */
static void func_00084E00(int obj, Window *win)
{
    char buf[0x200];
    float width;
    int x;
    int i;
    int y;

    width = win->rect.w;
    if (D_00136CC4)
        x = width - 5 * 7.1f - 64.0f;
    else
        x = width - 152.0f - 64.0f;
    win->color = (Color){ 0xC0, 0xC0, 0xC0, 0x40 };
    y = 2;
    for (i = 0; i < 14; i++) {
        int percent = B_001498F0[i] * 100 / D_00136C88[i];
        float left = -win->r[WINDOW_BODY].w * 0.5f;
        float top = -win->r[WINDOW_BODY].h * 0.5f;
        int level;
        int j;

        if (percent < RO_0013FEE0[D_00136CC0])
            continue;
        for (j = 3, level = 0; j >= 0; j--) {
            if (percent >= RO_0013FEE0[j]) {
                level = j;
                break;
            }
        }
        if (D_00136CC4) {
            windowFontColor(win, &D_00136CD0[level]);
            windowPrintf(win, 2.0f, y, "%s", D_00136C50[i]);
            windowPrintf(win, x, y, "%3d\xA1\xF3", percent);
            if (B_001498F0[i] > D_00136C88[i]) {
                float over = ((float)B_001498F0[i] - (float)D_00136C88[i]) / 1024.0f / 1024.0f;
                iosSPrintf(buf, "%3d\xA1\xF3", percent);
                windowPrintf(win, x + strlen(buf) * 7, y, " %1.3fMB", over);
            }
        } else {
            glDisable(0);
            glEnable(3);
            glBegin(7);
            glBlendFunc(5, 6);
            glColor4f(0.5f, 0.5f, 1.0f, 0.5f);
            glVertex2f(left + x, top + y + 5.0f);
            glVertex2f(left + x + 152.0f, top + y + 15.0f);
            glEnd();
            glBegin(7);
            glBlendFunc(5, 6);
            glColor4f((unsigned int)D_00136CD0[level].r / 128.0f, (unsigned int)D_00136CD0[level].g / 128.0f,
                      (unsigned int)D_00136CD0[level].b / 128.0f, 0.7f);
            glVertex2f(left + x, top + y + 5.0f);
            glVertex2f(left + x + percent * 152 / 100, top + y + 15.0f);
            glEnd();
            glDisable(3);
            windowFontColor(win, &D_00136CD0[level]);
            windowPrintf(win, 4.0f, y, "%s", D_00136C18[i]);
            windowPrintf(win, x, y, "%6.3fMB/%4.2fMB-%3d\xA1\xF3", B_001498F0[i] / 1024.0f / 1024.0f,
                         D_00136C88[i] / 1024.0f / 1024.0f, percent);
            if (B_001498F0[i] > D_00136C88[i]) {
                float over = ((float)B_001498F0[i] - (float)D_00136C88[i]) / 1024.0f / 1024.0f;
                iosSPrintf(buf, "%6.3fMB/%4.2fMB-%3d\xA1\xF3", B_001498F0[i] / 1024.0f / 1024.0f,
                           D_00136C88[i] / 1024.0f / 1024.0f, percent);
                windowPrintf(win, x + strlen(buf) * 7, y, " %1.3fMB", over);
            }
        }
        y += 16;
    }
}
