/* Full-screen effects: feedback blur, brightness, front fog, fades, and the camera's motion blur.
 */
#include "port.h"
#include "vu0.h"
#include "manager/camera_blur.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* The part of the graphics environment that drawFrontFog reads. */
typedef struct {
    char pad0[0xC];
    int r;
    int g;
    int b;
    char pad18[8];
    int a;
} GraphEnv;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
/* Declared volatile: drawDemoBar's constants are only scheduled right that way. */
extern volatile int gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(EE_LONG, EE_LONG);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern void spriteTexFast(int x, int y, int w, int h, unsigned int z, int *uv, int *rgba, int abe);
extern void iosRotMatrixZ(void *, float);
extern void iosSetRootDC(void);
extern BlurCamera *iosgluGetCameraContext(void);
extern void gluGetLookAtPosition(BlurVec *, float);
extern float iosGetATan2fExact(float, float);

extern BlurCamera B_001473D0;
extern BlurVec B_00147A70;
extern float B_00147A80[8];
extern int D_00130420;
extern int D_00130430[3];
extern int D_00130440;
extern int D_00130444;
extern int D_00130448;
extern int D_0013044C;
extern int D_00130450;
extern int D_00130454;
extern float D_00130458;
extern float D_0013045C;
extern float D_00130460;
extern float D_00130464;
extern float D_00130468;
extern float D_0013046C;
extern float D_00130470;
extern const float RO_0013C9D0;

extern int getDispScreenWidth(void);
extern int getDispScreenHeight(void);
extern int getDispBufferAddressTBP(void);
extern int getTWH(int);
extern void spriteSetTextureCoordinateST(void *s, float u, float v, float w, float h);
extern GraphEnv genv;

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                 \
    ((unsigned EE_LONG)(tbp) | ((unsigned EE_LONG)(tbw) << 14) | ((unsigned EE_LONG)(psm) << 20) |          \
     ((unsigned EE_LONG)(tw) << 26) | ((unsigned EE_LONG)(th) << 30) | ((unsigned EE_LONG)(tcc) << 34) |    \
     ((unsigned EE_LONG)(tfx) << 35) | ((unsigned EE_LONG)(cbp) << 37) | ((unsigned EE_LONG)(cpsm) << 51) | \
     ((unsigned EE_LONG)(csm) << 55) | ((unsigned EE_LONG)(csa) << 56) | ((unsigned EE_LONG)(cld) << 61))

static inline int add(int a, int b)
{
    return a + b;
}

void feedbackBlur(int alpha)
{
    int dispW = getDispScreenWidth();
    int dispH = getDispScreenHeight();
    int drawW = getDrawScreenWidth();
    int drawH = getDrawScreenHeight();
    int hw = drawW >> 1;
    int hh = drawH >> 1;

    int c = D_00130420;

    if (c > 0) {
        D_00130420 = c - 1;
        return;
    }
    if (alpha != 0) {
        EE_LONG m;
        int tbp;
        int twl;
        int twh;

        m = -1LL;
        m = m << 0x20;
        iosDlPushLayer(0x1D);
        gsRegBegin();
        {
            register EE_LONG t REGPIN("$3") = ((EE_LONG)alpha) << 0x20;
            gsReg(0x42, t | 0x64);
        }
        gsReg(0x47, 0x31001);
        gsReg(0x49, 0);
        gsReg(0x3B, (0x80LL << 0x20) | 0x80);
        gsReg(0x14, 0x20);
        tbp = getDispBufferAddressTBP();
        twl = getTWH(dispH);
        twh = getTWH(dispW);
        gsReg(6, (EE_LONG)tbp | ((EE_LONG)(dispW / 64) << 14) | ((EE_LONG)twh << 26) | ((EE_LONG)twl << 30));
        gsReg(0, 0x156);
        gsReg(1, (((0x3F800000LL << 0x10) | 0x8080) << 0x10) | 0x8080);
        gsReg(3, 0x80008);
        gsReg(4, (((0x800 - hw) * 0x10) | (((EE_LONG)((0x800 - hh) * 0x10)) << 0x10)) | m);
        gsReg(3, (dispW * 0x10 + 8) | (((EE_LONG)(dispH * 0x10 + 8)) << 0x10));
        gsReg(4, (add(hw, 0x800) * 0x10) | (((EE_LONG)(add(hh, 0x800) * 0x10)) << 0x10) | m);
        gsReg(0x42, (0x80LL << 0x20) | 0x44);
        gsReg(0x47, 0x5178D);
        gsReg(0x49, 1);
        gsRegEnd();
        iosDlPopLayer();
        return;
    }
}

