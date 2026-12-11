typedef unsigned long u64;
typedef struct { int s0, t0, s1, t1; } __attribute__((aligned(8))) STPair;
extern int setVertexPos(float *, void *, void *);
extern int func_00028E90(void *, float *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void texTransRequest(int, int, int);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int, u64);

/* ST-coordinate sibling of spriteDrawSpriteUV: the texture coordinates are four raw words
   at s+0x20..0x2C, copied into an 8-aligned local and written as two ST registers. */
void spriteDrawSpriteST(unsigned char *s, void *a1, float c, float d, float scale)
{
    float v[4];
    STPair b;
    STPair a;

    {
        register int x0 __asm__("$7") = *(int *)(s + 0x20);
        register int x1 __asm__("$8") = *(int *)(s + 0x24);
        a.s0 = x0;
        a.t0 = x1;
    }
    a.s1 = *(int *)(s + 0x28);
    a.t1 = *(int *)(s + 0x2C);
    b = a;
    if (setVertexPos(v, s, a1) != 0)
        return;
    scale = scale * (*(float *)(s + 8) * (float)s[7] * scale);
    if (scale > 0.0f) {
        u64 lo;
        u64 col;
        u64 m;
        int i0;
        int i1;

        iosDlPushLayer(0x1A);
        texTransRequest(*(int *)s, 0, 0);
        gsRegBegin();
        gsReg(0, ((u64)func_00028E90(s, v) << 6) | 0x16);
        lo = ((u64)0xFE00 << 46) | (u64)s[4];
        col = lo | ((u64)s[6] << 16 | (u64)s[5] << 8);
        gsReg(1, col | (u64)(unsigned int)scale << 24);
        scale = 16.0f;
        m = (u64)-1 << 32;
        gsReg(2, (u64)b.s0 | ((u64)b.t0 << 32));
        i0 = (int)v[0];
        i1 = (int)v[1];
        gsReg(4, (u64)((i0 << 4) + (int)((v[0] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[1] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(2, (u64)b.s1 | ((u64)b.t1 << 32));
        i0 = (int)v[2];
        i1 = (int)v[3];
        gsReg(4, (u64)((i0 << 4) + (int)((v[2] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[3] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(0x47, 0x5900D);
        gsReg(8, 5);
        gsRegEnd();
        iosDlPopLayer();
    }
}
