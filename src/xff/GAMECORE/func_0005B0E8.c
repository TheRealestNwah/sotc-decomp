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

#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define DEADZONE(v, lim, dead) \
    { \
        float r_; \
 \
        if (!(FABS(v) < (dead))) \
            r_ = ((v) < 0.0f ? -1.0f : 1.0f) * ((FABS(v) - (dead)) * ((lim) / ((lim) - (dead)))); \
        else \
            r_ = 0.0f; \
        (v) = r_; \
    }

/* Dead zone of 0.4 around the centre of a stick, per axis in proportion to its direction. */
#define STICK(x, y) \
    { \
        float len = (x) * (x) + (y) * (y); \
 \
        if (len < 0.15999997f) { \
            (y) = (x) = 0.0f; \
        } else { \
            float m = fsqrt(len); \
            float s = 1.0f / m; \
            float nx, ny; \
 \
            nx = (x) * s; \
            ny = (y) * s; \
            if (m > 1.0f) { \
                (x) = nx; \
                (y) = ny; \
            } else { \
                float lx_ = FABS(nx); \
                float ly_ = FABS(ny); \
                float dedx = lx_ * 0.4f; \
                float dedy = ly_ * 0.4f; \
 \
                DEADZONE((x), lx_, dedx) \
                DEADZONE((y), ly_, dedy) \
            } \
        } \
    }

static inline int padOn(int b)
{
    return padManagerData.hold & (1 << b);
}
#define BTN(o) padOn(gcGlobalVar.key[((o) - 0x314) / 4])

/* Returns 1 while the pad is idle: none of the ten game buttons held and both sticks centred. */
static int func_0005B0E8(void)
{
    float lx, ly, rx, ry;

    lx = -((float)padManagerData.lx / 127.5f - 1.0f);
    ly = -((float)padManagerData.ly / 127.5f - 1.0f);
    rx = -((float)padManagerData.rx / 127.5f - 1.0f);
    ry = -((float)padManagerData.ry / 127.5f - 1.0f);
    STICK(lx, ly)
    STICK(rx, ry)
    if (!(BTN(0x314) || BTN(0x318) || BTN(0x31C) || BTN(0x320) ||
          BTN(0x324) || BTN(0x328) || BTN(0x32C) || BTN(0x330) ||
          BTN(0x334) || BTN(0x338))) {
        if (lx == 0.0f && ly == 0.0f && rx == 0.0f && ry == 0.0f)
            return 1;
    }
    return 0;
}
