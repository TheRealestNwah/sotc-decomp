#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/worm_ik.h"

#ifdef TARGET_PC
#define PORT_sampleTrail_1(a0, a1, a2, a3, a4) ((int (*)(int, int, int, int, float))sampleTrail)(a0, a1, a3, a4, a2)
#else
#define PORT_sampleTrail_1 ((TrailSample)sampleTrail)
#endif
#ifdef TARGET_PC
#define PORT_turnWormJoint_2(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((void (*)(int, int, int, int, int, int, int, float))turnWormJoint)(a1, a2, a3, a4, a5, a6, a7, a0)
#else
#define PORT_turnWormJoint_2 ((NodeFallback)turnWormJoint)
#endif
#ifdef TARGET_PC
#define charrootdyn_getCollisionDB(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, int, float))charrootdyn_getCollisionDB)(a0, a1, a2, a3, a4, a6, a5)
#endif
#ifdef TARGET_PC
#define SlideCollisionFinder4DCB(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, float, float, int, int, int, int))SlideCollisionFinder4DCB)(a0, a1, a2, a7, a8, a3, a4, a5, a6)
#endif

static inline float clamp01(float x)
{
    x = x <= 1.0f ? x : 1.0f;
    return 0.0f <= x ? x : 0.0f;
}

static inline void hermite(float *w, float u)
{
    float u2 = u * u;
    float u3 = u * u2;

    w[0] = u3 + u3 - u2 * 3.0f + 1.0f;
    w[1] = -(u3 + u3 - u2 * 3.0f);
    w[2] = u3 - (u2 + u2) + u;
    w[3] = u3 - u2;
}

static inline void quatPosToMatrix(float *out0, float *quat, float *pos)
{
    register float *out REGPIN("$2") = out0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : "+r"(out) : "r"(pos) : "memory");
#endif
}

static inline float absf(float x)
{
    float r;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(x));
        o0.f[0] = __builtin_fabsf(o1.f[0]);
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
#endif
    return r;
}

static inline void slerpTo(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p REGPIN("$6") = &c;
    Vec4 *dst = dst0;
    float r;
    float dv;

    c.q = dst->q;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
        EeReg r2 = {{0}};
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        r2 = vu0_qmfc2(15);
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
#endif
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(p);
            EeReg o1 = EE_REG(p);
            EeReg o2 = EE_REG(-1.0f);
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_qmtc2(6, o2);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
#endif
    }
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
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
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
#endif
    vu0_normalize4(dst);
}

static inline void slerpTo2(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p REGPIN("$5") = &c;
    register Vec4 *dst REGPIN("$4");
    float r;
    float dv;

    dst = dst0;
    ASM_BARRIER("" : "+r"(dst));
    c.q = dst->q;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
        EeReg r2 = {{0}};
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        r2 = vu0_qmfc2(15);
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
#endif
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(p);
            EeReg o1 = EE_REG(p);
            EeReg o2 = EE_REG(-1.0f);
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_qmtc2(6, o2);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
#endif
    }
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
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
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
#endif
    vu0_normalize4(dst);
}

/* Appends a node to a worm's trail, a ring of 32 nodes. A new trail is filled with the first node.
 * The Original computes the distance to the previous node without using it. */
static inline void pushTrail(Trail *t, Vec4 *pos, Vec4 *dir)
{
    int i, idx, prev;

    if (t->full != 0) {
        for (i = 0; i < 32; i++) {
            t->node[i].pos.q = pos->q;
            t->node[i].dir.q = dir->q;
            t->fresh[i] = 1;
        }
        t->full = 0;
    }
    prev = (t->idx + 31) % 32;
    vu0_distSq(&t->node[prev].pos, &t->node[t->idx].pos);
    idx = t->idx + 1;
    if (idx == 32)
        idx = 0;
    t->idx = idx;
    t->fresh[idx] = 0;
    (t->node + t->idx)->pos.q = pos->q;
    t->node[t->idx].dir.q = dir->q;
}

static inline void quatPosToMatrixGap(float *out, float *quat, float *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
    ASM_BARRIER("");
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
#endif
}

