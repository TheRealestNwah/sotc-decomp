extern void gsReg(long, long);
extern int D_0017A82C, D_0017A830, D_0017A420[];

#ifdef NONMATCHING /* 14 diffs, same word count: register numbering only. Reusing x for (s4 + 0x800) << 4 (permuter) took it from 15. The Original keeps x and x*w in $a3 and D_0017A82C in $t2 (ours swap them), and puts (yh<<4)+8 in $s1 and (xw<<4)+8 in $s3 (ours swap them). */
static int func_00025188(int base, int dst, unsigned int id)
{
    int x, y, w, h, xw, yh, s4, ya, xs, b1, d1, v0, b0, u0, xw16, d0, u1, v1;

    id &= 0xFF;
    x = id & 0xF;
    y = id >> 4;
    w = D_0017A82C;
    h = D_0017A830;
    xw = x * w;
    xw16 = xw << 4;
    yh = y * h;
    s4 = D_0017A420[id];
    ya = yh + h;
    xs = xw + s4;
    x = (s4 + 0x800) << 4;
    v0 = (yh << 4) + 8;
    b0 = base + 0x8000;
    b1 = base + x;
    u1 = (xs << 4) + 8;
    d0 = dst + 0x8000;
    d1 = dst + ((h + 0x800) << 4);
    u0 = xw16 + 8;
    v1 = (ya << 4) + 8;

    if (((id + 0xDF) & 0xFF) < 0x5A) {
        gsReg(8, ((long)xw << 4) | ((long)xs << 14) | ((long)yh << 24) | 0xA | ((long)ya << 34));
        gsReg(3, (long)u0 | ((long)v0 << 16));
        gsReg(4, (long)b0 | ((long)d0 << 16) | 0xFFFE524F00000000L);
        gsReg(3, (long)u1 | ((long)v1 << 16));
        gsReg(4, (long)b1 | ((long)d1 << 16) | 0xFFFE524F00000000L);
    }
    return base + (s4 << 4);
}
#endif
