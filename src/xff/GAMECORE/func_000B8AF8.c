/* func_000B8AF8: Parked attempt, 172 diffs, full length (433 words, 0xB8AF8-0xB91BC: an alternate entry inside func_000B8AC0 whose end spimdisasm split off as func_000B9188). Picks the AI move state on a mode change (switch on x15C, jump table RO_00180130); calls the static helpers func_000B8728 and func_000B8850, which are section-relative in the Original. Mode 2 and 6 share mode 8/9's tail, mode 12's body precedes mode 11's, and the empty asm in mode 4 keeps gcc from merging it with the default. The scorer's Original length for this entry is a heuristic (it stops at the first jump-table jr); check sizes against 433 words. Remaining: w/thread/layout pins, the prologue x16C load hoisted above the zero stores, isLeft/isRight materialization in mode 10. */
#ifdef NONMATCHING
#include "common.h"

extern int isysGetThisSubThread(void);
extern char *GetLayoutClass(int);
extern void *GetCharacterClass(int);
extern float iosGetRandom(void);
extern float AI_GetTimeOfCurrMotion(void *, float);
extern float AI_GetAccelA(float, float, float, float);
extern float AI_GetAccelB(float, float, float, float);
extern float AI_GetAccelA_at0(float, float, float);
extern float AI_GetAccelB_at0(float, float, float);
extern s128 ZeroVector;
extern void func_000B8728(char *);
extern float func_000B8850(char *);

#define F(o) (*(float *)(w + (o)))
#define W(o) (*(int *)(w + (o)))
#define Q(o) (*(s128 *)(w + (o)))
#define P(o) (*(float *)(*(char **)(w + 0x64) + (o)))

static inline void calcAccel(float *pa, float *pb, float v0, float v1, float dist, float t)
{
    float b = AI_GetAccelB(v0, v1, dist, t);
    *pb = b;
    *pa = AI_GetAccelA(v0, v1, t, b);
}

static inline int isDiagonal(float v)
{
    if (v < 0.0f) {
        return v <= -0.70710677f;
    }
    return v >= 0.70710677f;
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
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(vec), "r"(quat) : "memory");
}

void func_000B8AF8(char *w_in)
{
    register char *w asm("$16") = w_in;
    register int thread asm("$17");
    register char *layout asm("$18");
    int mode;
    int kind;
    float t;
    float r;

    thread = isysGetThisSubThread();
    layout = GetLayoutClass(thread);
    mode = W(0x15C);
    if (W(0x158) == mode) {
        return;
    }
    W(0x18C) = 0;
    W(0x190) = 0;
    W(0x194) = 0;
    W(0x234) = 0;
    W(0x238) = 0;
    W(0x19C) = 0;
    W(0x198) = 0;
    kind = W(0x16C);
    W(0x178) = kind;
    Q(0x200) = ZeroVector;
    switch (mode) {
    case 3:
        W(0x240) = 0;
        F(0x180) = P(0xB0) + P(0xB4) * iosGetRandom();
        F(0x188) = P(0xA4) + P(0xA8) + P(0xAC) * iosGetRandom();
        F(0x2E8) = AI_GetAccelA_at0(F(0x210), 0.0f, P(0xA4));
        F(0x2EC) = AI_GetAccelB_at0(F(0x210), 0.0f, P(0xA4));
        F(0x2F0) = F(0x210);
        break;
    case 4:
        F(0x188) = 0.0f;
        __asm__ volatile("");
        W(0x240) = 0;
        break;
    case 1:
        W(0x240) = 0;
        W(0x174) = 0x10;
        F(0x188) = P(0x4C) * iosGetRandom();
        func_000B8728(w);
        {
            int near;
            int back;
            near = F(0x114) <= F(0x30) * 0.79999996f;
            back = 0;
            if (!near) {
                back = F(0x120) < -0.9848077f;
            }
            if (back) {
                F(0x188) = F(0x188) / (F(0x114) * 0.099999998f);
            }
        }
        break;
    case 2:
        W(0x240) = 0;
        W(0x174) = 0x10;
        W(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 6:
        W(0x240) = 0;
        W(0x174) = 0x10;
        W(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 7:
        W(0x240) = 0;
        W(0x174) = 0x10;
        func_000B8728(w);
        break;
    case 8:
    case 9:
        W(0x240) = 1;
        W(0x174) = 0x10;
        W(0x23C) = 0;
        F(0x188) = func_000B8850(w);
        break;
    case 10:
        W(0x240) = 0;
        W(0x23C) = 0;
        __asm__ volatile("");
        if (F(0x24C) - *(float *)(*(char **)(layout + 0x134) + 4) < F(0x60)) {
            F(0x2A0) = P(0x58) * 0.017453293f;
        } else {
            F(0x2A0) = (P(0x58) + (P(0x54) - P(0x58)) * iosGetRandom()) * 0.017453293f;
        }
        {
            int side = W(0x244);
            char *p = w + 0xD0;
            int dir = 0x13;
            if (!isLeft(w, side, p)) {
                if (isRight(w, side, p)) {
                    dir = 0x14;
                } else if (iosGetRandom() < 0.5f) {
                    dir = 0x13;
                } else {
                    dir = 0x14;
                }
            }
            W(0x174) = dir;
        }
        W(0x170) = W(0x16C) == 0x1C ? 0x11 : 0x12;
        Q(0x270) = Q(0x130);
        if (W(0x174) == 0x13) {
            r = W(0x170) == 0x11 ? F(0x2A0) : -F(0x2A0);
        } else {
            r = W(0x170) != 0x11 ? F(0x2A0) : -F(0x2A0);
        }
        t = func_000B8850(w) - 0.29999998f;
        F(0x2AC) = F(0x26C);
        F(0x188) = t;
        calcAccel(&F(0x2A4), &F(0x2A8), 0.0f, 0.0f, r, t);
        break;
    case 12:
        W(0x240) = 0;
        F(0x188) = P(0x64) + (P(0x60) - P(0x64)) * iosGetRandom();
        func_000B8728(w);
        break;
    case 11:
        W(0x240) = 0;
        W(0x23C) = 0;
        W(0x170) = kind == 0x1C ? 0x11 : 0x12;
        func_000B8850(w);
        t = func_000B8850(w);
        r = F(0x26C);
        F(0x2AC) = r;
        F(0x188) = t - 0.29999998f;
        calcAccel(&F(0x2A4), &F(0x2A8), 0.0f, 0.0f, -r, t);
        break;
    case 13:
        W(0x240) = 1;
        F(0x188) = 1.0f;
        __asm__ volatile("");
        W(0x23C) = 0;
        W(0x170) = kind == 0x1E ? 0x11 : 0x12;
        if (W(0x174) != 0x13) {
            W(0x174) = 0x13;
        } else {
            W(0x174) = 0x14;
        }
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

#endif