static inline WormWork *aiWork(int id)
{
    return (WormWork *)(((int)GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);
}

static inline int clipNotWater(void *from, void *to)
{
    char hit[0x50];
    return ClipCollisionDirectCallBack(hit, from, to, gcGlobalVar.col238, 0, 0, 0, coliJudgeNotWater, 0);
}

static inline void springStart(Spring *s, float y, float k, float v, float d, float g)
{
    if (k < 0.0f)
        k = 0.0f;
    s->f0 = y;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->f14 = d;
    s->n18 = 6;
    s->f4 = v;
    s->f10 = v * g * k;
}

static inline void springBounce(Spring *s, float y, float k, float g)
{
    float dz = y - s->f0;
    float q;

    if (k < 0.0f)
        k = 0.0f;
    q = s->f14;
    s->f8 = 0.0f;
    s->fC = 0.0f;
    s->n18--;
    s->f14 = q * q;
    s->f10 = (s->f4 * g + dz) * q * k;
}

/* Samples a worm's trail, a ring of 32 nodes, ofs behind its head: walks back from the current node to
 * the segment that contains the distance, writes the position on the cubic Hermite curve between its
 * ends and the blended, normalised direction, and returns 1, or 0 past the end of the trail. */
static int sampleTrail(Vec4 *pos, Vec4 *dir, Trail *t, Vec4 *from, float ofs)
{
    int idx = t->idx;
    int cur = t->cur;
    int i = (idx - cur + 32) % 32;
    float d = vu0_dist3(&t->node[i].pos, from);
    float len = t->len;
    float rest = len - d;

    if (t->fresh[i] != 0)
        return 0;
    while (t->cur < 0x1F) {
        i = (idx - t->cur + 32) % 32;
        if (ofs < d) {
            float w[4] __attribute__((aligned(16)));
            Vec4 tmp;
            int j;
            float m = iosFloatModulo(rest + ofs, len);
            float seg = t->len;
            float u = m / seg;

            u = clamp01(u);
            hermite(w, u);
            j = (t->idx - t->cur + 0x41) % 32;
            vu0_scale4(pos, &t->node[j].pos, w[0]);
            vu0_scale4(&tmp, &t->node[i].pos, w[1]);
            vu0_add3(pos, pos, &tmp);
            vu0_scale4(&tmp, &t->node[j].tangent, w[2] * seg);
            vu0_add3(pos, pos, &tmp);
            vu0_scale4(&tmp, &t->node[i].tangent, w[3] * seg);
            vu0_add3(pos, pos, &tmp);
            pos->f[3] = 1.0f;
            vu0_lerp3(dir, &t->node[i].dir, &t->node[j].dir, u);
            vu0_normalize3(dir, dir);
            return 1;
        }
        t->cur++;
        d += len;
    }
    return 0;
}

/* Recomputes each trail node's tangent from its two neighbours. */
static void calcTrailTangents(Trail *w)
{
    V4 a;
    V4 b;
    int i;

    for (i = 0; i < 32; i++) {
        int n = w->idx - i;
        int i1 = (n + 33) % 32;
        int i0 = (n + 32) % 32;
        int i2 = (n + 63) % 32;

        vu0_sub4(a, &w->node[i0].pos, &w->node[i1].pos);
        vu0_sub4(b, &w->node[i2].pos, &w->node[i0].pos);
        if (i == 0) {
            *(u_long128 *)a = *(u_long128 *)b;
        } else if (i == 31) {
            *(u_long128 *)b = *(u_long128 *)a;
        }
        vu0_add3(&w->node[i0].tangent, a, b);
        vu0_unit3(&w->node[i0].tangent);
        vu0_unit3(b);
        vu0_scale3(&w->node[i0].tangent, &w->node[i0].tangent, 1.0f / vu0_dot3(b, &w->node[i0].tangent));
    }
}

/* Records the head's pose in the trail, adding a node once it has moved far enough. */
static void recordTrail(Trail *w, u_long128 *pos, u_long128 *dir)
{
    int i;
    float d;
    int prev;

    if (w->full) {
        for (i = 0; i < 32; i++) {
            *(u_long128 *)&w->node[i].pos = *pos;
            *(u_long128 *)&w->node[i].dir = *dir;
            w->fresh[i] = 1;
        }
        w->full = 0;
    }
    prev = (w->idx + 31) % 32;
    d = vu0_distSq(&w->node[prev], &w->node[w->idx]);
    if (w->len * w->len < d) {
        w->idx++;
        if (w->idx == 32) {
            w->idx = 0;
        }
        w->fresh[w->idx] = 0;
    }
    *(u_long128 *)&w->node[w->idx].pos = *pos;
    *(u_long128 *)&w->node[w->idx].dir = *dir;
    calcTrailTangents(w);
    w->cur = 1;
}

/* Clears a worm's work and derives its joint spacing from the model's bone lengths. */
void initWormIKWork(int obj, float k)
{
    WormWork *w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(obj) + 0x41B3) & -16);
    ObjCharacter *chr = GetCharacterClass(obj);
    register char *s5 REGPIN("$21") = (char *)chr->skeleton;
    float sum = 0.0f;
    int i = 0x1F, cnt;
    register int n REGPIN("$3");
    register int m REGPIN("$5");
    char *q, *z;
    char *p;

    memset(w, 0, 0x18D0);
    w->unk1298 = 0;
    z = (char *)w->a;
    q = w;
    do {
        ReflectIK_initWormDynamics(q, &ZeroVector, &YUnitVector, &ZeroVector, k);
        q += 0x50;
        *z++ = 0;
    } while (--i >= 0);
    n = *(int *)(s5 + 4);
    w->count = n;
    if (n > 0) {
    p = *(char **)(s5 + 8) + 0x10;
    m = n;
    cnt = m;
    do {
            float len;
            len = vu0_length3b(p);
            sum += len;
            p += 0x40;
    } while (--cnt != 0);
    } else {
        m = n;
        ASM_BARRIER("");
    }
    { register int d REGPIN("$2") = m - 1; sum = sum / (float)d; }
    w->unk129B = 1;
    w->bounceRate = 10.0f;
    w->gravity = -7.3499999f;
    w->bounceRatio = 0.5f;
    w->length = sum * 6.0f;
    {
        char *y = (char *)w->seg;
        int j = 0x1F;
        do {
            *(int *)(y + 8) = 0;
            *(int *)(y + 0xC) = 0;
            *(int *)(y + 0x10) = 0;
            *(int *)(y + 0x14) = 0;
            y += 0x1C;
        } while (--j >= 0);
    }
    w->bankInterpSec = 2.0f;
    {
        char *t = (char *)&w->trail;
        float v = sum * chr->scale[0];
        t[0x60C] = 1;
        *(int *)(t + 0x604) = 0;
        *(int *)(t + 0x608) = 0;
        *(float *)(t + 0x600) = v;
    }
}

