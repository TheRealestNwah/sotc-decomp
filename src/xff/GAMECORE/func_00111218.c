/*
 * func_00111218 (GAMECORE, worm control group createWormCtrlWork ..
 * getBuryingWormCtrlWork): Parked attempt, NONMATCHING.
 *
 * Score (try_compilers, ee-gcc2.96): 738 differing words with
 * "-O2 -G0 -fno-strict-aliasing" (needs a config/ee_cflags.json entry),
 * 1095 with plain "-O2 -G0". Size: 1592 words compiled vs 1596 in the
 * Original (0x18F0 bytes incl. the func_00112AD0 tail spimdisasm split off).
 * Frame 0x300 and every spill slot (n, flagA, flagB, d, mat, inv, res)
 * match. Most of the 738 is position shift from the 4 missing words.
 *
 * What remains (aligned, register-insensitive diff = 15 words):
 * - clipRays loop: the Original keeps both `from` and `to` in s5/s4 and
 *   i*16 in s1 and computes (i*16+12)+base for the w stores; here `to` is
 *   rematerialised as sp+0x100 and from+i*16 / to+i*16 live across the
 *   calls (empty asm on `from` and `i` is what got this close; asm on `to`
 *   as well spills both).
 * - start: bnez + "addiu v1,sp,0x30" in the delay slot vs our bnel with the
 *   x110 base address.
 * - xEC==2 tail: mat (w->mat) set in the bne delay slot from the taken
 *   path in the Original; we fill it from the fall-through.
 * - vu0_apply(&vA0, m1B0, ...) recomputes sp+0x1B0 in the Original; we
 *   reuse quatToMatrix's pointer (one word short).
 * - 3 alignment nops after unconditional b follow from the above.
 * Lives in its own file src/xff/GAMECORE/func_00111218.c (callers in
 * func_00112B08.c and updateWormCtrlWork.c declare it extern).
 */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    int i[4];
    s128 q;
} Vec;

typedef struct {
    char pad0[0x20];
    Vec x20;
    char pad30[0xA8 - 0x30];
    int xA8;
    char padAC[0xE0 - 0xAC];
    int xE0;
    char padE4[0xF0 - 0xE4];
    int xF0;
    char padF4[0x3C3C - 0xF4];
    float x3C3C;
    int x3C40;
} PathWork;

typedef struct {
    char pad0[0x3E4];
    float x3E4;
    char pad3E8[0x5B4 - 0x3E8];
    int x5B4;
    char pad5B8[0xFF0 - 0x5B8];
    int xFF0;
    char padFF4[4];
    char xFF8[8];
    Vec x1000;
} Chr;

typedef struct {
    char pad0[0x134];
    Vec *pos;
} Obj;

typedef struct {
    char pad0[0x50];
    int x50;
    char pad54[4];
    float x58;
    float x5C;
    float x60;
    float x64;
    float x68;
    float x6C;
    char pad70[4];
    float x74;
    float x78;
    float x7C;
    char pad80[0x98 - 0x80];
    float x98;
    float x9C;
    Vec xA0;
    float xB0;
    char padB4[0xD0 - 0xB4];
    int xD0;
    char padD4[4];
    int xD8;
    int xDC;
    int xE0;
    int xE4;
    int xE8;
    int xEC;
} Ctrl;

typedef struct {
    char pad0[4];
    PathWork *pw;
    int x8;
    char padC[8];
    Chr *chr;
    Obj *obj;
    char pad1C[4];
    Vec mat[4];
    Vec inv[4];
    char padA0[0xCC - 0xA0];
    Ctrl *ctrl;
    char padD0[0x110 - 0xD0];
    Vec x110;
    char pad120[0x10];
    float x130;
    char pad134[0x140 - 0x134];
    Vec x140;
    char pad150[0x10];
    float x160;
} Work;

