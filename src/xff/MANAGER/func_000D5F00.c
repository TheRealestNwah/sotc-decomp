/* Draws a debug window's frame: the rounded body with its drop shadow, the title bar with the close and fold
 * boxes, and the border. drawFrame is a nested function (the Original passes it a static chain). */
typedef unsigned long u64;
typedef unsigned int u32;
typedef struct { float x, y; } Vec2;
typedef float Vec4[4] __attribute__((aligned(16)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) VecInit;
typedef struct { float x, y, a; } V3;
typedef struct { float x, y, w, h; } Rect;
typedef struct { u32 r, g, b, a; } __attribute__((aligned(16))) Color;
typedef struct {
    char pad0[0xC];
    float start;
    float open;
} WinRec;
typedef struct {
    char pad0[0x94];
    WinRec *rec;
    char pad98[0x1B8 - 0x98];
    u64 flags;
    int closed;
    char pad1C4[0x210 - 0x1C4];
    Color color;
    Color active;
    int hasTitle;
    int hasClose;
    int hasFold;
    char pad23C[0x250 - 0x23C];
    int border;
    Rect r[24];
} Window;

extern float D_00139B50[];
extern int D_00139BC0;
extern long iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(long);
extern void iosGetSinCosf(float *, float);
extern void gsRegBegin();
extern void gsReg();
extern void gsRegEnd();
extern void func_000D5A90(Window *);

#define FLAG(w, n) ((int)((w)->flags >> (n)) & 1)
#define RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))
#define XYZ(px, py) XYZF((int)(((px) + 2048.0f) * 16.0f), (int)(((py) + 2048.0f) * 16.0f), z, 0xFF)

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
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "lqc2 $vf6, 0(%1)\n\t"
        "vmul.xyz $vf5, $vf5, $vf6\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(a), "r"(b) : "memory");
}

static inline void vecAdd(float *a, float *b)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "lqc2 $vf6, 0(%1)\n\t"
        "vadd.xyz $vf5, $vf5, $vf6\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(a), "r"(b) : "memory");
}

static inline void setVec(float *d, VecInit *s)
{
    *(VecInit *)d = *s;
}

static void func_000D5F00(Window *w, int z)
{
    Vec4 center;
    float pts[4][8][4];
    Vec4 radius, inset;
    Rect *r = w->r;
    WinRec *rec = w->rec;
    float fade = rec->open * D_00139B50[D_00139BC0];
    float now;
    int i, j;
    auto void drawFrame(float *rect, u64 z, u32 *col) __asm__("func_000D5CE8");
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

    now = iosGetSecondFromTCount(iosGetTCountExtension());
    gsRegBegin();
    gsReg(0x14, 0L);
    gsReg(0x47, 0x30000L);
    gsReg(8, 5L);
    gsReg(0x42, 0x8000000044L);
    gsRegEnd();
        setVec(radius, &(VecInit){ 8.0f, 11.0f, 0.0f, 0.0f });
    setVec(inset, &(VecInit){ 3.0f, 5.0f, 0.0f, 0.0f });
    {
        Vec4 corner[4] = {
            { r[1].x + r[1].w - inset[0], r[1].y + r[1].h - inset[1], 0.0f, 0.0f },
            { r[1].x + inset[0], r[1].y + r[1].h - inset[1], 0.0f, 0.0f },
            { r[1].x + inset[0], r[1].y + inset[1], 0.0f, 0.0f },
            { r[1].x + r[1].w - inset[0], r[1].y + inset[1], 0.0f, 0.0f },
        };

        if (w->hasTitle) {
            corner[2][1] -= 16.0f;
            corner[3][1] -= 16.0f;
        }
        center[0] = r[1].x + r[1].w * 0.5f;
        center[1] = r[1].y + r[1].h * 0.5f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                iosGetSinCosf(((float (*)[4])pts)[i * 8 + j], i * 3.1415926f * 0.5f + j * 0.22439947f);
                vecMul(pts[i][j], radius);
                vecAdd(pts[i][j], corner[i]);
            }
        }
        if (!(w->closed & 1)) {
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
                gsReg(4, XYZ(center[0], center[1]));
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
            if (w->closed & 1) {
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
                drawFrame(&r[5].x, z + 1, &c2.r);
                gsReg(0, 0x89);
                gsReg(1, RGBAQ(0xFF, 0xFF, 0xFF, c2.a, 0x3F800000));
                gsReg(4, XYZ(r[5].x, r[5].y));
                gsReg(4, XYZ(r[5].x + r[5].w, r[5].y + r[5].h));
                gsReg(0, 0x89);
                gsReg(4, XYZ(r[5].x + r[5].w, r[5].y));
                gsReg(4, XYZ(r[5].x, r[5].y + r[5].h));
                gsRegEnd();
            }
            if (w->hasFold) {
                gsRegBegin();
                drawFrame(&r[5].x, z + 1, &c2.r);
                gsReg(0, 0x89);
                gsReg(1, RGBAQ(0xFF, 0xFF, 0xFF, c2.a, 0x3F800000));
                gsReg(4, XYZ(r[5].x, r[5].y));
                gsReg(4, XYZ(r[5].x + r[5].w, r[5].y));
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
    gsReg(0x47, 0x5140BL);
    gsReg(8, 0L);
    gsRegEnd();
}