/* Points a joint from a towards b, keeping the bone's length, and limits its turn. */
static void turnWormJoint(void *out, WormCtrl *n, void *a, void *b, void *q, void *v, void *opt, float deg)
{
    V4 d;
    V4 t;
    V4 m[4];
    V4 inv[4];
    V4 dir;
    V4 dq;
    V4 tgt;
    V4 rq;
    V4 lq;
    int id;
    ObjLayout *lay;
    char *p10;
    int idx;
    float s;
    int sz;

    id = n->id;
    GetMotionMatrixOfTargetFromParent(n->mtx, n->xC, n->motion, n->rot, n->xB4, n->xB8, n->idx);
    vu0_sub3(d, b, a);
    p10 = (char *)n->motion;
    idx = n->idx;
    sz = 0x10;
    lay = GetLayoutClass(id);
    vu0_mul3(t, (float *)(*(char **)(p10 + 8) + idx * 0x40 + sz), (float *)(lay->scale));
    s = vu0_sqrt(vu0_lengthSq3(t) / vu0_lengthSq3(d));
    vu0_scale3(d, d, s);
    vu0_add3(out, a, d);
    quatPosToMatrix((float *)m, q, out);
    vu0_invert((float *)inv, (float *)m);
    vu0_apply(dir, (float *)inv, v);
    vu0_normalize3(dir, dir);
    vu0_scale3(dir, dir, -1.0f);
    {
        float *dst = dq;
        float *z = ZUnitVector.f;
        float *up = z;
        ASM_BARRIER("" : "+r"(up) : "r"(z), "r"(dst) : "$5");
        GetDifferencialQuaternionWithNoRegularize(dst, dir, z, up);
    }
    if (opt != 0) {
        vu0_apply(tgt, (float *)inv, opt);
        GetQuaternionByAxisDirZY(rq, dir, tgt);
        DivQuaternion(lq, rq, dq);
        GetLimitationQuaternion(lq, lq, 0.26179937f);
        vu0_quatMul((float *)(char *)&((s128 *)(char *)n->rot)[n->idx], dq, lq);
    } else {
        GetLimitationQuaternion(dq, dq, 2.0f * (deg * 0.0174532924f));
        do {
            *(s128 *)(char *)&((s128 *)(char *)n->rot)[n->idx] = *(s128 *)dq;
            ASM_BARRIER_VOLATILE("" : : : "memory");
        } while (0);
    }
    GetMotionMatrixOfTargetFromParent(n->mtx, n->xC, n->motion, n->rot, n->xB4, n->xB8, n->idx);
}

/* Head of a worm: turns the current node's rotation from its X or Y axis, then builds the head's target
 * matrices. The two slerps differ only in pinned registers, so gcc keeps both copies; they share
 * vu0_normalize4 because gcc merges asm tails only when they come from the same source line. */
