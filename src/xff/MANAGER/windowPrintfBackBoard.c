/* windowPrintf over a backing board: draws a box sized to the formatted
 * text in the inverse of the window colour, then prints the text on it.
 * fmt is pinned to $s1 like windowPrintf; the board rectangle and colour
 * share one stack slot, hence the union. */
typedef char *va_list;
#define va_start(ap, last)     (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))

typedef struct {
    float f[4];
} Rect;

typedef struct {
    int c[4];
} __attribute__((aligned(8))) Col4;

typedef union {
    Rect r;
    Col4 c;
} RectCol;

extern float D_00139B68[];
extern int D_00139BC0;
extern int *getFontBoard(void);
extern int vsprintf(char *, const char *, va_list);
extern unsigned int strlen(const char *);
extern void windowSpriteNoTex(void *, Rect *, void *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int kColor(int, float, float, float, float);
extern void kPrintf(int, int, const char *, ...);

void windowPrintfBackBoard(char *w, const char *fmt_, float x, float y, ...)
{
    register const char *fmt asm("$17") = fmt_;
    char buf[0x100];
    Rect rect;
    RectCol rc;
    Col4 col;
    va_list ap;
    float fade;
    float px, py;
    int *board;
    int saved;
    unsigned int *wc;

    if (((int)(*(long *)(w + 0x1B8) >> 2) & 1) == 0)
        fade = D_00139B68[D_00139BC0];
    else
        fade = 1.0f;
    px = x + *(float *)(w + 0x198);
    py = y + *(float *)(w + 0x19C);
    if (px > -16.0f && py > -16.0f && px < *(float *)(w + 0x26C) && py < *(float *)(w + 0x270)) {
        board = getFontBoard();
        saved = *board;
        va_start(ap, y);
        vsprintf(buf, fmt, ap);
        *board = 0;
        wc = (unsigned int *)(w + 0x1F0);
        rc.r.f[0] = x - 4.0f;
        rc.r.f[1] = y - 2.0f;
        rc.r.f[2] = (float)strlen(buf) * 7.0f + 8.0f;
        rc.r.f[3] = 20.0f;
        rect = rc.r;
        col.c[0] = 0xFF - *(unsigned int *)(w + 0x1F0);
        col.c[1] = 0xFF - *(unsigned int *)(w + 0x1F4);
        col.c[2] = 0xFF - *(unsigned int *)(w + 0x1F8);
        col.c[3] = 0x40;
        rc.c = col;
        windowSpriteNoTex(w, &rect, &rc.c, 16777215.0f);
        iosDlPushLayer(0x1E);
        {
            float r = (float)wc[0] / 255.0f;
            float g = (float)wc[1] / 255.0f;
            float b = (float)wc[2] / 255.0f;
            float al = (float)wc[3] * 0.0078125f * fade;
            kColor(wc[4], r, g, b, al);
        }
        kPrintf((int)(x + *(float *)(w + 0x198) - *(float *)(w + 0x26C) * 0.5f), (int)(y + *(float *)(w + 0x19C) - *(float *)(w + 0x270) * 0.5f), buf);
        *board = saved;
        iosDlPopLayer();
    }
}
