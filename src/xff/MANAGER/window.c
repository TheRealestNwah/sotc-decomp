#include "port.h"
#include "manager/window.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* MANAGER debug windows: printing, frames, controls, the mouse cursor and the window list. The colours and the state
 * stay in the module's asm data and are referenced by label. The whole file needs -fno-strict-aliasing. */

typedef float Vec4f[4] __attribute__((aligned(16)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) VecInit;
typedef struct { float x, y, a; } V3;
typedef struct { u32 r, g, b, a; int fade; } TitleColor;
typedef struct {
    unsigned short u;
    char pad2[2];
    unsigned short v;
} TexOrigin;
typedef struct {
    char pad0[0xC];
    TexOrigin *origin;
} TexInfo;
typedef struct {
    char pad0[0x20];
    TexInfo *info;
} Texture;
typedef struct {
    char pad0[0xB4];
    WindowRec *rec;
} WindowObjView;
typedef struct { int f0; int f4; int f8; char padC[0xFE0]; unsigned char ax, ay; } PadManager;
#ifdef TARGET_PC
#include <stdarg.h>
#else
typedef char *va_list;
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
#endif

extern WindowState D_00139B80;
extern Vec4 D_00139B90;           /* D_00139B80.cur */
extern TitleColor D_00139BB0;     /* D_00139B80.title and fade */
extern int D_00139BC0;            /* D_00139B80.fade */
extern unsigned char D_00139BC4[]; /* D_00139B80.mode */
extern float D_00139BD0;          /* When each mouse button was last pressed. */
extern float D_00139BD4;
extern float D_00139BD8;
extern float D_00139B50[];        /* Fade tables, by D_00139BC0: frames and text. */
extern float D_00139B68[];
extern int B_0014E888[];          /* The two window groups. */
extern char rootPtn[];
extern PadManager padManagerData;

extern int *getFontBoard(void);
extern int vsprintf(char *, const char *, va_list);
extern int iosSPrintf(char *, const char *, ...);
extern u32 strlen(const char *);
extern int kColor(int, float, float, float, float);
extern void kPrintf(int, int, const char *, ...);
extern void kPrintfScale(int, int, float, const char *, ...);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int iosDlGetWorkBufId(void);
extern void iosDlLockObj(int *);
extern void iosPushDC(DC *);
extern void iosPopDC(void);
extern DCRes *iosCreateDC(int, int);
extern void iosReleaseDC(DCRes *);
extern void iosSetDCParam(DC *, int, int, int, int);
extern void iosSetDCClearParam(DC *, int, int, int, int, int);
extern void iosSetDCViewPortCenter(DC *, int, int, int, int, int, int);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getZBufferAddressFBP(void);
extern int gsRegBegin(void);
extern void gsReg(int, u64);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void gsRegEnd(void);
extern void texTransRequest(void *, int, int);
extern void texGetSize(Texture *, int *, int *);
extern void spriteDrawNoTex(int x, int y, int w, int h, int z, int r, int g, int b, int a);
extern void spriteDrawUVSensitive(int x, int y, int w, int h, int z, int u0, int v0, int u1, int v1, int r, int g,
                                  int b, int a);
extern EE_LONG iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(EE_LONG);
extern float iosGetSinf(float);
extern void iosGetSinCosf(float *, float);
extern float rintf(float);
extern Mouse *usbdevMouseGetStatus(void);
extern void mouseDispCursor(void);
extern void mouseClearStatus(Mouse *);
extern void mouseSetCursorPosition(float, float);
extern void *memset(void *, int, unsigned int);
extern void *iosMallocAlign(int, int, int);
extern void iosFree(void *);
extern int *CreateWindowObj(void *, WindowDesc *, void *, int);
extern Window *GetWindowClass(int *);
extern void RequestDeleteWindowObj(int);
extern int *isysGetThisSubThread(void);
extern void isysSleepSubThread(void);
extern void isysInitGroup(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);

void windowSpriteNoTex(Window *win, Rect r, float z, Color *col);
WindowRec *windowGetCurrentWindowHandle(void);
static void func_000D7AF0(Window *win);

#define FLAG(w, n) ((int)((w)->flags.l >> (n)) & 1)
#define RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))
#define XYZ(px, py) XYZF((int)(((px) + 2048.0f) * 16.0f), (int)(((py) + 2048.0f) * 16.0f), z, 0xFF)

static inline int isInsideRect(float *rect, float *pos)
{
    int inside = 0;

    if (pos[0] >= rect[0] && pos[1] >= rect[1] && pos[0] < rect[0] + rect[2] && pos[1] < rect[1] + rect[3])
        inside = 1;
    return inside;
}

/* Window-relative printf in the window's font colour. A window that is not the current one is faded; text outside the
 * body is skipped. fmt is pinned to $s1, which also leaves x and y in $f21 and $f22. */
void windowPrintf(Window *w, const char *fmt_, float x, float y, ...)
{
    register const char *fmt REGPIN("$17") = fmt_;
    char buf[0x100];
    va_list ap;
    float fade;
    float px, py;
    int *board;
    int saved;
    u32 *col;

    if (!FLAG(w, 2))
        fade = D_00139B68[D_00139BC0];
    else
        fade = 1.0f;
    px = x + w->ofs.x;
    py = y + w->ofs.y;
    if (px > -16.0f && py > -16.0f && px < w->r[WINDOW_BODY].w && py < w->r[WINDOW_BODY].h) {
        board = getFontBoard();
        saved = *board;
        va_start(ap, y);
        vsprintf(buf, fmt, ap);
        *board = 0;
        col = (u32 *)&w->font;
        iosDlPushLayer(0x1E);
        {
            float r = (float)col[0] / 255.0f;
            float g = (float)col[1] / 255.0f;
            float b = (float)col[2] / 255.0f;
            float al = (float)col[3] * 0.0078125f * fade;
            kColor(col[4], r, g, b, al);
        }
        kPrintf((int)(x + w->ofs.x - w->r[WINDOW_BODY].w * 0.5f),
                (int)(y + w->ofs.y - w->r[WINDOW_BODY].h * 0.5f), buf);
        *board = saved;
        iosDlPopLayer();
    }
}

/* The same with a scale. */
void windowPrintfScale(Window *w, const char *fmt_, float x, float y, float scale, ...)
{
    register const char *fmt REGPIN("$17") = fmt_;
    char buf[0x100];
    va_list ap;
    float fade;
    float px, py;
    int *board;
    int saved;
    u32 *col;

    if (!FLAG(w, 2))
        fade = D_00139B68[D_00139BC0];
    else
        fade = 1.0f;
    px = x + w->ofs.x;
    py = y + w->ofs.y;
    if (px > -16.0f && py > -16.0f && px < w->r[WINDOW_BODY].w && py < w->r[WINDOW_BODY].h) {
        board = getFontBoard();
        saved = *board;
        va_start(ap, scale);
        vsprintf(buf, fmt, ap);
        *board = 0;
        col = (u32 *)&w->font;
        iosDlPushLayer(0x1E);
        {
            float r = (float)col[0] / 255.0f;
            float g = (float)col[1] / 255.0f;
            float b = (float)col[2] / 255.0f;
            float al = (float)col[3] * 0.0078125f * fade;
            kColor(col[4], r, g, b, al);
        }
        kPrintfScale((int)(x + w->ofs.x - w->r[WINDOW_BODY].w * 0.5f),
                     (int)(y + w->ofs.y - w->r[WINDOW_BODY].h * 0.5f), scale, buf);
        *board = saved;
        iosDlPopLayer();
    }
}

/* windowPrintf on a board in the inverse colour. */
void windowPrintfBackBoard(Window *w, const char *fmt_, float x, float y, ...)
{
    register const char *fmt REGPIN("$17") = fmt_;
    char buf[0x100];
    va_list ap;
    float fade;
    float px, py;
    int *board;
    int saved;
    u32 *wc;

    if (!FLAG(w, 2))
        fade = D_00139B68[D_00139BC0];
    else
        fade = 1.0f;
    px = x + w->ofs.x;
    py = y + w->ofs.y;
    if (px > -16.0f && py > -16.0f && px < w->r[WINDOW_BODY].w && py < w->r[WINDOW_BODY].h) {
        board = getFontBoard();
        saved = *board;
        va_start(ap, y);
        vsprintf(buf, fmt, ap);
        *board = 0;
        wc = (u32 *)&w->font;
        {
            Rect rect = { x - 4.0f, y - 2.0f, (float)strlen(buf) * 7.0f + 8.0f, 20.0f };
            Color col = { 0xFF - w->font.r, 0xFF - w->font.g, 0xFF - w->font.b, 0x40 };

            windowSpriteNoTex(w, rect, 16777215.0f, &col);
        }
        iosDlPushLayer(0x1E);
        {
            float r = (float)wc[0] / 255.0f;
            float g = (float)wc[1] / 255.0f;
            float b = (float)wc[2] / 255.0f;
            float al = (float)wc[3] * 0.0078125f * fade;
            kColor(wc[4], r, g, b, al);
        }
        kPrintf((int)(x + w->ofs.x - w->r[WINDOW_BODY].w * 0.5f),
                (int)(y + w->ofs.y - w->r[WINDOW_BODY].h * 0.5f), buf);
        *board = saved;
        iosDlPopLayer();
    }
}

/* The bobbing arrow beside a menu row. */
void windowSpriteMenuArrow(Window *w, int x, int y)
{
    float t;
    float ofs;
    float fx, fy;
    EE_LONG z;
    int ix;

    t = iosGetSecondFromTCount(iosGetTCountExtension());
    t = t + t;
    ofs = (t - (float)(int)t) * 8.0f - 18.0f;
    iosDlPushLayer(0x1E);
    if (D_00139B80.tex != 0)
        texTransRequest(D_00139B80.tex, 3, 0);
    z = 0xFFFE524FLL << 32;
    gsRegBegin();
    fx = (float)x + w->ofs.x - w->r[WINDOW_BODY].w * 0.5f;
    fy = (float)y + w->ofs.y - w->r[WINDOW_BODY].h * 0.5f;
    gsReg(0x47, 0x30000);
    fx += ofs;
    gsReg(0, 0x4D);
    gsReg(1, 0x3F800000700080C0LL);
    ix = (int)((fx + 8.0f + 2048.0f) * 16.0f);
    gsReg(4, ix | ((EE_LONG)(int)((fy + 3.0f + 2048.0f) * 16.0f) << 16) | z);
    gsReg(4, (int)((fx + 11.0f + 2048.0f) * 16.0f) | ((EE_LONG)(int)((fy + 7.5f + 2048.0f) * 16.0f) << 16) | z);
    gsReg(4, ix | ((EE_LONG)(int)((fy + 12.0f + 2048.0f) * 16.0f) << 16) | z);
    gsReg(0x47, 0x5140B);
    gsRegEnd();
    iosDlPopLayer();
}

/* The front-most visible window under the cursor. */
static WindowRec *func_000D59E8(void)
{
    WindowRec *w;

    for (w = D_00139B80.tail; w != 0; w = w->prev) {
        if (FLAG(w->win, 5)) {
            if (isInsideRect(&w->win->r[WINDOW_FRAME].x, D_00139B80.cur.f))
                return w;
        }
    }
    return 0;
}

static inline void printAt(float x, float y, const char *s)
{
    kPrintf((int)x, (int)y, s);
}

/* The window's title, cut to the width left of its boxes. */
static void func_000D5A90(Window *w)
{
    char buf[0x100];
    float fade;
    char *text;
    float len;
    int *board;
    int saved;
    TitleColor *c = &D_00139BB0;

    if (!FLAG(w, 2))
        fade = D_00139B68[c->fade];
    else
        fade = 1.0f;
    text = w->title;
    if (w->hasTitle != 0 && strlen(text) != 0) {
        kColor(1, (float)c->r / 255.0f, (float)c->g / 255.0f, (float)c->b / 255.0f,
               (float)c->a * 0.0078125f * fade);
        iosSPrintf(buf, "%s", text);
        if (w->hasFold != 0)
            len = w->r[6].x - w->r[WINDOW_TITLE].x;
        else if (w->hasClose != 0)
            len = w->r[WINDOW_CLOSE].x - w->r[WINDOW_TITLE].x;
        else
            len = w->r[WINDOW_TITLE].w;
        buf[(int)len / 14 * 2] = 0;
        board = getFontBoard();
        saved = *board;
        *board = 0;
        ASM_BARRIER_VOLATILE("" ::: "memory");
        {
            float y = ((float *)&w->r[WINDOW_BODY])[9];
            ASM_BARRIER_VOLATILE("" : "+f"(y));
            printAt(((float *)&w->r[WINDOW_BODY])[0], y, buf);
        }
        *board = saved;
    }
}

/* A triangle strip whose vertices carry their own alpha: the drop shadow's soft edge. */
#define DRAW_STRIP(strip) \
    { \
        V3 *v = strip; \
        gsRegBegin(); \
        gsReg(0, 0x4C); \
        for (i = 0; i < sizeof(strip) / sizeof(strip[0]); i++, v++) { \
            gsReg(1, RGBAQ(0, 0, 0, (int)(v->a * 128.0f), 0x3F800000)); \
            gsReg(4, XYZ(v->x, v->y)); \
        } \
        gsRegEnd(); \
    }

/* The window's rounded outline, eight points per corner. */
#define DRAW_OUTLINE() \
    { \
        for (i = 0; i < 4; i++) { \
            for (j = 0; j < 8; j++) \
                gsReg(4, XYZ(pts[i][j][0], pts[i][j][1])); \
        } \
    }

static inline void vecMul(float *a, float *b)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(a), 5);
    }
