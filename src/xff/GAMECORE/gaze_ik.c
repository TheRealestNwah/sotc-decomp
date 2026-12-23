#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/gaze_ik.h"

#ifdef TARGET_PC
#define PORT_SetQuaternionByAxisRotateVExact_1(a0, a1, a2) \
    ((void (*)(int, int, float))SetQuaternionByAxisRotateVExact)(a0, a2, a1)
#else
#define PORT_SetQuaternionByAxisRotateVExact_1 ((void (*)(void *, float, void *))SetQuaternionByAxisRotateVExact)
#endif

/* Gaze IK (and the buries IK work setup): turns a creature's head towards a target. */

static int getGazeAncestor(int n, char *a);
static void toGazeLocalQuaternion(float *__restrict out, void *base, float *q, int idx, char *w);

#define RAD 57.29578f

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) +
            ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldB(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) +
            ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void quatMulIn(void *d, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(b);
        vu0_load(11, EE_ADDR(o0, 0x0));
        vu0_load(12, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o0, 0x0), 13);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         : : "r"(d), "r"(b) : "memory");
#endif
}

static inline float dot4p(void *a, void *b)
{
    float r;
    register int ri REGPIN("$2");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        o0 = vu0_qmfc2(15);
        EE_OUT(ri, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(ri);
        o0 = o1;
        EE_OUT(r, o0);
    }
#else
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
#endif
    return r;
}

static inline float dot4i(void *a, void *b)
{
    float r;
    int ri;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        o0 = vu0_qmfc2(15);
        EE_OUT(ri, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(ri);
        o0 = o1;
        EE_OUT(r, o0);
    }
#else
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
#endif
    return r;
}

static inline float dot4m(void *a, void *b)
{
    register float r REGPIN("$f0");
    int ri;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        o0 = vu0_qmfc2(15);
        EE_OUT(ri, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(ri);
        o0 = o1;
        EE_OUT(r, o0);
    }
#else
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
#endif
    return r;
}

static inline void negate4(void *v)
{
    float m = -1.0f;
    vu0_mulBy4(v, m);
}

static inline void slerpL(void *out, void *a, void *b, float t, void *tmp)
{
    union { float f; int i; } d;
    Q(tmp) = Q(b);
    d.f = dot4m(a, tmp);
    if (d.i < 0)
        negate4(tmp);
    vu0_lerp4(out, a, tmp, t);
}

#define SLERPL2(out, a, b, t, tmp) do { void *o_ = (out); float t_ = (t); union { float f; int i; } d_; \
    Q(tmp) = Q(b); d_.f = dot4m(a, tmp); if (d_.i < 0) negate4(tmp); vu0_lerp4(o_, a, tmp, t_); } while (0)

static inline void matInverse1(Mat *dst)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg r8 = {{0}};
        EeReg r9 = {{0}};
        EeReg r10 = {{0}};
        EeReg r11 = {{0}};
        EeReg r12 = {{0}};
        EeReg r13 = {{0}};
        EeReg r14 = {{0}};
        EeReg r15 = {{0}};
        vu0_load(24, EE_ADDR(o0, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&r8, EE_ADDR(o0, 0x0), 16);
        ee_load(&r9, EE_ADDR(o0, 0x10), 16);
        ee_load(&r10, EE_ADDR(o0, 0x20), 16);
        r11 = vu0_qmfc2(0);
        r12 = ee_pextlw(r9, r8);
        r13 = ee_pextuw(r9, r8);
        r14 = ee_pextlw(r11, r10);
        r15 = ee_pextuw(r11, r10);
        r8 = ee_pcpyld(r14, r12);
        r9 = ee_pcpyud(r12, r14);
        r10 = ee_pcpyld(r15, r13);
        r11 = ee_pcpyud(r13, r15);
        vu0_qmtc2(24, r8);
        vu0_qmtc2(25, r9);
        vu0_qmtc2(26, r10);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 24);
        vu0_store(EE_ADDR(o0, 0x10), 25);
        vu0_store(EE_ADDR(o0, 0x20), 26);
        vu0_store(EE_ADDR(o0, 0x30), 29);
    }
