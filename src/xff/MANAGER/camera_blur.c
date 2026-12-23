/* Camera motion blur, and its parameters. */
#include "manager/camera_blur.h"

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(long, long);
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

#define ABS(x) ((x) < 0 ? -(x) : (x))
/* A pixel coordinate as a GS coordinate, in 1/16 pixels around 2048. */
#define TOFIX(f) (((int)(f) << 4) + (int)(((f) - (float)(int)(f)) * 16.0f) + 0x8000)
#define CAMERA ((char *)&B_001473D0)

static inline float vu0Distance(void *a, void *b)
{
    float d;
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
    return d;
}

static inline void vu0ApplyMatrix(void *v, void *out, void *m)
{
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
}

static inline void vu0ScaleVector(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(v), "r"(s)
                         : "memory");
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
    long tex0;
    int sw;
    int sh;
    int div;
    int n;

    sw = getDrawScreenWidth();
    sh = getDrawScreenHeight();
    tex0 = 0xCC82L << 19;
    iosDlPushLayer(layer);
    gsRegBegin();
    gsReg(0x4C, getFrameBufferSizeFBP() | ((unsigned long)((w >> 6) & 0x3F) << 16) | 0x1000000);
    gsReg(0x18, ((0x800 - w / 2) << 4) | ((unsigned long)((0x800 - h / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(w - 1) << 16) | ((unsigned long)(h - 1) << 48));
    gsReg(0x4A, 0);
    gsReg(0x3B, (0x80L << 32) | 0x80);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x3F, 0);
    gsReg(8, 5);
    gsReg(0x14, 0x60);
    col = (BlurRect){(-w / 2) << 4, (-h / 2) << 4, w << 4, h << 4};
    rgba = (BlurRect){0x80, 0x80, 0x80, 0x80};
    uv = (BlurRect){4, 4, sw << 4, sh << 4};
    gsReg(6, getDrawBufferAddressTBP() | ((unsigned long)(sw / 64) << 14) | tex0);
    spriteTexFast(col.x, col.y, col.w, col.h, 0xFFFFFF, &uv.x, &rgba.x, 0);
    gsReg(0x47, 0x31001);
    gsReg(0x3F, 0);
    if (w == 0x100)
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned long)(w / 64) << 14) | (0xC402L << 19));
    else
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned long)(w / 64) << 14) | tex0);
    gsReg(0x4C, getDrawBufferAddressFBP() | ((unsigned long)((sw >> 6) & 0x3F) << 16));
    div = 1;
    gsReg(0x18, ((0x800 - sw / 2) << 4) | ((unsigned long)((0x800 - sh / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(sw - 1) << 16) | ((unsigned long)(sh - 1) << 48));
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
        gsReg(1, col.x | ((unsigned long)col.y << 8) | ((unsigned long)col.w << 16) |
                     ((unsigned long)col.h << 24) | (0x3F800000L << 32));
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
            gsReg(3, ((uvs[0][0] << 4) + 8) | ((unsigned long)((uvs[0][1] << 4) + 8) << 16));
            gsReg(4, xy[0] | ((unsigned long)xy[1] << 16) | (-1L << 32));
            gsReg(3, ((uvs[1][0] << 4) + 8) | ((unsigned long)((uvs[1][1] << 4) + 8) << 16));
            gsReg(4, xy[2] | ((unsigned long)xy[3] << 16) | (-1L << 32));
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
                vu0ApplyMatrix(&v[k], &v[k], mat);
                v[k][0] += ox;
                v[k][1] += oy;
                gsReg(3, ((uvs[k % 2][0] << 4) + 8) |
                             ((unsigned long)((uvs[k / 2][1] << 4) + 8) << 16));
                xy[0] = TOFIX(v[k][0]);
                xy[1] = TOFIX(v[k][1]);
                gsReg(4, xy[0] | ((unsigned long)xy[1] << 16) | (-1L << 32));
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

    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%1)\n"
                         ".set reorder\n"
                         :
                         : "r"((char *)camera + 0xC0), "r"(out), "r"(v)
                         : "memory");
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
    vu0ScaleVector(&B_00147A70, &B_00147A70, 1.0f / B_00147A70.f[3]);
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

    vu0ApplyMatrix(v, &r, camera + 0x1A0);
    return iosGetATan2fExact(r.f[1], r.f[0]) - 1.5707963f;
}
