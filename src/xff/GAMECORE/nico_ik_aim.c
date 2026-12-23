#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* IK aiming Source group: nico_IK_targetAiming, clampIkAngles and
 * nico_IK_setTargetQFromSkeletonRestWithLimit, in Original order.
 *
 * nico_IK_targetAiming aims the IK chain node at the target: resolves the focus node,
 * builds the node's world matrix and its inverse in VU0, moves the target into node space
 * and stores the clamped aiming quaternion. obj is read between the handle resolve and
 * GetSkeletonFocusNode, the matApply asm clobbers memory while quatToMat does not (so
 * sp+0x30 is recomputed and sp+0x70 stays in $v1), and quatToMat's operands are pinned to
 * $2/$3/$4.
 *
 * clampIkAngles clamps a quaternion's XYZ euler angles to the chain node's degree limits.
 *
 * nico_IK_setTargetQFromSkeletonRestWithLimit opens or closes the node's limited rest
 * blend weight, then blends the node's quaternion toward the target along the shortest arc
 * and normalizes it. Register-pinned temps (the tgt copy in v1, the dot4 result in v0)
 * give the Original's allocation. */

#include "port.h"
#include "dld.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/nico_ik_aim.h"


extern void convert_from_quater_to_rotXYZ_direct_motion_ik_base(float *, void *, int);
extern void convert_from_rotXYZ_to_quater_direct_motion_ik_base(void *, float *, int);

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
    register Mat *m_ REGPIN("$2") = m;
    register Vec4 *q_ REGPIN("$3") = q;
    register Vec4 *p_ REGPIN("$4") = p;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m_);
        EeReg o1 = EE_REG(q_);
        EeReg o2 = EE_REG(p_);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
#endif
}

static inline void getGlobalRest(Vec4 *out, IkTarget *ik, int obj, int idx)
{
    if (ik->sk->nodes[idx].parent == -1) {
        ObjLayout *lay = GetLayoutClass(obj);
        vu0_quatMul(out, (Vec4 *)lay->worldQuat, &ik->sk->nodes[ik->idx].q);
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

static void clampIkAngles(void *out, char *ik, void *q)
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
    register float r REGPIN("$f0");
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

static inline void negate4(void *v)
{
    float m = -1.0f;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(m);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
#endif
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    register void *o REGPIN("$6") = out;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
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
                         : : "r"(o), "r"(a), "r"(b), "f"(t) : "$8", "memory");
#endif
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
        clampIkAngles(&lim, dldResolve(ik->h), base);
        vu0_quatMul((Vec4 *)cc->ikBlendQuats + idx, &q, &lim);
        *w += rate * 0.5f;
        *w = *w <= 1.0f ? *w : 1.0f;
    } else {
        *w -= rate * 0.5f;
        *w = *w >= 0.0f ? *w : 0.0f;
    }
    cur = (Vec4 *)((ik->idx << 4) + (int)ik->q);
    src = (Vec4 *)((idx << 4) + (int)((ObjCharacter *)cc)->ikBlendQuats);
    t = *w;
    {
        register s128 tq REGPIN("$3") = cur->q;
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
