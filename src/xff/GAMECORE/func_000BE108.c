/* func_000BE108: Parked attempt, 36 diffs, same size (with the split tail). Everything after the prologue matches except the scheduling of the alpha conversion against the UV struct copy and loop constants (the Original converts late and loads D_0017AFFC first). */
#ifdef NONMATCHING
typedef struct { unsigned int u0, v0, u1, v1; } __attribute__((aligned(16))) UV;
extern UV RO_00180230;
extern float B_0019CCD4;
extern float D_0017AFF0;
extern float D_0017AFFC;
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
        float a = 2.0f * (float)i * 3.1415926f * k + phase;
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

static void func_000BE108(char *obj, int *in, int *out)
{
    UV uv = RO_00180230;
    int i;
    int alpha;
    long z;

    alpha = (int)(*(float *)(obj + 0x14) * 128.0f * (B_0019CCD4 * D_0017AFFC));
    makeRing(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing(out, D_0017AFF0 * 20.0f + 8.0f, 0.0f);
    gsReg(0x42, ((long)0x80 << 0x20) | 0x44);
    gsReg(0, 0x54);
    z = (long)0xFFFE524F << 0x20;
    gsReg(1, ((long)alpha << 0x18) | 0x3F80000000808080LL);
    for (i = 0; i < 0x2C; i++) {
        gsReg(2, (long)uv.u0 | ((long)uv.v0 << 0x20));
        gsReg(4, (long)in[i * 4] | ((long)in[i * 4 + 1] << 0x10) | z);
        gsReg(2, (long)uv.u1 | ((long)uv.v1 << 0x20));
        gsReg(4, (long)out[i * 4] | ((long)out[i * 4 + 1] << 0x10) | z);
    }
    gsReg(2, (long)uv.u0 | ((long)uv.v0 << 0x20));
    gsReg(4, (long)in[0] | ((long)in[1] << 0x10) | ((long)0xFFFE524F << 0x20));
    gsReg(2, (long)uv.u1 | ((long)uv.v1 << 0x20));
    gsReg(4, (long)out[0] | ((long)out[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}

#endif
