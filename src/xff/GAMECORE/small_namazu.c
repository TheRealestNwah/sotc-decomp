#include "gamecore/small_namazu.h"

#define F(o) (*(float *)(w + (o)))
#define I(o) (*(int *)(w + (o)))
#define P(o) (*(char **)(w + (o)))
#define Q(o) (*(s128 *)(w + (o)))
/* The motion parameters' float at the given offset. */
#define PRM(o) (*(float *)(*(char **)(w + 0x64) + (o)))
#define FAT(b, o) (*(float *)((char *)(b) + (o)))
#define IAT(b, o) (*(int *)((char *)(b) + (o)))
#define PAT(b, o) (*(char **)((char *)(b) + (o)))
#define DEF(o) (*(AIParam **)((char *)(o) + 0x64))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define NABS(x) ((x) < 0.0f ? (x) : -(x))
#define T (*(char **)(o + 0x64))
/* Every branch ends with this call and the same speed update; gcc merges the copies. */
#define RUN(target, accel) \
    AI_UpdateVelocity(o + 0x264, target, accel); \
    f = FAT(o, 0x260); \
    u = T; \
    FAT(o, 0x230) = FAT(u, 0x14) * f
#define timeUp(w) (F(0x18C) > F(0x188))

static int func_000B76A8(char *w, float a, float b);
static void func_000B78C8(char *w);
static int func_000B7B08(char *w, char *o);
static void func_000B7C58(char *w);
static void func_000B8510(SmallWork *w);
static void func_000B8728(SmallWork *o);
static float func_000B8850(char *w);
static void func_000B8AF8(char *w, int unused);
static void func_000B91C0(SmallWork *w, float acc, float target);
static void func_000B93F0(char *o, int a, int b);
static void func_000B9548(char *o, float a, float *p, float b);
static void func_000B9798(char *o);
static void func_000B9948(SmallWork *o);
static void func_000B9A38(SmallWork *o);
static void func_000B9B00(SmallWork *o);
static int func_000B9C98(char *o);
static int func_000B9E08(char *o);
static void func_000B9F18(char *o);
static void func_000BA098(SmallWork *o);
static void func_000BA170(SmallWork *o);
static void func_000BA290(char *w);
static void func_000BA520(char *w);
static void func_000BA980(char *w);
static void func_000BB520(SmallWork *w);

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatConj(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(in) : "memory");
}

/* Turns the creature: applies the roll b and the yaw a to its model rotation. */
static int func_000B76A8(char *w, float a, float b)
{
    Vec4 ry;
    Vec4 tmp;
    char *lc = GetLayoutClass(isysGetThisSubThread());
    float ang;

    ang = a * *(float *)(*(char **)(w + 0x64) + 0x10) * gcGlobalVar.dt;
    if (ang < 0.0f ? ang < -170.0f : ang > 170.0f) {
        ang = ang < 0.0f ? -170.0f : 170.0f;
    }
    SetQuaternionByAxisRotateVWithNoRegularize(w + 0x280, (int)(b * 32768.0f / 3.1415926f), w + 0x270);
    SetQuaternionByAxisRotateVWithNoRegularize(&ry, (int)(ang * 32768.0f / 180.0f), &YUnitVector);
    tmp.q = **(s128 **)(lc + 0x13C);
    quatMul(&tmp, w + 0x290, &tmp);
    quatMul(&tmp, &tmp, &ry);
    quatMul(*(void **)(lc + 0x13C), w + 0x280, &tmp);
    quatConj(w + 0x290, w + 0x280);
    return 0;
}

static inline void normalizeXYZ(void *output, const void *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}