#else
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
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
                         : : "r"(dst) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
#endif
}

static inline int parentN(int n, GazeIK *a)
{
    int i;
    int v = a->idx;

    for (i = 0; i != n; i++) {
        if (v < 0)
            return -2;
        if (v > 0 && (v & 0x10000))
            v = a->sk->opts[v & ~0x10000].parent;
        else
            v = a->sk->nodes[v].parent;
    }
    return v;
}

static inline void xchg(void *m, void *q)
{
    ExchangeLWQuaternion(m, q);
}

static inline void slerpNorm(Vec4 *b, Vec4 *out, Vec4 *a, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = vu0_dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        vu0_mulBy4(b, -1.0f);
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

static inline void lerpNorm(void *out, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG((float)(t));
        EeReg r8 = {{0}};
        r8 = o3;
        vu0_qmtc2(7, r8);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 9);
        vu0_load(14, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 15);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t), "r"(a), "r"(b) : "$8", "memory");
#endif
}

/* Places the node array after the header and clears each node. */
void initBuriesIKWork(void *obj, void *param, BuriesIKWork *w)
{
    int i = 0;

    w->nodes = (int)(w + 2);
    w->n = GetCharacterClassInitParamNbOptionNodes(param);
    for (; i < w->n; i++) {
        ((BuriesIKNode *)w->nodes)[i].a = 0;
        ((BuriesIKNode *)w->nodes)[i].b = 0;
        ((BuriesIKNode *)w->nodes)[i].c = 0;
    }
}

/* Position and rotation of the parent of the head's `id`th ancestor; 0 if the chain ends first. */
static int getGazeParentPose(float *out, float *out2, int id, char *w)
{
    float tmp[4] __attribute__((aligned(16)));
    int chr = *(int *)w;
    int s1 = getGazeAncestor(id, w);
    float *o = out;

    if (s1 == -1) {
        s1 = id - 1;
        if (getGazeAncestor(s1, w) < 0 || s1 < 0)
            return 0;
        *(s128 *)o = *(s128 *)(GetCharacterClass(chr) + 0x480);
        *(s128 *)out2 = *(s128 *)((ObjLayout *)GetLayoutClass(chr))->worldPos;
        return 1;
    }
    if (((ObjCharacter *)GetCharacterClass(chr))->rootNode == s1) {
        vu0_quatMul(o, GetCharacterClass(chr) + 0x480, (char *)&((char (*)[64])*(char **)(*(char **)(w + 0x10) +
                8))[s1][0x20]);
        vu0_normalize4(o);
        toGazeLocalQuaternion(out2, (void *)((ObjLayout *)GetLayoutClass(chr))->worldPos, out, s1, w);
        return 1;
    }
    if (s1 < 0 || (s1 > 0 && (s1 & 0x10000)))
        return 0;
    {
        register int o4 REGPIN("$3") = s1 << 4;
        register char *a REGPIN("$2") = (char *)(o4 + *(int *)(w + 4));
        register char *b REGPIN("$4");
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(tmp);
            EeReg o1 = EE_REG(a);
            vu0_load(11, EE_ADDR(o1, 0x0));
            vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
            vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
            vu0_store(EE_ADDR(o0, 0x0), 11);
        }
#else
        __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                             "vsubw.x vf5, vf0, vf0w\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "sqc2 vf11, 0x0(%0)\n"
                             : : "r"(tmp), "r"(a) : "memory");
