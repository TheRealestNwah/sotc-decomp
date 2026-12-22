typedef unsigned long u64;
typedef unsigned int u32;

extern void gsReg();

/* Draws a flat-shaded sprite rectangle through the GS register list: the outline in the given
 * colour, then again in grey with the colour's alpha. The macros are the SDK's SCE_GS_SET_RGBAQ and
 * SCE_GS_SET_XYZF. The Original stores an unset register to a stack slot before the first call. */
#define RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))

static void func_000D5CE8(float *rect, u64 z, u32 *col)
{
    u32 x0, y0, x1, y1;
    volatile int pad;
    register int un __asm__("$2");

    y0 = (int)((rect[1] + 2048.0f) * 16.0f);
    x0 = (int)((rect[0] + 2048.0f) * 16.0f);
    y1 = (int)((rect[1] + rect[3] + 2048.0f) * 16.0f);
    x1 = (int)((rect[0] + rect[2] + 2048.0f) * 16.0f);

    pad = un;
    gsReg(1, RGBAQ(col[0], col[1], col[2], col[3], 0x3F800000));
    gsReg(0, 0x4D);
    gsReg(4, XYZF(x0, y0, z, 0xFF));
    gsReg(4, XYZF(x1, y0, z, 0xFF));
    gsReg(4, XYZF(x1, y1, z, 0xFF));
    gsReg(4, XYZF(x0, y1, z, 0xFF));
    gsReg(4, XYZF(x0, y0, z, 0xFF));
    gsReg(0, 0x8A);
    gsReg(1, RGBAQ(0xA0, 0xA0, 0xA0, col[3], 0x3F800000));
    gsReg(4, XYZF(x0, y0, z, 0xFF));
    gsReg(4, XYZF(x1, y0, z, 0xFF));
    gsReg(4, XYZF(x1, y1, z, 0xFF));
    gsReg(4, XYZF(x0, y1, z, 0xFF));
    gsReg(4, XYZF(x0, y0, z, 0xFF));
}
