/* func_0005B0E8: Parked attempt, 116 diffs (was 307), same size and block layout. Pad idle test: both sticks through the dead-zone curve, then ten button bits. The result is one variable set only when the buttons are up and three axes are zero (early returns make gcc move the stick blocks behind the first jr); the button test is an inline so it stays sllv/and; the key table is a struct member so gcGlobalVar keeps its own base register. Remaining: the Original sets v0 = 0 in every branch delay slot (ours keeps the result in a2), and the four axis loads and divisions are scheduled in source order there (0x54..0x57), which shifts the FPU register numbering. The declaration order here is only the best-scoring one. */
#ifdef NONMATCHING
typedef struct {
    char pad0[8];
    int hold;
    char pad0C[0x54 - 0xC];
    unsigned char lx, ly, rx, ry;
} Pad;
extern Pad padManagerData;
extern struct { char pad[0x314]; int key[10]; } gcGlobalVar;

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define SGN(x) ((x) < 0.0f ? -1.0f : 1.0f)
#define AXIS(x, a, t) (ABS(x) < (t) ? 0.0f : SGN(x) * ((ABS(x) - (t)) * ((a) / ((a) - (t)))))

#define STICK(X, Y) do { \
    float m = X * X + Y * Y; \
    if (m < 0.15999997f) { \
        Y = 0.0f; \
        X = Y; \
    } else { \
        float inv, nx, ny, ax, ay, tx, ty; \
        m = fsqrt(m); \
        inv = 1.0f / m; \
        ny = Y * inv; \
        nx = X * inv; \
        if (1.0f < m) { \
            X = nx; \
            Y = ny; \
        } else { \
            ax = ABS(nx); \
            ay = ABS(ny); \
            ty = ay * 0.39999998f; \
            tx = ax * 0.39999998f; \
            X = AXIS(X, ax, tx); \
            Y = AXIS(Y, ay, ty); \
        } \
    } \
} while (0)

static inline int padOn(int b)
{
    return padManagerData.hold & (1 << b);
}
#define BTN(o) padOn(gcGlobalVar.key[((o) - 0x314) / 4])

static int func_0005B0E8(void)
{
    float ry = -(padManagerData.ry / 127.5f - 1.0f);
    float lx = -(padManagerData.lx / 127.5f - 1.0f);
    float ly = -(padManagerData.ly / 127.5f - 1.0f);
    float rx = -(padManagerData.rx / 127.5f - 1.0f);

    STICK(lx, ly);
    STICK(rx, ry);
    {
    int r = 0;
    if (!(BTN(0x314) || BTN(0x318) || BTN(0x31C) || BTN(0x320) || BTN(0x324) || BTN(0x328) || BTN(0x32C) ||
        BTN(0x330) || BTN(0x334) || BTN(0x338)) && lx == 0.0f && ly == 0.0f && rx == 0.0f)
        r = ry == 0.0f;
    return r;
    }
}

#endif