#endif
        b = *(char **)(w + 0xC);
        {
            register char *bb REGPIN("$3") = (char *)(o4 + (int)b);
            b = bb;
        }
        vu0_quatMul(o, b, tmp);
        {
            register int o6 REGPIN("$5") = s1 << 6;
            b = *(char **)(w + 0x10);
            {
                register char *cc REGPIN("$2") = (char *)(o6 + *(int *)(b + 8));
                vu0_quatMul(o, o, cc + 0x20);
            }
            vu0_normalize4(o);
            b = *(char **)(w + 8);
            *(s128 *)out2 = *(s128 *)((o6 += (int)b) + 0x30);
        }
    }
    return 1;
}

/* Plays the gaze addition animation for a yaw and pitch, scaled by the layout's limits. */
static void setGazeAnimation(char *chr, char *arg, int flag, float x, float y)
{
    char *w = *(char **)(chr + 0x110C);
    unsigned int *ch = (unsigned int *)dldResolve(*(unsigned int **)(arg + 0x18));
    float *info = (float *)dldB(ch);
    *(float *)(w + 0xB4) = x;
    *(float *)(w + 0xB8) = y;
    if (0.0f <= x) {
        x = x * RAD / info[4];
        if (1.0f < x) x = 1.0f;
    } else {
        x = x * RAD / info[3];
        if (x < -1.0f) x = -1.0f;
    }
    if (0.0f <= y) {
        y = y * RAD / info[1];
        if (1.0f < y) y = 1.0f;
    } else {
        y = y * RAD / info[2];
        if (y < -1.0f) y = -1.0f;
    }
    if (!flag) {
        x = -x;
        y = -y;
    }
    SetCharacterClassGazeAdditionChannelInfo(chr, ch, x, y);
}

/* Turns a creature's head towards its gaze target: walks the node chain to the head's parent, builds the target
 * rotation for the current mode, limits it to the layout's angles and blends the head towards it, or back to the
 * animation when there is no target. The extra asm operands and empty asm only fix gcc's register and instruction
 * order. */