#else
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "lqc2 $vf6, 0(%1)\n\t"
        "vmul.xyz $vf5, $vf5, $vf6\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(a), "r"(b) : "memory");
#endif
}

static inline void vecAdd(float *a, float *b)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(a), 5);
    }
#else
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "lqc2 $vf6, 0(%1)\n\t"
        "vadd.xyz $vf5, $vf5, $vf6\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(a), "r"(b) : "memory");
#endif
}

static inline void setVec(float *d, VecInit *s)
{
    *(VecInit *)d = *s;
}

/* Draws the frame: the rounded body with its drop shadow, the title bar with its boxes, and the border. drawFrame
 * is a nested function (the Original passes it a static chain). */
#ifdef TARGET_PC
static
#else
static void func_000D5F00(Window *w, int z)
{
    Vec4f center;
    float pts[4][8][4];
    Vec4f radius, inset;
    Rect *r = w->r;
    WindowRec *rec = w->rec;
    float fade = rec->open * D_00139B50[D_00139BC0];
    float now;
    int i, j;
    auto void drawFrame(float *rect, u64 z, u32 *col) __asm__("func_000D5CE8");
#endif
    void drawFrame(float *rect, u64 z, u32 *col)
    {
        u32 x0, y0, x1, y1;

        y0 = (int)((rect[1] + 2048.0f) * 16.0f);
        x0 = (int)((rect[0] + 2048.0f) * 16.0f);
        y1 = (int)((rect[1] + rect[3] + 2048.0f) * 16.0f);
        x1 = (int)((rect[0] + rect[2] + 2048.0f) * 16.0f);
        gsReg(1, RGBAQ(col[0], col[1], col[2], col[3], 0x3F800000));
        gsReg(0, 0x4D);
        gsReg(4, XYZF(x0, y0, z, 0xFF));
        gsReg(4, XYZF(x1, y0, z, 0xFF));
        gsReg(4, XYZF(x1, y1, z, 0xFF));
        gsReg(4, XYZF(x0, y1, z, 0xFF));
        gsReg(4, XYZF(x0, y0, z, 0xFF));
        gsReg(0, 0x8A);
        gsReg(1, RGBAQ(0xA0, 0xA0, 0xA0, col[3], 0x3F800000));
        gsReg(4, XYZF(x0, y0, z, 0xFF));
        gsReg(4, XYZF(x1, y0, z, 0xFF));
        gsReg(4, XYZF(x1, y1, z, 0xFF));
        gsReg(4, XYZF(x0, y1, z, 0xFF));
        gsReg(4, XYZF(x0, y0, z, 0xFF));
    }
#ifdef TARGET_PC
static void func_000D5F00(Window *w, int z)
{
    Vec4f center;
    float pts[4][8][4];
    Vec4f radius, inset;
    Rect *r = w->r;
    WindowRec *rec = w->rec;
    float fade = rec->open * D_00139B50[D_00139BC0];
    float now;
    int i, j;
#endif

    now = iosGetSecondFromTCount(iosGetTCountExtension());
    gsRegBegin();
    gsReg(0x14, 0LL);
    gsReg(0x47, 0x30000LL);
    gsReg(8, 5LL);
    gsReg(0x42, 0x8000000044LL);
    gsRegEnd();
        setVec(radius, &(VecInit){ 8.0f, 11.0f, 0.0f, 0.0f });
    setVec(inset, &(VecInit){ 3.0f, 5.0f, 0.0f, 0.0f });
    {
        Vec4f corner[4] = {
            { r[WINDOW_BODY].x + r[WINDOW_BODY].w - inset[0], r[WINDOW_BODY].y + r[WINDOW_BODY].h - inset[1],
              0.0f, 0.0f },
            { r[WINDOW_BODY].x + inset[0], r[WINDOW_BODY].y + r[WINDOW_BODY].h - inset[1], 0.0f, 0.0f },
            { r[WINDOW_BODY].x + inset[0], r[WINDOW_BODY].y + inset[1], 0.0f, 0.0f },
            { r[WINDOW_BODY].x + r[WINDOW_BODY].w - inset[0], r[WINDOW_BODY].y + inset[1], 0.0f, 0.0f },
        };

        if (w->hasTitle) {
            corner[2][1] -= 16.0f;
            corner[3][1] -= 16.0f;
        }
        center[0] = r[WINDOW_BODY].x + r[WINDOW_BODY].w * 0.5f;
        center[WINDOW_BODY] = r[WINDOW_BODY].y + r[WINDOW_BODY].h * 0.5f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                iosGetSinCosf(((float (*)[4])pts)[i * 8 + j], i * 3.1415926f * 0.5f + j * 0.22439947f);
                vecMul(pts[i][j], radius);
                vecAdd(pts[i][j], corner[i]);
            }
        }
        if (!(w->folded & 1)) {
            /* The block frees its stack slots for the title bar below. */
            {
                float a = w->color.a * fade;
                Vec2 ofs = { 4.5f, 6.0f };
                Color c;
                float alpha = a * 0.0078125f;
                V3 rim[16] = {
                    { pts[0][0][0], pts[0][0][1], alpha },
                    { pts[0][0][0] + ofs.x, pts[0][0][1] + ofs.y, 0.0f },
                    { pts[0][1][0], pts[0][1][1], alpha },
                    { pts[0][1][0] + ofs.x, pts[0][1][1] + ofs.y, 0.0f },
                    { pts[0][2][0], pts[0][2][1], alpha },
                    { pts[0][2][0] + ofs.x, pts[0][2][1] + ofs.y, 0.0f },
                    { pts[0][3][0], pts[0][3][1], alpha },
                    { pts[0][3][0] + ofs.x, pts[0][3][1] + ofs.y, 0.0f },
                    { pts[0][4][0], pts[0][4][1], alpha },
                    { pts[0][4][0] + ofs.x, pts[0][4][1] + ofs.y, 0.0f },
                    { pts[0][5][0], pts[0][5][1], alpha },
                    { pts[0][5][0] + ofs.x, pts[0][5][1] + ofs.y, 0.0f },
                    { pts[0][6][0], pts[0][6][1], alpha },
                    { pts[0][6][0] + ofs.x, pts[0][6][1] + ofs.y, 0.0f },
                    { pts[0][7][0], pts[0][7][1], alpha },
                    { pts[0][7][0] + ofs.x, pts[0][7][1] + ofs.y, 0.0f },
                };
                V3 right[5] = {
                    { pts[0][0][0] + ofs.x, pts[0][0][1] + ofs.y, 0.0f },
                    { pts[0][0][0], pts[0][0][1], alpha },
                    { pts[3][7][0] + ofs.x, pts[3][7][1] + ofs.y, 0.0f },
                    { pts[3][7][0], pts[3][7][1] + ofs.y, alpha },
                    { pts[3][7][0], pts[3][7][1], 0.0f },
                };
                V3 bottom[5] = {
                    { pts[0][7][0] + ofs.x, pts[0][7][1] + ofs.y, 0.0f },
                    { pts[0][7][0], pts[0][7][1], alpha },
                    { pts[1][0][0] + ofs.x, pts[1][0][1] + ofs.y, 0.0f },
                    { pts[1][0][0] + ofs.x, pts[1][0][1], alpha },
                    { pts[1][0][0], pts[1][0][1], 0.0f },
                };
                DRAW_STRIP(rim)
                DRAW_STRIP(right)
                DRAW_STRIP(bottom)
                gsRegBegin();
                c = w->color;
                gsReg(0, 0x4D);
                c.a = c.a * fade;
                gsReg(1, RGBAQ(c.r, c.g, c.b, c.a, 0x3F800000));
                gsReg(4, XYZ(center[0], center[WINDOW_BODY]));
                DRAW_OUTLINE()
                gsReg(4, XYZ(pts[0][0][0], pts[0][0][1]));
                gsRegEnd();
            }
        }
        if (w->hasTitle) {
            Color c1 = { 0x80, 0x40, 0x20, 0x7F };
            Color c2 = { 0x80, 0x40, 0x20, 0x7F };

            c1.a = (int)(c1.a * fade);
            c2.a = (int)(c2.a * fade);
            gsRegBegin();
            gsReg(0, 0x4D);
            gsReg(1, RGBAQ(c1.r, c1.g, c1.b, c1.a, 0x3F800000));
            if (w->folded & 1) {
                DRAW_OUTLINE()
            } else {
                Vec2 bar[20] = {
                    { (pts[2][0][0] + pts[3][7][0]) * 0.5f, (pts[2][0][1] + pts[3][7][1]) * 0.5f },
                    { pts[2][0][0], pts[2][0][1] + 12.0f },
                    { pts[2][0][0], pts[2][0][1] },
                    { pts[2][1][0], pts[2][1][1] },
                    { pts[2][2][0], pts[2][2][1] },
                    { pts[2][3][0], pts[2][3][1] },
                    { pts[2][4][0], pts[2][4][1] },
                    { pts[2][5][0], pts[2][5][1] },
                    { pts[2][6][0], pts[2][6][1] },
                    { pts[2][7][0], pts[2][7][1] },
                    { pts[3][0][0], pts[3][0][1] },
                    { pts[3][1][0], pts[3][1][1] },
                    { pts[3][2][0], pts[3][2][1] },
                    { pts[3][3][0], pts[3][3][1] },
                    { pts[3][4][0], pts[3][4][1] },
                    { pts[3][5][0], pts[3][5][1] },
                    { pts[3][6][0], pts[3][6][1] },
                    { pts[3][7][0], pts[3][7][1] },
                    { pts[3][7][0], pts[3][7][1] + 12.0f },
                    { pts[2][0][0], pts[2][0][1] + 12.0f },
                };
                Vec2 *v = bar;

                for (i = 0; i < sizeof(bar) / sizeof(bar[0]); i++, v++)
                    gsReg(4, XYZ(v->x, v->y));
            }
            gsRegEnd();
            if (w->hasClose) {
                gsRegBegin();
                drawFrame(&r[WINDOW_CLOSE].x, z + 1, &c2.r);
                gsReg(0, 0x89);
                gsReg(1, RGBAQ(0xFF, 0xFF, 0xFF, c2.a, 0x3F800000));
                gsReg(4, XYZ(r[WINDOW_CLOSE].x, r[WINDOW_CLOSE].y));
                gsReg(4, XYZ(r[WINDOW_CLOSE].x + r[WINDOW_CLOSE].w, r[WINDOW_CLOSE].y + r[WINDOW_CLOSE].h));
                gsReg(0, 0x89);
                gsReg(4, XYZ(r[WINDOW_CLOSE].x + r[WINDOW_CLOSE].w, r[WINDOW_CLOSE].y));
                gsReg(4, XYZ(r[WINDOW_CLOSE].x, r[WINDOW_CLOSE].y + r[WINDOW_CLOSE].h));
                gsRegEnd();
            }
            if (w->hasFold) {
                gsRegBegin();
                drawFrame(&r[WINDOW_CLOSE].x, z + 1, &c2.r);
                gsReg(0, 0x89);
                gsReg(1, RGBAQ(0xFF, 0xFF, 0xFF, c2.a, 0x3F800000));
                gsReg(4, XYZ(r[WINDOW_CLOSE].x, r[WINDOW_CLOSE].y));
                gsReg(4, XYZ(r[WINDOW_CLOSE].x + r[WINDOW_CLOSE].w, r[WINDOW_CLOSE].y));
                gsRegEnd();
            }
        }
        if (w->border == 0 || (w->border == 2 && FLAG(w, 3))) {
            Color c = { 0x60, 0x60, 0x60, 0x40 };

            if (FLAG(w, 2))
                c = w->active;
            c.a = (int)(c.a * fade);
            gsRegBegin();
            gsReg(0, 0x8A);
            gsReg(1, RGBAQ(c.r, c.g, c.b, c.a, 0x3F800000));
            DRAW_OUTLINE()
            gsReg(4, XYZ(pts[0][0][0], pts[0][0][1]));
            gsRegEnd();
        }
    }
    func_000D5A90(w);
    rec->open = (now - rec->start) * 4.0f;
    if (rec->open > 0.99f)
        rec->open = 0.99f;
    gsRegBegin();
    gsReg(0x47, 0x5140BLL);
    gsReg(8, 0LL);
    gsRegEnd();
}

