/* Matched (406 words). Same building blocks as func_000BE108 and func_000BD7A0: the ring inline twice, the fade alpha inline, GS register values through gsReg. The RGBAQ macro puts q in a local first, which is where the Original loads that constant. */
extern float D_0017AFF0;
extern float D_0017AFFC;
typedef struct { int pad0; float f4; } Fade;
extern Fade B_0019CCD0;
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern int getDrawScreenHeight(void);
extern void iosFTOI4Vector(int *, float *);
extern void gsReg(int, long);

static inline void makeRing(int *p, float radius, float phase)
{
    float v[4];
    int i;
    float k = 0.022727272f;

    for (i = 0; i < 0x2C; i++) {
        float a = 2.0f * (float)i * 3.1415927f * k + phase;
        float c = iosGetCosf(a);
        float s = iosGetSinf(a);
        v[0] = radius * c + 160.0f;
        v[1] = radius * 1.166667f * s + 160.0f;
        ((int *)v)[2] = 0;
        v[3] = 1.0f;
        v[1] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        iosFTOI4Vector(&p[i * 4], v);
        p[i * 4] += 0x8000;
        p[i * 4 + 1] += 0x8000;
    }
}

static inline float fadeAlpha(void)
{
    return B_0019CCD0.f4 * D_0017AFFC;
}

#define RGBAQ(r, g, b, a) ({ long q_ = (long)0x3F800000 << 32; (long)(r) | ((long)(g) << 8) | ((long)(b) << 16) | ((long)(a) << 24) | q_; })
#define XYZ(x, y) ((long)(x) | ((long)(y) << 16) | ((long)0xFFFE524F << 32))

static void func_000BCCF0(int *in, int *out, float t)
{
    int r = (int)(t * 35.0f);
    int g = (int)(t * 42.0f);
    int b = (int)(t * 50.0f);
    int w = (int)(t * 16.0f);
    int i;

    makeRing(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing(out, D_0017AFF0 * 20.0f + 2.0f, 0.0f);
    gsReg(0, (long)5 | ((long)1 << 3) | ((long)(fadeAlpha() != 1.0f) << 6) | ((long)(fadeAlpha() == 1.0f) << 7));
    gsReg(1, RGBAQ(r, g, b, (int)(fadeAlpha() * 64.0f)));
    gsReg(4, XYZ(0x8A00, (0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) << 4));
    for (i = 0; i < 0x2C; i++)
        gsReg(4, XYZ(in[i * 4], in[i * 4 + 1]));
    gsReg(4, XYZ(in[0], in[1]));
    gsReg(0, 0x4C);
    for (i = 0; i < 0x2C; i++) {
        gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 128.0f)));
        gsReg(4, XYZ(in[i * 4], in[i * 4 + 1]));
        gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 64.0f)));
        gsReg(4, XYZ(out[i * 4], out[i * 4 + 1]));
    }
    gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 128.0f)));
    gsReg(4, XYZ(in[0], in[1]));
    gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 64.0f)));
    gsReg(4, XYZ(out[0], out[1]));
}