void nico_gazeHeadIK4(GazeIK *w)
{
    V4 up;
    V4 pos;
    V4 q20;
    V4 q30;
    V4 q40;
    V4 q50;
    V4 q60;
    V4 y70;
    V4 y80;
    V4 q90;
    V4 vA0;
    V4 qB0;
    V4 pC0;
    V4 vD0;
    V4 vE0;
    V4 vF0;
    union {
        Mat m;
        struct {
            Vec4 a;
            Vec4 b;
            Vec4 c;
        } v;
    } u;
    float turn;
    float pitch;
    float turn2;
    float pitch2;
    int obj;
    char *ch;
    float *info;
    float *lim;
    ObjCharacter *chr;
    ObjLayout *lay;
    int flag;
    int upright;
    int allOk;
    int idx;
    int base;
    GazeWork *g;
    char *p;
    Vec4 *q590;
    int n;
    float t;
    float *cur;

    obj = w->obj;
    ch = dldResolve(w->h);
    info = (float *)dldResolve((unsigned int *)(ch + 8));
    {
        unsigned int *h_ = (unsigned int *)ch;
        unsigned int v_ = *h_;
        int off_ = v_ & 0x3FFFF;
        char *t_ = off_ != 0 ? *(char **)((char *)h_ - off_) : 0;
        if (t_ != 0 && t_ != (char *)DldSysUndefSymbol)
            lim = (float *)(*(char **)(t_ + 0x10) + ((v_ >> 18) & 0xFFF) * *(int *)(*(char **)(t_ + 8) + 0xC));
        else
            lim = 0;
    }
    flag = 0;
    chr = GetCharacterClass(obj);
    lay = GetLayoutClass(obj);
    g = *(GazeWork **)(chr->extraWork);
    idx = w->idx;
    base = idx & ~0x10000;
    {
        int i;
        char *p = (char *)chr->additions;

        if (!(*(int *)(*(char **)(chr->anim) + 0x68) & 1)) {
            allOk = 0;
        } else {
            for (i = 0; i < chr->additionCount; i++, p += 0x80) {
                char *o = *(char **)(p + 4);
                if (o != 0 && *(int *)(p + 0x44) != -2 && !(*(int *)(o + 0x68) & 1)) {
                    allOk = 0;
                    goto done;
                }
            }
            allOk = 1;
        }
    done:;
    }
    if (g == 0 || idx < 0 || base < 0)
        return;
    if (g->info != 0)
        info = g->info;
    {
        Vec4 *root = (Vec4 *)((char *)chr + 0x480);
        GetMotionMatrix(w->arg8, w->argC, (int)w->sk, w->arg4, w->argB4, w->argB8);
        vu0_axisY(y70, root);
        vu0_axisY(y80, (Vec4 *)lay->worldQuat);
        GetDifferencialQuaternionWithNoRegularize(q60, y80, y70, &ZUnitVector);
        vu0_quatMul(q60, q60, root);
        vu0_normalize4(q60);
        ExchangeLWQuaternion(q60, q60);
    }
    q590 = (Vec4 *)((char *)chr + 0x590);
    vu0_axisY(up, q590);
    cur = q50;
    if (!getGazeParentPose(q50, pos, *(int *)(ch + 4), (char *)w))
        return;
    for (n = *(int *)(ch + 4) - 1; n >= 0; n--) {
        int node = parentN(n, w);
        Vec4 *q;
        if (node < 0)
            return;
        {
            int obj_ = w->obj;
            float *b_;
            float *v_;

            xchg(q90, q50);
            b_ = pos;
            v_ = vA0;
            vu0_axisZ(v_, q90);
            if (node > 0 && (node & 0x10000)) {
                Q(vA0) = Q(pos);
            } else {
                vu0_scale3(v_, v_, vu0_length3((Vec4 *)((node << 6) + (int)w->sk->nodes + 0x10)));
                vu0_mul3(v_, v_, ((ObjLayout *)GetLayoutClass(obj_))->scale);
                vu0_add3(v_, v_, b_);
            }
            Q(pos) = Q(vA0);
            pos[3] = 1.0f;
        }
        if (node > 0 && (node & 0x10000)) {
            GetCharacterClassOptionNodeLocalQuaternionPos(qB0, pC0, chr, node & 0xFFFEFFFF, 1);
            vu0_quatMul(q50, q50, qB0);
        } else {
            vu0_quatMul(q50, q50, (Vec4 *)((node << 6) + (int)w->sk->nodes + 0x20));
        }
        vu0_normalize4(cur);
    }

    if (g->fB0 != 0) {
        ExchangeLWQuaternion(q90, GetCharacterClass(obj) + 0x480);
        vu0_axisY(up, q90);
        if (g->f94 == 0)
            g->f98 = 1.0f;
        if (g->f98 > 0.0f)
            g->f98 = g->f98 - GC_DT / info[3];
        g->f98 = (g->f98 >= 0.0f) ? g->f98 : 0.0f;
        if (g->f98 > 0.0f) {
            vu0_axisZ(vA0, &g->qA0);
            GetQuaternionByAxisDirZYExact(&g->qA0, vA0, up);
            vu0_axisZ(vA0, q90);
            GetQuaternionByAxisDirZYExact(q90, vA0, up);
            slerpL(q50, &g->qA0, q90, g->f98, vD0);
            vu0_normalize4(q50);
            vu0_axisZ(vE0, q50);
            GetQuaternionByAxisDirZYExact(q50, vE0, up);
        } else {
            Q(q50) = Q(q90);
        }
        g->f94 = 1;
    } else {
        if (g->f94 != 0)
            g->f98 = 1.0f;
        if (g->f98 > 0.0f)
            g->f98 = g->f98 - GC_DT / info[3];
        g->f98 = (g->f98 >= 0.0f) ? g->f98 : 0.0f;
        if (g->f98 > 0.0f) {
            vu0_axisZ(vD0, &g->qA0);
            GetQuaternionByAxisDirZYExact(&g->qA0, vD0, up);
            vu0_axisZ(vD0, q50);
            GetQuaternionByAxisDirZYExact(q50, vD0, up);
            SLERPL2(q50, &g->qA0, q50, g->f98, vE0);
            vu0_normalize4(q50);
        }
        g->f94 = 0;
        vu0_axisZ(vE0, q50);
        GetQuaternionByAxisDirZYExact(q50, vE0, up);
    }
    g->qA0.q = Q(q50);

    ExchangeLWQuaternion(q40, q590);
    vu0_axisZ(vE0, q40);
    GetQuaternionByAxisDirZYExact(q40, vE0, up);
    {
        char *l = lay;
        Mat *um;
        Vec4 *q;
        ASM_BARRIER_VOLATILE("" : "+r"(l));
        um = &u.m;
        ASM_BARRIER_VOLATILE("" : "+r"(um));
        q = *(Vec4 **)(l + 0x13C);
        ASM_BARRIER_VOLATILE("" : "+r"(q));
        vu0_quatToRotation(um, q);
        ASM_BARRIER_VOLATILE("");
        vu0_clear(&u.m.r[3]);
    }
    matInverse1(&u.m);
    vu0_apply(vF0, &u.m, up);
    {
        float z;
        upright = 1;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg zero = {{0}};
            o0 = zero;
            EE_OUT(z, o0);
        }
#else
        __asm__("mtc1 $0, %0" : "=f"(z) : "r"(upright));
#endif
        if (!(z <= vF0[1]))
            upright = 0;
    }
    vu0_axisZ(vE0, &g->q10);
    GetQuaternionByAxisDirZYExact(&g->q10, vE0, up);

    if (g->enable != 0) {
        float zero;
        if (allOk != 0) {
          float f70 = g->f70;
#ifdef TARGET_PC
          {
              EeReg o0 = {{0}};
              EeReg zero = {{0}};
              o0 = zero;
              EE_OUT(zero, o0);
          }
#else
          __asm__ __volatile__("mtc1 $0, %0" : "=f"(zero));
#endif
          if (f70 == zero) {
            if (g->mode == 1) {
                vu0_scale3(vF0, &g->dir50, -1.0f);
                vF0[3] = 1.0f;
                GetQuaternionByAxisDirZYExact(q20, vF0, up);
                g->timer = zero;
                flag = 1;
            } else if (g->mode == 2) {
                g->timer = zero;
                flag = 1;
                ((Vec4 *)(q20))->q = ((Vec4 *)(q50))->q;
            } else {
                vu0_sub4(&u.m.r[0], &g->pos, pos);
                vu0_unit3(&u.m.r[0]);
                vu0_scale3(&u.m.r[0], &u.m.r[0], -1.0f);
                GetQuaternionByAxisDirZYExact(q20, &u.m.r[0], up);
                if (__builtin_fabsf(GetTurnYAngleFromGlobalDir(q60, &u.m.r[0])) <= g->yawLimit) {
                    g->timer = zero;
                    flag = 1;
                } else if (g->active != 0) {
                    g->timer += GC_DT;
                    if (!(info[4] <= g->timer))
                        flag = 1;
                } else {
                    g->timer = zero;
                }
            }
          } else {
            g->timer = 0.0f;
          }
        } else {
            g->timer = 0.0f;
        }
    } else {
        g->timer = 0.0f;
    }

    if (flag != 0 && g->f70 == 0.0f) {
        float rate;
        float c;
        float d;

        DivQuaternion(q30, &g->q10, q50);
        vu0_normalize4(q30);
        adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * 1.01f, lim[4] * D2R * 1.01f, lim[1] * D2R * 1.01f,
                                     lim[2] * D2R * 1.01f);
        vu0_quatMul(&g->q10, q50, q30);
        vu0_normalize4(&g->q10);
        DivQuaternion(q30, q20, q50);
        vu0_normalize4(q30);
        adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * g->s34, lim[4] * D2R * g->s34, lim[1] * D2R * g->s38,
                                     lim[2] * D2R * g->s3C);
        vu0_quatMul(q20, q50, q30);
        vu0_normalize4(q20);
        {
            char *G = gcGlobalVar;

            rate = getRatioFromInterp(info[0], *(float *)(G + 0x190));
        }
        c = iosGetCosf(info[2] * D2R);
        DivQuaternion(vF0, q20, &g->q10);
        vu0_normalize4(vF0);
        PORT_SetQuaternionByAxisRotateVExact_1(vF0,
            adjustAnglePI(iosGetACosfExact(vF0[3]) * 2.0f), vF0);
        vu0_normalize4(vF0);
        d = dot4i(&IdentityQuaternion, vF0);
        if (d < c || g->moving != 0) {
            calcMoveQuaternion(&u.m.r[0], &IdentityQuaternion, &g->q20, info[0]);
            vu0_normalize4(&u.m.r[0]);
            if (dot4p(&u.m.r[0], vF0) >= 0.9993908f) {
                vu0_clear(vF0);
                g->moving = 0;
            } else {
                if (dot4p(&IdentityQuaternion, vF0) > dot4p(&IdentityQuaternion, &u.m.r[0])) {
                    vu0_clear(vF0);
                } else if (d < iosGetCosf(info[1] * D2R * chkTime2Int * 2.0f)) {
                    GetAdjustQuaternion(vF0, vF0, info[1] * D2R);
                } else {
                    GetLimitationQuaternion(vF0, vF0, info[1] * D2R);
                }
                g->moving = 1;
            }
        } else {
            vu0_clear(vF0);
            g->moving = 0;
        }
        {
            void *from = vF0;
            void *to = &u.m.r[0];
            void *out = &g->q20;
            float d;

            Q(&u.m.r[0]) = Q(&g->q20);
            d = vu0_dot4(from, &u.m.r[0]);
            if (((union { float f; int i; })d).i < 0)
                vu0_mulBy4(&u.m.r[0], -1.0f);
            lerpNorm(out, from, to, rate);
        }
        vu0_normalize4(&g->q20);
        ASM_BARRIER_VOLATILE("");
        {
            char *G = gcGlobalVar;

            slerpNorm((Vec4 *)&u.v.b, (Vec4 *)&u.m.r[0], (Vec4 *)&g->q20, (Vec4 *)&IdentityQuaternion, *(float *)(G +
                      0x190));
        }
        quatMulIn(&g->q10, &u.m.r[0]);
        vu0_normalize4(&g->q10);
        DivQuaternion(&g->q80, &g->q10, q50);
        vu0_normalize4(&g->q80);
        vu0_axisZ(&u.v.b, &g->q80);
        getTurnAndPitchFromDir(&u.v.b, &turn, &pitch);
        setGazeAnimation(chr, (char *)w, upright, turn, pitch);
        g->active = 1;
    } else {
        vu0_clear(&g->q20);
        g->moving = 0;
        if (allOk) {
            DivQuaternion(q30, q40, q50);
            vu0_normalize4(q30);
            adjustQuaternionYXZForLimit2(q30, q30, lim[3] * D2R * g->s34, lim[4] * D2R * g->s34, lim[1] * D2R *
                                         g->s38, lim[2] * D2R * g->s3C);
            vu0_quatMul(q20, q50, q30);
            vu0_normalize4(q20);
        } else {
            vu0_clear(q30);
            Q(q20) = Q(q50);
        }
        if (g->active != 0 || g->prevAll != allOk) {
            float a = iosGetACosfExact(vu0_dot4(q30, &g->q80));
            g->f70 = 1.0f;
            g->f74 = __builtin_fabsf(a) / (info[1] * D2R);
            if (g->f74 < info[3])
                g->f74 = info[3];
        }
        if (g->f70 > 0.0f) {
            if (g->f74 > 0.0f)
                g->f70 = g->f70 - GC_DT / g->f74;
            else
                g->f70 = 0.0f;
            {
                float f = g->f70;

                if (!(0.0f <= f))
                    f = 0.0f;
                g->f70 = f;
            }
        }
        if (g->f70 > 0.0f) {
            {
                void *out = &g->q80;
                void *from = &g->q80;
                float t = g->f70;
                union { float f; int i; } d;

                Q(&u.v.c) = Q(q30);
                d.f = dot4m(from, &u.v.c);
                if (d.i < 0)
                    negate4(&u.v.c);
                vu0_lerp4(out, from, &u.v.c, t);
            }
            vu0_normalize4(&g->q80);
            vu0_quatMul(&g->q10, q50, &g->q80);
            vu0_normalize4(&g->q10);
        } else {
            g->q80.q = Q(q30);
            g->q10.q = Q(q20);
        }
    set:
        vu0_axisZ(&u.v.c, &g->q80);
        getTurnAndPitchFromDir(&u.v.c, &turn2, &pitch2);
        setGazeAnimation(chr, (char *)w, upright, turn2, pitch2);
        g->active = 0;
    }
    g->prevAll = allOk;
}