static inline void drawNoTex(Window *win, Rect r, float z, Color *col)
{
    int x, y;

    iosDlPushLayer(0x1E);
    gsRegBegin();
    gsReg(0x47, 0x30000);
    x = (int)(r.x + win->ofs.x - win->r[WINDOW_BODY].w * 0.5f);
    y = (int)(r.y + win->ofs.y - win->r[WINDOW_BODY].h * 0.5f);
    spriteDrawNoTex(x, y,
                    (r.w != 0.0f) ? (int)r.w : (int)(win->r[WINDOW_BODY].w + 1.0f),
                    (r.h != 0.0f) ? (int)r.h : (int)(win->r[WINDOW_BODY].h + 1.0f),
                    (int)z, col->r, col->g, col->b, col->a);
    gsReg(0x47, 0x5140B);
    gsRegEnd();
    iosDlPopLayer();
}

static inline void drawSprite(Window *win, Rect r, float z, Color *col, Texture *tex)
{
    int tw = 0;
    int th = 0;

    if (tex != 0) {
        TexOrigin *origin;
        iosDlPushLayer(0x1E);
        texTransRequest(tex, 3, 0);
        texGetSize(tex, &tw, &th);
        gsRegBegin();
        origin = tex->info->origin;
        gsReg(0x47, 0x30000);
        spriteDrawUVSensitive((int)(r.x + win->ofs.x - win->r[WINDOW_BODY].w * 0.5f),
                              (int)(r.y + win->ofs.y - win->r[WINDOW_BODY].h * 0.5f),
                              (r.w != 0.0f) ? (int)r.w : (int)win->r[WINDOW_BODY].w,
                              (r.h != 0.0f) ? (int)r.h : (int)win->r[WINDOW_BODY].h, (int)z,
                              origin->u, origin->v, ((tw - 1) << 4) + origin->u, ((th - 1) << 4) + origin->v,
                              col->r >> 1, col->g >> 1, col->b >> 1, col->a);
        gsReg(0x47, 0x5140B);
        gsRegEnd();
        iosDlPopLayer();
    }
}

