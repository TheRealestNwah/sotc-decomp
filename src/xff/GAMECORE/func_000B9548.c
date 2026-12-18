/* func_000B9548: Parked attempt, 56 diffs, same size. Static velocity update called from func_000B9B00 and func_000BA980. Pinning t to $4 and a to $2 (sweep) took it from 126. Remaining: the Original reloads p[0] and d->f38 and copies the def pointer (daddu v0,v1) where gcc reuses them, and loads 0 into $f2 first. */
#ifdef NONMATCHING
extern int AI_UpdateVelocity(float *vel, float target, float accel);

typedef struct {
    char pad00[0x14];
    float f14;
    char pad18[0x20 - 0x18];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
} DefB9548;

#define F(o) (*(float *)(w + (o)))
static inline DefB9548 *getDef(char *w) { return *(DefB9548 **)(w + 0x64); }
#define DEF getDef(w)

static void func_000B9548(char *w, float x, float *p, float y)
{
    DefB9548 *d;
    register float t asm("$4");
    register float a asm("$2");
    float diff = F(0x230) - p[0];

    if (diff > 0.0f) {
        *(int *)(w + 0x268) = 0x26;
        d = DEF;
        t = x + d->f38 * d->f24;
        { float k; if (y < 0.0f) k = -y * d->f2C; else k = y * d->f2C; t = t + k; }
        a = d->f38 * F(0x300);
        t = t + (p[0] * d->f30 + F(0x2FC));
    } else if (diff < 0.0f) {
        *(int *)(w + 0x268) = 0x27;
        d = DEF;
        t = x - d->f38 * d->f28;
        { float k; if (y < 0.0f) k = -y * d->f2C; else k = y * d->f2C; t = t + k; }
        a = d->f38;
        t = t + (p[0] * d->f30 + F(0x2FC));
    } else if (F(0x23C) != 0.0f) {
        *(int *)(w + 0x268) = 0x28;
        d = DEF;
        if (y < 0.0f) {
            t = x + -y * d->f2C;
        } else {
            t = x + y * d->f2C;
        }
        F(0x234) = 0.0f;
        a = F(0x234);
        t = t + (p[0] * d->f30 + F(0x2FC));
    } else {
        *(int *)(w + 0x268) = 0x28;
        d = DEF;
        a = 0.0f;
        F(0x234) = 0.0f;
        t = x + p[0] * d->f30 + F(0x2FC);
    }
    AI_UpdateVelocity((float *)(w + 0x264), t, d->f20);
    F(0x230) = DEF->f14 * F(0x260);
    F(0x230) = F(0x230) * F(0x2F8);
    AI_UpdateVelocity((float *)(w + 0x234), a, DEF->f34);
    AI_UpdateVelocity(p, F(0x230), F(0x234));
    AI_UpdateVelocity((float *)(w + 0x238), DEF->f40, DEF->f3C);
    AI_UpdateVelocity(p + 2, 0.0f, F(0x238));
}

#endif
