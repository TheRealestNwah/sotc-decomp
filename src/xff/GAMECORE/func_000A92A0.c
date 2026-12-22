typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad0[0x190];
    float delta;
} GlobalView;

extern GlobalView gcGlobalVar;
extern Vec4 ZeroVector;
extern int isysGetThisSubThread(void);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(int, float);
extern int AI_UpdateVelocity(void *, float, float);
extern void AI_GetYRotQuaternion(void *, void *);
extern void func_0009ED08(char *, float, float, float);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

/* Leans the bat into its turn. */
static inline void updateBank(char *w, float speed, float *bank, float accel, float turn)
{
    float roll = 0.0f;
    float lean;
    float limit;
    float d;

    if (I(w, 0x274) == 0 || I(w, 0x274) == 10) {
        roll = -F(w, 0x760) * speed / F(P(w, 0x20), 0x28);
        limit = 1.2566369f;
        if (roll < 0.0f ? limit < -roll : limit < roll) {
            float clip = 1.2566369f;

            if (roll < 0.0f)
                clip = -clip;
            roll = clip;
        }
    }
    lean = -turn * 3.1415927f * speed / F(P(w, 0x20), 0x28);
    if (lean > 1.0995573f)
        lean = 1.0995573f;
    else if (lean < -1.0995573f)
        lean = -1.0995573f;
    roll += lean;
    if (roll < 0.0f ? roll < -1.0995573f : roll > 1.0995573f)
        roll = roll < 0.0f ? -1.0995573f : 1.0995573f;
    d = *bank - roll;
    d = (d < 0.0f ? -d : d) + 1.0f;
    AI_UpdateVelocity(bank, roll, accel * d);
}

/* How far the current motion moves in one frame at the given speed. */
static inline void motionStep(Vec4 *out, float rate)
{
    int me = isysGetThisSubThread();
    float scale;
    float one = 1.0f;

    if (rate < 0.1f)
        rate = 0.1f;
    /* Both arms are the same once the two scale factors are 1; the Original still makes the comparison. */
    if (rate >= one)
        scale = one / ((rate - one) * 1.0f + one);
    else
        scale = one / ((rate - one) * 1.0f + one);
    vscale4(out, GetCharacterClass(me) + 0x9E0, scale);
}

/* Moves an object by a velocity, its own velocity and the motion's step, no higher than `top`. */
static inline void moveObject(char *layout, Vec4 *own, Vec4 *velocity, Vec4 *motion, float top)
{
    Vec4 fly;
    Vec4 step;
    Vec4 walk;

    vscale4(&step, own, gcGlobalVar.delta);
    vscale4(&fly, velocity, gcGlobalVar.delta);
    rotateTo(&step, &step, P(layout, 0x13C));
    rotateTo(&walk, motion, P(layout, 0x13C));
    vadd3(&step, &step, &walk);
    vadd3(&step, &step, &fly);
    vadd3(P(layout, 0x134), P(layout, 0x134), &step);
    if (F(P(layout, 0x134), 4) >= top)
        F(P(layout, 0x134), 4) = top;
}

/* Adds to the bank angle in proportion to the room left below the limit. */
static inline float withRoom(float limit, float bank, char *w)
{
    float room = (bank < 0.0f ? bank + limit : limit - bank) / limit;

    return bank + F(w, 0x8D0) * room;
}

/* Moves the bat for one frame. */
static void func_000A92A0(char *w)
{
    Vec4 motion;
    int me = isysGetThisSubThread();
    char *layout;
    float rate;
    float bank;
    void *pos;

    if (I(w, 0x26C) >= 18)
        return;
    rate = (F(w, 0x30C) - 1.0f) * F(P(w, 0x20), 0) + 1.0f;
    if (rate < 0.1f)
        rate = 0.1f;
    SCRSetCharaMotionPlaySpeedRatioDirect(me, rate);
    updateBank(w, vlen(w + 0x2E0), (float *)(w + 0x308), F(P(w, 0x20), 0xB8), F(w, 0x2F4));
    bank = withRoom(1.0995573f, F(w, 0x308), w);
    if (I(w, 0) == 6) {
        F(w, 0x8D4) += (bank - F(w, 0x8D4)) * 3.0f * gcGlobalVar.delta;
        func_0009ED08(w, F(w, 0x2F4), F(w, 0x2FC), F(w, 0x8D4));
    } else
        func_0009ED08(w, F(w, 0x2F4), F(w, 0x2FC), bank);
    layout = GetLayoutClass(me);
    motionStep(&motion, rate);
    if ((unsigned int)(I(w, 0x26C) - 14) < 2) {
        moveObject(layout, &ZeroVector, &ZeroVector, &motion, F(w, 0x79C));
    } else if (I(w, 0x26C) != 20) {
        Vec4 velocity;
        Vec4 yaw;

        AI_GetYRotQuaternion(&yaw, P(layout, 0x13C));
        rotateTo(&velocity, w + 0x2E0, &yaw);
        moveObject(layout, &ZeroVector, &velocity, &motion, F(w, 0x79C));
    }
    pos = P(GetLayoutClass(me), 0x134);
    vadd3(pos, pos, w + 0x8E0);
}
