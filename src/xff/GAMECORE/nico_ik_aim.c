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
extern int *DldSysUndefSymbol;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 r[4];
} Mat;
typedef struct {
    char pad[0x20];
    Vec4 q;
    char pad30[8];
    int parent;
    int pad3C;
} Node;
typedef struct {
    int obj;
    Vec4 *q;
    char *base;
    Vec4 *cur;
    struct {
        int pad[2];
        Node *nodes;
    } *sk;
    int idx;
    unsigned int *h;
} IkTarget;

extern void convert_from_quater_to_rotXYZ_direct_motion_ik_base(float *, void *, int);
extern void convert_from_rotXYZ_to_quater_direct_motion_ik_base(void *, float *, int);

typedef struct {
    float pad0;
    float min;
    float max;
    char pad[0x1C];
} Limit;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static const Vec4 RO_0017D0F0 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };
static const Vec4 RO_0017D100 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern int GetSkeletonFocusNode(char *);
extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, int, int, int);
extern void GetCharacterClassNodeQuaternionPos(Vec4 **, Vec4 **, char *, int, int);
extern void GetTargetLookAtQuaternionOnBase(int, int, Vec4 *, char *, Vec4 *, Vec4 *, int, const Vec4 *, int, const Vec4 *);

static inline void quatToDir(Vec4 *out, Vec4 *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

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

static inline void matInverse(Mat *dst, Mat *src)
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

static inline void matApply(Vec4 *out, Mat *m, Vec4 *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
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

static inline void quatConj(Vec4 *d, Vec4 *a)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(d), "r"(a) : "memory");
}

static inline void getGlobalRest(Vec4 *out, IkTarget *ik, int obj, int idx)
{
    if (ik->sk->nodes[idx].parent == -1) {
        char *lay = GetLayoutClass(obj);
        quatMul(out, *(Vec4 **)(lay + 0x13C), &ik->sk->nodes[ik->idx].q);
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
    quatToDir(&dir, &q);
    GetCharacterClassNodeQuaternionPos(&pq, &pp, GetCharacterClass(obj), ik->idx, 0);
    quatToMat(&u.a.m, pq, pp);
    matInverse(&u.a.inv, &u.a.m);
    matApply(&ldir, &u.a.inv, &dir);
    matApply(&lpos, &u.a.inv, &p);
    getGlobalRest(&u.b.q, ik, ik->obj, ik->idx);
    quatConj(&u.b.n, &ik->q[ik->idx]);
    quatMul(&u.b.r, &ik->cur[ik->idx], &u.b.n);
    quatMul(&u.b.r, &u.b.r, &u.b.q);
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

static inline void normalize4(void *v)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v) : "memory");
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
    char *cc = GetCharacterClass(ik->obj);
    int idx = ik->idx;
    float *w = (float *)*(char **)(cc + 0x320) + idx;

    new_var = &ik;
    if (open) {
        getGlobalRest(&q, ik, (*new_var)->obj, idx);
        func_0003BEB8(&lim, dldResolve(ik->h), base);
        quatMul(*(Vec4 **)(cc + 0x328) + idx, &q, &lim);
        *w += rate * 0.5f;
        *w = *w <= 1.0f ? *w : 1.0f;
    } else {
        *w -= rate * 0.5f;
        *w = *w >= 0.0f ? *w : 0.0f;
    }
    cur = (Vec4 *)((ik->idx << 4) + (int)ik->q);
    src = (Vec4 *)((idx << 4) + *(int *)(cc + 0x328));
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
    normalize4(&ik->q[ik->idx]);
    ((float *)*(char **)(cc + 0x324))[idx] = 2.0f;
}
