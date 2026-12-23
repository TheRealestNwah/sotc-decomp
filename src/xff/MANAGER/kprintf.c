#include "port.h"
#include "manager/kprintf.h"

typedef struct {
    u64 NLOOP:15; u64 EOP:1; u64 pad16:16; u64 id:14; u64 PRE:1; u64 PRIM:11; u64 FLG:2; u64 NREG:4;
    u64 REGS0:4; u64 REGS1:4; u64 REGS2:4; u64 REGS3:4; u64 REGS4:4; u64 REGS5:4; u64 REGS6:4; u64 REGS7:4;
    u64 REGS8:4; u64 REGS9:4; u64 REGS10:4; u64 REGS11:4; u64 REGS12:4; u64 REGS13:4; u64 REGS14:4; u64 REGS15:4;
} GifTag;

typedef struct { int a, b, c, d; } FontParam;
typedef struct { int pad0; int pad1; int id; int pad3; FontParam p; } Font;

/* The font info fields as the glyph code reads them (by value). */
typedef union { int i; float f; } IF;
typedef struct { IF unk0[4]; IF w; IF h; IF adv; IF f1C; } FontInfoIF;

extern char D_00135850[];
extern int D_00135AA0;
extern int D_00135B40;
extern char B_001482A8[];
extern const FontParam RO_0013CD70;
extern unsigned short RO_0013CD88[];
extern const float RO_0013CE88[16];
extern const float RO_0013CEC8[16];
extern const float RO_0013CF08[16];

