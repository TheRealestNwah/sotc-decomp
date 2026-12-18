/* func_0005B0E8: Parked attempt, 307 diffs, same size. Remaining: register allocation and scheduling throughout. */
#ifdef NONMATCHING
typedef struct {
    char pad0[8];
    int hold;
    char pad0C[0x54 - 0xC];
    unsigned char lx, ly, rx, ry;
} Pad;
extern Pad padManagerData;
extern char gcGlobalVar[];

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
        X = Y = 0.0f; \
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

#define BTN(o) (padManagerData.hold & (1 << *(int *)(gcGlobalVar + (o))))

static int func_0005B0E8(void)
{
    float lx = -(padManagerData.lx / 127.5f - 1.0f);
    float ly = -(padManagerData.ly / 127.5f - 1.0f);
    float ry = -(padManagerData.ry / 127.5f - 1.0f);
    float rx = -(padManagerData.rx / 127.5f - 1.0f);

    STICK(lx, ly);
    STICK(rx, ry);
    if (BTN(0x314) || BTN(0x318) || BTN(0x31C) || BTN(0x320) || BTN(0x324) || BTN(0x328) || BTN(0x32C) ||
        BTN(0x330) || BTN(0x334) || BTN(0x338))
        return 0;
    return lx == 0.0f && ly == 0.0f && rx == 0.0f && ry == 0.0f;
}

#endif
