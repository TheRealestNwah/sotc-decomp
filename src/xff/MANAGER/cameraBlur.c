/* Camera motion blur: scales the blur by camera distance and angle change, then draws it through screenBlur. Addresses in the camera context go through B_001473D0 constants, and the intensity clear is an inline writing into the caller's Vec4. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct { long d[0x6A0 / 8]; } CamCtx;

extern CamCtx B_001473D0;
extern Vec4 B_00147A70;
extern float B_00147A80[8];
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

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern CamCtx *iosgluGetCameraContext(void);
extern void gluGetLookAtPosition(Vec4 *, float);
extern float GetBlurRadius(void *camera, float z, float x);
extern float iosGetATan2fExact(float, float);
extern void screenBlur(int, int, int, int, int, int, int, float, float);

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
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void vu0ScaleVector(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void clearIntensity(Vec4 *p)
{
    int i;
    for (i = 7; i >= 0; i--)
        B_00147A80[i] = 0;
    gluGetLookAtPosition(p, D_00130458);
    B_00147A70.q = p->q;
}

#define cam ((char *)&B_001473D0)
void cameraBlur(int force, float speed)
{
    Vec4 look;
    Vec4 a;
    int w;
    int h;
    int size;
    float r;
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
    if (ABS(vu0Distance((char *)&B_001473D0 + 0x140, (char *)&B_001473D0 + 0x170)) > D_00130470) {
        clearIntensity(&a);
        return;
    }
    zoom = GetBlurRadius(cam, ABS(vu0Distance(cam + 0x140, &B_00147A70)), 1.0f);
    vu0ApplyMatrix(&B_00147A70, &B_00147A70, cam + 0x660);
    vu0ScaleVector(&B_00147A70, &B_00147A70, 1.0f / B_00147A70.f[3]);
    dx = -(int)(B_00147A70.f[0] - 2048.0f);
    dy = -(int)(B_00147A70.f[1] - 2048.0f);
    zoom = GetBlurRadius(cam, ABS(vu0Distance(cam + 0x140, &look)), 1.0f) / zoom;
    zoom = (zoom - 1.0f) * D_0013046C + 1.0f;
    if (zoom < 0.8f)
        zoom = 0.8f;
    if (zoom > 1.2f)
        zoom = 1.2f;
    B_00147A70.q = look.q;
    {
    Vec4 b;
    vu0ApplyMatrix(cam + 0x160, &a, cam + 0x1A0);
    ang0 = iosGetATan2fExact(a.f[1], a.f[0]) - 1.5707963f;
    vu0ApplyMatrix(cam + 0x190, &b, cam + 0x1A0);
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
    screenBlur(D_00130448 ? 0x17 : 4, size, size, D_00130450, (int)((float)dx * k), (int)((float)dy * k),
               D_00130454, ang * k, (zoom - 1.0f) * k + 1.0f);
}