static inline void setFontColor(Window *win, FontColor c)
{
    win->font = c;
}

/* Draws the controls, clipped to the window, and grows the content size to fit them. */
static void func_000D73F0(Window *win, int z)
{
    Control *ctl;

    for (ctl = win->controls; ctl != 0; ctl = ctl->next) {
        if (win->extent.x < ctl->rect.x + ctl->rect.w)
            win->extent.x = ctl->rect.x + ctl->rect.w;
        if (win->extent.y < ctl->rect.y + ctl->rect.h)
            win->extent.y = ctl->rect.y + ctl->rect.h;
        if (ctl->rect.x + ctl->rect.w + win->ofs.x >= 0.0f && ctl->rect.x + win->ofs.x < win->rect.w
            && ctl->rect.y + ctl->rect.h + win->ofs.y >= 0.0f && ctl->rect.y + win->ofs.y < win->rect.h) {
            switch (ctl->type) {
            case 0:
                drawNoTex(win, ctl->rect, z, &ctl->col[0]);
                setFontColor(win, (FontColor){ ctl->col[3].r, ctl->col[3].g, ctl->col[3].b, ctl->col[3].a, ctl->mode });
                windowPrintf(win, "%s", ctl->rect.x, ctl->rect.y, ctl->data);
                break;
            case 3:
                drawSprite(win, ctl->rect, z, &ctl->col[3], ctl->data);
                break;
            case 4:
                drawNoTex(win, ctl->rect, z, &ctl->col[3]);
                break;
            }
            if (ctl->draw != 0)
                ctl->draw(ctl);
        }
    }
}

Control *windowAddControl(WindowRec *rec, ControlDesc *desc)
{
    Control *ctl = iosMallocAlign(*rec->obj, sizeof(Control), 0x10);

    if (ctl != 0) {
        ctl->window = rec->win;
        iosSPrintf(ctl->name, "%s", desc->name);
        {
        register Control *r REGPIN("$2");
        { register int t REGPIN("$4") = desc->id; ctl->id = t; }
        r = ctl;
        ASM_BARRIER("" : "+r"(r));
        ctl->type = desc->type;
        ctl->rect = desc->rect;
        ctl->col[0] = desc->back;
        ctl->col[1] = desc->back;
        ctl->col[2] = desc->back;
        ctl->col[3] = desc->text;
        ctl->col[4] = desc->text;
        ctl->col[5] = desc->text;
        ctl->mode = 1;
        ctl->modeNormal = 1;
        ctl->modeFocused = 0;
        ctl->data = desc->data;
        ctl->user = desc->user;
        ctl->draw = desc->draw;
        ctl->update = desc->update;
        ctl->next = rec->win->controls;
        rec->win->controls = ctl;
        return r;
        }
    }
    return ctl;
}

static inline Rect clientRect(Window *w)
{
    Rect r;

    r.x = w->rect.x;
    r.y = w->rect.y;
    r.w = w->rect.w < 16.0f ? 16.0f : w->rect.w;
    r.h = w->rect.h < 16.0f ? 16.0f : w->rect.h;
    return r;
}

/* Lays out the frame, client area, title bar, boxes and scroll bars. The three 8.0f border sizes are separate
 * variables, and the order of the statements is what the Original needs. */
static void func_000D7AF0(Window *win)
{
    Rect *r = win->r;
    Rect c0 = clientRect(win);
    float x0, y0, w, c, x1, c1, y1, c2, x2, title, y2, h, y3;
    float s0, s1, ly, s2, lw, rx, lx, rh, by, ry, lx2, lx3, ry2, ry3, b0, b1, b2, totalW, totalH;

    x0 = c0.x - 6.0f;
    y0 = c0.y - 6.0f;
    w = c0.w;
    c = 8.0f;
    x1 = x0 + c;
    c1 = 8.0f;
    y1 = y0 + c1;
    c2 = 8.0f;
    x2 = x1 + w;
    title = win->hasTitle ? 16.0f : 0.0f;
    y2 = y1 + title;
    h = win->folded & 1 ? 0.0f : c0.h;
    y3 = y2 + h;
    s0 = win->hasClose * 16 - 3;
    s1 = win->hasFold * 16 - 3;
    ly = y3 - 4.0f;
    s2 = win->size2 * 16 - 3;
    r[8].x = x0;
    r[8].y = y0;
    r[9].x = x1;
    r[9].y = y0;
    r[9].w = w;
    r[9].h = 8.0f;
    lw = w - 24.0f;
    rx = x2 - 4.0f;
    r[10].h = 8.0f;
    r[10].x = x2;
    r[8].w = c;
    r[10].y = y0;
    r[8].h = c2;
    r[2].x = x0;
    r[2].y = y1;
    r[2].w = 8.0f;
    r[2].h = title;
    r[3].x = x1;
    r[3].y = y1;
    r[3].w = w;
    r[3].h = title;
    r[10].w = c1;
    r[4].x = x2;
    r[4].y = y1;
    r[4].w = 8.0f;
    r[4].h = title;
    r[11].x = x0;
    r[11].y = y2;
    r[11].w = 8.0f;
    r[11].h = h;
    r[1].x = x1;
    r[1].y = y2;
    r[1].w = w;
    r[1].h = h;
    r[12].x = x2;
    r[12].y = y2;
    r[12].w = 8.0f;
    r[12].h = h;
    r[13].x = x0;
    r[13].y = y3;
    r[13].w = 8.0f;
    r[13].h = 8.0f;
    r[14].x = x1;
    r[14].y = y3;
    r[14].w = w;
    r[14].h = 8.0f;
    r[15].x = x2;
    r[15].y = y3;
    r[15].w = 8.0f;
    r[15].h = 8.0f;
    lx = x1 + 4.0f;
    rh = h - 24.0f;
    r[16].x = lx;
    r[16].y = ly;
    r[16].w = 8.0f;
    r[16].h = 8.0f;
    by = y1 + 1.0f;
    ry = y2 + 4.0f;
    lx2 = lx + 8.0f;
    r[17].x = lx2;
    r[17].y = ly;
    r[17].w = lw;
    r[17].h = 8.0f;
    lx3 = lx2 + w - 24.0f;
    ry2 = ry + 8.0f;
    r[18].x = lx3;
    r[18].y = ly;
    r[18].w = 8.0f;
    r[18].h = 8.0f;
    r[19].x = lx;
    r[19].y = ly;
    r[19].w = 8.0f;
    r[19].h = 8.0f;
    ry3 = ry2 + h - 24.0f;
    r[20].x = rx;
    r[20].y = ry;
    r[20].w = 8.0f;
    r[20].h = 8.0f;
    r[21].x = rx;
    r[21].y = ry2;
    r[21].w = 8.0f;
    r[21].h = rh;
    b0 = x2 - 18.0f + 1.0f;
    b1 = x2 - 36.0f + 1.0f;
    r[22].x = rx;
    r[22].y = ry3;
    r[22].w = 8.0f;
    r[22].h = 8.0f;
    r[23].x = rx;
    r[23].y = ry;
    r[23].w = 8.0f;
    r[23].h = 8.0f;
    b2 = x2 - 54.0f + 1.0f;
    r[5].x = b0;
    r[5].y = by;
    r[5].w = s0;
    r[5].h = s0;
    r[6].x = b1;
    r[6].y = by;
    r[6].w = s1;
    r[6].h = s1;
    r[7].x = b2;
    r[7].y = by;
    r[7].w = s2;
    r[7].h = s2;
    r[0].x = x0;
    totalW = x2 + 8.0f - x0;
    r[0].y = y0;
    r[0].w = totalW;
    totalH = y3 + 8.0f - y0;
    r[0].h = totalH;
}