void feedbackBlur2(int alpha)
{
    float sprite[20];
    int dispW = getDispScreenWidth();
    int dispH = getDispScreenHeight();
    int drawW = getDrawScreenWidth();
    int drawH = getDrawScreenHeight();
    int hw = drawW >> 1;
    int hh = drawH >> 1;
    EE_LONG m;

    if (D_00130420 > 0) {
        D_00130420--;
        return;
    }
    if (alpha == 0) {
        return;
    }
    m = -1LL;
    m = m << 0x20;
    iosDlPushLayer(0x1D);
    sprite[14] = drawW;
    sprite[15] = drawH;
    spriteSetTextureCoordinateST(sprite, 0.0f, 0.0f, 1.0f, dispH * 0.001953125f);
    gsRegBegin();
    gsReg(0x49, 0);
    gsReg(0x3B, (0x80LL << 0x20) | 0x80);
    gsReg(0x14, 0x60);
    gsReg(6, SCE_GS_SET_TEX0(getDispBufferAddressTBP(), dispW / 64, 0, getTWH(dispW), getTWH(dispH),
                             0, 0, 0, 0, 0, 0, 0));
    gsRegEnd();
    gsRegBegin();
    gsReg(0, 0x156);
    gsReg(1, ((EE_LONG)alpha << 24) | (((0x3F800000LL << 0x10) | 0x80) << 0x10) | 0x8080);
    gsReg(3, 0);
    gsReg(4, (((0x800 - hw) * 0x10 - 8) | (((EE_LONG)((0x800 - hh) * 0x10 - 0x18)) << 0x10)) | m);
    gsReg(3, (dispW * 0x10) | (((EE_LONG)(dispH * 0x10)) << 0x10));
    gsReg(4, ((hw + 0x800) * 0x10 - 8) | (((EE_LONG)((hh + 0x800) * 0x10 - 0x18)) << 0x10) | m);
    gsRegEnd();
    gsRegBegin();
    gsReg(0x42, (0x80LL << 0x20) | 0x44);
    gsReg(0x47, 0x5178D);
    gsReg(0x49, 1);
    gsRegEnd();
    iosDlPopLayer();
}

void screenBrightness(int level)
{
    int w, h, hw, hh;

    w = getDrawScreenWidth();
    level -= 8;
    h = getDrawScreenHeight();
    hw = w >> 1;
    hh = h >> 1;

    if (level != 0) {
        iosDlPushLayer(0x1E);
        gsRegBegin();
        gsReg(0x47, 0x31001);
        gsReg(0x3B, ((unsigned EE_LONG)0x80 << 32) | 0x80);
        gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x44);
        gsReg(0x49, 0);
        if (level < 0) {
            gsReg(1, ((unsigned EE_LONG)(-level * 4) << 24) | ((unsigned EE_LONG)0x3F800000 << 32));
        } else {
            gsReg(1, ((unsigned EE_LONG)level << 24) | ((unsigned EE_LONG)0x3F800000 << 32) | 0xFFFFFF);
        }
        gsReg(0, 0x146);
        gsReg(4, (unsigned EE_LONG)((0x800 - hw) << 4) | ((unsigned EE_LONG)((0x800 - hh) << 4) << 16) |
                     ((unsigned EE_LONG)0xFFFFFFFF << 32));
        gsReg(4, (unsigned EE_LONG)((hw + 0x800) << 4) | ((unsigned EE_LONG)((hh + 0x800) << 4) << 16) |
                     ((unsigned EE_LONG)0xFFFFFFFF << 32));
        gsReg(0x47, 0x5178D);
        gsReg(0x49, 1);
        gsRegEnd();
        iosDlPopLayer();
    }
}