static inline void vsubw(void *out, const void *a, const void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatRotateVector(void *out, void *quat, Vec4 *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* Handles the creature reaching the ground: aligns it to the ground plane. */
static void func_000B78C8(char *w)
{
    void *th;
    char *cc;
    char *lay;
    float h;
    float hh;
    Vec4 d;

    th = isysGetThisSubThread();
    cc = GetCharacterClass(th);
    lay = GetLayoutClass(th);
    h = F(0x24C) - F(0x1A4) - F(0x60) + *(float *)(*(char **)(w + 0x64) + 8);
    if (I(0x248) != 0 && h <= (*(float **)(lay + 0x134))[1]) {
        int one;
        quatRotateVector(w + 0x1C0, w + 0x1B0, &YUnitVector);
        one = 1;
        __asm__("" : "+r"(one) : : "memory");
        {
            register s128 rotated __asm__("$2") = Q(0x1C0);
            register Vec4 *inv __asm__("$3") = &YUnitVectorInv;
            I(0x244) = one;
            Q(0x1D0) = rotated;
            hh = F(0x24C);
            Q(0x1F0) = inv->q;
        }
        __asm__ __volatile__("");
        {
            register float *lp __asm__("$3") = *(float **)(lay + 0x134);
            F(0x1E0) = lp[0];
        }
        F(0x1E4) = hh;
        __asm__ __volatile__("" ::: "memory");
        F(0x1E8) = (*(float **)(lay + 0x134))[2];
        return;
    }
    if (I(0x244) != 0) {
        vsubw(&d, cc + 0x1000, *(char **)(lay + 0x134));
        quatRotateVector(w + 0x1C0, w + 0x1B0, &d);
        normalizeXYZ(w + 0x1D0, w + 0x1C0);
        Q(0x1F0) = GetCollisionDBPlane(cc + 0xFF8)->q;
        Q(0x1E0) = *(s128 *)(cc + 0x1000);
    }
}

static inline int isSideUp(char *w)
{
    float y = *(float *)(w + 0x1F4);
    if (y < 0.0f ? y <= -0.70710677f : 0.70710677f <= y)
        return 1;
    return 0;
}

static inline int isNeg(char *w, char *o)
{
    int r;
    if (*(int *)(w + 0x244) != 0) {
        if (isSideUp(w))
            r = *(float *)(w + 0x1C4) < 0.0f;
        else
            r = 0;
    } else
        r = *(float *)(o + 0x48) + *(float *)(w + 0x34) <= 0.0f;
    return r;
}

static inline int isPos(char *w, char *o)
{
    int r;
    if (*(int *)(w + 0x244) != 0) {
        if (isSideUp(w))
            r = 0.0f < *(float *)(w + 0x1C4);
        else
            r = 0;
    } else
        r = 0.0f <= *(float *)(o + 0x48) - *(float *)(w + 0x34);
    return r;
}

/* Whether either of the two side tests (isNeg, isPos) passes. */
static int func_000B7B08(char *w, char *o)
{
    if (isNeg(w, o) || isPos(w, o))
        return 1;
    return 0;
}

static inline int isNear(char *w)
{
    return F(0x114) <= F(0x30) * 0x1.999998p-1f;
}

static inline int isFront(char *w)
{
    return F(0x120) >= 0x1.6a09e2p-1f;
}

static inline int isClose(char *w)
{
    if (F(0xB0) < 10.0f && F(0x1A0) > 1.0f)
        return 1;
    {int r = 0; if (F(0xB0) < 5.0f) r = 1; return r;}
}

static inline int isFar(char *w)
{
    return F(0xB0) >= 10.0f;
}

static inline int canSee(char *w)
{ if (I(0x244) != 0 && F(0x1D0) > 0.0f) return 1; return 0; }

static inline int isStraight(float x)
{ if (x < 0.0f) { if (!(x < -0x1.fae146p-1f)) goto one; }
  else if (!(x > 0x1.fae146p-1f)) goto one;
  return 0; one: return 1; }

static inline int isDiag(float x)
{ if (x < 0.0f) { if (!(x <= -0x1.6a09e6p-1f)) goto zero; }
  else if (!(0x1.6a09e6p-1f <= x)) goto zero;
  return 1; zero: return 0; }

static inline int dirL(char *w, char *d){ if (I(0x244) != 0) { if (isDiag(F(0x1F4))) return F(0x1C4) < 0.0f; return 0; }
  return *(float *)(d + 0x48) + F(0x34) <= 0.0f; }
static inline int dirR(char *w, char *d){ if (I(0x244) != 0) { if (isDiag(F(0x1F4))) return F(0x1C4) > 0.0f; return 0; }
  return *(float *)(d + 0x48) - F(0x34) >= 0.0f; }
static inline int canApproach(char *w)
{
    int r;
    isysGetThisSubThread();
    if (F(0xB0) < 5.0f) { r = 0; if (!(F(0x1A0) > 1.0f) && 0x1.ccccccp-1f <= F(0xBC)) r = 1; }
    else { r = 0; if (F(0xB0) < 10.0f && -0.5f <= F(0xBC)) r = 1; }
    return r;
}

static inline int inRange(char *w)
{
    int r = 0;
    if (F(0x264) <= F(0x260))
        r = F(0x210) <= *(float *)(P(0x64) + 0x14) * F(0x260);
    return r;
}

/* Chooses the next AI state from the current action and what the creature senses. */
static void func_000B7C58(char *w)
{
    isysGetThisSubThread();
    switch (I(0x158)) {
    case 3:
        if (isClose(w))
            I(0x164) = 7;
        else if (timeUp(w))
            I(0x164) = 1;
        break;
    case 4:
        if (isClose(w))
            I(0x164) = 7;
        else if (inRange(w))
            I(0x164) = 3;
        break;
    case 1:
        if (isNear(w) || isFront(w)) {
            if (isClose(w)) {
                if (canSee(w)) {
                    if (isStraight(F(0x1F4)))
                        I(0x164) = 9;
                    else
                        I(0x164) = 0xA;
                } else if (canApproach(w)) {
                    I(0x164) = 6;
                } else {
                    I(0x164) = 7;
                }
            } else if (canSee(w)) {
                if (isStraight(F(0x1F4)))
                    I(0x164) = 8;
                else if (*(int *)(P(0x64) + 0xC) != 0)
                    I(0x164) = 0xA;
            } else if (*(int *)(P(0x64) + 0xC) != 0 && func_000B7B08(w, w + 0xD0)) {
                I(0x164) = 0xA;
            } else if (F(0x188) < F(0x18C) && isNear(w)) {
                if (F(0x180) < F(0x184) && I(0x2F4) == 0)
                    I(0x164) = 4;
                else if (*(int *)(P(0x64) + 0xC) != 0)
                    I(0x164) = 0xA;
            }
        } else {
            I(0x164) = 2;
        }
        break;
    case 2:
        I(0x164) = 1;
        break;
    case 6:
        if (isFar(w))
            I(0x164) = 1;
        else
            I(0x164) = 7;
        break;
    case 7:
        if (isNear(w) || isFront(w)) {
            if (isFar(w)) {
                if (canSee(w)) {
                    if (isStraight(F(0x1F4)))
                        I(0x164) = 8;
                    else if (*(int *)(P(0x64) + 0xC) != 0)
                        I(0x164) = 0xA;
                } else
                    I(0x164) = 1;
            } else if (canSee(w)) {
                if (isStraight(F(0x1F4)))
                    I(0x164) = 9;
                else if (*(int *)(P(0x64) + 0xC) != 0)
                    I(0x164) = 0xA;
            } else if (canApproach(w)) {
                I(0x164) = 6;
            }
        } else {
            I(0x164) = 6;
        }
        break;
    case 8:
        I(0x164) = 1;
        break;
    case 9:
        I(0x164) = 1;
        break;
    case 10:
        I(0x164) = 0xC;
        break;
    case 12: {
        char *d = w + 0xD0;
        if (dirL(w, d) && I(0x174) == 0x14) { I(0x164) = 0xD; break; }
        if (dirR(w, d) && I(0x174) == 0x13) I(0x164) = 0xB;
        else if (F(0x188) < F(0x18C)) I(0x164) = 0xB;
        break;
    }
    case 11:
        I(0x164) = 1;
        break;
    case 13:
        I(0x164) = 0xC;
        break;
    case 14:
        if (timeUp(w))
            I(0x164) = 0xF;
        break;
    }
}

/* Turns the state request into the next action, if the control mode allows it. */
static void func_000B8510(SmallWork *w)
{
    int th = isysGetThisSubThread();

    w->x168 = 0;
    switch (w->x160) {
    case 3:
        if (w->x150 == 0x21) { w->x15C = 3; w->x168 = 1; }
        break;
    case 4:
        if (w->x150 == 0x22) { w->x15C = 4; w->x168 = 1; }
        break;
    case 1:
        if (w->x150 == 0x22) { w->x15C = 1; w->x168 = 1; }
        break;
    case 2:
        if (w->x150 == 0x23) { w->x15C = 2; w->x168 = 1; }
        break;
    case 6:
        if (w->x150 == 0x23) { w->x15C = 6; w->x168 = 1; }
        break;
    case 7:
        if (w->x150 == 0x22) { w->x15C = 7; w->x168 = 1; }
        break;
    case 8:
        if (w->x150 == 0x23) { w->x15C = 8; w->x168 = 1; }
        break;
    case 9:
        if (w->x150 == 0x23) { w->x15C = 9; w->x168 = 1; }
        break;
    case 10:
        if (w->x150 == 0x23) { w->x15C = 10; w->x168 = 1; }
        break;
    case 12:
        if (w->x150 == 0x22) { w->x15C = 12; w->x168 = 1; }
        break;
    case 11:
        if (w->x150 == 0x23) { w->x15C = 11; w->x168 = 1; }
        break;
    case 13:
        if (w->x150 == 0x23) { w->x15C = 13; w->x168 = 1; }
        break;
    }
    if (w->x150 == 0x25 || AI_CheckDamage_Bow(0, th) || AI_CheckDamage_SoundBow(0, th)
        || (w->x304 != 0 && AI_CheckDamage_Impact(0, th))) {
        if (w->x160 == 0xF) {
            w->x15C = 0xF;
            w->x168 = 1;
        } else {
            w->x15C = 0xE;
            w->x168 = 1;
        }
    }
}

/* Carries the velocity over when the motion changes between turning and straight ones. */
static void func_000B8728(SmallWork *o)
{
    int m;
    float a;
    float b;
    float d;
    float e;
    float k14;
    float k30;

    m = o->x158;
    if (m == 2 || m == 6 || m == 8 || m == 9 || m == 10 || m == 11 || m == 13) {
        m = o->x17C;
        if (m == 30 || m == 31) {
            o->x210 = -o->x210;
            o->x218 = -o->x218;
        } else if (m == 28 || m == 29) {
            b = o->x210;
            a = o->x218;
            if (a < 0.0f) {
                a = -a;
            }
            o->x210 = a;
            if (m == 28) {
                o->x218 = -b;
            } else {
                o->x218 = b;
            }
        }
        o->x214 = 0.0f;
        a = o->x210;
        k30 = o->param->x30;
        k14 = o->param->x14;
        if (a < o->x214) {
            d = -a / k14;
        } else {
            d = a / k14;
        }
        if (a < 0.0f) {
            e = -a * k30;
        } else {
            e = a * k30;
        }
        o->x264 = d + e;
    }
}

static inline void calcAccelPair(float *pa, float *pb, float v0, float v1, float dist, float t)
{
    float b = AI_GetAccelB(v0, v1, dist, t);

    *pb = b;
    *pa = AI_GetAccelA(v0, v1, t, b);
}

/* Works out the accelerations of the current motion from the speeds at w+0x210 and w+0x218 and the motion's
   parameters (w+0x64), and returns the motion's time. Motions 0x1E and 0x1F use one pair of accelerations (+0x2B0),
   the others split the motion and get a second pair for its end (+0x2C0). Each distance lies between the one at
   constant final speed and the one under constant acceleration. */
static float func_000B8850(char *w)
{
    char *param;
    float t;

    t = AI_GetTimeOfCurrMotion(GetCharacterClass(isysGetThisSubThread()), FAT(PAT(w, 0x64), 0x68));
    if (t <= 0.0f) {
        FAT(w, 0x2B0) = 0.0f;
        FAT(w, 0x2B4) = 0.0f;
        FAT(w, 0x2C0) = 0.0f;
        FAT(w, 0x2C4) = 0.0f;
        FAT(w, 0x2BC) = 0.0f;
        return t;
    }
    if ((unsigned)(IAT(w, 0x178) - 0x1E) < 2) {
        float v0, v1, lo, hi, dist;

        param = PAT(w, 0x64);
        FAT(w, 0x2BC) = t;
        v0 = FAT(w, 0x210);
        v1 = v0 * FAT(param, 0x74);
        lo = v1 * t;
        hi = (v0 + v1) * 0.5f * t;
        dist = lo + (hi - lo) * FAT(param, 0x70);
        calcAccelPair(&FAT(w, 0x2B0), &FAT(w, 0x2B4), v0, v1, dist, t);
        FAT(w, 0x2C0) = 0.0f;
        FAT(w, 0x2C4) = 0.0f;
    } else {
        float v0, v1, part, lo, hi, dist, end;

        param = PAT(w, 0x64);
        v0 = FAT(w, 0x210);
        FAT(w, 0x2BC) = t * FAT(param, 0x78);
        FAT(w, 0x2CC) = t * (1.0f - FAT(param, 0x84));
        v1 = v0 * FAT(param, 0x80);
        part = t * FAT(param, 0x78);
        lo = v1 * part;
        hi = (v0 + v1) * 0.5f * part;
        dist = lo + (hi - lo) * FAT(param, 0x7C);
        calcAccelPair(&FAT(w, 0x2B0), &FAT(w, 0x2B4), v0, v1, dist, part);

        param = PAT(w, 0x64);
        v1 = FAT(param, 0x90) + FAT(w, 0x210) * FAT(param, 0x8C);
        part = t * FAT(param, 0x84);
        end = FAT(w, 0x218);
        lo = end * part;
        hi = (v1 * 3.0f - end) * 0.5f * part;
        dist = lo + (hi - lo) * FAT(param, 0x88);
        if (IAT(w, 0x178) == 0x1C)
            calcAccelPair(&FAT(w, 0x2C0), &FAT(w, 0x2C4), end, v1, dist, part);
        else
            calcAccelPair(&FAT(w, 0x2C0), &FAT(w, 0x2C4), end, -v1, -dist, part);
    }
    FAT(w, 0x2B8) = FAT(w, 0x210);
    FAT(w, 0x2C8) = FAT(w, 0x218);
    return t;
}

static inline void calcAccel(char *w, float v0, float v1, float dist, float t)
{
    float b = AI_GetAccelB(v0, v1, dist, t);

    F(0x2A8) = b;
    F(0x2A4) = AI_GetAccelA(v0, v1, t, b);
}

static inline int isDiagonal(float v)
{
    if (v < 0.0f) {
        if (!(v <= -0.70710677f))
            goto no;
    } else {
        if (!(v >= 0.70710677f))
            goto no;
    }
    return 1;
no:
    return 0;
}

static inline int isLeft(char *w, int side, char *p)
{
    if (side != 0) {
        if (isDiagonal(F(0x1F4))) {
            return F(0x1C4) < 0.0f;
        }
        return 0;
    }
    return *(float *)(p + 0x48) + F(0x34) <= 0.0f;
}

static inline int isRight(char *w, int side, char *p)
{
    if (side != 0) {
        if (isDiagonal(F(0x1F4))) {
            return F(0x1C4) > 0.0f;
        }
        return 0;
    }
    return *(float *)(p + 0x48) - F(0x34) >= 0.0f;
}

static inline void quatRotate(float *out, float *vec, float *quat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(vec), "r"(quat), "r"(out), "r"(out), "r"(out), "r"(vec) : "memory");
}

static inline int isBehind(char *w)
{
    return F(0x120) < -0.9848077f;
}

/* Starts the action x15C when it changes: clears the timers, then sets the duration, turn angle, direction and
   acceleration of the new action. */
static void func_000B8AF8(char *w, int unused)
{
    int thread;
    char *layout;
    int mode;
    int kind;
    float t;
    float r;
    float y;
    int back;

    thread = isysGetThisSubThread();
    layout = GetLayoutClass(thread);
    mode = I(0x15C);
    if (I(0x158) == mode) {
        return;
    }
    I(0x18C) = 0;
    I(0x190) = 0;
    I(0x194) = 0;
    I(0x234) = 0;
    I(0x238) = 0;
    I(0x19C) = 0;
    I(0x198) = 0;
    Q(0x200) = ZeroVector;
    kind = I(0x16C);
    I(0x178) = kind;
    switch (mode) {
    case 3:
        I(0x240) = 0;
        F(0x180) = PRM(0xB0) + PRM(0xB4) * iosGetRandom();
        F(0x188) = PRM(0xA4) + PRM(0xA8) + PRM(0xAC) * iosGetRandom();
        F(0x2E8) = AI_GetAccelA_at0(F(0x210), 0.0f, PRM(0xA4));
        F(0x2EC) = AI_GetAccelB_at0(F(0x210), 0.0f, PRM(0xA4));
        F(0x2F0) = F(0x210);
        break;
    case 4:
        F(0x188) = 0.0f;
        __asm__ volatile("");
        I(0x240) = 0;
        break;
    case 1:
        I(0x240) = 0;
        I(0x174) = 0x10;
        F(0x188) = PRM(0x4C) * iosGetRandom();
        func_000B8728(w);
        back = isNear(w) ? 0 : isBehind(w);
        if (back)
            F(0x188) = F(0x188) / (F(0x114) * 0.099999998f);
        break;
    case 2:
        I(0x240) = 0;
        I(0x174) = 0x10;
        I(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 6:
        I(0x240) = 0;
        I(0x174) = 0x10;
        I(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 7:
        I(0x240) = 0;
        I(0x174) = 0x10;
        func_000B8728(w);
        break;
    case 8:
    case 9:
        I(0x240) = 1;
        I(0x174) = 0x10;
        I(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 10: {
        float v;

        I(0x240) = 0;
        I(0x23C) = 0;
        y = F(0x24C);
        __asm__("");
        y -= *(float *)(*(char **)(layout + 0x134) + 4);
        if (y < F(0x60)) {
            F(0x2A0) = PRM(0x58) * 0.017453293f;
        } else {
            F(0x2A0) = (PRM(0x58) + (PRM(0x54) - PRM(0x58)) * iosGetRandom()) * 0.017453293f;
        }
        {
            char *p = w + 0xD0;
            int side = I(0x244);

            if (isLeft(w, side, p))
                I(0x174) = 0x13;
            else if (isRight(w, side, p))
                I(0x174) = 0x14;
            else if (iosGetRandom() < 0.5f)
                I(0x174) = 0x13;
            else
                I(0x174) = 0x14;
        }
        if (I(0x16C) == 0x1C)
            I(0x170) = 0x11;
        else
            I(0x170) = 0x12;
        Q(0x270) = Q(0x130);
        if (I(0x174) == 0x13) {
            if (I(0x170) == 0x11)
                r = F(0x2A0);
            else
                r = -F(0x2A0);
        } else {
            if (I(0x170) == 0x11)
                r = -F(0x2A0);
            else
                r = F(0x2A0);
        }
        v = 0.0f;
        F(0x188) = func_000B8850(w) - 0.3f;
        F(0x2AC) = F(0x26C);
        F(0x2A8) = AI_GetAccelB(v, v, r, F(0x188));
        F(0x2A4) = AI_GetAccelA(v, v, F(0x188), F(0x2A8));
        break;
    }
    case 12:
        I(0x240) = 0;
        F(0x188) = PRM(0x64) + (PRM(0x60) - PRM(0x64)) * iosGetRandom();
        func_000B8728(w);
        break;
    case 11: {
        float v;

        I(0x240) = 0;
        I(0x23C) = 0;
        if (kind == 0x1C)
            I(0x170) = 0x11;
        else
            I(0x170) = 0x12;
        v = 0.0f;
        func_000B8850(w);
        t = func_000B8850(w);
        F(0x188) = t - 0.3f;
        F(0x2AC) = F(0x26C);
        calcAccel(w, v, v, -F(0x26C), t);
        break;
    }
    case 13:
        I(0x240) = 1;
        F(0x188) = 1.0f;
        I(0x23C) = 0;
        if (kind == 0x1E)
            I(0x170) = 0x11;
        else
            I(0x170) = 0x12;
        if (I(0x174) == 0x13)
            I(0x174) = 0x14;
        else
            I(0x174) = 0x13;
        func_000B8850(w);
        break;
    case 14:
        F(0x188) = AI_GetTimeOfCurrMotion(GetCharacterClass(thread), 1.0f);
        quatRotate(&F(0x220), &F(0x210), *(float **)(layout + 0x13C));
        break;
    case 15:
        F(0x2EC) = 0.0f;
        break;
    default:
        F(0x188) = 0.0f;
        break;
    }
}

/* Moves the turn speed towards +target or -target according to the turn direction. */
static void func_000B91C0(SmallWork *w, float acc, float target)
{
    switch (w->x170) {
    case 0x10:
        w->x23C += -w->x23C * 4.0f * gcGlobalVar.dt;
        break;
    case 0x11:
        if (w->x23C < ABS(target)) {
            w->x23C += acc * gcGlobalVar.dt;
            if (ABS(target) < w->x23C)
                w->x23C = ABS(target);
        } else {
            w->x23C -= acc * gcGlobalVar.dt;
            if (w->x23C < ABS(target))
                w->x23C = ABS(target);
        }
        break;
    case 0x12:
        if (NABS(target) < w->x23C) {
            w->x23C -= acc * gcGlobalVar.dt;
            if (w->x23C < NABS(target))
                w->x23C = NABS(target);
        } else {
            w->x23C += acc * gcGlobalVar.dt;
            if (NABS(target) < w->x23C)
                w->x23C = NABS(target);
        }
        break;
    }
}

static inline void move(char *o, float speed)
{
    float t = *(float *)(o + 0x18C);
    float *vel = (float *)(o + 0x26C);

    if (t <= *(float *)(o + 0x188))
        *vel = *(float *)(o + 0x2AC) + *(float *)(o + 0x2A4) * 0.16666666f * t * t * t +
               *(float *)(o + 0x2A8) * 0.5f * t * t;
    else
        AI_UpdateVelocity(vel, speed, *(float *)(*(char **)(o + 0x64) + 0x5C));
}

/* Forward velocity for actions 0x13 and 0x14, signed by the direction b (0x11 or 0x12). */
static void func_000B93F0(char *o, int a, int b)
{
    float speed = *(float *)(o + 0x2A0);

    if (a == 0x13) {
        if (b == 0x11)
            move(o, speed);
        else if (b == 0x12)
            move(o, -speed);
    } else if (a == 0x14) {
        if (b == 0x11)
            move(o, -speed);
        else if (b == 0x12)
            goto last;
    }
    return;
last:
    move(o, speed);
}

static inline float turn(char *t, float x, float b)
{
    float k = FAT(t, 0x2C);

    if (b < 0.0f)
        return x + -b * k;
    return x + b * k;
}

/* Speeds up, slows down or holds the walk towards the wanted speed at o + 0x230, with extra acceleration for the
   turn b, then updates the forward (p[0]) and sideways (p[2]) velocities. The two pins keep the copied parameter
   pointer and the sum in the Original's registers. */
static void func_000B9548(char *o, float a, float *p, float b)
{
    register char *t __asm__("$2");
    register float y __asm__("$f12");
    char *u;
    float *v, *v2;
    float w, f;

    if (0.0f < FAT(o, 0x230) - p[0]) {
        *(int *)(o + 0x268) = 0x26;
        u = T;
        t = u;
        a = turn(t, a + FAT(u, 0x38) * FAT(u, 0x24), b);
        y = p[0] * FAT(t, 0x30) + FAT(o, 0x2FC);
        w = FAT(t, 0x38) * FAT(o, 0x300);
        RUN(a + y, FAT(t, 0x20));
    } else if (FAT(o, 0x230) - p[0] < 0.0f) {
        *(int *)(o + 0x268) = 0x27;
        u = T;
        t = u;
        a = turn(t, a - FAT(u, 0x38) * FAT(u, 0x28), b);
        y = p[0] * FAT(t, 0x30) + FAT(o, 0x2FC);
        w = FAT(t, 0x38);
        RUN(a + y, FAT(t, 0x20));
    } else if (FAT(o, 0x23C) != 0.0f) {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        t = u;
        a = turn(t, a, b);
        y = p[0] * FAT(t, 0x30) + FAT(o, 0x2FC);
        FAT(o, 0x234) = 0.0f;
        w = FAT(o, 0x234);
        RUN(a + y, FAT(t, 0x20));
    } else {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        y = a + p[0] * FAT(u, 0x30);
        FAT(o, 0x234) = 0.0f;
        w = 0.0f;
        RUN(y + FAT(o, 0x2FC), FAT(u, 0x20));
    }
    v = (float *)(o + 0x234);
    v2 = (float *)(o + 0x238);
    FAT(o, 0x230) = FAT(o, 0x230) * FAT(o, 0x2F8);
    AI_UpdateVelocity(v, w, FAT(u, 0x34));
    AI_UpdateVelocity(p, FAT(o, 0x230), *v);
    u = T;
    AI_UpdateVelocity(v2, FAT(u, 0x40), FAT(u, 0x3C));
    AI_UpdateVelocity(p + 2, 0.0f, *v2);
}

/* Speed update that follows quadratic curves of the time in the current state. */
static void func_000B9798(char *o)
{
    float *v = (float *)(o + 0x238);
    int th = isysGetThisSubThread();
    float t;
    float s;
    float d;

    s = FAT(*(char **)(o + 0x64), 0x68);
    FAT(o, 0x260) = s;
    AI_UpdateVelocity((float *)(o + 0x264), s, FAT(*(char **)(o + 0x64), 0x6C));
    if ((unsigned int)(*(int *)(o + 0x178) - 0x1E) < 2) {
        t = FAT(o, 0x18C);
        FAT(o, 0x210) = FAT(o, 0x2B8) + FAT(o, 0x2B0) * 0.5f * t * t + FAT(o, 0x2B4) * t;
        AI_UpdateVelocity(v, FAT(*(char **)(o + 0x64), 0x40), FAT(*(char **)(o + 0x64), 0x3C));
        AI_UpdateVelocity((float *)(o + 0x218), 0.0f, *v);
        return;
    }
    t = FAT(o, 0x18C);
    if (t <= FAT(o, 0x2BC))
        FAT(o, 0x210) = FAT(o, 0x2B8) + FAT(o, 0x2B0) * 0.5f * t * t + FAT(o, 0x2B4) * t;
    else
        AI_UpdateVelocity((float *)(o + 0x210), 0.0f, 0.1f);
    t = FAT(o, 0x18C);
    if (FAT(o, 0x2CC) <= t) {
        d = t - FAT(o, 0x2CC);
        FAT(o, 0x218) = FAT(o, 0x2C8) + FAT(o, 0x2C0) * 0.5f * d * d + FAT(o, 0x2C4) * d;
    }
    if (*(int *)(o + 0xC) != 0)
        return;
    AI_GetTimeOfCurrMotion(GetCharacterClass(th), 1.0f);
}

/* Motion update while standing. */
static void func_000B9948(SmallWork *o)
{
    float t;

    o->x184 = 0.0f;
    o->x260 = 1.0f;
    AI_UpdateVelocity(&o->x264, 1.0f, o->param->x20);
    o->x230 = 0.0f;
    t = o->x18C;
    if (t <= o->param->xA4) {
        o->x210 = o->x2F0 + o->x2E8 * 0.5f * t * t + o->x2EC * t;
    } else {
        AI_UpdateVelocity(&o->x210, o->x230, 1.0f);
    }
    AI_UpdateVelocity(&o->x238, o->param->x40, o->param->x3C);
    AI_UpdateVelocity(&o->x218, 0.0f, o->x238);
    AI_UpdateVelocity(&o->x23C, 0.0f, o->param->x44);
}

/* Motion update while walking. */
static void func_000B9A38(SmallWork *o)
{
    float f;

    AI_UpdateVelocity(&o->x23C, 0.0f, o->param->x44);
    AI_UpdateVelocity(&o->x264, o->x260 = o->param->xA0, o->param->x9C);
    f = o->x260;
    o->x230 = o->param->x14 * f;
    AI_UpdateVelocity(&o->x234, o->param->x94, o->param->x98);
    AI_UpdateVelocity(&o->x210, o->x230, o->x234);
    AI_UpdateVelocity(&o->x238, o->param->x40, o->param->x3C);
    AI_UpdateVelocity(&o->x218, 0.0f, o->x238);
}

/* Picks a turn direction while walking. */
static void func_000B9B00(SmallWork *o)
{
    float v;
    float a;
    float hi;
    float lo;
    float r;
    float r1;

    if (o->xE8 >= 0.0f) {
        if (o->x120 < 0.0f) {
            v = 1.0f - -o->x120 * 0.5f;
        } else {
            v = 1.0f - o->x120 * 0.5f;
        }
    } else {
        a = o->x120;
        if (a < 0.0f) {
            a = -a;
        }
        v = a * 0.5f;
    }
    hi = v * DEF(o)->x50;
    lo = (1.0f - v) * DEF(o)->x50;
    r1 = iosGetRandom() * 5.0f;
    r = iosGetRandom();
    isysGetThisSubThread();
    if (o->x190 < o->x194) {
        if (r < hi) {
            o->x170 = 0x11;
        } else if (r < hi + lo) {
            o->x170 = 0x12;
        } else {
            o->x170 = 0x10;
        }
        o->x190 = r1;
        o->x194 = 0.0f;
    }
    func_000B91C0(o, DEF(o)->x44, 1.0f);
    AI_GetRandomVelocity(&o->x260, (char *)o + 0x198, (char *)o + 0x19C, DEF(o)->x18, DEF(o)->x1C, 1.0f, DEF(o)->x48);
    func_000B9548(o, o->x260, &o->x210, *(float *)((char *)o + 0x23C));
}

static inline int isWithin(char *o)
{
    return *(float *)(o + 0x114) <= *(float *)(o + 0x30) * 0.8f;
}

/* Picks the turn action for a threat that is far or behind. */
static int func_000B9C98(char *o)
{
    int behind;
    int dir;
    int back;
    float rnd;

    behind = isWithin(o) ? 0 : *(float *)(o + 0x120) < -0.98480771f;
    if (behind) {
        dir = 0.0f <= *(float *)(o + 0xE8) ? 0x11 : 0x12;
        back = *(float *)(o + 0x120) < -0.2f;
        if (back) {
            return dir == 0x11 ? 0x1E : 0x1F;
        }
    } else if (!isWithin(o)) {
        dir = 0.0f <= *(float *)(o + 0xE8) ? 0x11 : 0x12;
    } else {
        rnd = iosGetRandom();
        dir = *(int *)(o + 0x170);
        if (*(float *)(o + 0x190) < *(float *)(o + 0x194)) {
            if (rnd < 0.5f) {
                dir = 0x11;
            } else if (rnd < 1.0f) {
                dir = 0x12;
            } else {
                dir = 0x10;
            }
        }
    }
    return dir == 0x11 ? 0x1C : 0x1D;
}

/* Picks the turn action towards or away from the threat. */
static int func_000B9E08(char *o)
{
    int near;
    int wide;
    int dir;

    isysGetThisSubThread();
    near = *(float *)(o + 0x114) <= *(float *)(o + 0x30) * 0.8f;
    if (near) {
        if (*(float *)(o + 0xB0) < 8.0f) {
            dir = *(float *)(o + 0x88) >= 0.0f ? 0x16 : 0x15;
        } else {
            dir = *(float *)(o + 0x88) >= 0.0f ? 0x16 : 0x15;
        }
        if (dir == 0x15) {
            return 0x1C;
        }
        if (dir == 0x16) {
            return 0x1D;
        }
        if (dir == 0x17) {
            return 0x1E;
        }
        if (dir == 0x18) {
            return 0x1F;
        }
    } else {
        wide = 0.70710665f <= *(float *)(o + 0x120);
        if (!wide) {
            return func_000B9C98(o);
        }
    }
    return 0x1A;
}

static inline float vecDot(void *a, void *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

/* Picks one of the turn actions 0x1C-0x1F and its motion from the threat direction. */
static void func_000B9F18(char *o)
{
    int r;
    int k;
    float f = *(float *)(o + 0x1F4);
    float d;

    if (f < 0.0f ? f < -0.7071067f : 0.7071067f < f) {
        r = 0;
    } else {
        d = vecDot((float *)(o + 0x1F0), (float *)(o + 0x130));
        if (d < 0.0f ? d < -0.7071067f : 0.7071067f < d)
            r = 1;
        else
            r = 0;
    }
    f = *(float *)(o + 0x1C8);
    if (r)
        k = 0.0f <= f ? 0x1F : 0x1E;
    else
        k = 0.0f <= f ? 0x1D : 0x1C;
    *(int *)(o + 0x16C) = k;
    if (k == 0x1C)
        *(int *)(o + 0x170) = 0x15;
    else if (k == 0x1D)
        *(int *)(o + 0x170) = 0x16;
    else if (k == 0x1E)
        *(int *)(o + 0x170) = 0x17;
    else if (k == 0x1F)
        *(int *)(o + 0x170) = 0x18;
    func_000B9798(o);
    AI_UpdateVelocity((float *)(o + 0x26C), 0.0f, *(float *)(*(char **)(o + 0x64) + 0x5C));
}

static inline void decay(float *v)
{
    float a = *v;

    if (a < 0.0f) {
        a = -a;
    }
    AI_UpdateVelocity(v, 0.0f, a);
}

/* Motion update that brings the creature to a stop. */
static void func_000BA098(SmallWork *o)
{
    o->x230 = 0.0f;
    o->x260 = 1.0f;
    o->x264 = 1.0f;
    AI_UpdateVelocity(&o->x234, o->param->x94, o->param->x98);
    AI_UpdateVelocity(&o->x23C, 0.0f, 1.0f);
    o->x194 = 0.0f;
    o->x19C = 0.0f;
    decay(&o->x220);
    decay(&o->x224);
    decay(&o->x228);
}

/* Motion update after death; turns collision off after 60. */
static void func_000BA170(SmallWork *o)
{
    o->x230 = 0.0f;
    o->x260 = 1.0f;
    o->x264 = 1.0f;
    AI_UpdateVelocity(&o->x234, o->param->x94, o->param->x98);
    AI_UpdateVelocity(&o->x23C, 0.0f, 1.0f);
    o->x194 = 0.0f;
    o->x19C = 0.0f;
    if (o->x18C < 60.0f) {
        AI_UpdateVelocity(&o->x2EC, 1.0f, 0.1f);
        AI_UpdateVelocity(&o->x220, 0.0f, 1.0f);
        AI_UpdateVelocity(&o->x224, -0.2f, o->x2EC);
        AI_UpdateVelocity(&o->x228, 0.0f, 1.0f);
    } else {
        void *thread = isysGetThisSubThread();
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&o->x220) : "memory");
        SetCharacterObjCollisionProcFlag(thread, 0);
    }
}

/* Reads the parent flag, the control mode and the target creature into the work area. */
static void func_000BA290(char *w)
{
    register char *a0 __asm__("$4");
    int th = isysGetThisSubThread();
    char *tl = GetLayoutClass(*(int *)(w + 0x40));
    char *lc = GetLayoutClass(th);
    char *cc = GetCharacterClass(th);
    char *ndir;
    char *conj;
    char *dirq;
    int mode;
    int c;
    float len;
    register int b __asm__("$3");

    if (AI_PlayerParentFlag(th, *(int *)(w + 0x40)) != 0) {
        char *d = *(char **)(w + 0x64);
        *(int *)(w + 0x2F4) = 1;
        *(float *)(w + 0x2FC) = *(float *)(d + 0xB8);
        *(float *)(w + 0x2F8) = *(float *)(d + 0xBC);
        *(float *)(w + 0x300) = *(float *)(d + 0xC0);
    } else {
        *(int *)(w + 0x2F4) = 0;
        *(float *)(w + 0x2FC) = 0.0f;
        *(float *)(w + 0x2F8) = 1.0f;
        *(float *)(w + 0x300) = 1.0f;
    }
    mode = *(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750);
    if (mode == ControlMode_NAMAZU_DEFAULT)
        c = 0x21;
    else if (mode == ControlMode_NAMAZU_MOVE)
        c = 0x22;
    else if (mode == ControlMode_NAMAZU_TURN)
        c = 0x23;
    else
        c = (mode == ControlMode_NAMAZU_DEATH) ? 0x25 : 0x21;
    *(int *)(w + 0x150) = c;
    quatRotateVector((Vec4 *)(w + 0x130), (float *)*(char **)(lc + 0x13C), (Vec4 *)XUnitVector);
    *(s128 *)(w + 0x140) = *(s128 *)(w + 0x130);
    ndir = w + 0x140;
    __asm__ __volatile__("" : : : "memory");
    *(int *)(w + 0x144) = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(ndir) : "memory");
    conj = w + 0x1B0;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(*(char **)(lc + 0x13C)), "r"(conj) : "memory");
    dirq = w + 0x130;
    AI_GetSmallAnimalAIParam(w + 0x70, *(char **)(tl + 0x134), *(char **)(lc + 0x134), conj, dirq, ndir);
    AI_GetSmallAnimalAIParam(w + 0xD0, w + 0x20, *(char **)(lc + 0x134), conj, dirq, ndir);
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(tl + 0x30) : "$2");
    *(float *)(w + 0x1A0) = len;
    __asm__ __volatile__("" : : : "memory");
    /* The call argument and the 0x362 byte are pinned to $a0 and $v1, as in the Original. */
    a0 = w;
    __asm__ __volatile__("" : "+r"(a0) : : "memory");
    *(int *)(w + 0x244) = *(int *)(cc + 0xFF0);
    b = *(signed char *)(cc + 0x362);
    __asm__("" : "+r"(b));
    *(int *)(w + 0x248) = b;
    if (b != 0) {
        *(float *)(w + 0x24C) = *(float *)(cc + 0x10C8);
    }
    func_000B78C8(a0);
}