void windowCursorBlink(Color *out, Color *in)
{
    float turn = iosGetSecondFromTCount(iosGetTCountExtension()) * 3.14159265f;
    float scale = (iosGetSinf(2.0f * turn) + 1.0f) * 0.25f + 0.5f;

    out->r = (unsigned int)(in->r * scale) & 0xFF;
    out->g = (unsigned int)(in->g * scale) & 0xFF;
    out->b = (unsigned int)(in->b * scale) & 0xFF;
    out->a = in->a;
}

void windowSetMouseStatus(void)
{
    float now;
    float x;
    float y;
    int d0;
    int d1;
    int d2;
    Vec4 p;
    Mouse *st;

    D_00139B80.mouse = usbdevMouseGetStatus();
    D_00139B80.xC = 0;
    D_00139B80.x8 = 0;
    now = iosGetSecondFromTCount(iosGetTCountExtension());
    D_00139B80.x8 |= padManagerData.f8 & 0x20;
    D_00139B80.xC |= padManagerData.f8 & 0x40;
    st = D_00139B80.mouse;
    d0 = 0;
    if (st->trig[0] && now - D_00139BD0 < 0.25f)
        d0 = 1;
    st->dbl[0] |= d0;
    st = D_00139B80.mouse;
    d1 = 0;
    if (st->trig[1] && now - D_00139BD4 < 0.25f)
        d1 = 1;
    st->dbl[1] |= d1;
    st = D_00139B80.mouse;
    d2 = 0;
    if (st->trig[2] && now - D_00139BD8 < 0.25f)
        d2 = 1;
    st->dbl[2] |= d2;
    if (!D_00139B80.mouse->dbl[0] && D_00139B80.mouse->trig[0])
        D_00139BD0 = now;
    if (!D_00139B80.mouse->dbl[1] && D_00139B80.mouse->trig[1])
        D_00139BD4 = now;
    if (!D_00139B80.mouse->dbl[2] && D_00139B80.mouse->trig[2])
        D_00139BD8 = now;
    if (padManagerData.f0 & 8) {
        x = (padManagerData.ax / 127.5f - 1.0f) * 1.5f;
        y = (padManagerData.ay / 127.5f - 1.0f) * 1.5f;
        x = x < 0.0f ? x * -x : x * x;
        x = x < 0.0f ? x * -x : x * x;
        y = y < 0.0f ? y * -y : y * y;
        y = y < 0.0f ? y * -y : y * y;
        x = rintf(x);
        y = rintf(y);
        D_00139B80.mouse->dx += x;
        D_00139B80.mouse->dy += y;
        D_00139B80.mouse->x += x;
        D_00139B80.mouse->y += y;
        if (x != 0.0f || y != 0.0f)
            mouseDispCursor();
    }
    p.f[0] = D_00139B80.mouse->x;
    p.f[1] = D_00139B80.mouse->y;
    D_00139B80.cur.q = p.q;
    mouseSetCursorPosition(p.f[0], p.f[1]);
    D_00139B80.mouse->x = p.f[0];
    D_00139B80.mouse->y = p.f[1];
}

/* Keeps the cursor inside a window that captures it. */
static inline Rect getRect(Rect *rects)
{
    Rect r;

    r.x = rects[1].x;
    r.y = rects[3].y;
    r.w = rects[1].w;
    r.h = rects[3].h + rects[1].h;
    return r;
}

static inline int clampCursor(Rect r)
{
    int changed = 0;

    if (D_00139B80.cur.f[0] <= r.x) {
        D_00139B80.cur.f[0] = r.x;
        changed = 1;
    } else if (r.x + r.w - 1.0f < D_00139B80.cur.f[0]) {
        D_00139B80.cur.f[0] = r.x + r.w - 1.0f;
        changed = 1;
    }
    if (D_00139B80.cur.f[1] <= r.y) {
        D_00139B80.cur.f[1] = r.y;
        changed = 1;
    } else if (r.y + r.h - 1.0f < D_00139B80.cur.f[1]) {
        D_00139B80.cur.f[1] = r.y + r.h - 1.0f;
        changed = 1;
    }
    return changed;
}

static void func_000D8380(Window *o)
{
    int changed = 0;
    Rect *rects = o->r;

    if (!(FLAG(o, 9))) {
        changed = clampCursor(getRect(rects));
    }
    if (changed) {
        Vec2 *c = (Vec2 *)&D_00139B80.cur;

        mouseSetCursorPosition(c->x, c->y);
        *(volatile float *)&((volatile Vec2 *)D_00139B80.mouse)->x = c->x;
        D_00139B80.mouse->y = c->y;
    }
}

/* Picks the resize cursor from the border the mouse is over. */
static inline int hitRect(Rect *r, Vec2 *p)
{
    int in = 0;

    if (p->x >= r->x && p->y >= r->y && r->x + r->w > p->x && r->y + r->h > p->y) {
        in = 1;
    }
    return in;
}

static void func_000D84C8(int keep)
{
    WindowRec *h = windowGetCurrentWindowHandle();
    Window *o = 0;
    Rect *w;

    if (h) {
        o = h->win;
    }
    w = 0;
    if (o) {
        w = o->r;
    }
    D_00139B80.cursor = 0;
    if (w && (FLAG(o, 6)) && !o->folded) {
        if (hitRect(&w[WINDOW_TOP_LEFT + 0], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 3;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 2], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 4;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 5], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 4;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 7], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 3;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 1], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 1;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 3], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 2;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 4], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 2;
        } else if (hitRect(&w[WINDOW_TOP_LEFT + 6], (Vec2 *)&D_00139B80.cur)) {
            D_00139B80.cursor = 1;
        }
    }
    if (!keep) {
        D_00139B80.cursor = 6;
    }
    if (D_00139B80.tex) {
        texTransRequest(D_00139B80.tex, 3, 0);
    }
}

static inline void listAppend(WindowRec *r)
{
    WindowRec *t;

    r->next = 0;
    t = D_00139B80.tail;
    r->prev = t;
    if (t != 0)
        t->next = r;
    D_00139B80.tail = r;
    if (D_00139B80.head == 0)
        D_00139B80.head = r;
}

static inline void listRemove(WindowRec *r)
{
    if (r->prev != 0)
        r->prev->next = r->next;
    if (r->next != 0)
        r->next->prev = r->prev;
    if (r == D_00139B80.head)
        D_00139B80.head = r->next;
    if (r == D_00139B80.tail)
        D_00139B80.tail = r->prev;
    r->prev = 0;
    r->next = 0;
}