void drawFrontFog(void)
{
    int hw = getDrawScreenWidth() >> 1;
    int hh = getDrawScreenHeight() >> 1;

    if (genv.a != 0) {
        iosDlPushLayer(0x14);
        gsRegBegin();
        gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x44);
        gsReg(0x47, 0x31001);
        gsReg(0x49, 0);
        gsReg(0, 0x4E);
        gsReg(1, (unsigned EE_LONG)genv.r | ((unsigned EE_LONG)genv.g << 8) |
                     ((unsigned EE_LONG)genv.b << 16) | ((unsigned EE_LONG)genv.a << 24) |
                     ((unsigned EE_LONG)0x3F800000 << 32));
        gsReg(4, (unsigned EE_LONG)((0x800 - hw) << 4) | ((unsigned EE_LONG)((0x800 - hh) << 4) << 16) |
                     ((unsigned EE_LONG)0xFFFFFFFF << 32));
        gsReg(4, (unsigned EE_LONG)((hw + 0x800) << 4) | ((unsigned EE_LONG)((hh + 0x800) << 4) << 16) |
                     ((unsigned EE_LONG)0xFFFFFFFF << 32));
        gsReg(0x47, 0x5178D);
        gsReg(0x49, 1);
        gsRegEnd();
        iosDlPopLayer();
    }
}

void fadeScreen(float alpha)
{
    unsigned EE_LONG a = (unsigned EE_LONG)(int)(alpha * 128.0f) << 32;
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight() >> 1;

    iosDlPushLayer(D_00130440);
    gsRegBegin();
    gsReg(0x42, a | 0x64);
    gsReg(0x47, 0x31001);
    gsReg(0x49, 0);
    gsReg(0, 0x146);
    gsReg(1, (unsigned EE_LONG)D_00130430[0] | ((unsigned EE_LONG)D_00130430[1] << 8) |
                 ((unsigned EE_LONG)D_00130430[2] << 16) | ((unsigned EE_LONG)0x80 << 24) |
                 ((unsigned EE_LONG)0x3F800000 << 32));
    gsReg(4, (unsigned EE_LONG)((0x800 - (w >> 1)) << 4) | ((unsigned EE_LONG)((0x800 - h) << 4) << 16) |
                 ((unsigned EE_LONG)0xFFFFFFFF << 32));
    gsReg(4, (unsigned EE_LONG)((0x800 + (w >> 1)) << 4) | ((unsigned EE_LONG)((0x800 + h) << 4) << 16) |
                 ((unsigned EE_LONG)0xFFFFFFFF << 32));
    gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x44);
    gsReg(0x47, 0x5178D);
    gsReg(0x49, 1);
    gsRegEnd();
    iosDlPopLayer();
}