void nico_calcWormGenealogicalNodeHeadBase(WormCtrl *m)
{
    Vec4 dir;
    int id = m->id;
    WormWork *wk = (WormWork *)(((int)GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);

    D_0017B8C8 = 0;
    wk->node[0].position.q = *(s128 *)(m->mtx[m->idx] + 0x30);
    if (wk->unk1298 != 0) {
        vu0_sub3(&dir, &wk->node[D_0017B8C8].position, &wk->node[D_0017B8C8 + 1].position);
        vu0_unit3(&dir);
        if (0.0f <= wk->bankInterpSec) {
            Vec4 fwd;
            register int *n REGPIN("$20");
            ObjLayout *lay = GetLayoutClass(id);
            float t = wk->bankInterpSec;
            float len = vu0_length3b(lay->vel);
            float ratio = vu0_length3b(m->motion->mtx[m->idx] + 0x10) * lay->scale[2] / len;

            if (!(0.0f < len))
                ratio = t * 10.0f;
            n = &D_0017B8C8;
            vu0_axisZ(&fwd, &wk->rot[*n]);
            if (t < ratio)
                t = ratio;
            if (wk->attainX != 0) {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.f190);
                GetQuaternionByAxisDirZX(&q, &fwd, &wk->attainVector);
                slerpTo(&wk->rot[*n], &q, t);
            } else if (0.98f < absf(vu0_dot3(&fwd, &YUnitVector))) {
                Vec4 e;

                GetEulerYXZFromQuaternion(&e, &wk->rot[*n]);
                e.f[2] = getValueInterp(e.f[2], 0.0f, t, gcGlobalVar.f190);
                GetQuaternionByEulerYXZ(&wk->rot[*n], e.f[0], e.f[1], e.f[2]);
            } else {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.f190);
                GetQuaternionByAxisDirZY(&q, &fwd, &YUnitVector);
                {
                    register char *b REGPIN("$2") = (char *)((D_0017B8C8 << 4) + (int)wk);

                    slerpTo2((Vec4 *)(b + 0xA20), &q, t);
                }
            }
        }
        vu0_axisY(&B_001A5B50, &wk->rot[D_0017B8C8]);
        GetQuaternionByAxisDirZY(&m->rot[m->idx], &dir, &B_001A5B50);
        wk->attainX = 0;
    } else {
        vu0_clear(&wk->attainVector);
        wk->attainX = 0;
    }
    {
        int *n = &D_0017B8C8;

        ASM_BARRIER("" : : "r"(n));
        wk->rot[*n].q = m->rot[m->idx].q;
        vu0_normalize4(&wk->rot[*n]);
    }
    GetMotionMatrixOfTargetFromRoot(m->mtx, m->xC, m->motion, m->rot, m->xB4, m->xB8, m->idx);
}

/* Restarts a worm's trail from the poses of its 32 IK joints, the last joint first. */
void nico_restartWormGenealogicalNodeFromOtherIK(WormCtrl *ctrl)
{
    WormWork *w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(ctrl->id) + 0x41B3) & ~0xF);
    Vec4 dir;
    int i;

    for (i = 0; i < 32; i++) {
        vu0_axisY(&dir, (Vec4 *)((char *)w + (32 - i) * 0x10 + 0xA20));
        pushTrail(&w->trail, (Vec4 *)((char *)w + (32 - i) * 0x50 + 0x10), &dir);
    }
    w->unk1298 = 1;
}

/* The float goes third here, which sets up the arguments in the Original's order. */
typedef int (*TrailSample)(void *, void *, float, void *, void *);
/* turnWormJoint with its turn limit first, for the same reason. */
typedef void (*NodeFallback)(float, void *, void *, void *, void *, void *, void *, void *);