typedef struct { int pad; int x4; } ScriptDef;
typedef struct { char pad0[0x190]; float x190; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern float chkTime2Int;
extern ScriptDef *ScriptCtrlDef_SCRStop;
extern Vec YUnitVector;
extern Vec ZUnitVector;
extern Vec IdentityQuaternion;

extern float getRatioFromInterp(float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern int widePathCollisionDirect(void *, void *, void *, float, int, int, int);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, int, int, int, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int, int, int, void *, int);
extern int getColiGroupByUserPathWork(void *);
extern void *getRealColJudgeFunc(void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetAdjustQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void iosGetStabXZVector(void *, void *);
extern void iosRotMatrixY(void *, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void getTurnAndPitchFromDir(void *, float *, float *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern float iosGetCosf(float);
extern float adjustAngleForLimit(float, float);
extern void calcMoveQuaternion(void *, void *, void *, float);

#include "vu0.h"

static inline float vuSqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* d = direction of the quaternion's z axis */
static inline void quatDirZ(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline void quatToMatrix(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(q) : "memory");
}

static inline void storeUnit(void *d)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

static inline void matInverse(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatLerp(void *d, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline float interpTo(float cur, float tgt, float rate, float dt)
{
    float t = getRatioFromInterp(rate, dt);
    return tgt * t + cur * (1.0f - t);
}

static inline float predictStop(float p, float v, float rate)
{
    float dt = chkTime2Int + chkTime2Int;

    if (dt <= rate) {
        while (__builtin_fabsf(v) > 0.5f) {
            p += v * dt;
            v = interpTo(v, 0.0f, rate, dt);
        }
    }
    return p;
}

typedef struct {
    Vec p;          /* 0x10 */
    Vec d;          /* 0x20 */
    Vec t30;
    Vec t40;
    Vec t50;
    Vec v60;
    Vec v70;
    Vec v80;
    Vec v90;
    Vec vA0;
    Vec vB0;
    Vec c[8];       /* 0xC0 .. 0x130 */
    union { Vec v; int hit[4]; } u140;
    Vec v150;
    char buf[0x50]; /* 0x160 */
    Vec m1B0[4];
    Vec m1F0[4];
} Locals;

static inline void quatBlend(Vec *from, Vec *out, Vec *tmp, float t)
{
    union { float f; int i; } d;

    tmp->q = out->q;
    d.f = dot4(from, tmp);
    if (d.i < 0)
        vu0_scale4(tmp, tmp, -1.0f);
    quatLerp(out, from, tmp, t);
    vu0_normalize4(out);
}

static inline void clipRays(void *buf, Work *w, float *from, float *to, int *res)
{
    int i;

    __asm__("" : "+r"(from));
    for (i = 0; i < 4; i++) {
        int grp;

        __asm__("" : "+r"(i));
        from[i * 4 + 3] = 1.0f;
        to[i * 4 + 3] = 1.0f;
        grp = getColiGroupByUserPathWork(w->pw);
        *res++ = ClipCollisionDirectCallBack(buf, &from[i * 4], &to[i * 4], grp, 0, 0, 0, getRealColJudgeFunc(w->pw), 0);
    }
}

#ifdef NONMATCHING
static void func_00111218(Vec *pos, Vec *dir, int n, Work *w)
{
    Locals L;
    float turn0;
    float pitch0;
    float turn1;
    float pitch1;
    float turn2;
    float pitch2;
    Ctrl *ctrl;
    PathWork *pw;
    int flagA;
    int flagB;
    union { float f; int i; } d;
    Vec *mat;
    Vec *inv;
    int *res;
    Vec *base;

    ctrl = w->ctrl;
    flagA = 0;
    pw = w->pw;
    flagB = 0;
    if (n == 0 || pw->xA8 == 0 || ctrl->xDC == 0) {
        L.p.q = pos->q;
        base = &w->x110;
        inv = w->inv;
    } else {
        float len;
        float span;
        float d;
        float r;

        vu0_sub4(&L.t30, pos, base = &w->x110);
        len = vu0_length3(&L.t30);
        span = len / ctrl->x9C;
        vu0_normalize3(&L.t30, &L.t30);
        d = vu0_dot3(&L.t30, dir);
        L.t50.q = dir->q;
        vu0_normalize3(&L.t50, &L.t50);
        d = len * __builtin_fabsf(d);
        vu0_scale3(&L.t40, &L.t50, -d);
        L.p.q = pos->q;
        d = __builtin_fabsf(d);
        inv = w->inv;
        for (r = 0.5f; r >= 0.2f; r -= 0.1f) {
            float k = d * r;
            float t = k / ctrl->x9C;

            if (t < 1.0f || span - t < 1.0f || len - k < 1.0f)
                continue;
            vu0_scale3(&L.v60, &L.t40, r);
            vu0_add4(&L.v60, &L.v60, pos);
            vu0_apply(&L.v70, inv, &L.v60);
            if (widePathCollisionDirect(w->pw, w->obj->pos, &L.v70, w->pw->x3C3C, w->pw->x3C40, w->pw->xF0, 0) == 0) {
                L.p.q = L.v60.q;
                L.p.v.w = 1.0f;
                break;
            }
        }
    }

    vu0_sub4(&L.d, &L.p, base);
    vu0_length3(&L.d);
    vu0_normalize3(&L.d, &L.d);
    if (n != 0 && pw->xE0 == 0)
        flagA = ctrl->x50 != 0;
    if (flagA == 0) {
        if (ctrl->x58 >= ctrl->x9C) {
            int keep = 1;

            if (__builtin_fabsf(ctrl->xB0 - ctrl->x9C) > 0.2f) {
                if (ctrl->x9C < ctrl->xB0) {
                    if (predictStop(ctrl->x9C, ctrl->x98, ctrl->x68) < ctrl->xB0) {
                        keep = 0;
                        ctrl->x98 = interpTo(ctrl->x98, ctrl->x5C, ctrl->x60, gcGlobalVar.x190);
                    }
                } else if (ctrl->xB0 < ctrl->x9C) {
                    if (ctrl->xB0 < predictStop(ctrl->x9C, ctrl->x98, ctrl->x68)) {
                        keep = 0;
                        ctrl->x98 = interpTo(ctrl->x98, ctrl->x64, ctrl->x68, gcGlobalVar.x190);
                    }
                }
            }
            if (keep)
                ctrl->x98 = interpTo(ctrl->x98, 0.0f, ctrl->x68, gcGlobalVar.x190);
        } else {
            ctrl->x98 = interpTo(ctrl->x98, ctrl->x64, ctrl->x68, gcGlobalVar.x190);
        }
    } else {
        ctrl->x98 = interpTo(ctrl->x98, ctrl->x64, ctrl->x68, gcGlobalVar.x190);
        if (ctrl->x9C <= 0.2f)
            CharaCtrlSetScriptCtrlStatus(w->x8, ScriptCtrlDef_SCRStop->x4);
    }

    if (ctrl->xEC == 2) {
        if (w->chr->x5B4 != 0) {
            vu0_apply(&L.v60, inv, &L.p);
            vu0_apply(&L.v70, inv, &L.d);
            vu0_sub4(&L.c[2], &L.v60, w->obj->pos);
            vu0_normalize3(&L.c[2], &L.c[2]);
            vu0_cross(&L.c[1], &L.c[2], &YUnitVector);
            vu0_scale3(&L.c[2], &L.c[2], w->chr->x3E4);
            vu0_normalize3(&L.c[1], &L.c[1]);
            vu0_scale3(&L.c[1], &L.c[1], w->chr->x3E4 * 0.7f);
            L.c[3].q = w->obj->pos->q;
            L.c[4].q = w->obj->pos->q;
            L.c[6].q = L.v60.q;
            L.c[5].q = L.v60.q;
            vu0_add3(&L.c[3], &L.c[3], &L.c[1]);
            vu0_add3(&L.c[5], &L.c[5], &L.c[1]);
            vu0_sub3(&L.c[4], &L.c[4], &L.c[1]);
            vu0_sub3(&L.c[6], &L.c[6], &L.c[1]);
            L.c[6].v.w = 1.0f;
            L.c[3].v.w = 1.0f;
            L.c[4].v.w = 1.0f;
            L.c[5].v.w = 1.0f;
            if (ClipCollisionDirectCallBackOneObj(&L.v80, w->obj->pos, &L.v60, w->chr->x5B4, 0, 0, 0, 0) != 0
                || ClipCollisionDirectCallBackOneObj(&L.v80, &L.c[3], &L.c[5], w->chr->x5B4, 0, 0, 0, 0) != 0
                || ClipCollisionDirectCallBackOneObj(&L.v80, &L.c[4], &L.c[6], w->chr->x5B4, 0, 0, 0, 0) != 0) {
                L.c[7].q = L.v60.q;
                L.c[7].v.y = w->obj->pos->v.y;
                ctrl->xE8 = 1;
                if (ClipCollisionDirectCallBackOneObj(&L.v80, w->obj->pos, &L.c[7], w->chr->x5B4, 0, 0, 0, 0) != 0) {
                  if (ctrl->xE4 != 0) {
                    L.u140.v.q = L.v60.q;
                    L.u140.v.v.y += 15.0f;
                    L.v150.q = w->obj->pos->q;
                    L.v150.v.y += 10.0f;
                    if (w->obj->pos->v.y > 17.0f
                        || ClipCollisionDirectCallBackOneObj(&L.v80, w->obj->pos, &L.u140.v, w->chr->x5B4, 0, 0, 0, 0) != 0
                        || ClipCollisionDirectCallBackOneObj(&L.v80, w->obj->pos, &L.v150, w->chr->x5B4, 0, 0, 0, 0) != 0)
                        L.v70.v.y = -1.0f;
                    else
                        L.v70.v.y = 1.0f;
                  } else {
                    L.v70.v.y = -2.0f;
                  }
                } else {
                    L.v70.v.y = 0.0f;
                }
                vu0_normalize3(&L.v70, &L.v70);
            }
            mat = w->mat;
            vu0_apply(&L.d, mat, &L.v70);
        } else {
            mat = w->mat;
        }
    } else {
        mat = w->mat;
    }

    if (ctrl->xE0 != 0) {
        if (ctrl->xEC == 2 && w->chr->xFF0 != 0) {
            vu0_sub4(&L.v60, &w->chr->x1000, w->obj->pos);
            if (L.v60.v.y < 0.0f)
                L.v60.v.y = 0.0f;
            vu0_normalize3(&L.v60, &L.v60);
            vu0_apply(&L.v60, mat, &L.v60);
            L.v60.v.x = -L.v60.v.x;
            L.v60.v.y = -L.v60.v.y;
            GetDifferencialQuaternionWithNoRegularize(&L.v80, &L.v60, &ZUnitVector, &YUnitVector);
            vu0_normalize4(&L.v80);
            GetAdjustQuaternion(&L.v80, &L.v80, 1.0471975f);
            quatDirZ(&L.v70, &L.v80);
            if ((*GetCollisionDBAttributeAdr(w->chr->xFF8) & 0x7C000000) != 0x30000000) {
                L.d.q = L.v70.q;
            } else {
                vu0_add3(&L.d, &L.d, &L.v70);
                vu0_normalize3(&L.d, &L.d);
            }
            flagB = 1;
        } else {
            vu0_apply(&L.v90, inv, &L.p);
            vu0_sub4(&L.vA0, &L.v90, w->obj->pos);
            vu0_normalize3(&L.vA0, &L.vA0);
            L.vA0.v.w = 1.0f;
            L.vB0.q = L.vA0.q;
            L.c[0].q = w->pw->x20.q;
            L.vB0.v.y = 0.0f;
            L.c[0].v.y = 0.0f;
            vu0_normalize3(&L.vB0, &L.vB0);
            vu0_normalize3(&L.c[0], &L.c[0]);
            if (vu0_dot3(&L.vB0, &L.c[0]) > 0.5f) {
                int hit;

                vu0_cross(&L.c[2], &L.vA0, &YUnitVector);
                vu0_normalize3(&L.c[2], &L.c[2]);
                L.c[2].v.w = 0.0f;
                vu0_apply(&L.c[1], mat, &L.c[2]);
                hit = widePathCollisionDirect(w->pw, w->obj->pos, &L.v90, w->pw->x3C3C, w->pw->x3C40, 1, 1);
                if (hit == 2 || (ctrl->xEC == 2 && hit == 4)) {
                    vu0_sub4(&L.d, &L.d, &L.c[1]);
                    vu0_normalize3(&L.d, &L.d);
                } else if (hit == 3 || (ctrl->xEC == 2 && hit == 5)) {
                    vu0_add4(&L.d, &L.d, &L.c[1]);
                    vu0_normalize3(&L.d, &L.d);
                }
            }
        }
    }

    if (flagB == 0 && ctrl->x7C > 0.0f && ctrl->xD8 != 0) {
        vu0_apply(&L.v60, inv, &L.d);
        L.v80.q = w->pw->x20.q;
        L.v70.q = L.v80.q;
        if (ctrl->xEC == 1) {
            iosGetStabXZVector(&L.v70, &L.v70);
            iosGetStabXZVector(&L.v60, &L.v60);
        }
        if (vu0_dot3(&L.v60, &L.v70) <= 0.0f) {
            GetDifferencialQuaternionWithNoRegularize(&L.v90, &L.v60, &L.v70, &YUnitVector);
            vu0_normalize4(&L.v90);
            GetLimitationQuaternion(&L.v90, &L.v90, 1.5707963f);
            quatToMatrix(L.m1B0, &L.v90);
            storeUnit(&L.m1B0[3]);
            vu0_apply(&L.vA0, L.m1B0, &L.v70);
            vu0_scale3(&L.vA0, &L.vA0, ctrl->x7C);
            vu0_scale3(&L.vB0, &w->pw->x20, w->chr->x3E4);
            L.c[0].q = w->obj->pos->q;
            vu0_add4(&L.c[1], w->obj->pos, &L.vB0);
            L.c[2].q = w->obj->pos->q;
            vu0_add4(&L.c[3], w->obj->pos, &L.vB0);
            vu0_add3(&L.c[4], &L.c[0], &L.vA0);
            vu0_add3(&L.c[5], &L.c[1], &L.vA0);
            vu0_sub3(&L.c[6], &L.c[2], &L.vA0);
            vu0_sub3(&L.c[7], &L.c[3], &L.vA0);
            clipRays(L.buf, w, L.c[0].f, L.c[4].f, L.u140.hit);
            res = L.u140.hit;
            if ((res[0] != 0 || res[1] != 0) && res[2] == 0 && res[3] == 0) {
                if (ctrl->xEC == 1) {
                    float s = vuSqrt(L.v80.v.x * L.v80.v.x) + L.v80.v.z * L.v80.v.z;

                    if (L.d.v.x >= 0.0f)
                        iosRotMatrixY(L.m1F0, 1.7453292f);
                    else
                        iosRotMatrixY(L.m1F0, -1.7453292f);
                    vu0_apply(&L.v60, L.m1F0, &L.v70);
                    vu0_scale4(&L.v60, &L.v60, s);
                    L.v60.v.y = L.v80.v.y;
                    vu0_normalize3(&L.v60, &L.v60);
                    vu0_apply(&L.d, mat, &L.v60);
                } else {
                    L.d.v.x = -L.d.v.x;
                    L.d.v.y = -L.d.v.y;
                }
            }
        }
    }

    if (ctrl->xEC == 1) {
        vu0_apply(&L.v90, inv, &L.d);
        iosGetStabXZVector(&L.vA0, &w->x140);
        iosGetStabXZVector(&L.vB0, &L.v90);
        L.vB0.v.w = 1.0f;
        L.vA0.v.w = 1.0f;
        if (vu0_dot3(&L.vA0, &L.vB0) < 0.0f) {
            float lim;
            float a;

            GetQuaternionByAxisDirZY(&L.c[0], &L.vA0, &YUnitVector);
            quatToMatrix(&L.c[5], &L.c[0]);
            storeUnit(&L.u140.v);
            matInverse(&L.c[1], &L.c[1]);
            vu0_apply(&L.v150, &L.c[1], &L.vB0);
            getTurnAndPitchFromDir(&L.v150, &turn0, &pitch0);
            lim = w->x160;
            a = turn0;
            if (lim < a)
                turn0 = a = lim;
            else if (a < -lim)
                turn0 = a = -lim;
            GetQuaternionByEulerYXZ(&L.c[0], 0.0f, a, 0.0f);
            quatDirZ(&L.v150, &L.c[0]);
            vu0_apply(&L.vB0, &L.c[5], &L.v150);
            vu0_apply(&L.d, mat, &L.vB0);
        }
    }

    {
        float c;
        Vec *q;

        vu0_apply(&L.c[0], inv, &L.d);
        getTurnAndPitchFromDir(&L.c[0], &turn1, &pitch1);
        if (ctrl->x78 < pitch1)
            pitch1 = ctrl->x78;
        else if (pitch1 < ctrl->x74)
            pitch1 = ctrl->x74;
        if (ctrl->xD0 != 0 && w->chr->xFF0 != 0) {
            pitch1 = w->x160;
            if (pitch1 > 1.3962634f)
                pitch1 = 1.3962634f;
        }
        GetQuaternionByEulerYXZ(&L.c[1], pitch1, turn1, 0.0f);
        quatDirZ(&L.c[0], &L.c[1]);
        vu0_apply(&L.d, mat, &L.c[0]);
        c = iosGetCosf(0.05235988f);
        getTurnAndPitchFromDir(&L.d, &turn2, &pitch2);
        turn2 = adjustAngleForLimit(turn2, w->x160);
        pitch2 = adjustAngleForLimit(pitch2, w->x160);
        GetQuaternionByEulerYXZ(&L.c[2], pitch2, turn2, 0.0f);
        if (dot4(&IdentityQuaternion, &L.c[2]) < c) {
            calcMoveQuaternion(&L.c[3], &IdentityQuaternion, &ctrl->xA0, ctrl->x6C);
            if (!(dot4(&L.c[3], &L.c[2]) >= c))
                GetAdjustQuaternion(&L.c[2], &L.c[2], w->x160);
            else
                storeUnit(&L.c[2]);
        } else {
            storeUnit(&L.c[2]);
        }
        GetLimitationQuaternion(&ctrl->xA0, &ctrl->xA0, w->x160 + w->x160);
        {
            Vec *from = &L.c[2];
            Vec *out = &ctrl->xA0;
            Vec *tmp = &L.c[4];
            float t = w->x130;

            tmp->q = out->q;
            d.f = dot4(from, tmp);
            if (d.i < 0)
                vu0_scale4(tmp, tmp, -1.0f);
            quatLerp(out, from, tmp, t);
            vu0_normalize4(out);
        }
    }
}
#endif