extern int iosDlGetLayerNum(void);
extern void iosDlPushLayer(int);
extern int iosDlGetWorkBufId(void);
extern void iosDlChainTailCurrent(void *);
extern void iosDlPopLayer(void);
extern int iosDlGetLayer(void);
extern float UnitMatrix[];
extern void glLoadMatrixf(float *);
extern void iosgluGetViewCoordPosition(float *, float *);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int reg, u64 value);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void iosFTOI4Vector(int *dst, float *src);
extern int getDispBufferAddressTBP(void);
extern void iosGetFontInfo(void *, int);
extern unsigned int iosGetFontIDWithEUC(int);
extern unsigned int iosGetFontIDWithSJIS(int);
extern void *iosGetPacketPtrPath1(void);
extern void iosSetPacketPtrPath1(void *);
extern int *getSpriteDispFlag(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int vsprintf(char *, const char *, va_list);
extern void FlushCache(int);
extern void iosFree(int);
extern void iosSyncGP(void);
extern void iosTransTex(void *, int, int, int, int);
extern int iosEntryLocaleFontNoLoad(int, Font *);

void graphInitAllLayer(void)
{
    int i;

    for (i = 0; i < iosDlGetLayerNum(); i++) {
        iosDlPushLayer(i);
        iosDlChainTailCurrent(D_00135850 + iosDlGetWorkBufId() * 0xB0);
        iosDlPopLayer();
    }
}

/* Draws the background box behind a string. */
static void func_00014CD0(float *pos, unsigned char *str, FontInfo *font)
{
    float maxx = pos[0];
    float maxy = pos[1];
    float x0 = maxx;
    float x = maxx;
    float y = maxy;
    int v1;
    unsigned char c;
    float v[4];
    int i4[4];

    v1 = *str;
    while (v1 != 0) {
        c = v1;
        if (c < 0x20) {
            if (*str != 9) {
                if (*str == 10) {
                    x = x0;
                    y += (float)(font->h - font->f1C);
                }
            } else {
                x += (float)((((font->w << 1) - font->adv) >> 1) << 2);
            }
        } else if (((v1 + 0xE0) & 0xFF) < 0x60u) {
            if (c == 0x20)
                x += (float)(((font->w << 1) - font->adv) >> 1);
            else
                x += (float)(((font->w << 1) - font->adv) >> 1);
        } else {
            str++;
            x += (float)((font->w << 1) - font->adv);
        }
        str++;
        if (maxx < x)
            maxx = x;
        if (maxy < y)
            maxy = y;
        v1 = *str;
    }
    if (str[-1] != 10)
        maxy += (float)(font->h - font->f1C);
    gsRegBegin();
    v[0] = pos[0] + 1.5f;
    v[1] = pos[1] + 1.5f;
    v[2] = maxx + 1.5f;
    v[3] = maxy + 1.5f;
    iosFTOI4Vector(i4, v);
    gsReg(0x42, 0x8000000044ULL);
    gsReg(0, 0x4E);
    gsReg(1, 0x3F80000060000000ULL);
    gsReg(4, (i4[0] + 0x8000) | ((u64)(i4[1] + 0x8000) << 16) | 0xFFFFFFFF00000000ULL);
    gsReg(4, (i4[2] + 0x8000) | ((u64)(i4[3] + 0x8000) << 16) | 0xFFFFFFFF00000000ULL);
    gsRegEnd();
}

static inline float advance(IF w, int m, IF adv, int shift, float *r)
{
    return (float)((w.i * m - adv.i) >> shift) * r[15];
}

/* Writes one glyph sprite to the packet. Pinning c to $a0 gives the
 * Original's registers around the /7 division; taking t >> 8 into its own
 * variable before the getDispBufferAddressTBP call leaves the low nibble a
 * plain pseudo in $a0, so its unsigned float conversion shifts into $v1 like
 * the Original. Computing the last statement's advance through an inline
 * helper taking the font fields by value orders its loads like the Original. */
static int func_00014F18(PKT **pkt, float *r, unsigned int (*fn)(int), int arg, int shift)
{
    FontInfoIF info;
    float xy[4];
    int ixy[4];
    unsigned int t;
    unsigned int hi8;
    int tbp;
    register int c REGPIN("$4");
    int hi;
    float u0, v0, u1, v1;
    FontInfoIF *fi = &info;
    float s;
    float f;

    if (r[4] > r[0] || r[5] > r[1] || r[6] < r[0] || r[7] < r[1]) {
        return 0;
    }
    iosGetFontInfo(&info, D_001359F0.font);
    t = fn(arg);
    if (t >= 0x200) {
        t -= 0x380;
    }
    hi8 = t >> 8;
    tbp = getDispBufferAddressTBP();
    c = hi8;
    hi = c / 7;
    tbp += (c % 7) << 10;
    {
        unsigned int lo = t & 0xF;
        u0 = (float)lo * 0.0625f + 0.003f;
    }
    v0 = (float)((t & 0xFF) >> 4) * 0.0625f + 0.003f;
    v1 = v0 + (float)fi->h.i * 0.00390625f - 0.003f;
    u1 = u0 + (float)fi->w.i * 2.0f * 0.00390625f - 0.003f;
    xy[0] = r[0] - (float)(shift * fi->w.i / 2) + (float)(shift * 3);
    xy[1] = r[1];
    s = r[15];
    f = (float)fi->w.i;
    xy[2] = xy[0] + (shift ? f * 1.3499999046325684f : f * 2.0f) * s;
    xy[3] = xy[1] + (float)fi->h.i * s;
    iosFTOI4Vector(ixy, xy);
    (*pkt)++->d = 0x56;
    (*pkt)++->d = ((u64)(tbp | 0x10000))
              | (hi ? (u64)0xC458 << 19 : (u64)0xC448 << 19)
              | (*(int *)&r[12] ? (u64)0x2007F700 << 32 : (u64)0x2007F720 << 32);
    (*pkt)++->d = (u64)*(unsigned int *)&u0 | ((u64)*(unsigned int *)&v0 << 32);
    (*pkt)++->d = (u64)(ixy[0] + 0x8000) | ((u64)(ixy[1] + 0x8000) << 16) | ((u64)-1 << 32);
    (*pkt)++->d = (u64)*(unsigned int *)&u1 | ((u64)*(unsigned int *)&v1 << 32);
    (*pkt)++->d = (u64)(ixy[2] + 0x8000) | ((u64)(ixy[3] + 0x8000) << 16) | ((u64)-1 << 32);
    r[0] += advance(fi->w, 2, fi->adv, shift, r);
    return 1;
}

/* Draws a string at the context's cursor: fn maps a character code to its glyph. */
static void func_00015310(float *r, unsigned char *s, unsigned int (*fn)(int))
{
    FontInfo info;
    PKT *pkt;
    int n = 0;
    PKT *top;
    int c;
    int k;
    int q;

    iosGetFontInfo(&info, D_001359F0.font);
    if (r[6] < r[0]) {
        k = *s;
        while (k) {
            if ((signed char)k >= 0) {
                if (*s == 10) {
                    r[0] = r[2];
                    r[1] += (float)(info.h - info.f1C) * r[15];
                }
            } else {
                s++;
            }
            s++;
            k = *s;
        }
    }
    if (r[7] < r[1]) {
        return;
    }
    if (D_001359F0.box) {
        func_00014CD0(r, s, &info);
    }
    iosDlChainTailCurrent(&D_00135AA0);
    gsRegBegin();
    {
        gsReg(1, (u64)(int)(r[8] * 255.0f) | (u64)(int)(r[9] * 255.0f) << 8 | (u64)(int)(r[10] * 255.0f) << 16 | (u64)(int)(r[11] * 128.0f) << 24 | 0x3F80000000000000ULL);
    }
    gsRegEnd();
    top = iosGetPacketPtrPath1();
    {
        register PKT *t REGPIN("$7") = top + 4;

        ASM_BARRIER("" : "+r"(t));
        pkt = t;
    }
    while (*s) {
        if (*s < 0x20) {
            switch (*s) {
            case 9:
                goto space;
            case 10:
                r[0] = r[2];
                r[1] += (float)(info.h - info.f1C) * r[15];
                break;
            }
        } else if ((unsigned char)(*s - 0x20) < 0x60) {
            if (*s == 0x20) {
            space:
                r[0] += (float)((info.w * 2 - info.adv) >> 1) * r[15];
            } else {
                n += func_00014F18(&pkt, r, iosGetFontIDWithEUC, RO_0013CD88[*s], 1);
            }
        } else {
            n += func_00014F18(&pkt, r, fn, (s[1] << 8) | *s++, 0);
        }
        s++;
    }
    while ((unsigned int)pkt & 0xF) {
        pkt++->d = 0;
    }
    iosSetPacketPtrPath1(pkt);
    if (n > 0) {
        q = ((unsigned int)((char *)pkt - (char *)top) >> 4) - 1;
        pkt = top;
        ((u64 *)pkt)[0] = q | 0x60000000;
        pkt = (PKT *)((char *)top + 8);
        *(int *)pkt = 0x10000000;
        pkt = (PKT *)((char *)top + 12);
        *(int *)pkt = q | 0x50000000;
        pkt = (PKT *)((char *)top + 16);
        *(u128 *)pkt = 0;
        ((GifTag *)pkt)->FLG = 1;
        ((GifTag *)pkt)->PRE = 0;
        ((GifTag *)pkt)->EOP = 1;
        ((GifTag *)pkt)->NREG = 6;
        ((GifTag *)pkt)->NLOOP = n;
        ((GifTag *)pkt)->REGS0 = 0;
        ((GifTag *)pkt)->REGS1 = 6;
        ((GifTag *)pkt)->REGS2 = 2;
        ((GifTag *)pkt)->REGS3 = 4;
        ((GifTag *)pkt)->REGS4 = 2;
        ((GifTag *)pkt)->REGS5 = 4;
        iosDlChainTailCurrent(top);
    }
}

static inline void initContext(KPrintContext *ctx, float x, float y, float r, float g, float b, float a, int param0, int param1)
{
    ctx->base_x = x;
    ctx->base_y = y;
    ctx->x = x;
    ctx->y = y;
    ctx->r = r;
    ctx->g = g;
    ctx->b = b;
    ctx->a = a;
    ctx->param0 = param0;
    ctx->param1 = param1;
    ctx->layer = iosDlGetLayer();
    ctx->min_x = (float)(-getDrawScreenWidth() - 16);
    ctx->min_y = (float)(-getDrawScreenHeight() - 16);
    ctx->max_x = (float)getDrawScreenWidth();
    ctx->max_y = (float)getDrawScreenHeight();
    ctx->scale = 1.0f;
}

void kPrintf(int x, int y, const char *fmt, ...)
{
    KPrintContext ctx;
    va_list ap;

    if (D_001359F0.enabled) {
        initContext(&ctx, x, y, D_001359F0.r, D_001359F0.g, D_001359F0.b, D_001359F0.a, D_001359F0.param0, 0);
        ctx.layer = iosDlGetLayer();
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)&ctx, B_001482A8, iosGetFontIDWithEUC);
    }
}