/* Sets the limit ratios; a change restarts the blend. */
void setRatioGazeIKWork(char *p, float x, float y, float z)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        if (w->s34 != x || w->s38 != y || w->s3C != z) {
            w->f70 = 1.0f;
        }
        w->s34 = x;
        w->s38 = y;
        w->s3C = z;
    }
}

/* Sets the yaw limit. */
void setGoingAngleGazeIKWork(char *p, float a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->yawLimit = a;
    }
}

/* Sets the gaze direction. */
void setGazeDirGazeIKWork(char *p, s128 *v)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->dir50.q = *v;
    }
}

/* Overrides the layout's gaze parameters. */
void setSubParamGazeIKWork(char *p, float *info)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->info = info;
    }
}

/* Sets the gaze mode. */
void setGazeModeGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->mode = a;
    }
}

/* Turns the root rotation override on or off. */
void setExecRootQuatGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->fB0 = a;
    }
}

/* Turns the gaze on or off. */
void setExecGazeIKWork(char *p, int a)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w != 0) {
        w->enable = a;
    }
}

/* Sets the gaze target position. */
void updateGazeIKWork(char *p, s128 *target)
{
    GazeWork *w = *(GazeWork **)(p + 0x110C);

    if (w) {
        w->pos.q = *target;
        w->pos.f[3] = 1.0f;
    }
}