static inline void vadd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vscale(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void vscalew(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void vsub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vnormalize(void *out, void *a)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a) : "memory");
}

static inline float vdistsq(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

/* Moves and turns the model for this frame. */
static void func_000BA520(char *w)
{
    int th = isysGetThisSubThread();
    float r = *(float *)(w + 0x264);
    float k;
    float h;
    float lim;
    float dy;
    float dsq;
    int th2;
    register char *lc asm("$18");
    char *lay0;
    char *lay;
    char *lay3;
    char *pos;
    Vec4 v;
    Vec4 t;
    Vec4 d;
    Vec4 e;

    if (r < 0.1f)
        r = 0.1f;
    SCRSetCharaMotionPlaySpeedRatioDirect(th, r);
    func_000B76A8(w, *(float *)(w + 0x23C), *(float *)(w + 0x26C));
    k = *(float *)(w + 0x60);
    lc = GetLayoutClass(th);
    AI_GetMotionBasicVelocity(w + 0x200, GetCharacterClass(th) + 0x9E0, *(float *)(w + 0x264));
    if ((unsigned int)(*(int *)(w + 0x15C) - 0xE) < 2) {
        quatRotateVector(&v, *(float **)(lc + 0x13C), (Vec4 *)(w + 0x200));
        vadd(&v, w + 0x220, &v);
    } else {
        vadd(&v, w + 0x210, w + 0x200);
        quatRotateVector(&v, *(float **)(lc + 0x13C), &v);
        *(s128 *)(w + 0x220) = v.q;
    }
    if (*(int *)(w + 0x2F4) != 0)
        k *= 0.5f;
    vscale(&v, &v, k);
    lay0 = GetLayoutClass(th);
    vscale(&t, &v, gcGlobalVar.dt);
    vadd(*(char **)(lay0 + 0x134), *(char **)(lay0 + 0x134), &t);

    th2 = isysGetThisSubThread();
    lay = GetLayoutClass(th2);
    h = *(float *)(w + 0x24C) - *(float *)(w + 0x1A4) + *(float *)(*(char **)(w + 0x64) + 8);
    if (h < ((float *)*(char **)(lay + 0x134))[1]) {
        char *cc = GetCharacterClass(th2);
        register int f asm("$3");
        ((float *)*(char **)(lay + 0x134))[1] = h;
        __asm__ __volatile__("" : : : "memory");
        f = *(int *)(cc + 0xFF0);
        if (f != 0) {
            vsubw(&d, cc + 0x1000, *(char **)(lay + 0x134));
            *(int *)&d.f[1] = 0;
            vnormalize(&d, &d);
            if (vecDot(&d, w + 0x140) > 0.0f)
                v.q = ZeroVector;
        }
    }

    lay3 = GetLayoutClass(isysGetThisSubThread());
    pos = *(char **)(lay3 + 0x134);
    dsq = vdistsq(pos, w + 0x20);
    dy = ((float *)pos)[1] - *(float *)(w + 0x24);
    if (*(float *)(w + 0x30) * *(float *)(w + 0x30) < dsq) {
        vsub(&e, pos, w + 0x20);
        vnormalize(&e, &e);
        vscalew(&e, &e, *(float *)(w + 0x30));
        vadd(*(char **)(lay3 + 0x134), w + 0x20, &e);
    }
    lim = *(float *)(w + 0x34);
    if (((dy < 0.0f) ? -dy : dy) > lim) {
        float *p = (float *)*(char **)(lay3 + 0x134);
        float b = *(float *)(w + 0x24);
        if (dy < 0.0f) {
            float nl = -lim;
            __asm__("" : "+f"(nl));
            p[1] = b + nl;
        } else
            p[1] = b + lim;
    }
}

static inline int isAxis(float x)
{
    return x < 0.0f ? x < -0x1.6a09e2p-1f : 0x1.6a09e2p-1f < x;
}

static inline int isSide(char *w)
{
    float x = F(0x1F4);
    float d;
    if (x < 0.0f ? x < -0x1.6a09e2p-1f : 0x1.6a09e2p-1f < x)
        return 0;
    d = vecDot(w + 0x1F0, w + 0x130);
    if (d < 0.0f) {
        if (d < -0x1.6a09e2p-1f)
            goto one;
        goto zero;
    }
    if (!(0x1.6a09e2p-1f < d))
        goto zero;
one:
    return 1;
zero:
    return 0;
}

static inline int sideDir(char *w)
{
    if (isSide(w))
    {
        if (!(0.0f <= F(0x1C8))) return 0x1E;
        return 0x1F;
    }
    return 0.0f <= F(0x1C8) ? 0x1D : 0x1C;
}

static inline int pickDir(char *w)
{
    isysGetThisSubThread();
    return func_000B9E08(w);
}

/* Runs the current action and picks its script control. The empty asm clobbering $2 makes v0 dead before the calls
   whose result is stored at 0x16C, so the compare's delay slot holds a plain bne. The barriers in cases 2 and 11 keep
   the 0.0f argument separate and order the argument setup; the memory barrier in case 7 keeps the 2.0f load late. */
static void func_000BA980(char *w)
{
    int t = isysGetThisSubThread();
    int s;
    int r;
    float rnd;
    float v;

    switch (I(0x15C)) {
    case 3:
        func_000B9948(w);
        s = I(0x164);
        if (s == 1)
            I(0x16C) = 0x1A;
        else if (s == 7)
            I(0x16C) = 0x1A;
        break;
    case 4:
        func_000B9A38(w);
        s = I(0x164);
        if (s == 1)
            I(0x16C) = 0x1A;
        else if (s == 7)
            I(0x16C) = 0x1A;
        else if (s == 3)
            I(0x16C) = 0x1B;
        break;
    case 1:
        func_000B9B00(w);
        s = I(0x164);
        if (s == 2)
            { __asm__("" ::: "$2"); I(0x16C) = func_000B9C98(w); }
        else if (s == 4)
            I(0x16C) = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); I(0x16C) = func_000B9E08(w); }
        else if (s == 7)
            I(0x16C) = 0x1A;
        else if (s == 8)
            I(0x16C) = sideDir(w);
        else if (s == 9)
            I(0x16C) = sideDir(w);
        else if (s == 10)
            I(0x16C) = 0x1C;
        else
            I(0x16C) = 0x1A;
        break;
    case 2:
        func_000B9798(w);
        { char *nv; char *d = P(0x64); float z = 0.0f; __asm__("" : "+f"(z), "+r"(d));
          nv = w + 0x26C; __asm__("" : "+r"(nv), "+r"(d)); AI_UpdateVelocity(nv, z, *(float *)(d + 0x5C)); }
        s = I(0x164);
        if (s == 1)
            I(0x16C) = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); I(0x16C) = func_000B9E08(w); }
        else if (s == 7)
            I(0x16C) = 0x1A;
        else if (s == 8)
            I(0x16C) = sideDir(w);
        break;
    case 6:
        r = pickDir(w);
        I(0x16C) = r;
        if (r == 0x1C)
            I(0x170) = 0x15;
        else if (r == 0x1D)
            I(0x170) = 0x16;
        else if (r == 0x1E)
            I(0x170) = 0x17;
        else if (r == 0x1F)
            I(0x170) = 0x18;
        func_000B9798(w);
        AI_UpdateVelocity(w + 0x26C, 0.0f, *(float *)(P(0x64) + 0x5C));
        s = I(0x164);
        if (s == 1)
            I(0x16C) = 0x1A;
        else if (s == 7)
            I(0x16C) = 0x1A;
        break;
    case 7:
        if (I(0x2F4) != 0) {
            rnd = iosGetRandom();
            isysGetThisSubThread();
            if (F(0x190) < F(0x194)) {
                if (rnd < 0.5f) I(0x170) = 0x11; else if (rnd < 1.0f) I(0x170) = 0x12; else I(0x170) = 0x10;
                __asm__("" ::: "memory");
                I(0x194) = 0;
                F(0x190) = 2.0f;
            }
        } else {
            if (0.0f <= F(0x88)) I(0x170) = 0x12; else I(0x170) = 0x11;
        }
        func_000B91C0(w, *(float *)(P(0x64) + 0x44), 1.0f);
        v = *(float *)(P(0x64) + 0x1C);
        F(0x260) = v;
        func_000B9548(w, v, w + 0x210, F(0x23C));
        s = I(0x164);
        if (s == 1)
            I(0x16C) = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); I(0x16C) = func_000B9E08(w); }
        else if (s == 8)
            I(0x16C) = sideDir(w);
        else if (s == 9)
            I(0x16C) = sideDir(w);
        else if (s == 10)
            I(0x16C) = 0x1C;
        break;
    case 8:
        func_000B9F18(w);
        if (I(0x164) == 1)
            I(0x16C) = 0x1A;
        break;
    case 9:
        func_000B9F18(w);
        if (I(0x164) == 1)
            I(0x16C) = 0x1A;
        break;
    case 10:
        func_000B9798(w);
        func_000B93F0(w, I(0x174), I(0x170));
        if (I(0x164) == 12)
            I(0x16C) = 0x1A;
        break;
    case 12: {
        char *d = P(0x64);
        AI_GetRandomVelocity((float *)(w + 0x260), w + 0x198, w + 0x19C,
                             *(float *)(d + 0x18), *(float *)(d + 0x1C), 1.0f, *(float *)(d + 0x48));
        func_000B9548(w, F(0x260), w + 0x210, F(0x23C));
        s = I(0x164);
        if (s == 11)
            I(0x16C) = 0x1C;
        else if (s == 13)
            I(0x16C) = 0x1E;
        break;
    }
    case 11: {
        float tt;
        float *p;
        func_000B9798(w);
        tt = F(0x18C);
        p = (float *)(w + 0x26C);
        if (tt <= F(0x188))
            *p = F(0x2AC) + F(0x2A4) * 0x1.555554p-3f * tt * tt * tt + F(0x2A8) * 0.5f * tt * tt;
        else
            { char *d = P(0x64); float z = 0.0f; __asm__("" : "+f"(z)); AI_UpdateVelocity(p, z, *(float *)(d + 0x5C)); }
        if (I(0x164) == 1)
            I(0x16C) = 0x1A;
        break;
    }
    case 13:
        func_000B9798(w);
        if (I(0x164) == 12)
            I(0x16C) = 0x1A;
        break;
    case 14:
        func_000BA098(w);
        I(0x16C) = 0x20;
        break;
    case 15:
        func_000BA170(w);
        I(0x16C) = 0x20;
        break;
    }

    switch (I(0x16C)) {
    case 27:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRStop->status);
        break;
    case 26:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRGoF->status);
        break;
    case 28:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRGoL->status);
        break;
    case 29:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRGoR->status);
        break;
    case 30:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRFastL->status);
        break;
    case 31:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRFastR->status);
        break;
    case 32:
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRDeath->status);
        break;
    }
}