void kPrintfScale(int x, int y, float scale, const char *fmt, ...)
{
    KPrintContext ctx;
    va_list ap;

    if (D_001359F0.enabled) {
        initContext(&ctx, x, y, D_001359F0.r, D_001359F0.g, D_001359F0.b, D_001359F0.a, D_001359F0.param0, 0);
        ctx.scale = scale;
        ctx.layer = iosDlGetLayer();
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)&ctx, B_001482A8, iosGetFontIDWithEUC);
    }
}

void kPrintfAsSprite(int x, int y, const char *fmt, ...)
{
    KPrintContext ctx;
    va_list ap;

    if (D_001359F0.enabled && *getSpriteDispFlag()) {
        initContext(&ctx, x, y, D_001359F0.r, D_001359F0.g, D_001359F0.b, D_001359F0.a, D_001359F0.param0, 0);
        ctx.layer = iosDlGetLayer();
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)&ctx, B_001482A8, iosGetFontIDWithEUC);
    }
}

void kprintfSJIS(int x, int y, const char *fmt, ...)
{
    KPrintContext ctx;
    va_list ap;

    if (D_001359F0.enabled) {
        initContext(&ctx, x, y, D_001359F0.r, D_001359F0.g, D_001359F0.b, D_001359F0.a, D_001359F0.param0, 0);
        ctx.layer = iosDlGetLayer();
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)&ctx, B_001482A8, iosGetFontIDWithSJIS);
    }
}