void drawDemoBar(int arg0, int arg1, float alpha)
{
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight() >> 1;
    int a = (int)(alpha * 128.0f);
    int hw = w >> 1;
    if (a != 0) {
        EE_LONG m;
        int x0;
        int x1;
        iosDlPushLayer(arg0);
        gsRegBegin();
        gsReg(0x42, (((EE_LONG)a) << 0x20) | 0x64);
        gsReg(0x47, 0x31001);
        m = -1LL;
        m = m << 0x20;
        gsReg(0x49, 0);
        gsReg(0, 0x146);
        gsReg(1, ((0x3F800000LL << 0x10) | 0x8000) << 0x10);
        x0 = (0x800 - hw) * 0x10;
        gsReg(4, (x0 | (((EE_LONG)((0x800 - h) * 0x10)) << 0x10)) | m);
        x1 = add(hw, 0x800) * 0x10;
        gsReg(4, (x1 | (((EE_LONG)(add(arg1 - h, 0x800) * 0x10)) << 0x10)) | m);
        gsReg(4, (x0 | (((EE_LONG)(add(h - arg1, 0x800) * 0x10)) << 0x10)) | m);
        gsReg(4, (x1 | (((EE_LONG)(add(h, 0x800) * 0x10)) << 0x10)) | m);
        gsReg(0x42, (0x80LL << 0x20) | 0x44);
        gsReg(0x47, 0x5100D);
        gsReg(0x49, 1);
        gsReg(1, (((0x3F800000LL << 0x10) | 0x80FF) << 0x10) | 0xFFFF);
        gsRegEnd();
        iosDlPopLayer();
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
/* A pixel coordinate as a GS coordinate, in 1/16 pixels around 2048. */
#define TOFIX(f) (((int)(f) << 4) + (int)(((f) - (float)(int)(f)) * 16.0f) + 0x8000)
#define CAMERA ((char *)&B_001473D0)

static inline float vu0Distance(void *a, void *b)
{
    float d;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        __builtin_memcpy(g2, &vu0_q, 4);
        { int t_ = (int)(g2[0]);
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
#endif
    return d;
}

static inline void vu0ApplyMatrix(void *v, void *out, void *m)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 0x10);
        vu0_load(16, (char *)(m) + 0x20);
        vu0_load(17, (char *)(m) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
#endif
}

/* Draws count rotated, scaled copies of the frame, each fainter than the last. */
void screenBlur(int layer, int w, int h, int count, int dx, int dy, int alpha, float angle,
                float zoom)
{
    BlurRect col;
    BlurRect rgba;
    BlurRect uv;
    int uvs[2][2];
    int xy[4];
    int i;
    float scale;
    EE_LONG tex0;
    int sw;
    int sh;
    int div;
    int n;

    sw = getDrawScreenWidth();
    sh = getDrawScreenHeight();
    tex0 = 0xCC82LL << 19;
    iosDlPushLayer(layer);
    gsRegBegin();
    gsReg(0x4C, getFrameBufferSizeFBP() | ((unsigned EE_LONG)((w >> 6) & 0x3F) << 16) | 0x1000000);
    gsReg(0x18, ((0x800 - w / 2) << 4) | ((unsigned EE_LONG)((0x800 - h / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(w - 1) << 16) | ((unsigned EE_LONG)(h - 1) << 48));
    gsReg(0x4A, 0);
    gsReg(0x3B, (0x80LL << 32) | 0x80);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x3F, 0);
    gsReg(8, 5);
    gsReg(0x14, 0x60);
    col = (BlurRect){(-w / 2) << 4, (-h / 2) << 4, w << 4, h << 4};
    rgba = (BlurRect){0x80, 0x80, 0x80, 0x80};
    uv = (BlurRect){4, 4, sw << 4, sh << 4};
    gsReg(6, getDrawBufferAddressTBP() | ((unsigned EE_LONG)(sw / 64) << 14) | tex0);
    spriteTexFast(col.x, col.y, col.w, col.h, 0xFFFFFF, &uv.x, &rgba.x, 0);
    gsReg(0x47, 0x31001);
    gsReg(0x3F, 0);
    if (w == 0x100)
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned EE_LONG)(w / 64) << 14) | (0xC402LL << 19));
    else
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned EE_LONG)(w / 64) << 14) | tex0);
    gsReg(0x4C, getDrawBufferAddressFBP() | ((unsigned EE_LONG)((sw >> 6) & 0x3F) << 16));
    div = 1;
    gsReg(0x18, ((0x800 - sw / 2) << 4) | ((unsigned EE_LONG)((0x800 - sh / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(sw - 1) << 16) | ((unsigned EE_LONG)(sh - 1) << 48));
    gsReg(0x42, 0x44);
    col.x = 0x80;
    col.y = 0x80;
    col.w = 0x80;
    col.h = alpha;
    gsReg(8, 5);
    for (i = 0; i < count; i++) {
        div++;
        uvs[0][0] = 0;
        uvs[0][1] = 0;
        uvs[1][0] = w;
        uvs[1][1] = h;
        n = count - i;
        scale = (zoom - 1.0f) * (float)n / (float)count + 1.0f;
        col.h = 0x80 / div;
        if (col.h <= 0)
            continue;
        gsReg(1, col.x | ((unsigned EE_LONG)col.y << 8) | ((unsigned EE_LONG)col.w << 16) |
                     ((unsigned EE_LONG)col.h << 24) | (0x3F800000LL << 32));
        if (ABS(angle) < 0.015707961f) {
            float fw = (float)sw * scale;
            float fh = (float)sh * scale;
            float r[4] = {(float)(dx * n / count) - fw * 0.5f, (float)(dy * n / count) - fh * 0.5f,
                          (float)(dx * n / count) - fw * 0.5f + fw,
                          (float)(dy * n / count) - fh * 0.5f + fh};
            gsReg(0, 0x156);
            xy[0] = TOFIX(r[0]);
            xy[1] = TOFIX(r[1]);
            xy[2] = TOFIX(r[2]);
            xy[3] = TOFIX(r[3]);
            gsReg(3, ((uvs[0][0] << 4) + 8) | ((unsigned EE_LONG)((uvs[0][1] << 4) + 8) << 16));
            gsReg(4, xy[0] | ((unsigned EE_LONG)xy[1] << 16) | (-1LL << 32));
            gsReg(3, ((uvs[1][0] << 4) + 8) | ((unsigned EE_LONG)((uvs[1][1] << 4) + 8) << 16));
            gsReg(4, xy[2] | ((unsigned EE_LONG)xy[3] << 16) | (-1LL << 32));
        } else {
            float ang = -angle * (float)(count - i) / (float)count;
            float mat[16] __attribute__((aligned(16)));
            float v[4][4] __attribute__((aligned(16))) = {
                {(float)-sw * scale * 0.5f, (float)-sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)sw * scale * 0.5f, (float)-sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)-sw * scale * 0.5f, (float)sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)sw * scale * 0.5f, (float)sh * scale * 0.5f, 0.0f, 1.0f}};
            float ox;
            float oy;
            int k;
            ox = (float)(dx * n / count);
            oy = (float)(dy * n / count);
            gsReg(0, 0x154);
            iosRotMatrixZ(mat, ang);
            for (k = 0; k < 4; k++) {
                vu0_apply(&v[k], mat, &v[k]);
                v[k][0] += ox;
                v[k][1] += oy;
                gsReg(3, ((uvs[k % 2][0] << 4) + 8) |
                             ((unsigned EE_LONG)((uvs[k / 2][1] << 4) + 8) << 16));
                xy[0] = TOFIX(v[k][0]);
                xy[1] = TOFIX(v[k][1]);
                gsReg(4, xy[0] | ((unsigned EE_LONG)xy[1] << 16) | (-1LL << 32));
            }
        }
    }
    gsReg(0x47, 0x5000D);
    gsRegEnd();
    iosSetRootDC();
    iosDlPopLayer();
}

