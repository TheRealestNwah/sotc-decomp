/* Draws one staff-roll font character as a sprite and returns the x position after it (12.4 fixed point).
 * The corner positions are computed before the texture coordinates, and the CLAMP value's terms are in
 * this order, to give the Original's registers. */
extern void gsReg(long, long);
extern int D_0017A82C, D_0017A830, D_0017A420[];

static int func_00025188(int x, int y, unsigned int c)
{
    int cellW, cellH, charW;
    int s0, t0, s1, t1;
    int x0, y0, x1, y1;
    int u0, v0, u1, v1;

    c &= 0xFF;
    cellW = D_0017A82C;
    cellH = D_0017A830;
    charW = D_0017A420[c];
    s0 = (c & 0xF) * cellW;
    t0 = (c >> 4) * cellH;
    t1 = t0 + cellH;
    s1 = s0 + charW;
    x0 = x + 0x8000;
    y0 = y + 0x8000;
    x1 = x + ((charW + 0x800) << 4);
    y1 = y + ((cellH + 0x800) << 4);
    u0 = (s0 << 4) + 8;
    v0 = (t0 << 4) + 8;
    u1 = (s1 << 4) + 8;
    v1 = (t1 << 4) + 8;

    /* '!' to 'z' */
    if (((c + 0xDF) & 0xFF) < 0x5A) {
        gsReg(8, ((long)s0 << 4) | 0xA | ((long)s1 << 14) | ((long)t0 << 24) | ((long)t1 << 34));
        gsReg(3, (long)u0 | ((long)v0 << 16));
        gsReg(4, (long)x0 | ((long)y0 << 16) | 0xFFFE524F00000000L);
        gsReg(3, (long)u1 | ((long)v1 << 16));
        gsReg(4, (long)x1 | ((long)y1 << 16) | 0xFFFE524F00000000L);
    }
    return x + (charW << 4);
}