/* A following joint of a worm: placed on the head's trail, else moved by its own dynamics. */
void nico_calcWormGenealogicalNodeNextBase(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    char sp[0x20] __attribute__((aligned(16)));
    int s2 = *(int *)m;
    char *wk = (char *)(((int)GetSCRCharaAIWorkPtr(s2) + 0x41B3) & ~0xF);
    ObjLayout *lay;
    float len;

    if (*(signed char *)(wk + 0x1298) != 0) {
        register char *b10 REGPIN("$2") = *(char **)(m + 0x10);
        register int ix REGPIN("$3") = *(int *)(m + 0x14);
        register char *src REGPIN("$3");
        src = (char *)((ix << 6) + (int)*(char **)(b10 + 8)) + 0x10;
        len = vu0_length3b(src);
        lay = GetLayoutClass(s2);
        if (PORT_sampleTrail_1(sp, sp + 0x10, len * lay->scale[2], wk + 0x12A0, wk +
                D_0017B8C8 * 0x50 + 0x10)) {
            PORT_turnWormJoint_2(180.0f, (wk + D_0017B8C8 * 0x50) + 0x10, ctrl, (wk +
                    D_0017B8C8 * 0x50) - 0x40,
                          (char *)&((char (*)[0x40])*(char **)(m + 8))[*(int *)(m + 0x14)] + 0x30,
                          wk + D_0017B8C8 * 0x10 + 0xA10, sp, sp + 0x10);
        } else {
            { register char *e REGPIN("$9") = wk + D_0017B8C8 * 0x50;
            PORT_turnWormJoint_2(*(float *)(e + 0x40), e + 0x10, ctrl, e - 0x40,
                          (char *)&((char (*)[0x40])*(char **)(m + 8))[*(int *)(m + 0x14)] + 0x30,
                          wk + D_0017B8C8 * 0x10 + 0xA10, e + 0x60, 0); }
        }
        vu0_quatMul(wk + D_0017B8C8 * 0x10 + 0xA20, wk + D_0017B8C8 * 0x10 + 0xA10, (char *)&((s128 *)*(char **)(m +
                4))[*(int *)(m + 0x14)]);
        vu0_normalize4((char *)(D_0017B8C8 * 0x10 + (int)wk) + 0xA20);
    } else {
        *(s128 *)(wk + D_0017B8C8 * 0x50 + 0x10) = *(s128 *)((char *)&((char (*)[0x40])*(char **)(m +
                8))[*(int *)(m + 0x14)] + 0x30);
        ASM_BARRIER_VOLATILE("" ::: "memory");
        { register char *sp2 REGPIN("$3") = (char *)((*(int *)(m + 0x14) << 4) + (int)*(char **)(m + 0xC));
          *(s128 *)(wk + D_0017B8C8 * 0x10 + 0xA20) = *(s128 *)sp2; }
    }
}

/* Head of a worm that follows: records its trail, or restarts it from the model's pose. */
void nico_calcWormGenealogicalNodeHead(WormCtrl *arg)
{
    register int scratch REGPIN("$10");
    WormWork *w;
    int i;

    w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(arg->id) + 0x41B3) & ~0xF);

    /* Reserve t2 across the test on the call path. That makes ee-gcc
       annul the counter address load in the delay slot on that path.
       The empty constraints emit no code and no C value depends on t2. */
    ASM_BARRIER_VOLATILE("" : "=r"(scratch) : "r"(arg));
    if (w->unk1298 != 0) {
        ASM_BARRIER_VOLATILE("" : : "r"(scratch));
        nico_calcWormGenealogicalNodeHeadBase(arg);
        recordTrail(&w->trail, &w->node[1].position, &B_001A5B50);
    } else {
        D_0017B8C8 = 0;
        w->node[0].position.q = *(s128 *)((char *)arg->mtx + arg->idx * 0x40 + 0x30);
        w->rot[D_0017B8C8].q = *(s128 *)((char *)arg->xC + arg->idx * 0x10);
    }

    if (w->unk129B != 0) {
        WormNode *n;
        Spring *s;
        int j;

        i = D_0017B8C8;
        n = (WormNode *)(i * sizeof(WormNode) + (int)w);

        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
        s = w->seg;
        for (j = 0x1F; j >= 0; j--) {
            *(int *)&s->f8 = 0;
            *(int *)&s->fC = 0;
            *(int *)&s->f10 = 0;
            *(int *)&s->f14 = 0;
            s++;
        }
        w->unk1299 = 0;
    }
    D_0017B8C8++;
}

/* Tail of a worm. The empty asm between the two matrix asm statements fills an issue slot,
 * which orders the address setup after them as in the Original. */
void nico_calcWormGenealogicalNodeTailBase(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    int id = *(int *)m;
    WormWork *wk = aiWork(id);
    ObjLayout *lay = GetLayoutClass(id);
    WormWork *wk2;

    {
        float mtx[16] __attribute__((aligned(16)));
        F4 v = { 0.0f, 0.0f, -1.0f, 1.0f };
        WormWork *p = wk;

        quatPosToMatrixGap(mtx, (float *)&p->rot[D_0017B8C8], (float *)&p->node[D_0017B8C8].position);
        vu0_apply(&p->node[D_0017B8C8 + 1].position, mtx, (float *)&v);
    }
    vu0_clear(D_0017B8C8 * 0x10 + (int)wk + 0xA30);
    wk2 = aiWork(*(int *)m);
    nico_calcWormGenealogicalNodeNextBase(ctrl);
    if (wk2->unk129B != 0) {
        int i = D_0017B8C8;
        WormNode *n = (WormNode *)(i * (int)sizeof(WormNode) + (int)wk2);

        n->velocity.q = ZeroVector.q;
        wk2->lastPos[i].q = n->position.q;
        wk2->a[i] = 0;
        wk2->b[i] = 0;
        wk2->c[i] = 0;
    }
    D_0017B8C8++;
    if (wk->unk1298 == 0) {
        float dir[4] __attribute__((aligned(16)));

        vu0_sub4(dir, &wk->node[0].position, &wk->node[1].position);
        vu0_unit3(dir);
        dir[3] = 1.0f;
        GetQuaternionByAxisDirZY((void *)lay->worldQuat, dir, &YUnitVector);
    }
    vu0_normalize4((void *)lay->worldQuat);
}

