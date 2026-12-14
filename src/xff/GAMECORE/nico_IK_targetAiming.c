/* Parked: 166 differing words, one word longer than the Original (259 words). Aims an IK
   node at the skeleton's focus node: builds the node's matrix from its quaternion and position
   (translation row in the same asm, so both pointers load first), inverts it, takes the focus
   direction and position into node space, combines the global rest rotation (getGlobalRest,
   as in nico_IK_setTargetQFromSkeletonRestWithLimit) with the current and target rotations,
   and calls GetTargetLookAtQuaternionOnBase. From an archived draft at 200. Remaining: obj
   stays live in a callee-saved register through getGlobalRest (one extra $s6 save; passing
   ik->obj instead gives 185), and the matrix pointer is rematerialized instead of kept in $s0. */
#ifdef NONMATCHING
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

static const Vec4 RO_0017D0F0 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };
static const Vec4 RO_0017D100 = { .f = { -0.0f, 1.0f, -0.0f, 0.0f } };

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern int GetSkeletonFocusNode(char *);
extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, int, int, int);
extern void GetCharacterClassNodeQuaternionPos(Vec4 **, Vec4 **, char *, int, int);
extern void GetTargetLookAtQuaternionOnBase(int, int, Vec4 *, char *, Vec4 *, Vec4 *, int, const Vec4 *, int, const Vec4 *);

static inline char *dldResolve(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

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
                         : : "r"(m), "r"(q), "r"(p) : "memory");
}

static inline void setTrans(Mat *m, Vec4 *p)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(p) : "memory");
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
                         : : "r"(out), "r"(m), "r"(v));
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

    node = GetSkeletonFocusNode(dldResolve(ik->h) + 0x5C);
    obj = ik->obj;
    GetMotionNodeQuaternionPos(&q, &p, obj, node, 0);
    quatToDir(&dir, &q);
    GetCharacterClassNodeQuaternionPos(&pq, &pp, GetCharacterClass(obj), ik->idx, 0);
    quatToMat(&u.a.m, pq, pp);
    matInverse(&u.a.inv, &u.a.m);
    matApply(&ldir, &u.a.inv, &dir);
    matApply(&lpos, &u.a.inv, &p);
    getGlobalRest(&u.b.q, ik, obj, ik->idx);
    quatConj(&u.b.n, &ik->q[ik->idx]);
    quatMul(&u.b.r, &ik->cur[ik->idx], &u.b.n);
    quatMul(&u.b.r, &u.b.r, &u.b.q);
    GetTargetLookAtQuaternionOnBase(base, arg2, &u.b.r, ik->base + ik->idx * 64 + 0x30, &lpos, &ldir, 0, &RO_0017D0F0, 0, &RO_0017D100);
}
#endif
