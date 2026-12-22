/* Places a wind box's layout at its target node, applies the X flip and the box scale, and kicks the
   wind emitter. The m/q/p and kick locals share one 6-quadword buffer w. Its address goes through an
   opaque copy (wp) so the axis-rotation call rebuilds it from $sp, as in the Original. */
typedef int s128 __attribute__((mode(TI)));
typedef union { float f[4]; s128 q; } Vec4;

extern char *GetLayoutClass(void *);
extern void GetMotionNodeQuaternionPosToolCoord(Vec4 *, Vec4 *, void *, int, int);

static inline void quatMatrix(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;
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
                         : : "r"(dst), "r"(qq) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(tt) : "memory");
}
static inline void quatMatrixQ(void *dst0, void *q, void *t)
{
    register void *dst asm("$3") = dst0;
    register void *qq asm("$2") = q;
    register void *tt asm("$4") = t;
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
                         : : "r"(dst), "r"(qq) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(tt) : "memory");
}

static inline void quatMul(void *dst, void *a, void *b)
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
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void quatNormalize(void *dst, void *a)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(dst), "r"(a) : "memory");
}

static inline void applyMatrix(void *dst, void *m, void *v)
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
                         : : "r"(dst), "r"(m), "r"(v) : "memory");
}

static inline void vecMulD(void *dst0, void *a0, void *b)
{
    register void *dst asm("$2") = dst0;
    register void *a asm("$3") = a0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}
static inline void vecMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}
static inline void calcNodeCoord(Vec4 *offv, Vec4 *pos, Vec4 *rot, void *target, int node, void *offq, Vec4 *m)
{
#define q m[4]
#define p m[5]
    Vec4 *mtx;
    Vec4 *quat;
    char *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = *(Vec4 **)(l + 0x154) + node;
        mtx = *(Vec4 **)(l + 0x15C) + node * 4;
    } else {
        quat = &q;
        mtx = m;
        GetMotionNodeQuaternionPosToolCoord(&q, &p, target, node, 1);
        quatMatrix(mtx, &q, &p);
    }
    quatMul(rot, quat, offq);
    quatNormalize(rot, rot);
    applyMatrix(pos, mtx, offv);
}
#undef q
#undef p

typedef struct { void *a; void *b; void *c; void *d; } WindParam;
extern Vec4 All1Vector;
extern Vec4 XUnitVector;
extern Vec4 IdentityQuaternion;
extern Vec4 ZeroPoint;
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, Vec4 *);
extern void SetGeometryPointerNodePosState(void *, void *, int, Vec4 *, Vec4 *);
extern int SequenceKickWindBox(int, WindParam *);

static inline void vscale(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void kick(void *obj, int handle, Vec4 *w)
{
    WindParam *p;
    char *layout;
    p = (WindParam *)&w[1];
    layout = GetLayoutClass(obj);
    p->a = layout + 0x1B8;
    ((WindParam *)&w[1])->c = layout + 0x40;
    ((WindParam *)&w[1])->d = layout + 0x44;
    ((WindParam *)&w[1])->b = layout + 0x48;
    SetGeometryPointerNodePosState(&w[2], obj, 0, &IdentityQuaternion, &ZeroPoint);
    SequenceKickWindBox(handle, p);
}

static void updateWindBoxGeo(void *obj, void *target, int node, char *geo, int handle, int flag)
{
    Vec4 v;
    Vec4 w[6];
    char *g = geo + 0x10;
    register char *lc asm("$17") = GetLayoutClass(obj);
    Vec4 *scale = &All1Vector;
    Vec4 *wp;

    if (target != 0) {
        char *l = GetLayoutClass(target);
        if (l != 0)
            scale = (Vec4 *)(l + 0x90);
    }
    vecMul(&v, g, scale);
    {
        register Vec4 *rot asm("$19");
        Vec4 *pos;
        rot = *(Vec4 **)(lc + 0x13C);
        __asm__("" : "+r"(rot));
        pos = *(Vec4 **)(lc + 0x134);
        {
            register char *oq asm("$30") = geo + 0x20;
            calcNodeCoord(&v, pos, rot, target, node, oq, w);
            wp = w;
            __asm__("" : "+r"(wp));
        }
    }
    {
        register Vec4 *axis __asm__("$6") = &XUnitVector;
        register Vec4 *arg __asm__("$4");
        void *q;

        __asm__("" : : "r"(axis));
        arg = w;
        q = *(void **)(lc + 0x13C);
        SetQuaternionByAxisRotateVWithNoRegularize(arg, -0x8000, axis);
        quatMul(q, q, wp);
    }
    {
        char *e = g + 0x40;
        char *d = lc + 0x90;
        vecMulD(d, e, scale);
        vscale(d, 2.0f);
    }
    ((Vec4 *)(lc + 0x40))->q = ((Vec4 *)(g + 0x20))->q;
    ((Vec4 *)(lc + 0x40))->f[1] = ((Vec4 *)(lc + 0x40))->f[1] / (((Vec4 *)(lc + 0x40))->f[0] * 0.5f);
    ((Vec4 *)(lc + 0x40))->f[1] = ((Vec4 *)(lc + 0x40))->f[1] / ((Vec4 *)(g + 0x40))->f[1];
    quatMatrixQ(*(void **)(lc + 0x158), *(void **)(lc + 0x13C), *(void **)(lc + 0x134));
    if (flag == 0 && g[0x30])
        kick(obj, handle, w);
}
