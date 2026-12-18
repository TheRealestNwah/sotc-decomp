/* Parked: 47 diffs (102 before; 49 before the sweep's empty asm). v[2] is stored right after the sin call and v[3] before the screen-height adjust, as the Original schedules them; mode is an if/else on != 1.0, and the 0x80 flag goes through an empty asm so it's or'd from a register. The empty-asm launder on the 0x8000 constant stops it being hoisted (the Original adds it via $at). Remaining: the Original keeps only the hi parts of B_0019CCD0/D_0017AFFC in s0/s1 and recomputes the addresses at each of the three uses (volatile declarations make it worse, 97); the 0x8000 adds are scheduled around slti differently. */
#ifdef NONMATCHING
extern float D_0017AFF0;
extern float D_0017AFFC;
extern float D_0017B010;
extern struct {
    int pad0;
    float f4;
} B_0019CCD0;
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern int getDrawScreenHeight(void);
extern void iosFTOI4Vector(int *, float *);
extern void gsReg(int, long);

void func_000BD7A0(int *buf)
{
    float v[4];
    float radius = D_0017AFF0 * 20.0f;
    float phase = D_0017B010 * 4.0f * 3.1415927f;
    int *p = buf;
    int i;
    int mode;
    int *q;

    for (i = 0; i < 0x2C; i++) {
        float a = 2.0f * (float)i * 3.1415927f * 0.022727272f + phase;
        float c = iosGetCosf(a);
        float s = iosGetSinf(a);
        v[2] = 0;
        v[0] = radius * c + 160.0f;
        v[1] = radius * 1.166667f * s + 160.0f;
        v[3] = 1.0f;
        v[1] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        iosFTOI4Vector(p, v);
        { int k = 0x8000; __asm__("" : "+r"(k)); p[0] = k + p[0]; k = 0x8000; __asm__("" : "+r"(k)); p[1] = k + p[1]; }
        p += 4;
    }
    if (B_0019CCD0.f4 * D_0017AFFC != 1.0f)
        mode = 0x42;
    else
        mode = 2;
    if (B_0019CCD0.f4 * D_0017AFFC == 1.0f)
        { int f = 0x80; __asm__("" : "+r"(f)); mode |= f; }
    gsReg(0, mode);
    __asm__ volatile("");
    gsReg(1, ((long)(int)(B_0019CCD0.f4 * D_0017AFFC * 128.0f) << 0x18) | (((long)0x3F800000 << 0x10 | 0xFF) << 0x10 | 0xFFFF));
    q = buf;
    for (i = 0; i < 0x2C; i++) {
        gsReg((i & 1) ? 0xC : 4, (long)q[0] | ((long)q[1] << 0x10) | ((long)0xFFFE524F << 0x20));
        q += 4;
    }
    gsReg(4, (long)buf[0] | ((long)buf[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}
#endif