static inline void setCursorPos(Vec4 *position)
{
    D_00139B80.cur.q = position->q;
    mouseSetCursorPosition(position->f[0], position->f[1]);
    D_00139B80.mouse->x = position->f[0];
    D_00139B80.mouse->y = position->f[1];
}

static inline void onWindow(WindowRec *r, float *o)
{
    Vec4 v;
    Window *ww = r->win;

    memset(&v, 0, 16);
    v.f[0] = o[0] + ww->r[WINDOW_BODY].x;
    v.f[1] = o[1] + ww->r[WINDOW_BODY].y;
    setCursorPos(&v);
}

/* Draws the windows back to front, raising the ones that asked for it. */
void windowDraw(void)
{
    WindowRec *r;
    WindowRec *sel;
    int id;
    int buf;

    iosDlPushLayer(0x1E);
    if (D_00139B80.head) {
        for (r = D_00139B80.tail; r; r = r->prev) {
            Window *w = r->win;
            w->flags.l &= ~4;
            if (w->raise) {
                Window *w2 = r->win;
                listRemove(r);
                listAppend(r);
                w2->raise = 0;
            }
        }
        D_00139B80.tail->win->flags.l |= 4;
        sel = func_000D59E8();
        for (r = D_00139B80.tail; r; r = r->prev) {
            Window *w = r->win;
            w->flags.b.target = r == sel;
            w->flags.b.hover = isInsideRect(&w->r[WINDOW_BODY].x, D_00139B80.cur.f);
        }
        buf = 0xFFE3D0;
        for (r = D_00139B80.head; r; r = r->next, buf += 0x10) {
            Window *w;
            DC *dc;
            w = r->win;
            id = iosDlGetWorkBufId();
            dc = &r->res->dc[id];
            if (w->destroy || (w->flags.i & 1))
                continue;
            switch (D_00139B80.mode) {
            case 0:
                break;
            case 1:
                if (!FLAG(w, 2))
                    continue;
                break;
            case 2:
                continue;
            }
            iosDlLockObj(r->obj);
            if (FLAG(w, 5)) {
                Window *v;
                int sw, sh, x, y, ww, hh, ox, oy;
                func_000D5F00(w, buf);
                v = r->win;
                sw = getDrawScreenWidth();
                sh = getDrawScreenHeight();
                x = v->r[WINDOW_BODY].x + (float)(sw >> 1);
                y = v->r[WINDOW_BODY].y + (float)(sh >> 1);
                ww = v->r[WINDOW_BODY].w;
                hh = v->r[WINDOW_BODY].h;
                ox = -x - ww / 2;
                oy = -y - hh / 2;
                if (x < 0) {
                    ww += x;
                    x = 0;
                } else if (sw - 1 < x) {
                    x = sw - 1;
                }
                if (y < 0) {
                    hh += y;
                    y = 0;
                } else if (sh - 1 < y) {
                    y = sh - 1;
                }
                if (sw - 1 < x + ww)
                    ww = sw - x - 1;
                if (sh - 1 < y + hh)
                    hh = sh - y - 1;
                iosSetDCViewPortCenter(dc, x, y, ww, (v->folded & 1) ? 0 : hh, ox, oy);
            }
            iosPushDC(dc);
            if (w->drawBody)
                w->drawBody(*r->obj, w);
            if (FLAG(w, 5)) {
                if (w->controls)
                    func_000D73F0(w, buf);
                if (w->draw)
                    w->draw(*r->obj, w);
            }
            iosPopDC();
        }
        for (r = D_00139B80.head; r; r = r->next) {
            Window *w = r->win;
            if (w->flags.i & 1) {
                if (w == D_00139B80.tail->win && FLAG(w, 1)) {
                    float off[2];
                    off[0] = 4.0f;
                    off[1] = 4.0f;
                    onWindow(r, off);
                }
                w->flags.l &= ~1;
            }
        }
    }
    func_000D84C8(D_00139B80.mode != 2);
    iosDlPopLayer();
}

static inline int isInsideRectWin(Window *w, float *rect, float *pos)
{
    int inside;
    float x, y;
    if (w == 0)
        return isInsideRect(rect, pos);
    inside = 0;
    x = rect[0] + w->ofs.x;
    if (x <= pos[0]) {
        y = rect[1] + w->ofs.y;
        if (y <= pos[1] && pos[0] < x + rect[2] && pos[1] < y + rect[3])
            inside = 1;
    }
    return inside;
}

static int func_000D8DF0(Window *w)
{
    int f;
    float *p;
    int on;

    on = w->flags.b.target;
    p = w ? &w->r[0].x : 0;
    f = on != 0;
    if (p) {
        if (isInsideRectWin(w, p + 4, D_00139B90.f))
            f |= 4;
        if (isInsideRect(p + 8, D_00139B90.f) || isInsideRect(p + 12, D_00139B90.f) ||
            isInsideRect(p + 16, D_00139B90.f))
            f |= 8;
        if (isInsideRect(p + 32, D_00139B90.f) || isInsideRect(p + 40, D_00139B90.f) ||
            isInsideRect(p + 52, D_00139B90.f) || isInsideRect(p + 60, D_00139B90.f) ||
            isInsideRect(p + 36, D_00139B90.f) || isInsideRect(p + 44, D_00139B90.f) ||
            isInsideRect(p + 48, D_00139B90.f) || isInsideRect(p + 56, D_00139B90.f))
            f |= 0x10;
    }
    if (w->flags.b.target) {
        if (D_00139B80.mouse->trig[0])
            f |= 0x20;
        if (D_00139B80.mouse->trig[1])
            f |= 0x40;
        if (D_00139B80.mouse->trig[2])
            f |= 0x80;
        if (D_00139B80.mouse->dbl[0])
            f |= 0x100;
        if (D_00139B80.mouse->dbl[1])
            f |= 0x200;
        if (D_00139B80.mouse->dbl[2])
            f |= 0x400;
        if (D_00139B80.mouse->rel[0])
            f |= 0x800;
        if (D_00139B80.mouse->rel[1])
            f |= 0x1000;
        if (D_00139B80.mouse->rel[2])
            f |= 0x2000;
        if (D_00139B80.mouse->held[0])
            f |= 0x4000;
        if (D_00139B80.mouse->held[1])
            f |= 0x8000;
        if (D_00139B80.mouse->held[2])
            f |= 0x10000;
    }
    if (D_00139B80.x8)
        f |= 0x20000;
    if (D_00139B80.xC)
        f |= 0x40000;
    return f;
}

/* Takes a window off the list, waits for the windows it owns to go, and deletes it. */
static void func_000D93F0(Window *w)
{
    WindowRec *n = w->rec;
    WindowRec *o = n->parent;
    Control *c;
    int *p;
    int last;
    int cnt;

    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    if (n == D_00139B80.head)
        D_00139B80.head = n->next;
    if (n == D_00139B80.tail)
        D_00139B80.tail = n->prev;
    n->next = 0;
    n->prev = 0;
    if (o) {
        o->win->flags.l &= ~0x100;
        o->win->flags.l |= 0x200;
        o->win->raise = 1;
        o->win->status = 0;
        for (c = o->win->controls; c; c = c->next)
            c->state = 0;
    }
    for (;;) {
        cnt = 0;
        last = 0;
        for (p = isysGroupForFirst(&w->group, 0); p; p = isysGroupForNext(p, 0)) {
            last = *p;
            cnt++;
        }
        if (last)
            isysGroupForExit(last, 0);
        if (!cnt)
            break;
        isysSleepSubThread();
    }
    RequestDeleteWindowObj((int)n->obj);
}

#define HIT(i) isInsideRect(&w->r[i].x, D_00139B80.cur.f)

static inline void requestClose(Window *w)
{
    if (w != 0)
        w->destroy = 1;
}

static inline Rect controlRect(Control *c, Rect *r)
{
    Rect o;

    o.x = r[1].x + c->rect.x;
    o.y = r[1].y + c->rect.y;
    o.w = c->rect.w == 0.0f ? r[1].w : c->rect.w;
    o.h = c->rect.h == 0.0f ? r[1].h : c->rect.h;
    return o;
}

static inline void controlSetState(Control *c, int state)
{
    c->state = state;
    if (c->update != 0)
        c->update(c);
}

static inline void controlsRelease(Window *w)
{
    Control *c;

    for (c = w->controls; c != 0; c = c->next) {
        if (c->state & 1)
            controlSetState(c, 2);
        else
            c->state = 0;
    }
}