void kprintfContext(KPrintContext *ctx, const char *fmt, ...)
{
    va_list ap;

    if (D_001359F0.enabled) {
        iosDlPushLayer(ctx->layer);
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)ctx, B_001482A8, iosGetFontIDWithEUC);
        iosDlPopLayer();
    }
}

void kprintfContextCentering(KPrintContext *ctx, const char *fmt, ...)
{
    FontInfo info;
    FontInfo *fi = &info;
    va_list ap;
    KPrintState *state = &D_001359F0;
    char *p;
    int n;
    char c;
    char d;

    if (state->enabled) {
        iosDlPushLayer(ctx->layer);
        p = B_001482A8;
        va_start(ap, fmt);
        vsprintf(p, fmt, ap);
        iosGetFontInfo(fi, state->font);
        c = *p++;
        n = 0;
        if (c != 0 && c != '\n') {
            do {
                d = *p++;
                n++;
            } while (d != 0 && d != '\n');
        }
        ctx->x = ctx->base_x - (float)(n * ((fi->w * 2 - fi->adv) >> 1)) * 0.5f;
        func_00015310((float *)ctx, B_001482A8, iosGetFontIDWithEUC);
        iosDlPopLayer();
    }
}

void kprintfContextSJIS(KPrintContext *ctx, const char *fmt, ...)
{
    va_list ap;

    if (D_001359F0.enabled) {
        iosDlPushLayer(ctx->layer);
        va_start(ap, fmt);
        vsprintf(B_001482A8, fmt, ap);
        func_00015310((float *)ctx, B_001482A8, iosGetFontIDWithSJIS);
        iosDlPopLayer();
    }
}

/* Uploads the 14 font pages and the two text CLUTs to VRAM, then frees the font file. */
static void func_00016038(void)
{
    int info[8];
    int info2[8];
    int i = 0;

    iosGetFontInfo(info, D_001359F0.font);
    do {
        FlushCache(0);
        iosSyncGP();
        iosTransTex((char *)(info[2]) + (i << 15), getDispBufferAddressTBP() + ((i % 7) << 10), 0x100, 0x100, (i / 7) ? 0x2C : 0x24);
        i++;
    } while (i < 0xE);
    FlushCache(0);
    iosSyncGP();
    iosTransTex(D_001359F0.clut0, 0x3FB8, 8, 2, 0);
    FlushCache(0);
    iosSyncGP();
    iosTransTex(D_001359F0.clut1, 0x3FB9, 8, 2, 0);
    FlushCache(0);
    iosSyncGP();
    iosGetFontInfo(info2, D_001359F0.font);
    if (info2[2] != 0) {
        iosFree(info2[2]);
        info2[2] = 0;
    }
}

#define F2U(x) ((unsigned int)((x) * 255.0f))

