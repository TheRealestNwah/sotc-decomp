/* Static draw callback (fn68) of the createStringInputDialog keyboard window. Needs -fno-strict-aliasing. */
typedef struct { float f[4]; } Rect;
typedef struct { int c[4]; } __attribute__((aligned(8))) Col4;
typedef struct { int f[8]; } __attribute__((aligned(8))) Color8;
typedef struct { float x, y; signed char c; char pad9[3]; char *str; } KeyEnt;
typedef struct { char pad0[0x14]; char *buf; int pos; } Input;
typedef struct { char pad0[0x1B0]; float w; char pad1B4[0x3E0 - 0x1B4]; Input *in; } Win;

extern void *memset(void *, int, unsigned int);
extern long iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(long);
extern void windowSpriteNoTex(void *, Rect *, void *, float);
extern void windowFontColor(void *, void *);
extern void windowPrintf(void *, float, float, const char *, ...);
extern Color8 D_00141340, D_00140EB0, D_00141360;
extern Col4 D_00141380;
extern char D_00140E90[];
extern KeyEnt D_00139730[5][13];
extern int D_00139B40;
extern int D_00139B44;

static void func_000D3B80(void *unused, Win *w)
{
    int col[4];
    Color8 c1;
    Color8 c2;
    Color8 c3;
    Rect rect;
    Rect r2;
    char s[33];
    Input *in;
    int blink;
    int i;
    int r;
    int c;

    in = w->in;
    memset(col, 0, sizeof(col));
    col[3] = 0x80;
    c1 = D_00141340;
    c2 = D_00140EB0;
    c3 = D_00141360;
    r2.f[0] = 0.0f;
    r2.f[1] = 4.0f;
    r2.f[2] = w->w;
    r2.f[3] = 24.0f;
    rect = r2;
    blink = (int)(iosGetSecondFromTCount(iosGetTCountExtension()) * 2.0f);
    windowSpriteNoTex(w, &rect, col, 16777215.0f);
    windowFontColor(w, &c1);
    windowPrintf(w, 4.0f, 6.0f, D_00140E90, in->buf);
    if (blink & 1) {
        for (i = 0; i <= 32; i++)
            s[i] = (i < in->pos) << 5;
        s[in->pos] = '_';
        windowFontColor(w, &c3);
        windowPrintf(w, 4.0f, 10.0f, D_00140E90, s);
    }
    for (i = 0; i < 5; i++) {
        for (c = 0; c < 13; c++) {
            KeyEnt *k = &D_00139730[i][c];
            if (i == D_00139B44 && c == D_00139B40) {
                {
                    union { Rect r; Col4 c; } t;
                    t.r.f[0] = k->x;
                    t.r.f[1] = k->y;
                    t.r.f[2] = 15.0f;
                    t.r.f[3] = 17.0f;
                    r2 = t.r;
                    t.c = D_00141380;
                    windowSpriteNoTex(w, &r2, &t.c, 16777215.0f);
                }
                windowFontColor(w, &c1);
            } else {
                windowFontColor(w, &c2);
            }
            windowPrintf(w, k->x, k->y, D_00140E90, k->str);
        }
    }
}
