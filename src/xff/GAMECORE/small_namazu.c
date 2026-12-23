#include "object_class.h"
#include "vu0.h"
#include "gamecore/small_namazu.h"

#define F(o) (*(float *)((char *)w + (o)))
/* The motion parameters' float at the given offset. */
#define FAT(b, o) (*(float *)((char *)(b) + (o)))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define NABS(x) ((x) < 0.0f ? (x) : -(x))
#define T (*(char **)((char *)o + 0x64))
/* Every branch ends with this call and the same speed update; gcc merges the copies. */
#define RUN(target, accel) \
    AI_UpdateVelocity(o + 0x264, target, accel); \
    f = FAT(o, 0x260); \
    u = T; \
    FAT(o, 0x230) = FAT(u, 0x14) * f
#define timeUp(w) (F(0x18C) > F(0x188))

static int func_000B76A8(SmallWork *w, float a, float b);
static void func_000B78C8(SmallWork *w);
static int func_000B7B08(SmallWork *w, SmallWork *o);
static void func_000B7C58(SmallWork *w);
static void func_000B8510(SmallWork *w);
static void func_000B8728(SmallWork *o);
static float func_000B8850(SmallWork *w);
static void func_000B8AF8(SmallWork *w, int unused);
static void func_000B91C0(SmallWork *w, float acc, float target);
static void func_000B93F0(SmallWork *o, int a, int b);
static void func_000B9548(char *o, float a, float *p, float b);
static void func_000B9798(SmallWork *o);
static void func_000B9948(SmallWork *o);
static void func_000B9A38(SmallWork *o);
static void func_000B9B00(SmallWork *o);
static int func_000B9C98(SmallWork *o);
static int func_000B9E08(SmallWork *o);
static void func_000B9F18(SmallWork *o);
static void func_000BA098(SmallWork *o);
static void func_000BA170(SmallWork *o);
static void func_000BA290(SmallWork *w);
static void func_000BA520(SmallWork *w);
static void func_000BA980(SmallWork *w);
static void func_000BB520(SmallWork *w);