/* The window's thread: title bar, close box, moving and resizing with the mouse, then its controls. */
static void T_000D9560(void)
{
    Window *w = GetWindowClass(isysGetThisSubThread());
    Rect *r = w->r;

    for (;;) {
        if (w->destroy) {
            func_000D93F0(w);
        } else if (!(w->flags.i & 1) && FLAG(w, 5) && !FLAG(w, 8) && !FLAG(w, 9)) {
            if (FLAG(w, 3)) {
                if (D_00139B80.mouse->dbl[0] && w->hasTitle && (w->flags.l & 0xC0) == 0x40 && HIT(WINDOW_TITLE))
                    w->folded ^= 1;
                if (D_00139B80.mouse->trig[0]) {
                    int size = 0;

                    if (FLAG(w, 6))
                        size = w->folded == 0;
                    if (size && HIT(WINDOW_TOP_LEFT))
                        w->flags.p.drag = DRAG_TOP_LEFT;
                    else if (size && HIT(WINDOW_TOP_RIGHT))
                        w->flags.p.drag = DRAG_TOP_RIGHT;
                    else if (size && HIT(WINDOW_BOTTOM_LEFT))
                        w->flags.p.drag = DRAG_BOTTOM_LEFT;
                    else if (size && HIT(WINDOW_BOTTOM_RIGHT))
                        w->flags.p.drag = DRAG_BOTTOM_RIGHT;
                    else if (size && HIT(WINDOW_TOP))
                        w->flags.p.drag = DRAG_TOP;
                    else if (size && HIT(WINDOW_LEFT))
                        w->flags.p.drag = DRAG_LEFT;
                    else if (size && HIT(WINDOW_RIGHT))
                        w->flags.p.drag = DRAG_RIGHT;
                    else if (size && HIT(WINDOW_BOTTOM))
                        w->flags.p.drag = DRAG_BOTTOM;
                    else if (w->hasTitle && w->hasClose && HIT(WINDOW_CLOSE))
                        requestClose(w);
                    else if (w->hasTitle && HIT(WINDOW_TITLE))
                        w->flags.p.drag = DRAG_TITLE;
                    if (!FLAG(w, 2))
                        w->raise = 1;
                }
                if (D_00139B80.mouse->trig[2] && isInsideRect(&w->rect.x, D_00139B80.cur.f))
                    w->flags.p.drag = DRAG_MOVE;
            }
            if (FLAG(w, 2)) {
                if (D_00139B80.mouse->held[2] && w->flags.p.drag == DRAG_MOVE) {
                    w->rect.x += D_00139B80.mouse->dx;
                    w->rect.y += D_00139B80.mouse->dy;
                }
                if (D_00139B80.mouse->held[0]) {
                    switch (w->flags.p.drag) {
                    case DRAG_TITLE:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.y += D_00139B80.mouse->dy;
                        break;
                    case DRAG_MOVE:
                        break;
                    case DRAG_TOP:
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case DRAG_LEFT:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.w -= D_00139B80.mouse->dx;
                        break;
                    case DRAG_RIGHT:
                        w->rect.w += D_00139B80.mouse->dx;
                        break;
                    case DRAG_BOTTOM:
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    case DRAG_TOP_LEFT:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.w -= D_00139B80.mouse->dx;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case DRAG_TOP_RIGHT:
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.w += D_00139B80.mouse->dx;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case DRAG_BOTTOM_LEFT:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.w -= D_00139B80.mouse->dx;
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    case DRAG_BOTTOM_RIGHT:
                        w->rect.w += D_00139B80.mouse->dx;
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    }
                }
            }
            if (D_00139B80.mouse->rel[2] && w->flags.p.drag == DRAG_MOVE)
                w->flags.p.drag = DRAG_NONE;
            if (D_00139B80.mouse->rel[0] && w->flags.p.drag != DRAG_NONE) {
                w->flags.p.drag = DRAG_NONE;
                if (w->rect.w < 16.0f)
                    w->rect.w = 16.0f;
                if (w->rect.h < 16.0f)
                    w->rect.h = 16.0f;
            }
            w->status = 0;
            w->wheel = 0.0f;
            func_000D7AF0(w);
            if ((w->flags.l & 0x84) == 0x84)
                func_000D8380(w);
            if (FLAG(w, 2)) {
                w->status = func_000D8DF0(w);
                w->cursor.x = D_00139B80.cur.f[0] - r[1].x;
                w->cursor.y = D_00139B80.cur.f[1] - r[1].y;
                w->wheel = D_00139B80.mouse->wheel;
                if (HIT(WINDOW_BODY)) {
                    Control *c;

                    for (c = w->controls; c != 0; c = c->next) {
                        Rect rc = controlRect(c, r);
                        int state;

                        if (isInsideRectWin(w, &rc.x, D_00139B80.cur.f)) {
                            state = func_000D8DF0(w);
                            controlSetState(c, state);
                        } else if (c->state & 1) {
                            state = 2;
                            controlSetState(c, state);
                        } else {
                            c->state = 0;
                        }
                    }
                } else {
                    controlsRelease(w);
                }
            } else {
                controlsRelease(w);
            }
        }
        isysSleepSubThread();
    }
}

WindowRec *windowCreate(WindowDesc *desc, WindowRec *parent, int group)
{
    int sw;
    int sh;
    int *obj;
    Window *win;
    WindowRec *rec;
    int i;

    sw = getDrawScreenWidth();
    sh = getDrawScreenHeight();
    desc->x -= (float)(sw >> 1);
    desc->y -= (float)(sh >> 1);
    obj = CreateWindowObj(rootPtn, desc, T_000D9560, 0);
    if (obj == 0)
        return 0;
    isysAddGroupWithLinkParam(obj, &B_0014E888[group], 0, 0);
    win = GetWindowClass(obj);
    rec = iosMallocAlign(*obj, 0x20, 0x10);
    rec->start = iosGetSecondFromTCount(iosGetTCountExtension());
    *(int *)&rec->open = 0;
    if (rec == 0)
        return 0;
    win->rec = rec;
    rec->obj = obj;
    rec->win = win;
    rec->parent = parent;
    if (parent != 0) {
        isysAddGroupWithLinkParam(obj, &parent->win->group, 0, 0);
        parent->win->flags.l |= 0x100;
        parent->win->flags.l &= ~4;
        parent->win->flags.l &= ~8;
        parent->win->flags.l &= ~0x10;
    }
    rec->res = iosCreateDC(*rec->obj, 2);
    for (i = 0; i < 2; i++) {
        Window *w2;
        DC *dc;
        int fbp, zbp;
        int w, h;
        int x, y, ww, wh;
        int cx, cy;

        fbp = getDrawBufferAddressFBP();
        zbp = getZBufferAddressFBP();
        iosSetDCParam((DC *)((int)rec->res->dc + i * 0x190), fbp, zbp, sw, sh);
        iosSetDCClearParam((DC *)((int)rec->res->dc + i * 0x190), 0, 0, 0, 0, 0x80);
        dc = (DC *)(i * 0x190 + (int)rec->res->dc);
        w2 = rec->win;
        w = getDrawScreenWidth();
        h = getDrawScreenHeight();
        x = (int)(w2->r[WINDOW_BODY].x + (float)(w >> 1));
        y = (int)(w2->r[WINDOW_BODY].y + (float)(h >> 1));
        ww = (int)w2->r[WINDOW_BODY].w;
        wh = (int)w2->r[WINDOW_BODY].h;
        cx = -x - ww / 2;
        cy = -y - wh / 2;
        if (x < 0) {
            ww += x;
            x = 0;
        } else if (w - 1 < x) {
            x = w - 1;
        }
        if (y < 0) {
            wh += y;
            y = 0;
        } else if (h - 1 < y) {
            y = h - 1;
        }
        if (w - 1 < x + ww)
            ww = w - x - 1;
        if (h - 1 < y + wh)
            wh = h - y - 1;
        iosSetDCViewPortCenter(dc, x, y, ww, (w2->folded & 1) ? 0 : wh, cx, cy);
    }
    func_000D7AF0(win);
    if (desc->top) {
        listAppend(rec);
    } else {
        WindowRec *t = D_00139B80.tail;
        listAppend(rec);
        if (t != 0) {
            Window *tw = t->win;
            listRemove(t);
            listAppend(t);
            tw->raise = 0;
        }
    }
    win->flags.l |= 1;
    win->flags.l |= 2;
    mouseClearStatus(D_00139B80.mouse);
    D_00139B80.xC = 0;
    D_00139B80.x8 = 0;
    return rec;
}