void kInit(void)
{
    Font f;
    int i;

    f.p.a = RO_0013CD70.a;
    f.p.b = RO_0013CD70.b;
    f.p.c = RO_0013CD70.c;
    f.p.d = RO_0013CD70.d;
    D_001359F0.font = 0;
    f.id = iosEntryLocaleFontNoLoad(D_00135B40, &f);
    for (i = 0; i < 16; i++) {
        D_001359F0.clut0[i] = (F2U(RO_0013CF08[i]) << 24) | (F2U(RO_0013CE88[i]) | (F2U(RO_0013CE88[i]) << 16) | (F2U(RO_0013CE88[i]) << 8));
    }
    for (i = 0; i < 16; i++) {
        D_001359F0.clut1[i] = (F2U(RO_0013CF08[i]) << 24) | (F2U(RO_0013CEC8[i]) | (F2U(RO_0013CEC8[i]) << 16) | (F2U(RO_0013CEC8[i]) << 8));
    }
    D_001359F0.box = 0;
    D_001359F0.r = D_001359F0.g = D_001359F0.b = D_001359F0.a = 1.0f;
    func_00016038();
    D_001359F0.enabled = 1;
}

void kSetTex(int tex)
{
    D_00135B40 = tex;
}

void kColor(int mode, float r, float g, float b, float a)
{
    KPrintState *k = &D_001359F0;

    k->r = r;
    k->g = g;
    k->b = b;
    k->a = a;
    k->param0 = mode;
}

void iosInitKPrintfContext(KPrintContext *ctx, int param0, int param1, float x, float y, float r, float g, float b, float a)
{
    ctx->base_x = x;
    ctx->base_y = y;
    ctx->x = x;
    ctx->y = y;
    ctx->r = r;
    ctx->g = g;
    ctx->b = b;
    ctx->a = a;
    ctx->param0 = param0;
    ctx->param1 = param1;
    ctx->layer = iosDlGetLayer();
    ctx->min_x = (float)(-getDrawScreenWidth() - 16);
    ctx->min_y = (float)(-getDrawScreenHeight() - 16);
    ctx->max_x = (float)getDrawScreenWidth();
    ctx->max_y = (float)getDrawScreenHeight();
    ctx->scale = 1.0f;
}

/* Places the context at a point of the 3D scene; returns whether it is in front of the camera. */
int iosInitKPrintfContext3D(KPrintContext *ctx, float *pos, int param0, int param1, float r, float g, float b, float a)
{
    float view[4];

    glLoadMatrixf(UnitMatrix);
    iosgluGetViewCoordPosition(view, pos);
    ctx->r = r;
    ctx->base_x = view[0];
    ctx->base_y = view[1];
    ctx->x = view[0];
    ctx->y = view[1];
    ctx->g = g;
    ctx->b = b;
    ctx->a = a;
    ctx->param0 = param0;
    ctx->param1 = param1;
    ctx->layer = iosDlGetLayer();
    ctx->min_x = (float)(-getDrawScreenWidth() - 16);
    ctx->min_y = (float)(-getDrawScreenHeight() - 16);
    ctx->max_x = (float)getDrawScreenWidth();
    ctx->max_y = (float)getDrawScreenHeight();
    ctx->scale = 1.0f;
    return 0.0f < view[2];
}

void iosSetKPrintfColorContext(KPrintContext *ctx, int param0, float r, float g, float b, float a)
{
    ctx->r = r;
    ctx->g = g;
    ctx->b = b;
    ctx->a = a;
    ctx->param0 = param0;
}

void iosSetKPrintfLocateContext(KPrintContext *ctx, float x, float y)
{
    ctx->base_x = x;
    ctx->x = x;
    ctx->base_y = y;
    ctx->y = y;
}

void iosSetKPrintfLocateContextRelativePosition(KPrintContext *ctx, float x, float y)
{
    ctx->x = ctx->x - x;
    ctx->base_x = ctx->base_x - x;
    ctx->y = ctx->y - y;
    ctx->base_y = ctx->base_y - y;
}

void iosSetKPrintfDynamicsContext(KPrintContext *ctx, int param1)
{
    ctx->param1 = param1;
}

void iosSetKPrintfDlContext(KPrintContext *ctx, int layer)
{
    ctx->layer = layer;
}

void iosSetKPrintfScaleContext(KPrintContext *ctx, float scale)
{
    ctx->scale = scale;
}
