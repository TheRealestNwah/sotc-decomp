/* A character's control for one frame. The pad input (stick, buttons, hold times) is read into the
 * character's control data, then the motion rules run on it for the character and its target. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

/* One port's pad data. */
typedef struct {
    int on;
    int pad4;
    int trigger;
    int release;
    char pad10[0xE78];
    unsigned int holdFrames[32];
    unsigned int lastFrames[32];
    int xF88[2];
    char padF90[8];
} Pad;

/* The buttons a control scheme uses, as bit numbers. */
typedef struct {
    int x0, x4, x8, xC, x10, x14, x18, x1C;
} KeyMap;

typedef struct {
    float level;
    float y;
    float x;
    int mode;
    float dir[4];
    int trigger20;
    int on24;
    float hold28;
    int release2C;
    float last30;
    int trigger34;
    int on38;
    float hold3C;
    int release40;
    float last44;
    int trigger48;
    int on4C;
    float hold50;
    int release54;
    float last58;
    int trigger5C;
    int on60;
    float hold64;
    int release68;
    float last6C;
    int on70;
    float hold74;
    unsigned long flags;
} CtrlInput;

typedef struct {
    CtrlInput now;
    CtrlInput prev;
    char pad100[0xF0];
} Ctrl;

typedef struct {
    long w[0x3E];
} CtrlCopy;

typedef struct {
    char pad0[0x13C];
    Vec4 *quat;
    char pad140[0x230];
    short x370;
    char pad372[0xA2];
    int x414;
    char pad418[0x112];
    signed char x52A;
    char pad52B[0xC];
    signed char x537;
    char pad538[0x228];
    Ctrl ctrl;
    int control;
    char pad954[0xC];
    int controller;
    char pad964[0x60];
    signed char x9C4;
    char pad9C5[3];
    void (*x9C8)(int);
    void (*x9CC)(int, void *);
    char pad9D0[0x6A0];
    int x1070;
} CharClass;

typedef struct {
    char pad0[0x158];
    float (*matrix)[4];
} LayoutClass;

extern Pad padManagerData[];
extern CtrlInput D_00136780;
extern int D_00136ADC;
extern int D_00136AE0;
extern Vec4 YUnitVector, ZUnitVectorInv;

extern CharClass *GetCharacterClass(int);
extern LayoutClass *GetLayoutClass(int);
extern void ResetCharacterClassMailRelationalTriggerFlags(CharClass *, float);
extern void RecvCharacterObjMail(int);
extern void CheckLetter(int, void *);
extern void CheckDamageLetter(void);
extern void iosPadGetXZInputL(float *, Pad *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern int memcmp(const void *, const void *, unsigned int);
extern void func_0004BF48(void *, CharClass *, CtrlInput *, float);
extern void func_0004E880(int, CharClass *, void *, int);
extern void func_0004EFA0(int, CharClass *, void *, int);
extern int GetMainAnimation(int, float);
extern int GetSubAnimation(int, float);
extern int ResetCharacterClassCtrlRelationInfos(CharClass *);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define SGN(x) ((x) < 0.0f ? -1.0f : 1.0f)
#define AXIS(x, m, th) (ABS(x) < (th) ? 0.0f : SGN(x) * ((ABS(x) - (th)) * ((m) / ((m) - (th)))))
#define BIT(f, n) ((int)((f) >> (n)) & 1)

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float lenSqXZ(void *a)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a)
                         : "$2");
    return r;
}

static inline void applyMatrix(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(m), "r"(v)
                         : "memory");
}

/* The up direction of a rotation. */
static inline void quatUp(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(q)
                         : "memory");
}

static inline void rotate(void *d, void *q, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         :
                         : "r"(q), "r"(v)
                         : "memory");
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d)
                         : "memory");
}

static inline int padOn(int port, int mask) { return padManagerData[port].on & mask; }

static inline int padTrigger(int port, int mask) { return padManagerData[port].trigger & mask; }

static inline int padRelease(int port, int mask) { return padManagerData[port].release & mask; }

#define ON(port, n) padOn(port, 1 << (n))
#define TRIGGER(port, n) padTrigger(port, 1 << (n))
#define RELEASE(port, n) padRelease(port, 1 << (n))
#define HOLD_TIME(port, n) (padManagerData[port].holdFrames[n] * (1.0f / 60.0f))
#define LAST_TIME(port, n) (padManagerData[port].lastFrames[n] * (1.0f / 60.0f))

