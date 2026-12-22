/* Places a particle object: follows either the camera-attached parent (func arg `other`) or a node of the target, rebuilds its matrix, then starts or stops the effect. The callbacks return int, which is why the Original never loads their address into $v0. */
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

extern Vec4 All1Vector;
extern Vec4 XUnitVector;
extern Vec4 IdentityQuaternion;
extern Vec4 ZeroPoint;
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, Vec4 *);
extern void SetGeometryPointerNodePosState(void *, void *, int, Vec4 *, Vec4 *);
extern int get_particle_camera_follow_attr_from_effect_id(int);
extern char *iosgluGetCameraContext(void);
extern int ClipPoint(void *, void *);

static inline void vecScale(void *dst, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(s) : "memory");
}

static inline int isVisible(void *pos, int mode)
{
    int vis = 1;
    int clip = ClipPoint(pos, iosgluGetCameraContext() + 0x5A0);

    if (mode == 2) {
        if (clip != 0)
            vis = 0;
    } else {
        int below = mode < 3;

        __asm__("" : : "r"(below));
        return 1;
    }
    return vis;
}

void updateParticleGeo(int p0, void *obj, int p2, void *target, int node, char *geo, void *other, int p7,
                       int id, int flag, int (*kickfn)(int, int, void *, int, void *),
                       int (*cb)(int, int, int))
{
    Vec4 w[7];
    char *tl = GetLayoutClass(target);
    char *lc = GetLayoutClass(obj);

    if (*(int *)(geo + 0x30) != 0 && other != 0) {
        char *ol = GetLayoutClass(other);
        int a = get_particle_camera_follow_attr_from_effect_id(id);
        if (a == 2 || a == 3)
            quatMul(*(void **)(lc + 0x13C), *(void **)(ol + 0x13C), geo + 0x10);
        if (a == 1 || a == 3) {
            vecScale(&w[0], geo, -1.0f);
            applyMatrix(*(void **)(lc + 0x134), *(void **)(ol + 0x158), &w[0]);
        }
        if (!isVisible(*(void **)(tl + 0x134), *(int *)(geo + 0x30)))
            return;
    } else {
        Vec4 *pos;
        Vec4 *rot = *(Vec4 **)(lc + 0x13C);
        pos = *(Vec4 **)(lc + 0x134);
        calcNodeCoord((Vec4 *)geo, pos, rot, target, node, geo + 0x10, &w[1]);
    }
    quatMatrix(*(void **)(lc + 0x158), *(void **)(lc + 0x13C), *(void **)(lc + 0x134));
    {
        Vec4 *sc = (Vec4 *)(lc + 0x90);
        char *f = geo + 0x20;
        if (flag != 0) {
            if (cb != 0) {
                if (0.5f < sc->f[0]) {
                    if (f[1] == 0)
                        cb(p7, id, 0);
                } else {
                    if (f[1] != 0)
                        cb(p7, id, 1);
                }
            }
        } else if (f[0] != 0) {
            register Vec4 *iq asm("$17");
            register Vec4 *zp asm("$18");
            register Vec4 *qq;
            {
                Vec4 *t = &w[5];
                __asm__("" : "+r"(t));
                qq = &w[4];
                SetQuaternionByAxisRotateVWithNoRegularize(t, -0x8000, &XUnitVector);
                __asm__("");
            }
            iq = &IdentityQuaternion;
            __asm__("" : "+r"(iq));
            zp = &ZeroPoint;
            __asm__("" : "+r"(zp));
            quatMul(qq, iq, &w[5]);
            SetGeometryPointerNodePosState(&w[0], obj, 0, qq, zp);
            kickfn(id, p2, target, p0, &w[0]);
        }
        sc->q = (f[1] != 0 ? &All1Vector : &ZeroPoint)->q;
    }
}
