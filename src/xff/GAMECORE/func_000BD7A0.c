/* Matched (181 words). The ring loop is the same inline as func_000BE108, here with a phase. The fade alpha is an inline function read three times: its return label keeps cse from reusing the second read's addresses after the gsReg(0) call. The PRIM value is the GS macro form, 2 | abe << 6 | aa1 << 7. */
extern float D_0017AFF0;
extern float D_0017AFFC;
extern float D_0017B010;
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

static void func_000BD7A0(int *buf)
{
    int i;

    makeRing(buf, D_0017AFF0 * 20.0f, D_0017B010 * 4.0f * 3.1415927f);
    gsReg(0, (long)2 | ((long)(fadeAlpha() != 1.0f) << 6) | ((long)(fadeAlpha() == 1.0f) << 7));
    gsReg(1, ((long)(int)(fadeAlpha() * 128.0f) << 0x18) | (((long)0x3F800000 << 0x10 | 0xFF) << 0x10 | 0xFFFF));
    for (i = 0; i < 0x2C; i++)
        gsReg((i & 1) ? 0xC : 4, (long)buf[i * 4] | ((long)buf[i * 4 + 1] << 0x10) | ((long)0xFFFE524F << 0x20));
    gsReg(4, (long)buf[0] | ((long)buf[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}
