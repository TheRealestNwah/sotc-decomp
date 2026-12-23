/* IK aiming Source group: nico_IK_targetAiming, func_0003BEB8 and
 * nico_IK_setTargetQFromSkeletonRestWithLimit, in Original order.
 *
 * nico_IK_targetAiming aims the IK chain node at the target: resolves the focus node,
 * builds the node's world matrix and its inverse in VU0, moves the target into node space
 * and stores the clamped aiming quaternion. obj is read between the handle resolve and
 * GetSkeletonFocusNode, the matApply asm clobbers memory while quatToMat does not (so
 * sp+0x30 is recomputed and sp+0x70 stays in $v1), and quatToMat's operands are pinned to
 * $2/$3/$4.
 *
 * func_0003BEB8 clamps a quaternion's XYZ euler angles to the chain node's degree limits.
 *
 * nico_IK_setTargetQFromSkeletonRestWithLimit opens or closes the node's limited rest
 * blend weight, then blends the node's quaternion toward the target along the shortest arc
 * and normalizes it. Register-pinned temps (the tgt copy in v1, the dot4 result in v0)
 * give the Original's allocation. */

#include "object_class.h"
#include "vu0.h"
#include "gamecore/nico_ik_aim.h"

extern int *DldSysUndefSymbol;

extern void convert_from_quater_to_rotXYZ_direct_motion_ik_base(float *, void *, int);
extern void convert_from_rotXYZ_to_quater_direct_motion_ik_base(void *, float *, int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static const Vec4 RO_0017D0F0 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };
static const Vec4 RO_0017D100 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };

extern ObjCharacter *GetCharacterClass(int);
extern ObjLayout *GetLayoutClass(int);
extern int GetSkeletonFocusNode(char *);
extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, int, int, int);
extern void GetCharacterClassNodeQuaternionPos(Vec4 **, Vec4 **, char *, int, int);
extern void GetTargetLookAtQuaternionOnBase(int, int, Vec4 *, char *, Vec4 *, Vec4 *, int, const Vec4 *, int, const Vec4 *);

static inline void quatToMat(Mat *m, Vec4 *q, Vec4 *p)
{
    register Mat *m_ __asm__("$2") = m;
    register Vec4 *q_ __asm__("$3") = q;
    register Vec4 *p_ __asm__("$4") = p;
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m_), "r"(q_), "r"(p_));
}

static inline void quatMul(Vec4 *d, Vec4 *a, Vec4 *b)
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void getGlobalRest(Vec4 *out, IkTarget *ik, int obj, int idx)
{
    if (ik->sk->nodes[idx].parent == -1) {
        ObjLayout *lay = GetLayoutClass(obj);
        quatMul(out, (Vec4 *)lay->worldQuat, &ik->sk->nodes[ik->idx].q);
    } else {
        out->q = ik->sk->nodes[idx].q.q;
    }
}

void nico_IK_targetAiming(int base, IkTarget *ik, int arg2)
{
    Vec4 lpos;
    Vec4 ldir;
    union {
        struct {
            Mat m;
            Mat inv;
        } a;
        struct {
            Vec4 q;
            Vec4 r;
            Vec4 n;
        } b;
    } u;
    Vec4 dir;
    Vec4 q;
    Vec4 p;
    Vec4 *pq;
    Vec4 *pp;
    int obj;
    int node;

    {
        char *t = dldResolve(ik->h);
        obj = ik->obj;
        node = GetSkeletonFocusNode(t + 0x5C);
    }
    GetMotionNodeQuaternionPos(&q, &p, obj, node, 0);
    vu0_axisZ(&dir, &q);
    GetCharacterClassNodeQuaternionPos(&pq, &pp, GetCharacterClass(obj), ik->idx, 0);
    quatToMat(&u.a.m, pq, pp);
    vu0_invert(&u.a.inv, &u.a.m);
    vu0_apply(&ldir, &u.a.inv, &dir);
    vu0_apply(&lpos, &u.a.inv, &p);
    getGlobalRest(&u.b.q, ik, ik->obj, ik->idx);
    vu0_quatConj(&u.b.n, &ik->q[ik->idx]);
    vu0_quatMul(&u.b.r, &ik->cur[ik->idx], &u.b.n);
    vu0_quatMul(&u.b.r, &u.b.r, &u.b.q);
    GetTargetLookAtQuaternionOnBase(base, arg2, &u.b.r, ik->base + ik->idx * 64 + 0x30, &lpos, &ldir, 0, &RO_0017D0F0, 0, &RO_0017D100);
}

static void func_0003BEB8(void *out, char *ik, void *q)
{
    float rot[4];
    Limit *lim = (Limit *)dldResolve((unsigned int *)(ik + 0xC));
    int i;

    convert_from_quater_to_rotXYZ_direct_motion_ik_base(rot, q, *(int *)(ik + 0x14));
    for (i = 0; i < 3; i++) {
        float a = rot[i] * 57.2957795f;

        rot[i] = a < lim[i].min ? lim[i].min * 0.0174532925f : lim[i].max < a ? lim[i].max * 0.0174532925f : rot[i];
    }
    convert_from_rotXYZ_to_quater_direct_motion_ik_base(out, rot, *(int *)(ik + 0x14));
}

static inline float dot4(void *a, void *b)
{
    register float r __asm__("$f0");
    register int ri __asm__("$2");

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(ri) : "r"(a), "r"(b));
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(ri));
    return r;
}

static inline void negate4(void *v)
{
    float m = -1.0f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    register void *o __asm__("$6") = out;

    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

void nico_IK_setTargetQFromSkeletonRestWithLimit(IkTarget *ik, void *base, int open, float rate)
{
    Vec4 q;
    Vec4 lim;
    Vec4 tgt;
    union {
        float f;
        int i;
    } d;
    IkTarget **new_var;
    float t;
    Vec4 *cur;
    Vec4 *src;
    ObjCharacter *cc = GetCharacterClass(ik->obj);
    int idx = ik->idx;
    float *w = (float *)(char *)cc->ikBlendTime + idx;

    new_var = &ik;
    if (open) {
        getGlobalRest(&q, ik, (*new_var)->obj, idx);
        func_0003BEB8(&lim, dldResolve(ik->h), base);
        vu0_quatMul((Vec4 *)cc->ikBlendQuats + idx, &q, &lim);
        *w += rate * 0.5f;
        *w = *w <= 1.0f ? *w : 1.0f;
    } else {
        *w -= rate * 0.5f;
        *w = *w >= 0.0f ? *w : 0.0f;
    }
    cur = (Vec4 *)((ik->idx << 4) + (int)ik->q);
    src = (Vec4 *)((idx << 4) + *(int *)((char *)cc + 0x328));
    t = *w;
    {
        register s128 tq __asm__("$3") = cur->q;
        tgt.q = tq;
    }
    d.f = dot4(src, &tgt);
    if (d.i < 0) {
        negate4(&tgt);
    }
    lerp4(cur, src, &tgt, t);
    vu0_normalize4(&ik->q[ik->idx]);
    ((float *)(char *)cc->ikBlendDuration)[idx] = 2.0f;
}