static inline void receiveMail(int obj, float dt)
{
    CharClass *c = GetCharacterClass(obj);

    ResetCharacterClassMailRelationalTriggerFlags(c, dt);
    RecvCharacterObjMail(obj);
    CheckLetter(obj, CheckDamageLetter);
    if (c->x52A & 0x80)
        c->x52A = 0;
}

static inline void runRules(int obj, Ctrl *ctrl, int active, float dt)
{
    CharClass *c = GetCharacterClass(obj);

    if (c->x1070 == 1) {
        GetMainAnimation(obj, dt);
        func_0004E880(obj, c, ctrl, c->x537);
        GetSubAnimation(obj, dt);
    } else {
        CtrlCopy copy;
        int use = active ? c->x414 : 1;
        void (*handler)(int, void *) = c->x9CC;
        void *in = handler ? (void *)&copy : ctrl;

        if (handler) {
            copy = *(CtrlCopy *)ctrl;
            handler(obj, &copy);
        }
        func_0004EFA0(obj, c, in, use);
        GetMainAnimation(obj, dt);
        func_0004E880(obj, c, in, use);
        GetSubAnimation(obj, dt);
    }
}

static inline void resetRelations(int obj)
{
    CharClass *c = GetCharacterClass(obj);

    ResetCharacterClassCtrlRelationInfos(c);
    *(long *)((char *)c + 0x928) = 0;
}

/* The second pad has no analogue X axis: its left and right buttons stand in for it. */
static inline float digitalX(int on) { return on & 0x4000 ? -1.0f : on & 0x1000 ? 1.0f : 0.0f; }