void windowReInit(void)
{
    int i;
    int sw;
    int sh;

    sw = getDrawScreenWidth();
    sh = getDrawScreenHeight();

    for (i = 0; i < 2; i++) {
        int *g;
        WindowObjView *last = 0;

        for (g = isysGroupForFirst(&B_0014E888[i], 0); g != 0; g = isysGroupForNext(g, 0)) {
            WindowRec *wo;
            int j;

            last = (WindowObjView *)*g;
            wo = last->rec;
            for (j = 0; j < 2; j++) {
                Window *win;
                DC *dc;
                int fbp, zbp;
                int w, h;
                int x, y, ww, wh;
                int cx, cy;

                fbp = getDrawBufferAddressFBP();
                zbp = getZBufferAddressFBP();
                iosSetDCParam(&wo->res->dc[j], fbp, zbp, sw, sh);
                dc = (DC *)(i * 0x190 + (int)wo->res->dc);
                win = wo->win;
                w = getDrawScreenWidth();
                h = getDrawScreenHeight();
                x = (int)(win->r[WINDOW_BODY].x + (float)(w >> 1));
                y = (int)(win->r[WINDOW_BODY].y + (float)(h >> 1));
                ww = (int)win->r[WINDOW_BODY].w;
                wh = (int)win->r[WINDOW_BODY].h;
                cx = -x - ww / 2;
                cy = -y - wh / 2;
                if (x < 0) {
                    ww += x;
                    x = 0;
                } else if (w - 1 < x) {
                    x = w - 1;
                }
                if (y < 0) {
                    wh += y;
                    y = 0;
                } else if (h - 1 < y) {
                    y = h - 1;
                }
                if (w - 1 < x + ww)
                    ww = w - x - 1;
                if (h - 1 < y + wh)
                    wh = h - y - 1;
                iosSetDCViewPortCenter(dc, x, y, ww, (win->folded & 1) ? 0 : wh, cx, cy);
            }
        }
        if (last != 0)
            isysGroupForExit((int)last, 0);
    }
}

int *windowSemiTransRate(void)
{
    return &D_00139BC0;
}

void *windowDisplayMode(void)
{
    return D_00139BC4;
}

void windowFontColor(Window *w, FontColor *font)
{
    w->font = *font;
}

void windowSpriteNoTex(Window *win, Rect r, float z, Color *col)
{
    int x, y;

    iosDlPushLayer(0x1E);
    gsRegBegin();
    gsReg(0x47, 0x30000);
    x = (int)(r.x + win->ofs.x - win->r[WINDOW_BODY].w * 0.5f);
    y = (int)(r.y + win->ofs.y - win->r[WINDOW_BODY].h * 0.5f);
    spriteDrawNoTex(x, y,
                    (r.w == 0.0f) ? (int)(win->r[WINDOW_BODY].w + 1.0f) : (int)r.w,
                    (r.h == 0.0f) ? (int)(win->r[WINDOW_BODY].h + 1.0f) : (int)r.h,
                    (int)z, col->r, col->g, col->b, col->a);
    gsReg(0x47, 0x5140B);
    gsRegEnd();
    iosDlPopLayer();
}

void windowSprite(Window *win, Rect r, float z, Color *col, Texture *tex)
{
    int tw = 0;
    int th = 0;

    if (tex != 0) {
        TexOrigin *origin;
        iosDlPushLayer(0x1E);
        texTransRequest(tex, 3, 0);
        texGetSize(tex, &tw, &th);
        gsRegBegin();
        origin = tex->info->origin;
        gsReg(0x47, 0x30000);
        spriteDrawUVSensitive((int)(r.x + win->ofs.x - win->r[WINDOW_BODY].w * 0.5f),
                              (int)(r.y + win->ofs.y - win->r[WINDOW_BODY].h * 0.5f),
                              (r.w != 0.0f) ? (int)r.w : (int)win->r[WINDOW_BODY].w,
                              (r.h != 0.0f) ? (int)r.h : (int)win->r[WINDOW_BODY].h, (int)z,
                              origin->u, origin->v, ((tw - 1) << 4) + origin->u, ((th - 1) << 4) + origin->v,
                              col->r >> 1, col->g >> 1, col->b >> 1, col->a);
        gsReg(0x47, 0x5140B);
        gsRegEnd();
        iosDlPopLayer();
    }
}

int windowCheckCursorInRect(Window *window, float *rect, float *cursor)
{
    float x = rect[0];
    if (window == 0) {
        float cursorY;
        float cursorX;
        return x <= (cursorX = cursor[0]) && rect[1] <= (cursorY = cursor[1])
            && cursorX < x + rect[2] && cursorY < rect[1] + rect[3];
    }
    else {
        float y;
        float shiftedX = x + window->ofs.x;
        return shiftedX <= cursor[0] && (y = rect[1] + window->ofs.y) <= cursor[1]
            && cursor[0] < shiftedX + rect[2] && cursor[1] < y + rect[3];
    }
}

void windowGetCursorPos(Vec4 *out)
{
    out->q = D_00139B90.q;
}

void windowSetCursorPos(Vec4 *position)
{
    char *state = (char *)&D_00139B90;
    ((Vec4 *)state)->q = position->q;
    state -= 0x10;
    mouseSetCursorPosition(position->f[0], position->f[1]);
    (*(Vec4 **)(state + 4))->f[0] = position->f[0];
    (*(Vec4 **)(state + 4))->f[1] = position->f[1];
}

void windowGetCursorPosOnWindow(WindowRec *rec, Vec4 *pos)
{
    Window *w = rec->win;
    pos->q = D_00139B90.q;
    pos->f[0] -= w->r[WINDOW_BODY].x;
    pos->f[1] -= w->r[WINDOW_BODY].y;
}

void windowSetCursorPosOnWindow(WindowRec *rec, Vec4 *position)
{
    Vec4 absolute;
    char *state = (char *)&D_00139B90;
    Window *window = rec->win;
    memset(&absolute, 0, sizeof(absolute));
    absolute.f[0] = position->f[0] + window->r[WINDOW_BODY].x;
    absolute.f[1] = position->f[1] + window->r[WINDOW_BODY].y;
    ((Vec4 *)state)->q = absolute.q;
    state -= 0x10;
    mouseSetCursorPosition(absolute.f[0], absolute.f[1]);
    (*(Vec4 **)(state + 4))->f[0] = absolute.f[0];
    (*(Vec4 **)(state + 4))->f[1] = absolute.f[1];
}

Mouse *windowGetMouseStatus(void)
{
    return D_00139B80.mouse;
}

WindowRec *windowGetCurrentWindowHandle(void)
{
    return D_00139B80.tail;
}

WindowRec *windowGetTargetWindowHandle(void)
{
    WindowRec *w;

    for (w = D_00139B80.tail; w != 0; w = w->prev) {
        if (w->win->flags.b.target)
            return w;
    }
    return 0;
}

void windowDelete(WindowRec *rec)
{
    void (*close)(int, Window *);

    if (rec == 0)
        return;
    close = rec->win->close;
    if (close != 0)
        close(*rec->obj, rec->win);
    iosReleaseDC(rec->res);
}

void windowCloseRequest(Window *w)
{
    if (w != 0)
        w->destroy = 1;
}

void windowDeleteAllObjByGroup(int grp)
{
    int o = 0;
    int *g;
    Window *w;

    for (g = isysGroupForFirst(&B_0014E888[grp], 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = *g;
        w = (Window *)((char *)o + 0x20);
        if (w != 0)
            w->destroy = 1;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

void windowDeleteControl(Control *c)
{
    Control *p = c->window->controls;

    if (p != 0) {
        while (p->next != c) {
            p = p->next;
            if (p == 0)
                goto end;
        }
        p->next = c->next;
    }
end:
    iosFree(c);
}

void windowInit(void)
{
    int i;

    D_00139B80.cursor = 0;
    D_00139B80.head = 0;
    D_00139B80.tail = 0;
    D_00139B80.title.b = 0xFF;
    D_00139B80.title.g = 0xFF;
    D_00139B80.title.r = 0xFF;
    D_00139B80.title.a = 0x70;
    D_00139B80.mouse = usbdevMouseGetStatus();
    for (i = 0; i < 2; i++)
        isysInitGroup(&B_0014E888[i]);
}

void windowSetTex(void *tex)
{
    D_00139B80.tex = tex;
}
