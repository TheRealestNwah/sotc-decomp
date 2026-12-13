typedef struct {
    int psm;
    int fbp;
    int tbp;
    int tw;
    int th;
    int w;
    int h;
    int fpsm;
    int fbp2;
    int tbp2;
    int tw2;
    int th2;
    int w2;
    int h2;
} BgTex;

typedef struct {
    int v[4];
} __attribute__((aligned(16))) BgVec;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern void *memset(void *, int, unsigned int);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern void gsRegBegin(void);
extern void gsReg(int reg, unsigned long value);
extern void gsRegEnd(void);
extern void spriteNoTexFast(int x0, int y0, int x1, int y1, int rgb, int *color, int a6);
extern void spriteTexFast(int x0, int y0, int x1, int y1, int rgb, int *uv, int *color, int a7);
extern int FBOfs[2];

static inline int bgLog2(int n)
{
    int i;
    for (i = 0; i < 11; i++) {
        if (!((1 << i) < n))
            return i;
    }
    return -1;
}

void bgEnd(void)
{
    BgTex t;
    /* The texture descriptor and the four sprite vectors share one stack slot. */
    union {
        BgTex tex;
        struct {
            BgVec color;
            BgVec c2;
            BgVec r;
            BgVec black;
        } v;
    } u;
    BgVec uv;
    BgVec rect;
    register int height __asm__("$2");
    register int hx __asm__("$3");
    int hy;
    int alpha;
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight();

    u.tex.psm = 0;
    u.tex.fbp = getDrawBufferAddressFBP();
    u.tex.tbp = getDrawBufferAddressTBP();
    u.tex.tw = bgLog2(w);
    u.tex.th = bgLog2(h);
    u.tex.w = w;
    u.tex.h = h;
    u.tex.fpsm = 0;
    u.tex.fbp2 = getFrameBufferSizeFBP();
    u.tex.tbp2 = getFrameBufferSizeTBP();
    u.tex.tw2 = 8;
    u.tex.th2 = 8;
    u.tex.w2 = 0x100;
    u.tex.h2 = 0x100;
    t = u.tex;
    u.v.color = (BgVec){ { 0x80, 0x80, 0x80, 0x80 } };
    memset(&u.v.c2, 0, 16);
    alpha = 0x80;
    __asm__("" : "+r"(alpha));
    u.v.c2.v[3] = alpha;
    iosDlPushLayer(1);
    gsRegBegin();
    gsReg(0x42, 0x44 | ((unsigned long)0x80 << 32));
    gsReg(0x47, 0x31001);
    rect.v[0] = FBOfs[0];
    rect.v[1] = FBOfs[1];
    rect.v[2] = t.w << 4;
    height = t.h;
    rect.v[3] = height << 4;
    uv = rect;
    rect = (BgVec){ { FBOfs[0] - t.w2 * 8, FBOfs[1] - t.h2 * 8, t.w2 << 4, t.h2 << 4 } };
    gsReg(0x4C, (unsigned long)t.fbp2 | ((unsigned long)((t.w2 >> 6) & 0x3F) << 16)
                    | ((unsigned long)(t.fpsm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - t.w2 / 2) << 4) | ((unsigned long)((0x800 - t.h2 / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(t.w2 - 1) << 16) | ((unsigned long)(t.h2 - 1) << 48));
    spriteNoTexFast(-t.w2 * 8, -t.h2 * 8, t.w2 << 4, t.h2 << 4, 0xFFFFFF, u.v.c2.v, 0);
    gsReg(6, (unsigned long)t.tbp | ((unsigned long)(t.w >> 6) << 14) | ((unsigned long)t.psm << 20)
                 | ((unsigned long)t.tw << 26) | ((unsigned long)t.th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, u.v.color.v, 0);
    gsRegEnd();
    iosSetRootDC();
    gsRegBegin();
    hx = -w / 2;
    hy = -h / 2;
    u.v.r.v[0] = hx << 4;
    u.v.r.v[1] = hy << 4;
    u.v.r.v[2] = w << 4;
    u.v.r.v[3] = h << 4;
    memset(&u.v.black, 0, 16);
    gsReg(0x47, 0x32001);
    spriteNoTexFast(u.v.r.v[0], u.v.r.v[1], u.v.r.v[2], u.v.r.v[3], 1, u.v.black.v, 1);
    gsReg(0x42, 0x44 | ((unsigned long)0x80 << 32));
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    iosDlPopLayer();
}