/* The creature's AI thread. A volatile char return on AI_OptFloatFrameSample keeps the Original's copy scheduling. */
static void func_000BB520(SmallWork *w)
{
    int th;

    for (;;) {
        while (gcGlobalVar.dt >= 1.0f)
            scrRunM(1);
        th = isysGetThisSubThread();
        CharaCtrlResetAllScriptCtrlStatus(th);
        SCRCharaTurnDirectInput(th, 0.0f);
        func_000BA290(w);
        func_000B7C58(w);
        func_000B8510(w);
        func_000B8AF8(w, 0);
        func_000BA980(w);
        func_000BA520(w);
        AI_OptFloatFrameSample(isysGetThisSubThread(), w->x14);
        w->x158 = w->x15C;
        w->x160 = w->x164;
        w->x154 = w->x150;
        w->x17C = w->x178;
        w->x18C += gcGlobalVar.dt;
        w->x194 += gcGlobalVar.dt;
        w->x19C += gcGlobalVar.dt;
        w->x184 += gcGlobalVar.dt;
        isysGetThisSubThread();
        scrRunM(1);
    }
}

static inline char *dldData(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module != 0 && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10);
    return 0;
}

/* Script entry: allocates and initialises the work area, then starts the AI thread. */
void nico_SmallNamazuStart(void)
{
    register int thr asm("$16") = isysGetThisSubThread();
    register char *s2 asm("$18");
    register char *s1 asm("$17");
    register char *o asm("$18");
    char *lay, *node, *tbl, *v;
    register int thr2 asm("$17");
    int mode, c, st;
    float sc;

    s2 = (char *)iosCreatePartition(rootPtn, 0x343);
    *(char **)(GetScriptCharacterClass(thr) + 0x11FC) = s2;
    CharaCtrlResetCtrlStatus(thr);
    CharaCtrlResetAllScriptCtrlStatus(thr);
    s1 = GetScriptCharacterClass(thr);
    o = _SCRMallocAlign(s2, 0x310, 0x10);
    *(char **)(s1 + 0x1200) = o;
    *(char **)(o + 0x64) = getEditWorkInitData(*(int *)(GetScriptClass(thr) + 0x40));
    CharaCtrlResetCtrlStatus(thr);
    while ((*(char **)(o + 0x40) = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(o, 3);
    AI_InitAnimalOptimize(o + 0x14);
    *(int *)(o + 0x158) = 0;
    *(int *)(o + 0x15C) = 1;
    *(int *)(o + 0x160) = 1;
    *(int *)(o + 0x164) = 1;
    *(int *)(o + 0x170) = 0x10;
    *(int *)(o + 0x174) = 0x10;
    *(int *)(o + 0x178) = 0x1A;
    *(int *)(o + 0x16C) = 0x1A;
    *(s128 *)(o + 0x210) = *(s128 *)&ZeroVector;
    *(int *)(o + 0x234) = 0;
    *(int *)(o + 0x238) = 0;
    *(int *)(o + 0x23C) = 0;
    *(int *)(o + 0x184) = 0;
    {
        /* Load both values before building 1.0f and keep them live through the first store. */
        register float defaultValue asm("$f2") = RO_001801CC;
        register float initValue asm("$f0");
        register float one asm("$f1");
        asm("" : "+f"(defaultValue) : : "$f0", "$f1");
        initValue = *(float *)(*(char **)(o + 0x64) + 0xB0);
        asm("" : "+f"(initValue) : : "$f1");
        one = 1.0f;
        asm("" : "+f"(defaultValue) : "f"(one), "f"(initValue));
        *(float *)(o + 0x180) = initValue;
        *(float *)(o + 0x260) = one;
        *(float *)(o + 0x264) = one;
        *(float *)(o + 0x24C) = defaultValue;
    }
    *(int *)(o + 0x304) = 1;
    *(int *)(o + 0x188) = 0;
    *(int *)(o + 0x18C) = 0;
    *(int *)(o + 0x190) = 0;
    *(int *)(o + 0x194) = 0;
    *(int *)(o + 0x198) = 0;
    *(int *)(o + 0x19C) = 0;
    *(int *)(o + 0x240) = 0;
    *(int *)(o + 0x2F4) = 0;
    *(int *)(o + 0x2A0) = 0;
    *(s128 *)(o + 0x130) = *(s128 *)XUnitVector;
    *(s128 *)(o + 0x1E0) = *(s128 *)&ZeroVector;
    *(s128 *)(o + 0x200) = *(s128 *)&ZeroVector;
    *(float *)(o + 0x1A4) = *(float *)(*(char **)(GetCharacterClass(isysGetThisSubThread()) + 0x1140) + 0x88);
    *(s128 *)(o + 0x290) = *(s128 *)IdentityQuaternion;
    *(s128 *)(o + 0x280) = *(s128 *)IdentityQuaternion;
    *(s128 *)(o + 0x270) = *(s128 *)XUnitVector;
    *(int *)(o + 0x26C) = 0;
    thr2 = isysGetThisSubThread();
    mode = *(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750);
    if (mode == ControlMode_NAMAZU_DEFAULT)
        c = 0x21;
    else if (mode == ControlMode_NAMAZU_MOVE)
        c = 0x22;
    else if (mode == ControlMode_NAMAZU_TURN)
        c = 0x23;
    else
        c = (mode == ControlMode_NAMAZU_DEATH) ? 0x25 : 0x21;
    *(int *)(o + 0x150) = c;
    switch (c) {
    case 0x21:
        *(int *)(o + 0x178) = 0x1B;
        break;
    case 0x22:
        *(int *)(o + 0x178) = 0x1A;
        break;
    default:
        *(int *)(o + 0x178) = 0x1B;
        break;
    }
    *(int *)(o + 0x17C) = 0x19;
    GAMEUTIL_get_object_scale(o + 0x50, thr2);
    sc = (*(float *)(o + 0x50) + *(float *)(o + 0x54) + *(float *)(o + 0x58)) / 3.0f;
    *(float *)(o + 0x60) = sc;
    *(char *)(GetCharacterClass(thr2) + 0xA25) = 1;
    thr = isysGetThisSubThread();
    node = (char *)getSObjNode(thr);
    lay = GetLayoutClass(thr);
    if (node) {
        tbl = *(char **)((char *)&SH_SmallAnimalTypeDEFAULT + 0x10);
        if (tbl)
            *(int *)(o + 0x304) = *(int *)(tbl + *(short *)(node + 0x34) * 0x34 + 0x2C);
        *(int *)(o + 4) = *(short *)(node + 0x50);
        *(int *)(o + 8) = *(short *)(node + 0x52);
        *(s128 *)(o + 0x20) = *(s128 *)(node + 0x20);
        *(float *)(o + 0x30) = *(float *)(node + 0x30);
        *(float *)(o + 0x34) = *(float *)(node + 0x40);
    } else {
        *(int *)(o + 8) = 0;
        *(int *)(o + 4) = -1;
        *(s128 *)(o + 0x20) = **(s128 **)(lay + 0x134);
        *(float *)(o + 0x30) = 10.0f;
        *(float *)(o + 0x34) = 3.0f;
    }
    v = dldData(*(unsigned int **)(GetScriptClass(isysGetThisSubThread()) + 0x48));
    if (v)
        *(float *)(o + 0x18) = *(float *)(v + 4);
    isysJumpSubThread(func_000BB520, (int)o);
}