static inline void readPad(CtrlInput *ctrl, CharClass *targetClass, LayoutClass *l, KeyMap *map,
                           int port)
{
    float v[4] __attribute__((aligned(16)));
    float oldX = ctrl->x;
    int keepX = BIT(ctrl->flags, 18);

    *ctrl = D_00136780;
    if (keepX) {
        ctrl->x = oldX;
        ctrl->flags |= 0x40000;
    }
    iosPadGetXZInputL(v, &padManagerData[port]);
    if (port) {
        int on = padManagerData[port].on;
        float t = digitalX(on);
        float x, z;
        float sq;

        x = t;
        v[0] = x;
        sq = v[0] * v[0] + v[2] * v[2];
        z = v[2];
        if (sq < 0.4f * 0.4f) {
            v[2] = z = 0.0f;
            v[0] = z;
        } else {
            float len = squareRoot(sq);
            float inv = 1.0f / len;

            x = v[0] * inv;
            z = v[2] * inv;
            if (len > 1.0f) {
                v[0] = x;
                v[2] = z;
            } else {
                float ax = ABS(x);
                float az = ABS(z);
                float tx = ax * 0.4f;
                float tz = az * 0.4f;

                v[0] = AXIS(v[0], ax, tx);
                v[2] = AXIS(v[2], az, tz);
            }
        }
    }
    ctrl->y = -v[2];
    if (!BIT(ctrl->flags, 18))
        ctrl->x = v[0];
    else
        ctrl->flags &= ~0x40000;
    ctrl->level = lenSqXZ(v);
    ctrl->mode = padManagerData[port].xF88[1];
    if (ctrl->level > 0.1f * 0.1f) {
        Vec4 dir;
        Vec in = {ctrl->x, ctrl->y, 0.0f, 0.0f};
        Vec4 up;
        Vec4 front;
        Vec4 q;

        applyMatrix(&dir, l->matrix, &in);
        applyMatrix(&front, l->matrix, &ZUnitVectorInv);
        quatUp(&up, targetClass->quat);
        GetDifferencialQuaternionWithNoRegularize(&q, &up, &front, &YUnitVector);
        rotate(&dir, &q, &dir);
        *(s128 *)ctrl->dir = dir.q;
    }
    {
        int b8 = map->x8;
        int b14 = map->x14;
        int b18 = map->x18;
        int b10 = map->x10;
        int bC = map->xC;
        int b0 = map->x0;
        int b4 = map->x4;
        int b1C = map->x1C;

        if (TRIGGER(port, b8))
            ctrl->trigger20 = 1;
        if (RELEASE(port, b8)) {
            ctrl->release2C = 1;
            ctrl->last30 = LAST_TIME(port, b8);
        }
        if (ON(port, b8)) {
            ctrl->on24 = 1;
            ctrl->hold28 = HOLD_TIME(port, b8);
        }
        if (TRIGGER(port, b14))
            ctrl->trigger34 = 1;
        if (RELEASE(port, b14)) {
            ctrl->release40 = 1;
            ctrl->last44 = LAST_TIME(port, b14);
        }
        if (ON(port, b14)) {
            ctrl->on38 = 1;
            ctrl->hold3C = HOLD_TIME(port, b14);
        }
        if (TRIGGER(port, b18))
            ctrl->flags |= 1;
        if (ON(port, b18)) {
            ctrl->on70 = 1;
            ctrl->hold74 = HOLD_TIME(port, b18);
        }
        if (TRIGGER(port, b10))
            ctrl->flags |= 8;
        if (ON(port, b10))
            ctrl->flags |= 0x10;
        if (TRIGGER(port, bC))
            ctrl->flags |= 2;
        if (ON(port, bC))
            ctrl->flags |= 4;
        if (TRIGGER(port, b0))
            ctrl->flags |= 0x1000;
        if (TRIGGER(port, b4))
            ctrl->flags |= 0x4000;
        if (TRIGGER(port, b1C))
            ctrl->flags |= 0x20;
        if (ON(port, b1C))
            ctrl->flags |= 0x40;
        if (RELEASE(port, b1C))
            ctrl->flags |= 0x80;
        if (TRIGGER(port, 3))
            ctrl->flags |= 0x100;
        if (TRIGGER(port, 9))
            ctrl->trigger48 = 1;
        if (RELEASE(port, 9)) {
            ctrl->release54 = 1;
            ctrl->last58 = LAST_TIME(0, 9);
        }
        if (ON(port, 9)) {
            ctrl->on4C = 1;
            ctrl->hold50 = HOLD_TIME(0, 9);
        }
        if (TRIGGER(port, 10))
            ctrl->trigger5C = 1;
        if (RELEASE(port, 10)) {
            ctrl->release68 = 1;
            ctrl->last6C = LAST_TIME(0, 10);
        }
        if (ON(port, 10)) {
            ctrl->on60 = 1;
            ctrl->hold64 = HOLD_TIME(0, 10);
        }
        if (TRIGGER(port, 8))
            ctrl->flags |= 0x200;
        if (TRIGGER(port, 12))
            ctrl->flags |= 0x400;
        if (TRIGGER(port, 14))
            ctrl->flags |= 0x10000;
        if (ON(port, 12))
            ctrl->flags |= 0x800;
        if (ON(port, 15))
            ctrl->flags |= 0x2000;
        if (ON(port, 13))
            ctrl->flags |= 0x8000;
        if (ON(port, 14))
            ctrl->flags |= 0x20000;
    }
}

/* Runs a character's control for one frame: its mail, the pad input and the motion rules, for the
 * character and the object it controls. */
static void func_0004F910(int chr, int layout, KeyMap *map, int second, float dt)
{
    CharClass *c = GetCharacterClass(chr);
    int controller;
    CharClass *targetClass;
    int active;
    int target;
    Ctrl *ctrl;

    active = second ? 1 : layout;
    target = c->control;
    controller = c->controller;
    ctrl = &c->ctrl;
    targetClass = GetCharacterClass(target);
    if (controller == chr)
        receiveMail(target, dt);
    if (target != chr)
        receiveMail(chr, dt);
    if (c->x9C8)
        c->x9C8(chr);
    if (active) {
        readPad(&ctrl->now, targetClass, GetLayoutClass(layout), map, second != 0);
        D_00136ADC = memcmp(ctrl, &D_00136780, 0x80);
        if (c->x9C4)
            ctrl->prev = ctrl->now;
    }
    if (D_00136AE0 != 0 && c->x370 == 2)
        c->ctrl.prev.on70 = 1;
    func_0004BF48((char *)ctrl + 0x100, targetClass, &ctrl->prev, dt);
    if (controller == chr)
        runRules(target, ctrl, active, dt);
    if (target != chr) {
        runRules(chr, ctrl, active, dt);
        if (target != chr)
            resetRelations(target);
    }
    if (controller == chr)
        resetRelations(chr);
}
