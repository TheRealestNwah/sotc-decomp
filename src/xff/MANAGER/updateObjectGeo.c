/* Places a layout object from its geometry entry: takes the coordinates of a target node, applies scale and visibility, and mirrors the entry into the layout class. Needs -fno-strict-aliasing. The empty asm after quatMul evens out two live ranges ($s7/$fp); the $2 clobber in isVisible keeps gcc from making the mode branch likely. */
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
                         : : "r"(dst0), "r"(qq) : "memory");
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
extern void SetLayoutClassScaleElem(char *, Vec4 *, int);
static inline void calcNodeCoord(Vec4 *offv, Vec4 *pos, Vec4 *rot, void *target, int node, void *offq, char *lc, char *g)
{
    Vec4 m[4];
    Vec4 q;
    Vec4 p;
    Vec4 sc;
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
        quatMatrix(m, &q, &p);
    }
    quatMul(rot, quat, offq);
    quatNormalize(rot, rot);
    __asm__("");
    applyMatrix(pos, mtx, offv);
    vecMul(&sc, GetLayoutClass(target) + 0x90, g + 0x20);
    SetLayoutClassScaleElem(lc, &sc, 1);
}

extern Vec4 ZeroVector;
extern void SetLayoutObjAccessSwitch(void *, int);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void EntryChildGroupManagerObj(void *, void *, void *);
extern void FlushCollisionWork(void *);
extern char *iosgluGetCameraContext(void);
extern int ClipPoint(void *, void *);
extern char D_00091170[];

static inline int isVisible(void *pos, int mode)
{
    int vis = 1;
    int clip = ClipPoint(pos, iosgluGetCameraContext() + 0x5A0);

    if (mode == 2) {
        __asm__("" : : : "$2");
        if (clip != 0)
            vis = 0;
    } else {
        int below = mode < 3;

        __asm__("" : : "r"(below));
        return 1;
    }
    return vis;
}

void updateObjectGeo(void *obj, void *target, int node, char *geo, int d, int unk8, int flag, float f)
{
    char *g = geo + 0x10;
    char *tl = GetLayoutClass(target);
    char *lc = GetLayoutClass(obj);
    char *e;

    SetLayoutObjAccessSwitch(obj, tl[0x1B8]);
    UpdateLayoutClassPastSimpleGeometry(lc);
    {
        void *offq = geo + 0x20;
        Vec4 *offv = (Vec4 *)(geo + 0x10);
        Vec4 *rot = *(Vec4 **)(lc + 0x13C);
        Vec4 *pos = *(Vec4 **)(lc + 0x134);
        calcNodeCoord(offv, pos, rot, target, node, offq, lc, g);
    }
    UpdateLayoutClassSimpleGeometry(lc, f);
    if (*(char **)(lc + 0x144) != 0)
        *(float *)(*(char **)(lc + 0x144) + 0x244) = *(float *)(g + 0x30);
    if (*(int *)(lc + 0x184) != 0) {
        if (flag == 0) {
            if (lc[0x1BB] != 0) {
                if (0.0f < *(float *)(g + 0x30)) {
                    lc[0x1BB] = 0;
                    EntryChildGroupManagerObj(target, lc + 0x10C, D_00091170);
                }
            } else if (*(float *)(g + 0x30) == 0.0f) {
                lc[0x1BB] = 1;
            }
        } else {
            lc[0x1BB] = 1;
        }
        FlushCollisionWork(obj);
    } else {
        *(s128 *)(lc + 0x30) = ZeroVector.q;
    }
    if ((lc[0x1B7] = *(unsigned char *)(g + 0x38)) == 0)
        goto skip;
    {
        int mode = lc[0x1B6];
        ((Vec4 *)(lc + 0x40))->q = ((Vec4 *)g)->q;
        ((Vec4 *)(lc + 0x40))->f[0] = -((Vec4 *)(lc + 0x40))->f[0];
        ((Vec4 *)(lc + 0x40))->f[2] = -((Vec4 *)(lc + 0x40))->f[2];
        *(s128 *)(lc + 0x80) = *(s128 *)(g + 0x10);
        e = *(char **)(tl + 0x134);
        SetLayoutObjAccessSwitch(obj, isVisible(e, mode));
    }
skip:
    if ((lc[0x1B6] = *(unsigned char *)(g + 0x34)) != 0)
        *(s128 *)(lc + 0x80) = *(s128 *)(g + 0x10);
}