static int getGazeAncestor(int n, char *a)
{
    int i;
    int v = *(int *)(a + 0x14);

    for (i = 0; i != n; i++) {
        if (v < 0)
            return -2;
        if (v > 0 && (v & 0x10000))
            v = *(int *)(*(char **)(*(char **)(a + 0x10) + 0x24) + (v & ~0x10000) * 64 + 0x30);
        else
            v = *(int *)(*(char **)(*(char **)(a + 0x10) + 0x8) + v * 64 + 0x38);
    }
    return v;
}

/* __restrict on out lets the epilogue's first ld move above the final w store, as in the Original. */
static void toGazeLocalQuaternion(float *__restrict out, void *base, float *q, int idx, char *w)
{
    float m[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    int obj = *(int *)w;

    ExchangeLWQuaternion(m, q);
    vu0_axisZ(v, m);
    if (idx > 0 && (idx & 0x10000)) {
        *(s128 *)v = *(s128 *)base;
    } else {
        vu0_scale3(v, v, vu0_length3((float *)((idx << 6) + *(int *)(*(char **)(w + 0x10) + 8) + 0x10)));
        vu0_mul3(v, v, (float *)(((ObjLayout *)GetLayoutClass(obj))->scale));
        vu0_add3(v, v, base);
    }
    *(s128 *)out = *(s128 *)v;
    out[3] = 1.0f;
}