/* Turns the creature: applies the roll b and the yaw a to its model rotation. */
static int func_000B76A8(SmallWork *w, float a, float b)
{
    Vec4 ry;
    Vec4 tmp;
    ObjLayout *lc = GetLayoutClass(isysGetThisSubThread());
    float ang;

    ang = a * *(float *)(((char *)w->param) + 0x10) * gcGlobalVar.dt;
    if (ang < 0.0f ? ang < -170.0f : ang > 170.0f) {
        ang = ang < 0.0f ? -170.0f : 170.0f;
    }
    SetQuaternionByAxisRotateVWithNoRegularize(w->x280, (int)(b * 32768.0f / 3.1415926f), w->x270);
    SetQuaternionByAxisRotateVWithNoRegularize(&ry, (int)(ang * 32768.0f / 180.0f), &YUnitVector);
    tmp.q = *(s128 *)lc->worldQuat;
    vu0_quatMul(&tmp, w->x290, &tmp);
    vu0_quatMul(&tmp, &tmp, &ry);
    vu0_quatMul((void *)lc->worldQuat, w->x280, &tmp);
    vu0_quatConj(w->x290, w->x280);
    return 0;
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
static void func_000B78C8(SmallWork *w)
{
    void *th;
    char *cc;
    ObjLayout *lay;
    float h;
    float hh;
    Vec4 d;

    th = isysGetThisSubThread();
    cc = GetCharacterClass(th);
    lay = GetLayoutClass(th);
    h = w->x24C - w->x1A4 - *(float *)((char *)w + 0x60) + *(float *)(((char *)w->param) + 8);
    if (w->x248 != 0 && h <= (lay->worldPos)[1]) {
        int one;
        quatRotateVector(&w->x1C0, w->x1B0, &YUnitVector);
        one = 1;
        __asm__("" : "+r"(one) : : "memory");
        {
            register s128 rotated __asm__("$2") = w->x1C0.q;
            register Vec4 *inv __asm__("$3") = &YUnitVectorInv;
            w->x244 = one;
            *(s128 *)((char *)w + 0x1D0) = rotated;
            hh = w->x24C;
            w->x1F0.q = inv->q;
        }
        __asm__ __volatile__("");
        {
            register float *lp __asm__("$3") = lay->worldPos;
            *(float *)((char *)w + 0x1E0) = lp[0];
        }
        *(float *)((char *)w + 0x1E4) = hh;
        __asm__ __volatile__("" ::: "memory");
        *(float *)((char *)w + 0x1E8) = (lay->worldPos)[2];
        return;
    }
    if (w->x244 != 0) {
        vu0_sub4(&d, cc + 0x1000, (char *)lay->worldPos);
        quatRotateVector(&w->x1C0, w->x1B0, &d);
        vu0_normalize3(w->x1D0, (char *)&w->x1C0);
        w->x1F0.q = GetCollisionDBPlane(cc + 0xFF8)->q;
        *(s128 *)((char *)w + 0x1E0) = *(s128 *)(cc + 0x1000);
    }
}

static inline int isSideUp(SmallWork *w)
{
    float y = w->x1F0.f[1];
    if (y < 0.0f ? y <= -0.70710677f : 0.70710677f <= y)
        return 1;
    return 0;
}

static inline int isNeg(SmallWork *w, SmallWork *o)
{
    int r;
    if (w->x244 != 0) {
        if (isSideUp(w))
            r = w->x1C0.f[1] < 0.0f;
        else
            r = 0;
    } else
        r = *(float *)((char *)o + 0x48) + *(float *)((char *)w + 0x34) <= 0.0f;
    return r;
}

static inline int isPos(SmallWork *w, SmallWork *o)
{
    int r;
    if (w->x244 != 0) {
        if (isSideUp(w))
            r = 0.0f < w->x1C0.f[1];
        else
            r = 0;
    } else
        r = 0.0f <= *(float *)((char *)o + 0x48) - *(float *)((char *)w + 0x34);
    return r;
}

/* Whether either of the two side tests (isNeg, isPos) passes. */
static int func_000B7B08(SmallWork *w, SmallWork *o)
{
    if (isNeg(w, o) || isPos(w, o))
        return 1;
    return 0;
}

static inline int isNear(SmallWork *w)
{
    return w->x114 <= *(float *)((char *)w + 0x30) * 0x1.999998p-1f;
}

static inline int isFront(SmallWork *w)
{
    return w->x120 >= 0x1.6a09e2p-1f;
}

static inline int isClose(SmallWork *w)
{
    if (w->xB0 < 10.0f && w->x1A0 > 1.0f)
        return 1;
    {int r = 0; if (w->xB0 < 5.0f) r = 1; return r;}
}

static inline int isFar(SmallWork *w)
{
    return w->xB0 >= 10.0f;
}

static inline int canSee(SmallWork *w)
{ if (w->x244 != 0 && *(float *)((char *)w + 0x1D0) > 0.0f) return 1; return 0; }

static inline int isStraight(float x)
{ if (x < 0.0f) { if (!(x < -0x1.fae146p-1f)) goto one; }
  else if (!(x > 0x1.fae146p-1f)) goto one;
  return 0; one: return 1; }

static inline int isDiag(float x)
{ if (x < 0.0f) { if (!(x <= -0x1.6a09e6p-1f)) goto zero; }
  else if (!(0x1.6a09e6p-1f <= x)) goto zero;
  return 1; zero: return 0; }

static inline int dirL(SmallWork *w, char *d){ if (w->x244 != 0) { if (isDiag(w->x1F0.f[1])) return w->x1C0.f[1] < 0.0f; return 0; }
  return *(float *)(d + 0x48) + *(float *)((char *)w + 0x34) <= 0.0f; }
static inline int dirR(SmallWork *w, char *d){ if (w->x244 != 0) { if (isDiag(w->x1F0.f[1])) return w->x1C0.f[1] > 0.0f; return 0; }
  return *(float *)(d + 0x48) - *(float *)((char *)w + 0x34) >= 0.0f; }
static inline int canApproach(SmallWork *w)
{
    int r;
    isysGetThisSubThread();
    if (w->xB0 < 5.0f) { r = 0; if (!(w->x1A0 > 1.0f) && 0x1.ccccccp-1f <= w->xBC) r = 1; }
    else { r = 0; if (w->xB0 < 10.0f && -0.5f <= w->xBC) r = 1; }
    return r;
}

static inline int inRange(SmallWork *w)
{
    int r = 0;
    if (w->x264 <= w->x260)
        r = w->x210 <= *(float *)(((char *)w->param) + 0x14) * w->x260;
    return r;
}

/* Chooses the next AI state from the current action and what the creature senses. */
static void func_000B7C58(SmallWork *w)
{
    isysGetThisSubThread();
    switch (w->x158) {
    case 3:
        if (isClose(w))
            w->x164 = 7;
        else if (timeUp(w))
            w->x164 = 1;
        break;
    case 4:
        if (isClose(w))
            w->x164 = 7;
        else if (inRange(w))
            w->x164 = 3;
        break;
    case 1:
        if (isNear(w) || isFront(w)) {
            if (isClose(w)) {
                if (canSee(w)) {
                    if (isStraight(w->x1F0.f[1]))
                        w->x164 = 9;
                    else
                        w->x164 = 0xA;
                } else if (canApproach(w)) {
                    w->x164 = 6;
                } else {
                    w->x164 = 7;
                }
            } else if (canSee(w)) {
                if (isStraight(w->x1F0.f[1]))
                    w->x164 = 8;
                else if (*(int *)(((char *)w->param) + 0xC) != 0)
                    w->x164 = 0xA;
            } else if (*(int *)(((char *)w->param) + 0xC) != 0 && func_000B7B08(w, w->xD0)) {
                w->x164 = 0xA;
            } else if (w->x188 < w->x18C && isNear(w)) {
                if (w->x180 < w->x184 && w->x2F4 == 0)
                    w->x164 = 4;
                else if (*(int *)(((char *)w->param) + 0xC) != 0)
                    w->x164 = 0xA;
            }
        } else {
            w->x164 = 2;
        }
        break;
    case 2:
        w->x164 = 1;
        break;
    case 6:
        if (isFar(w))
            w->x164 = 1;
        else
            w->x164 = 7;
        break;
    case 7:
        if (isNear(w) || isFront(w)) {
            if (isFar(w)) {
                if (canSee(w)) {
                    if (isStraight(w->x1F0.f[1]))
                        w->x164 = 8;
                    else if (*(int *)(((char *)w->param) + 0xC) != 0)
                        w->x164 = 0xA;
                } else
                    w->x164 = 1;
            } else if (canSee(w)) {
                if (isStraight(w->x1F0.f[1]))
                    w->x164 = 9;
                else if (*(int *)(((char *)w->param) + 0xC) != 0)
                    w->x164 = 0xA;
            } else if (canApproach(w)) {
                w->x164 = 6;
            }
        } else {
            w->x164 = 6;
        }
        break;
    case 8:
        w->x164 = 1;
        break;
    case 9:
        w->x164 = 1;
        break;
    case 10:
        w->x164 = 0xC;
        break;
    case 12: {
        char *d = w->xD0;
        if (dirL(w, d) && w->x174 == 0x14) { w->x164 = 0xD; break; }
        if (dirR(w, d) && w->x174 == 0x13) w->x164 = 0xB;
        else if (w->x188 < w->x18C) w->x164 = 0xB;
        break;
    }
    case 11:
        w->x164 = 1;
        break;
    case 13:
        w->x164 = 0xC;
        break;
    case 14:
        if (timeUp(w))
            w->x164 = 0xF;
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
static float func_000B8850(SmallWork *w)
{
    char *param;
    float t;

    t = AI_GetTimeOfCurrMotion(GetCharacterClass(isysGetThisSubThread()), *(float *)((char *)(*(char **)((char *)w + 0x64)) + 0x68));
    if (t <= 0.0f) {
        *(float *)((char *)w + 0x2B0) = 0.0f;
        *(float *)((char *)w + 0x2B4) = 0.0f;
        *(float *)((char *)w + 0x2C0) = 0.0f;
        *(float *)((char *)w + 0x2C4) = 0.0f;
        *(float *)((char *)w + 0x2BC) = 0.0f;
        return t;
    }
    if ((unsigned)(*(int *)((char *)w + 0x178) - 0x1E) < 2) {
        float v0, v1, lo, hi, dist;

        param = *(char **)((char *)w + 0x64);
        *(float *)((char *)w + 0x2BC) = t;
        v0 = *(float *)((char *)w + 0x210);
        v1 = v0 * *(float *)((char *)param + 0x74);
        lo = v1 * t;
        hi = (v0 + v1) * 0.5f * t;
        dist = lo + (hi - lo) * *(float *)((char *)param + 0x70);
        calcAccelPair(&*(float *)((char *)w + 0x2B0), &*(float *)((char *)w + 0x2B4), v0, v1, dist, t);
        *(float *)((char *)w + 0x2C0) = 0.0f;
        *(float *)((char *)w + 0x2C4) = 0.0f;
    } else {
        float v0, v1, part, lo, hi, dist, end;

        param = *(char **)((char *)w + 0x64);
        v0 = *(float *)((char *)w + 0x210);
        *(float *)((char *)w + 0x2BC) = t * *(float *)((char *)param + 0x78);
        *(float *)((char *)w + 0x2CC) = t * (1.0f - *(float *)((char *)param + 0x84));
        v1 = v0 * *(float *)((char *)param + 0x80);
        part = t * *(float *)((char *)param + 0x78);
        lo = v1 * part;
        hi = (v0 + v1) * 0.5f * part;
        dist = lo + (hi - lo) * *(float *)((char *)param + 0x7C);
        calcAccelPair(&*(float *)((char *)w + 0x2B0), &*(float *)((char *)w + 0x2B4), v0, v1, dist, part);

        param = *(char **)((char *)w + 0x64);
        v1 = *(float *)((char *)param + 0x90) + *(float *)((char *)w + 0x210) * *(float *)((char *)param + 0x8C);
        part = t * *(float *)((char *)param + 0x84);
        end = *(float *)((char *)w + 0x218);
        lo = end * part;
        hi = (v1 * 3.0f - end) * 0.5f * part;
        dist = lo + (hi - lo) * *(float *)((char *)param + 0x88);
        if (*(int *)((char *)w + 0x178) == 0x1C)
            calcAccelPair(&*(float *)((char *)w + 0x2C0), &*(float *)((char *)w + 0x2C4), end, v1, dist, part);
        else
            calcAccelPair(&*(float *)((char *)w + 0x2C0), &*(float *)((char *)w + 0x2C4), end, -v1, -dist, part);
    }
    *(float *)((char *)w + 0x2B8) = *(float *)((char *)w + 0x210);
    *(float *)((char *)w + 0x2C8) = *(float *)((char *)w + 0x218);
    return t;
}

static inline void calcAccel(SmallWork *w, float v0, float v1, float dist, float t)
{
    float b = AI_GetAccelB(v0, v1, dist, t);

    w->x2A8 = b;
    w->x2A4 = AI_GetAccelA(v0, v1, t, b);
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

static inline int isLeft(SmallWork *w, int side, char *p)
{
    if (side != 0) {
        if (isDiagonal(w->x1F0.f[1])) {
            return w->x1C0.f[1] < 0.0f;
        }
        return 0;
    }
    return *(float *)(p + 0x48) + *(float *)((char *)w + 0x34) <= 0.0f;
}

static inline int isRight(SmallWork *w, int side, char *p)
{
    if (side != 0) {
        if (isDiagonal(w->x1F0.f[1])) {
            return w->x1C0.f[1] > 0.0f;
        }
        return 0;
    }
    return *(float *)(p + 0x48) - *(float *)((char *)w + 0x34) >= 0.0f;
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

static inline int isBehind(SmallWork *w)
{
    return w->x120 < -0.9848077f;
}

/* Starts the action x15C when it changes: clears the timers, then sets the duration, turn angle, direction and
   acceleration of the new action. */
static void func_000B8AF8(SmallWork *w, int unused)
{
    int thread;
    ObjLayout *layout;
    int mode;
    int kind;
    float t;
    float r;
    float y;
    int back;

    thread = isysGetThisSubThread();
    layout = GetLayoutClass(thread);
    mode = w->x15C;
    if (w->x158 == mode) {
        return;
    }
    *(int *)&w->x18C = 0;
    *(int *)&w->x190 = 0;
    *(int *)&w->x194 = 0;
    *(int *)&w->x234 = 0;
    *(int *)&w->x238 = 0;
    *(int *)&w->x19C = 0;
    *(int *)((char *)w + 0x198) = 0;
    *(s128 *)((char *)w + 0x200) = ZeroVector;
    kind = w->x16C;
    w->x178 = kind;
    switch (mode) {
    case 3:
        w->x240 = 0;
        w->x180 = *(float *)(((char *)w->param) + 0xB0) + *(float *)(((char *)w->param) + 0xB4) * iosGetRandom();
        w->x188 = *(float *)(((char *)w->param) + 0xA4) + *(float *)(((char *)w->param) + 0xA8) + *(float *)(((char *)w->param) + 0xAC) * iosGetRandom();
        w->x2E8 = AI_GetAccelA_at0(w->x210, 0.0f, *(float *)(((char *)w->param) + 0xA4));
        w->x2EC = AI_GetAccelB_at0(w->x210, 0.0f, *(float *)(((char *)w->param) + 0xA4));
        w->x2F0 = w->x210;
        break;
    case 4:
        w->x188 = 0.0f;
        __asm__ volatile("");
        w->x240 = 0;
        break;
    case 1:
        w->x240 = 0;
        w->x174 = 0x10;
        w->x188 = *(float *)(((char *)w->param) + 0x4C) * iosGetRandom();
        func_000B8728(w);
        back = isNear(w) ? 0 : isBehind(w);
        if (back)
            w->x188 = w->x188 / (w->x114 * 0.099999998f);
        break;
    case 2:
        w->x240 = 0;
        w->x174 = 0x10;
        *(int *)&w->x23C = 0;
        w->x188 = func_000B8850(w);
        break;
    case 6:
        w->x240 = 0;
        w->x174 = 0x10;
        *(int *)&w->x23C = 0;
        w->x188 = func_000B8850(w);
        break;
    case 7:
        w->x240 = 0;
        w->x174 = 0x10;
        func_000B8728(w);
        break;
    case 8:
    case 9:
        w->x240 = 1;
        w->x174 = 0x10;
        *(int *)&w->x23C = 0;
        w->x188 = func_000B8850(w);
        break;
    case 10: {
        float v;

        w->x240 = 0;
        *(int *)&w->x23C = 0;
        y = w->x24C;
        __asm__("");
        y -= *(float *)((char *)layout->worldPos + 4);
        if (y < *(float *)((char *)w + 0x60)) {
            w->x2A0 = *(float *)(((char *)w->param) + 0x58) * 0.017453293f;
        } else {
            w->x2A0 = (*(float *)(((char *)w->param) + 0x58) + (*(float *)(((char *)w->param) + 0x54) - *(float *)(((char *)w->param) + 0x58)) * iosGetRandom()) * 0.017453293f;
        }
        {
            char *p = w->xD0;
            int side = w->x244;

            if (isLeft(w, side, p))
                w->x174 = 0x13;
            else if (isRight(w, side, p))
                w->x174 = 0x14;
            else if (iosGetRandom() < 0.5f)
                w->x174 = 0x13;
            else
                w->x174 = 0x14;
        }
        if (w->x16C == 0x1C)
            w->x170 = 0x11;
        else
            w->x170 = 0x12;
        *(s128 *)((char *)w + 0x270) = w->x130.q;
        if (w->x174 == 0x13) {
            if (w->x170 == 0x11)
                r = w->x2A0;
            else
                r = -w->x2A0;
        } else {
            if (w->x170 == 0x11)
                r = -w->x2A0;
            else
                r = w->x2A0;
        }
        v = 0.0f;
        w->x188 = func_000B8850(w) - 0.3f;
        w->x2AC = w->x26C;
        w->x2A8 = AI_GetAccelB(v, v, r, w->x188);
        w->x2A4 = AI_GetAccelA(v, v, w->x188, w->x2A8);
        break;
    }
    case 12:
        w->x240 = 0;
        w->x188 = *(float *)(((char *)w->param) + 0x64) + (*(float *)(((char *)w->param) + 0x60) - *(float *)(((char *)w->param) + 0x64)) * iosGetRandom();
        func_000B8728(w);
        break;
    case 11: {
        float v;

        w->x240 = 0;
        *(int *)&w->x23C = 0;
        if (kind == 0x1C)
            w->x170 = 0x11;
        else
            w->x170 = 0x12;
        v = 0.0f;
        func_000B8850(w);
        t = func_000B8850(w);
        w->x188 = t - 0.3f;
        w->x2AC = w->x26C;
        calcAccel(w, v, v, -w->x26C, t);
        break;
    }
    case 13:
        w->x240 = 1;
        w->x188 = 1.0f;
        *(int *)&w->x23C = 0;
        if (kind == 0x1E)
            w->x170 = 0x11;
        else
            w->x170 = 0x12;
        if (w->x174 == 0x13)
            w->x174 = 0x14;
        else
            w->x174 = 0x13;
        func_000B8850(w);
        break;
    case 14:
        w->x188 = AI_GetTimeOfCurrMotion(GetCharacterClass(thread), 1.0f);
        quatRotate(&w->x220, &w->x210, layout->worldQuat);
        break;
    case 15:
        w->x2EC = 0.0f;
        break;
    default:
        w->x188 = 0.0f;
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

static inline void move(SmallWork *o, float speed)
{
    float t = o->x18C;
    float *vel = &o->x26C;

    if (t <= o->x188)
        *vel = o->x2AC + o->x2A4 * 0.16666666f * t * t * t +
               o->x2A8 * 0.5f * t * t;
    else
        AI_UpdateVelocity(vel, speed, *(float *)(((char *)o->param) + 0x5C));
}

/* Forward velocity for actions 0x13 and 0x14, signed by the direction b (0x11 or 0x12). */
static void func_000B93F0(SmallWork *o, int a, int b)
{
    float speed = o->x2A0;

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
    float k = *(float *)((char *)t + 0x2C);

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

    if (0.0f < *(float *)((char *)o + 0x230) - p[0]) {
        *(int *)(o + 0x268) = 0x26;
        u = T;
        t = u;
        a = turn(t, a + *(float *)((char *)u + 0x38) * *(float *)((char *)u + 0x24), b);
        y = p[0] * *(float *)((char *)t + 0x30) + *(float *)((char *)o + 0x2FC);
        w = *(float *)((char *)t + 0x38) * *(float *)((char *)o + 0x300);
        RUN(a + y, *(float *)((char *)t + 0x20));
    } else if (*(float *)((char *)o + 0x230) - p[0] < 0.0f) {
        *(int *)(o + 0x268) = 0x27;
        u = T;
        t = u;
        a = turn(t, a - *(float *)((char *)u + 0x38) * *(float *)((char *)u + 0x28), b);
        y = p[0] * *(float *)((char *)t + 0x30) + *(float *)((char *)o + 0x2FC);
        w = *(float *)((char *)t + 0x38);
        RUN(a + y, *(float *)((char *)t + 0x20));
    } else if (*(float *)((char *)o + 0x23C) != 0.0f) {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        t = u;
        a = turn(t, a, b);
        y = p[0] * *(float *)((char *)t + 0x30) + *(float *)((char *)o + 0x2FC);
        *(float *)((char *)o + 0x234) = 0.0f;
        w = *(float *)((char *)o + 0x234);
        RUN(a + y, *(float *)((char *)t + 0x20));
    } else {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        y = a + p[0] * *(float *)((char *)u + 0x30);
        *(float *)((char *)o + 0x234) = 0.0f;
        w = 0.0f;
        RUN(y + *(float *)((char *)o + 0x2FC), *(float *)((char *)u + 0x20));
    }
    v = (float *)(o + 0x234);
    v2 = (float *)(o + 0x238);
    *(float *)((char *)o + 0x230) = *(float *)((char *)o + 0x230) * *(float *)((char *)o + 0x2F8);
    AI_UpdateVelocity(v, w, *(float *)((char *)u + 0x34));
    AI_UpdateVelocity(p, *(float *)((char *)o + 0x230), *v);
    u = T;
    AI_UpdateVelocity(v2, *(float *)((char *)u + 0x40), *(float *)((char *)u + 0x3C));
    AI_UpdateVelocity(p + 2, 0.0f, *v2);
}

/* Speed update that follows quadratic curves of the time in the current state. */
static void func_000B9798(SmallWork *o)
{
    float *v = &o->x238;
    int th = isysGetThisSubThread();
    float t;
    float s;
    float d;

    s = *(float *)((char *)(((char *)o->param)) + 0x68);
    *(float *)((char *)o + 0x260) = s;
    AI_UpdateVelocity(&o->x264, s, *(float *)((char *)(((char *)o->param)) + 0x6C));
    if ((unsigned int)(o->x178 - 0x1E) < 2) {
        t = *(float *)((char *)o + 0x18C);
        *(float *)((char *)o + 0x210) = *(float *)((char *)o + 0x2B8) + *(float *)((char *)o + 0x2B0) * 0.5f * t * t + *(float *)((char *)o + 0x2B4) * t;
        AI_UpdateVelocity(v, *(float *)((char *)(((char *)o->param)) + 0x40), *(float *)((char *)(((char *)o->param)) + 0x3C));
        AI_UpdateVelocity(&o->x218, 0.0f, *v);
        return;
    }
    t = *(float *)((char *)o + 0x18C);
    if (t <= *(float *)((char *)o + 0x2BC))
        *(float *)((char *)o + 0x210) = *(float *)((char *)o + 0x2B8) + *(float *)((char *)o + 0x2B0) * 0.5f * t * t + *(float *)((char *)o + 0x2B4) * t;
    else
        AI_UpdateVelocity(&o->x210, 0.0f, 0.1f);
    t = *(float *)((char *)o + 0x18C);
    if (*(float *)((char *)o + 0x2CC) <= t) {
        d = t - *(float *)((char *)o + 0x2CC);
        *(float *)((char *)o + 0x218) = *(float *)((char *)o + 0x2C8) + *(float *)((char *)o + 0x2C0) * 0.5f * d * d + *(float *)((char *)o + 0x2C4) * d;
    }
    if (o->xC != 0)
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
    hi = v * (*(AIParam **)((char *)o + 0x64))->x50;
    lo = (1.0f - v) * (*(AIParam **)((char *)o + 0x64))->x50;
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
    func_000B91C0(o, (*(AIParam **)((char *)o + 0x64))->x44, 1.0f);
    AI_GetRandomVelocity(&o->x260, (char *)o + 0x198, (char *)o + 0x19C, (*(AIParam **)((char *)o + 0x64))->x18, (*(AIParam **)((char *)o + 0x64))->x1C, 1.0f, (*(AIParam **)((char *)o + 0x64))->x48);
    func_000B9548(o, o->x260, &o->x210, *(float *)((char *)o + 0x23C));
}

static inline int isWithin(SmallWork *o)
{
    return o->x114 <= *(float *)((char *)o + 0x30) * 0.8f;
}

/* Picks the turn action for a threat that is far or behind. */
static int func_000B9C98(SmallWork *o)
{
    int behind;
    int dir;
    int back;
    float rnd;

    behind = isWithin(o) ? 0 : o->x120 < -0.98480771f;
    if (behind) {
        dir = 0.0f <= o->xE8 ? 0x11 : 0x12;
        back = o->x120 < -0.2f;
        if (back) {
            return dir == 0x11 ? 0x1E : 0x1F;
        }
    } else if (!isWithin(o)) {
        dir = 0.0f <= o->xE8 ? 0x11 : 0x12;
    } else {
        rnd = iosGetRandom();
        dir = o->x170;
        if (o->x190 < o->x194) {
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
static int func_000B9E08(SmallWork *o)
{
    int near;
    int wide;
    int dir;

    isysGetThisSubThread();
    near = o->x114 <= *(float *)((char *)o + 0x30) * 0.8f;
    if (near) {
        if (o->xB0 < 8.0f) {
            dir = o->x88 >= 0.0f ? 0x16 : 0x15;
        } else {
            dir = o->x88 >= 0.0f ? 0x16 : 0x15;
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
        wide = 0.70710665f <= o->x120;
        if (!wide) {
            return func_000B9C98(o);
        }
    }
    return 0x1A;
}

/* Picks one of the turn actions 0x1C-0x1F and its motion from the threat direction. */
static void func_000B9F18(SmallWork *o)
{
    int r;
    int k;
    float f = o->x1F0.f[1];
    float d;

    if (f < 0.0f ? f < -0.7071067f : 0.7071067f < f) {
        r = 0;
    } else {
        d = vu0_dot3(o->x1F0.f, o->x130.f);
        if (d < 0.0f ? d < -0.7071067f : 0.7071067f < d)
            r = 1;
        else
            r = 0;
    }
    f = o->x1C0.f[2];
    if (r)
        k = 0.0f <= f ? 0x1F : 0x1E;
    else
        k = 0.0f <= f ? 0x1D : 0x1C;
    o->x16C = k;
    if (k == 0x1C)
        o->x170 = 0x15;
    else if (k == 0x1D)
        o->x170 = 0x16;
    else if (k == 0x1E)
        o->x170 = 0x17;
    else if (k == 0x1F)
        o->x170 = 0x18;
    func_000B9798(o);
    AI_UpdateVelocity(&o->x26C, 0.0f, *(float *)(((char *)o->param) + 0x5C));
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
        vu0_clear(&o->x220);
        SetCharacterObjCollisionProcFlag(thread, 0);
    }
}

/* Reads the parent flag, the control mode and the target creature into the work area. */
static void func_000BA290(SmallWork *w)
{
    register char *a0 __asm__("$4");
    int th = isysGetThisSubThread();
    ObjLayout *tl = GetLayoutClass(*(int *)((char *)w + 0x40));
    ObjLayout *lc = GetLayoutClass(th);
    char *cc = GetCharacterClass(th);
    char *ndir;
    char *conj;
    char *dirq;
    int mode;
    int c;
    float len;
    register int b __asm__("$3");

    if (AI_PlayerParentFlag(th, *(int *)((char *)w + 0x40)) != 0) {
        char *d = ((char *)w->param);
        w->x2F4 = 1;
        w->x2FC = *(float *)(d + 0xB8);
        w->x2F8 = *(float *)(d + 0xBC);
        w->x300 = *(float *)(d + 0xC0);
    } else {
        w->x2F4 = 0;
        w->x2FC = 0.0f;
        w->x2F8 = 1.0f;
        w->x300 = 1.0f;
    }
    mode = ((ObjCharacter *)GetCharacterClass(isysGetThisSubThread()))->controlMode;
    if (mode == ControlMode_NAMAZU_DEFAULT)
        c = 0x21;
    else if (mode == ControlMode_NAMAZU_MOVE)
        c = 0x22;
    else if (mode == ControlMode_NAMAZU_TURN)
        c = 0x23;
    else
        c = (mode == ControlMode_NAMAZU_DEATH) ? 0x25 : 0x21;
    w->x150 = c;
    quatRotateVector(&w->x130, (float *)(char *)lc->worldQuat, (Vec4 *)XUnitVector);
    w->x140.q = w->x130.q;
    ndir = (char *)&w->x140;
    __asm__ __volatile__("" : : : "memory");
    *(int *)((char *)w + 0x144) = 0;
    vu0_unit3(ndir);
    conj = w->x1B0;
    vu0_quatConj(conj, (char *)lc->worldQuat);
    dirq = (char *)&w->x130;
    AI_GetSmallAnimalAIParam(w->x70, (char *)tl->worldPos, (char *)lc->worldPos, conj, dirq, ndir);
    AI_GetSmallAnimalAIParam(w->xD0, w->x14 + 0xC, (char *)lc->worldPos, conj, dirq, ndir);
    len = vu0_length3b(tl->vel);
    w->x1A0 = len;
    __asm__ __volatile__("" : : : "memory");
    /* The call argument and the 0x362 byte are pinned to $a0 and $v1, as in the Original. */
    a0 = w;
    __asm__ __volatile__("" : "+r"(a0) : : "memory");
    w->x244 = *(int *)(cc + 0xFF0);
    b = *(signed char *)(cc + 0x362);
    __asm__("" : "+r"(b));
    w->x248 = b;
    if (b != 0) {
        w->x24C = *(float *)(cc + 0x10C8);
    }
    func_000B78C8(a0);
}

static inline void vsub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

/* Moves and turns the model for this frame. */
static void func_000BA520(SmallWork *w)
{
    int th = isysGetThisSubThread();
    float r = w->x264;
    float k;
    float h;
    float lim;
    float dy;
    float dsq;
    int th2;
    register char *lc asm("$18");
    ObjLayout *lay0;
    ObjLayout *lay;
    ObjLayout *lay3;
    char *pos;
    Vec4 v;
    Vec4 t;
    Vec4 d;
    Vec4 e;

    if (r < 0.1f)
        r = 0.1f;
    SCRSetCharaMotionPlaySpeedRatioDirect(th, r);
    func_000B76A8(w, w->x23C, w->x26C);
    k = *(float *)((char *)w + 0x60);
    lc = GetLayoutClass(th);
    AI_GetMotionBasicVelocity(w->x200, GetCharacterClass(th) + 0x9E0, w->x264);
    if ((unsigned int)(w->x15C - 0xE) < 2) {
        quatRotateVector(&v, ((ObjLayout *)lc)->worldQuat, (Vec4 *)(w->x200));
        vu0_add3(&v, (char *)&w->x220, &v);
    } else {
        vu0_add3(&v, (char *)&w->x210, w->x200);
        quatRotateVector(&v, ((ObjLayout *)lc)->worldQuat, &v);
        *(s128 *)((char *)w + 0x220) = v.q;
    }
    if (w->x2F4 != 0)
        k *= 0.5f;
    vu0_scale3(&v, &v, k);
    lay0 = GetLayoutClass(th);
    vu0_scale3(&t, &v, gcGlobalVar.dt);
    vu0_add3((char *)lay0->worldPos, (char *)lay0->worldPos, &t);

    th2 = isysGetThisSubThread();
    lay = GetLayoutClass(th2);
    h = w->x24C - w->x1A4 + *(float *)(((char *)w->param) + 8);
    if (h < ((float *)(char *)lay->worldPos)[1]) {
        char *cc = GetCharacterClass(th2);
        register int f asm("$3");
        ((float *)(char *)lay->worldPos)[1] = h;
        __asm__ __volatile__("" : : : "memory");
        f = *(int *)(cc + 0xFF0);
        if (f != 0) {
            vu0_sub4(&d, cc + 0x1000, (char *)lay->worldPos);
            *(int *)&d.f[1] = 0;
            vu0_normalize3(&d, &d);
            if (vu0_dot3(&d, &w->x140) > 0.0f)
                v.q = ZeroVector;
        }
    }

    lay3 = GetLayoutClass(isysGetThisSubThread());
    pos = (char *)lay3->worldPos;
    dsq = vu0_distSq(pos, w->x14 + 0xC);
    dy = ((float *)pos)[1] - *(float *)((char *)w + 0x24);
    if (*(float *)((char *)w + 0x30) * *(float *)((char *)w + 0x30) < dsq) {
        vu0_sub3(&e, pos, w->x14 + 0xC);
        vu0_normalize3(&e, &e);
        vu0_scale4(&e, &e, *(float *)((char *)w + 0x30));
        vu0_add3((char *)lay3->worldPos, w->x14 + 0xC, &e);
    }
    lim = *(float *)((char *)w + 0x34);
    if (((dy < 0.0f) ? -dy : dy) > lim) {
        float *p = (float *)(char *)lay3->worldPos;
        float b = *(float *)((char *)w + 0x24);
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

static inline int isSide(SmallWork *w)
{
    float x = w->x1F0.f[1];
    float d;
    if (x < 0.0f ? x < -0x1.6a09e2p-1f : 0x1.6a09e2p-1f < x)
        return 0;
    d = vu0_dot3(&w->x1F0, &w->x130);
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

static inline int sideDir(SmallWork *w)
{
    if (isSide(w))
    {
        if (!(0.0f <= w->x1C0.f[2])) return 0x1E;
        return 0x1F;
    }
    return 0.0f <= w->x1C0.f[2] ? 0x1D : 0x1C;
}

static inline int pickDir(SmallWork *w)
{
    isysGetThisSubThread();
    return func_000B9E08(w);
}

/* Runs the current action and picks its script control. The empty asm clobbering $2 makes v0 dead before the calls
   whose result is stored at 0x16C, so the compare's delay slot holds a plain bne. The barriers in cases 2 and 11 keep
   the 0.0f argument separate and order the argument setup; the memory barrier in case 7 keeps the 2.0f load late. */
static void func_000BA980(SmallWork *w)
{
    int t = isysGetThisSubThread();
    int s;
    int r;
    float rnd;
    float v;

    switch (w->x15C) {
    case 3:
        func_000B9948(w);
        s = w->x164;
        if (s == 1)
            w->x16C = 0x1A;
        else if (s == 7)
            w->x16C = 0x1A;
        break;
    case 4:
        func_000B9A38(w);
        s = w->x164;
        if (s == 1)
            w->x16C = 0x1A;
        else if (s == 7)
            w->x16C = 0x1A;
        else if (s == 3)
            w->x16C = 0x1B;
        break;
    case 1:
        func_000B9B00(w);
        s = w->x164;
        if (s == 2)
            { __asm__("" ::: "$2"); w->x16C = func_000B9C98(w); }
        else if (s == 4)
            w->x16C = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); w->x16C = func_000B9E08(w); }
        else if (s == 7)
            w->x16C = 0x1A;
        else if (s == 8)
            w->x16C = sideDir(w);
        else if (s == 9)
            w->x16C = sideDir(w);
        else if (s == 10)
            w->x16C = 0x1C;
        else
            w->x16C = 0x1A;
        break;
    case 2:
        func_000B9798(w);
        { char *nv; char *d = ((char *)w->param); float z = 0.0f; __asm__("" : "+f"(z), "+r"(d));
          nv = (char *)&w->x26C; __asm__("" : "+r"(nv), "+r"(d)); AI_UpdateVelocity(nv, z, *(float *)(d + 0x5C)); }
        s = w->x164;
        if (s == 1)
            w->x16C = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); w->x16C = func_000B9E08(w); }
        else if (s == 7)
            w->x16C = 0x1A;
        else if (s == 8)
            w->x16C = sideDir(w);
        break;
    case 6:
        r = pickDir(w);
        w->x16C = r;
        if (r == 0x1C)
            w->x170 = 0x15;
        else if (r == 0x1D)
            w->x170 = 0x16;
        else if (r == 0x1E)
            w->x170 = 0x17;
        else if (r == 0x1F)
            w->x170 = 0x18;
        func_000B9798(w);
        AI_UpdateVelocity(&w->x26C, 0.0f, *(float *)(((char *)w->param) + 0x5C));
        s = w->x164;
        if (s == 1)
            w->x16C = 0x1A;
        else if (s == 7)
            w->x16C = 0x1A;
        break;
    case 7:
        if (w->x2F4 != 0) {
            rnd = iosGetRandom();
            isysGetThisSubThread();
            if (w->x190 < w->x194) {
                if (rnd < 0.5f) w->x170 = 0x11; else if (rnd < 1.0f) w->x170 = 0x12; else w->x170 = 0x10;
                __asm__("" ::: "memory");
                *(int *)&w->x194 = 0;
                w->x190 = 2.0f;
            }
        } else {
            if (0.0f <= w->x88) w->x170 = 0x12; else w->x170 = 0x11;
        }
        func_000B91C0(w, *(float *)(((char *)w->param) + 0x44), 1.0f);
        v = *(float *)(((char *)w->param) + 0x1C);
        w->x260 = v;
        func_000B9548(w, v, &w->x210, w->x23C);
        s = w->x164;
        if (s == 1)
            w->x16C = 0x1A;
        else if (s == 6)
            { __asm__("" ::: "$2"); w->x16C = func_000B9E08(w); }
        else if (s == 8)
            w->x16C = sideDir(w);
        else if (s == 9)
            w->x16C = sideDir(w);
        else if (s == 10)
            w->x16C = 0x1C;
        break;
    case 8:
        func_000B9F18(w);
        if (w->x164 == 1)
            w->x16C = 0x1A;
        break;
    case 9:
        func_000B9F18(w);
        if (w->x164 == 1)
            w->x16C = 0x1A;
        break;
    case 10:
        func_000B9798(w);
        func_000B93F0(w, w->x174, w->x170);
        if (w->x164 == 12)
            w->x16C = 0x1A;
        break;
    case 12: {
        char *d = ((char *)w->param);
        AI_GetRandomVelocity(&w->x260, w->x198, &w->x19C,
                             *(float *)(d + 0x18), *(float *)(d + 0x1C), 1.0f, *(float *)(d + 0x48));
        func_000B9548(w, w->x260, &w->x210, w->x23C);
        s = w->x164;
        if (s == 11)
            w->x16C = 0x1C;
        else if (s == 13)
            w->x16C = 0x1E;
        break;
    }
    case 11: {
        float tt;
        float *p;
        func_000B9798(w);
        tt = w->x18C;
        p = &w->x26C;
        if (tt <= w->x188)
            *p = w->x2AC + w->x2A4 * 0x1.555554p-3f * tt * tt * tt + w->x2A8 * 0.5f * tt * tt;
        else
            { char *d = ((char *)w->param); float z = 0.0f; __asm__("" : "+f"(z)); AI_UpdateVelocity(p, z, *(float *)(d + 0x5C)); }
        if (w->x164 == 1)
            w->x16C = 0x1A;
        break;
    }
    case 13:
        func_000B9798(w);
        if (w->x164 == 12)
            w->x16C = 0x1A;
        break;
    case 14:
        func_000BA098(w);
        w->x16C = 0x20;
        break;
    case 15:
        func_000BA170(w);
        w->x16C = 0x20;
        break;
    }

    switch (w->x16C) {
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
    mode = ((ObjCharacter *)GetCharacterClass(isysGetThisSubThread()))->controlMode;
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
        *(s128 *)(o + 0x20) = *(s128 *)((ObjLayout *)lay)->worldPos;
        *(float *)(o + 0x30) = 10.0f;
        *(float *)(o + 0x34) = 3.0f;
    }
    v = dldData(*(unsigned int **)(GetScriptClass(isysGetThisSubThread()) + 0x48));
    if (v)
        *(float *)(o + 0x18) = *(float *)(v + 4);
    isysJumpSubThread(func_000BB520, (int)o);
}