/* A joint falling under its own dynamics: gravity, water surface, collision and bouncing. */
static void dropWormJoint(void *node, WormCtrl *arg, int id, WormWork *w, WormNode *e, char *fp, int flag)
{
    V4 p10;
    V4 p20;
    V4 p30;
    char *sp;
    Spring *s;
    int r;
    unsigned int was;
    float dt;

    *(s128 *)p30 = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
    sp = (char *)w->seg;
    s = (Spring *)sp + D_0017B8C8;
    dt = gcGlobalVar.f190;
    p30[1] += 100.0f;
    r = clipNotWater(p30, &e[D_0017B8C8 + 1].position.f[0]);
    was = ((char *)(D_0017B8C8 + (int)w))[0xEA0];
    if (w->unk1299 == 0) {
        float hi = e[D_0017B8C8 + 1].position.f[1];
        float lo = e[D_0017B8C8].position.f[1];
        float d = hi - lo;
        float lim = gcGlobalVar.f190 * 9.8f;
        if (d < 0.0f ? lim < -d : lim < d) {
            if (d < 0.0f)
                d = -lim;
            else
                d = lim;
            d = hi - d;
        } else
            d = lo;
        e[D_0017B8C8 + 1].position.f[1] = d;
    } else if (r == 0) {
        if (was == 0) {
            e[D_0017B8C8 + 1].position.f[1] += *(float *)(sp + 0x384) * dt;
        } else {
            goto block;
        }
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float g, a, v;
    block:
        g = gcGlobalVar.f190;
        a = *(float *)(sp + 0x384) * g;
        v = a;
        if (r != 0) {
            v = 0.0f;
            s->f10 = 0.0f;
            s->fC = 0.0f;
        }
        if (s->n18 <= 0) {
            s->f10 = 0.0f;
            s->f8 = 0.0f;
            s->fC = a * s->f14;
        } else {
            float n = s->f10 * g + v;
            s->fC *= g;
            s->f8 *= g;
            s->f10 = n;
            if (n < a)
                s->f10 = a;
            s->f10 *= 0.98999995f;
        }
        if (r == 0)
            e[D_0017B8C8 + 1].position.f[1] += s->fC;
    }
    {
        V4 diff;
        char *p10;
        int idx;
        ObjLayout *lay;
        float l1, l2, lim;
        vu0_sub4(diff, &e[D_0017B8C8 + 1].position.f[0], &e[D_0017B8C8].position.f[0]);
        p10 = (char *)arg->motion;
        idx = arg->idx;
        lay = GetLayoutClass(id);
        vu0_mul3(p30, *(char **)(p10 + 8) + idx * 0x40 + 0x10, lay->scale);
        l1 = vu0_length3(p30);
        l2 = vu0_length3(diff);
        lim = l1 + (l2 - l1) * 0.149999992f;
        if (l2 < lim) {
            vu0_mulBy3(diff, l2 / lim);
            vu0_add3(&e[D_0017B8C8 + 1].position.f[0], &e[D_0017B8C8].position.f[0], diff);
        }
    }
    *(s128 *)p10 = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
    *(s128 *)p20 = *(s128 *)((char *)w + D_0017B8C8 * 0x10 + 0xC30);
    if (D_0017B8C8 % 6 == 0)
        charrootdyn_getCollisionDB(fp + 0xE20, *(char **)(fp + 0xE38) + *(short *)(fp + 0x370) * 4, id,
                &e[D_0017B8C8].position.f[0],
                                   (char *)w + D_0017B8C8 * 0x10 + 0xC20, w->length, *(int *)(fp + 0x1C0));
    if (clipNotWater(p20, p10) != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w->unk1299 = 1;
    } else if (r != 0) {
        ((char *)(D_0017B8C8 + (int)w))[0xEA0] = 1;
        w->unk1299 = 1;
        ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
    }
    if (((char *)(D_0017B8C8 + (int)w))[0xEA0] != 0) {
        float f10;
        float m;
        if (r == 0) {
            char slide[0x80];
            if (SlideCollisionFinder4DCB(slide, p20, p10, fp + 0xE20, 0, coliJudgeNotWater, 0, 0.02f, 0.01f) != 0) {
                s128 q = *(s128 *)slide;

                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 1;
                *(s128 *)&e[D_0017B8C8 + 1].position.f[0] = q;
                ((WormWork *)w)->f[D_0017B8C8] *= 0.75f;
                if (was == 0) {
                    springStart(s, e[D_0017B8C8 + 1].position.f[1], *(float *)(slide + 0x14), *(float *)(sp + 0x380),
                            *(float *)(sp + 0x388), gcGlobalVar.f190);
                    *(float *)((char *)w + D_0017B8C8 * 4 + 0xE20) = 0.95f;
                } else {
                    springBounce(s, e[D_0017B8C8 + 1].position.f[1], *(float *)(slide + 0x14), gcGlobalVar.f190);
                }
            } else {
                ((char *)(D_0017B8C8 + (int)w))[0xEC0] = 0;
            }
            if (vu0_dist3(&e[D_0017B8C8 + 1].position.f[0], (char *)w + D_0017B8C8 * 0x10 +
                    0xC30) * gcGlobalVar.f194 < 0.39999998f)
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 1;
            else
                ((char *)(D_0017B8C8 + (int)w))[0xEE0] = 0;
        }
        f10 = s->f10;
        m = (s->fC + f10) * gcGlobalVar.f194;
        s->f10 = f10 * gcGlobalVar.f194;
        s->fC = m;
        s->f8 = m;
    }
    *(s128 *)((char *)w + D_0017B8C8 * 0x10 + 0xC30) = *(s128 *)&e[D_0017B8C8 + 1].position.f[0];
}