/* The screen x of a point at depth z and offset x from the view axis, from the screen centre. */
float GetBlurRadius(void *camera, float z, float x)
{
    /* Unused; the original frame reserves it below out. */
    float unused[4] __attribute__((aligned(16)));
    float out[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16))) = {x, RO_0013C9D0, z, 1.0f};

    vu0_apply(out, (char *)camera + 0xC0, v);
    return out[0] / out[3] - 2048.0f;
}

/* cameraBlurClearIntensityArray, inlined. */
static inline void clearIntensity(BlurVec *p)
{
    int i;
    for (i = 7; i >= 0; i--)
        B_00147A80[i] = 0;
    gluGetLookAtPosition(p, D_00130458);
    B_00147A70.q = p->q;
}

/* Works out how far the view moved, turned and zoomed since the last frame, averages the strength
 * over eight frames and draws the blur. */
void cameraBlur(int force, float speed)
{
    BlurVec look;
    BlurVec a;
    int w;
    int h;
    int size;
    float zoom;
    int dx;
    int dy;
    float ang;
    float ang0;
    float d2;
    float t;
    float min2;
    float max2;
    float inten = 0.0f;
    int upd;
    float sum;
    float avg;
    float k;
    int i;

    w = getDrawScreenWidth();
    h = getDrawScreenHeight();
    size = (D_0013044C << 8) + 0x100;
    if (force != 0 || speed != 0.0f)
        B_001473D0 = *iosgluGetCameraContext();
    if (D_00130444 == 0) {
        clearIntensity(&a);
        return;
    }
    if (D_00130458 != D_0013045C) {
        D_00130458 = D_0013045C;
        clearIntensity(&a);
        return;
    }
    gluGetLookAtPosition(&look, D_00130458);
    if (ABS(vu0Distance(CAMERA + 0x140, CAMERA + 0x170)) > D_00130470) {
        clearIntensity(&a);
        return;
    }
    zoom = GetBlurRadius(CAMERA, ABS(vu0Distance(CAMERA + 0x140, &B_00147A70)), 1.0f);
    vu0ApplyMatrix(&B_00147A70, &B_00147A70, CAMERA + 0x660);
    vu0_scale3(&B_00147A70, &B_00147A70, 1.0f / B_00147A70.f[3]);
    dx = -(int)(B_00147A70.f[0] - 2048.0f);
    dy = -(int)(B_00147A70.f[1] - 2048.0f);
    zoom = GetBlurRadius(CAMERA, ABS(vu0Distance(CAMERA + 0x140, &look)), 1.0f) / zoom;
    zoom = (zoom - 1.0f) * D_0013046C + 1.0f;
    if (zoom < 0.8f)
        zoom = 0.8f;
    if (zoom > 1.2f)
        zoom = 1.2f;
    B_00147A70.q = look.q;
    {
        BlurVec b;
        vu0ApplyMatrix(CAMERA + 0x160, &a, CAMERA + 0x1A0);
        ang0 = iosGetATan2fExact(a.f[1], a.f[0]) - 1.5707963f;
        vu0ApplyMatrix(CAMERA + 0x190, &b, CAMERA + 0x1A0);
        ang = ang0 - (iosGetATan2fExact(b.f[1], b.f[0]) - 1.5707963f);
        min2 = D_00130460 * D_00130460 * 3.0f;
        max2 = D_00130464 * D_00130464 * 3.0f;
        t = (float)w * (zoom - 1.0f);
        d2 = (float)(dx * dx + dy * dy) + t * t;
        if ((dx == 0 && dy == 0 && zoom == 0.0f) || ABS(dx) > w / 2 || ABS(dy) > h / 2 || d2 < min2)
            inten = 0.0f;
        else if (d2 < max2)
            inten = (d2 - min2) / (max2 - min2);
        else
            inten = 1.0f;
    }
    upd = 0;
    if (speed > 0.0f || force != 0)
        upd = 1;
    sum = 0.0f;
    for (i = 0; i < 7; i++) {
        if (upd)
            B_00147A80[i] = B_00147A80[i + 1];
        sum += B_00147A80[i];
    }
    if (upd) {
        sum += inten;
        B_00147A80[7] = inten;
    }
    avg = sum * 0.125f;
    if (avg <= D_00130468 * 0.005f)
        return;
    k = avg * D_00130468;
    screenBlur(D_00130448 ? 0x17 : 4, size, size, D_00130450, (int)((float)dx * k),
               (int)((float)dy * k), D_00130454, ang * k, (zoom - 1.0f) * k + 1.0f);
}

