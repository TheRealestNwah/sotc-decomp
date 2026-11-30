extern int gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int reg, unsigned long value);
extern void iosFTOI4Vector(int *dst, float *src);

static void func_00014CD0(float *pos, unsigned char *str, int *font)
{
    float maxx = pos[0];
    float maxy = pos[1];
    float x0 = maxx;
    float x = maxx;
    float y = maxy;
    int v1;
    unsigned char c;
    float v[4];
    int i4[4];

    v1 = *str;
    while (v1 != 0) {
        c = v1;
        if (c < 0x20) {
            if (*str != 9) {
                if (*str == 10) {
                x = x0;
                y += (float)(font[5] - font[7]);
                }
            } else {
                x += (float)((((font[4] << 1) - font[6]) >> 1) << 2);
            }
        } else if (((v1 + 0xE0) & 0xFF) < 0x60u) {
            if (c == 0x20)
                x += (float)(((font[4] << 1) - font[6]) >> 1);
            else
                x += (float)(((font[4] << 1) - font[6]) >> 1);
        } else {
            str++;
            x += (float)((font[4] << 1) - font[6]);
        }
        str++;
        if (maxx < x)
            maxx = x;
        if (maxy < y)
            maxy = y;
        v1 = *str;
    }
    if (str[-1] != 10)
        maxy += (float)(font[5] - font[7]);
    gsRegBegin();
    v[0] = pos[0] + 1.5f;
    v[1] = pos[1] + 1.5f;
    v[2] = maxx + 1.5f;
    v[3] = maxy + 1.5f;
    iosFTOI4Vector(i4, v);
    gsReg(0x42, 0x8000000044UL);
    gsReg(0, 0x4E);
    gsReg(1, 0x3F80000060000000UL);
    gsReg(4, (i4[0] + 0x8000) | ((unsigned long)(i4[1] + 0x8000) << 16) | 0xFFFFFFFF00000000UL);
    gsReg(4, (i4[2] + 0x8000) | ((unsigned long)(i4[3] + 0x8000) << 16) | 0xFFFFFFFF00000000UL);
    gsRegEnd();
}