/* Head of a falling worm. The register pins reproduce the Original's argument and address setup, and
 * pinning the tail counter keeps the two D_0017B8C8 increments from being cross-jumped. */
void nico_calcWormGenealogicalNodeDownHead(WormCtrl *ctrl)
{
    char *m = (char *)ctrl;
    char sp[0x20] __attribute__((aligned(16)));
    int s2 = *(int *)m;
    WormWork *wk = (WormWork *)(((int)GetSCRCharaAIWorkPtr(s2) + 0x41B3) & ~0xF);
    char *cc;
    char *e;
    int idx;

    wk->unk129B = 1;
    D_0017B8C8 = 0;
    vu0_axisY(sp, wk->rot);
    if (wk->unk129A == 0) {
        {
        register char * pa1 REGPIN("$5");
        register int pa2 REGPIN("$6");
        register char * pa3 REGPIN("$7");
        register char * pt0 REGPIN("$8");
        cc = GetCharacterClass(s2);
        {
        register int i0 REGPIN("$2") = D_0017B8C8;
        register char *e0 REGPIN("$4");
        pa1 = m; pa2 = s2;
        e0 = (char *)wk + i0 * 0x50;
        *(s128 *)((char *)wk + i0 * 0x10 + 0xC20) = *(s128 *)(e0 + 0x10);
        e = e0;
        }
        pa3 = wk; pt0 = wk;
        *(s128 *)((char *)wk + D_0017B8C8 * 0x50 + 0x10) = *(s128 *)((char *)((*(int *)(m + 0x14) << 6) + *(int *)(m + 8)) +
                0x30);
        dropWormJoint(e + 0x70, (WormCtrl *)pa1, pa2, pa3, (WormNode *)pt0, cc, 1);
        }
        idx = D_0017B8C8;
        e = (char *)(idx * 0x50 + (int)wk);
        vu0_sub3(sp + 0x10, e + 0x10, e + 0x60);
        vu0_unit3(sp + 0x10);
        GetQuaternionByAxisDirZY((char *)*(int *)(m + 4) + *(int *)(m + 0x14) * 0x10, sp + 0x10, sp);
        GetMotionMatrix(*(int *)(m + 8), *(int *)(m + 0xC), *(int *)(m + 0x10), *(int *)(m + 4), *(int *)(m + 0xB4),
                *(int *)(m + 0xB8));
        { int dd = D_0017B8C8; register int o2 REGPIN("$2") = *(int *)(m + 0x14);
        o2 = o2 * 0x10;
        o2 = o2 + *(int *)(m + 4);
        *(s128 *)((char *)wk + dd * 0x10 + 0xA20) = *(s128 *)o2; }
        { register int i2 REGPIN("$2") = D_0017B8C8;
        i2 = i2 * 0x10;
        e = (char *)(i2 + (int)wk) + 0xA20; }
        vu0_normalize4(e);
        { register int n REGPIN("$3") = D_0017B8C8; D_0017B8CC = 0; D_0017B8C8 = n + 1; }
        return;
    }
    nico_calcWormGenealogicalNodeHeadBase(ctrl);
    D_0017B8C8 += 1;
}