void skipBlur(int skip)
{
    D_00130420 = skip;
}

void setFadeColor(int color)
{
    if (color != 0) {
        if (color == 1) {
            D_00130430[0] = 200;
            D_00130430[1] = 200;
            D_00130430[2] = 200;
        }
    } else {
        D_00130430[0] = 0;
        D_00130430[1] = 0;
        D_00130430[2] = 0;
    }
}

void setFadeLayer(int layer)
{
    D_00130440 = layer;
}

void cameraBlurClearIntensityArray(void)
{
    int i;
    BlurVec p;

    for (i = 7; i >= 0; i--)
        B_00147A80[i] = 0.0f;
    gluGetLookAtPosition(&p, D_00130458);
    B_00147A70.q = p.q;
}

void *getCameraBlurSw(void)
{
    return &D_00130444;
}

void *getBlurAlsoChara(void)
{
    return &D_00130448;
}

void *getBlurWorkSize(void)
{
    return &D_0013044C;
}

void *getNBlurPlanes(void)
{
    return &D_00130450;
}

void *getBlurIntensity(void)
{
    return &D_00130454;
}

void *getBlurZBase(void)
{
    return &D_0013045C;
}

void *getBlurMinThreshold(void)
{
    return &D_00130460;
}

void *getBlurMaxThreshold(void)
{
    return &D_00130464;
}

void *getBlurShutterSpeed(void)
{
    return &D_00130468;
}

void *getBlurXYZRatio(void)
{
    return &D_0013046C;
}

void *getBlurCamMoveThreshold(void)
{
    return &D_00130470;
}

/* The angle of a direction in the camera's view, from straight up. */
float getBankAngle(char *camera, float *v)
{
    BlurVec r;

    vu0_apply(&r, camera + 0x1A0, v);
    return iosGetATan2fExact(r.f[1], r.f[0]) - 1.5707963f;
}