/* A following joint of a falling worm. */
void nico_calcWormGenealogicalNodeDownNext(WormCtrl *arg)
{
    int obj;
    WormWork *w;
    char *cls;
    WormNode *n;
    Vec4 *p;

    obj = arg->id;
    w = (char *)(((int)GetSCRCharaAIWorkPtr(obj) + 0x41B3) & ~0xF);
    cls = GetCharacterClass(obj);
    p = &((WormNode *)w)[D_0017B8C8 + 1].velocity;
    if (w->unk129A == 0) {
        dropWormJoint(p, arg, obj, w, (WormNode *)w, cls, 0);
        n = (WormNode *)(char *)w + D_0017B8C8;
        turnWormJoint(&n->position, arg, &n[-1].position, (char *)arg->mtx + arg->idx * 64 + 0x30,
                      (s128 *)&w->attainVector + D_0017B8C8, &n[1].position, 0, n->parameter);
        vu0_quatMul((float *)((s128 *)(w->rot) + D_0017B8C8), (float *)((s128 *)&w->attainVector + D_0017B8C8), (float *)(arg->rot + arg->idx));
        vu0_normalize4((s128 *)(w->rot) + D_0017B8C8);
        D_0017B8C8++;
    } else {
        nico_calcWormGenealogicalNodeNextBase(arg);
        D_0017B8C8++;
    }
}

/* The worm work inside a character's AI work, 16-byte aligned. */
void *getWormIKWork(int actor)
{
    return (void *)(((int)GetSCRCharaAIWorkPtr(actor) + 0x41B3) & ~0xF);
}

/* Gravity and bounce of the falling joints. */
void setWormIKBoundDynamics(WormWork *w, float f1, float f2, float f3)
{
    w->bounceRate = f1;
    w->gravity = f2;
    w->bounceRatio = f3;
}

/* Sets the turn limit of all 32 joints. */
void setWormIKNodeLimit(WormWork *w, float limit)
{
    int i;
    char *p = (char *)w + 0x9F0;

    for (i = 31; i >= 0; i--) {
        *(float *)p = limit;
        p -= 0x50;
    }
}

/* Sets how long the head takes to bank. */
void setWormIKBankInterpSec(WormWork *w, float sec)
{
    w->bankInterpSec = sec;
}

/* Makes the head bank towards a fixed X vector. */
void setWormIKAttainXVector(WormWork *w, Vec4 *v)
{
    w->attainX = 1;
    w->attainVector.q = v->q;
}

/* Collision filter: every surface but water. */
int coliJudgeNotWater(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C00) != 0x4400;
}

/* Makes the next head update restart from the model's pose. */
void nico_restartWormGenealogicalNodeFromDemo(WormCtrl *ctrl)
{
    (*(signed char *)((char *)((((int)GetSCRCharaAIWorkPtr(ctrl->id) + 0x41B3) & ~0xF)) + 0x1298)) = 0;
}

/* A following joint, saving its start state on the first frame. */
void nico_calcWormGenealogicalNodeNext(WormCtrl *arg)
{
    WormWork *w;
    int i;

    w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(arg->id) + 0x41B3) & ~0xF);
    nico_calcWormGenealogicalNodeNextBase(arg);
    if (w->unk129B != 0) {
        WormNode *n;

        i = D_0017B8C8;
        n = (WormNode *)(i * 0x50 + (int)w);

        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
    }
    D_0017B8C8++;
}

/* The last joint; on the first frame also records the joint count. */
void nico_calcWormGenealogicalNodeTail(WormCtrl *a)
{
    WormWork *w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(a->id) + 0x41B3) & ~0xF);
    signed char flag = w->unk129B;

    nico_calcWormGenealogicalNodeTailBase(a);
    w->unk129B = 0;
    if (flag != 0) {
        int i = D_0017B8C8;
        int c;
        WormNode *n = (WormNode *)(i * 0x50 + (int)w);
        n->velocity.q = ZeroVector.q;
        w->lastPos[i].q = n->position.q;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
        w->unk1298 = 1;
        c = D_0017B8C8;
        w->unk129A = 0;
        w->count = c;
    }
}

/* The last joint of a falling worm; flags the worm once every joint has settled. */
void nico_calcWormGenealogicalNodeDownTail(WormCtrl *a)
{
    WormWork *w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(a->id) + 0x41B3) & ~0xF);
    int ok;
    int i;

    nico_calcWormGenealogicalNodeTailBase(a);
    ok = 1;
    for (i = 1; i < w->count - 2; i++) {
        if (((signed char *)((char *)w + 0xEE0))[i] == 0)
            ok = 0;
    }
    if (ok)
        w->unk129A = 1;
}

/* Passes its argument straight on. */
void nico_calcWormGenealogicalNodeDownNextLast(WormCtrl *arg)
{
    nico_calcWormGenealogicalNodeDownNext(arg);
}
