/* Head of a worm: turns the current node's rotation from its X or Y axis, then builds the
 * head's target matrices. The two slerps differ only in the registers their pointers are
 * pinned to, so gcc keeps two copies; they share quatNormalize because gcc merges asm tails
 * only when they come from the same source line. Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { char pad0[0x10]; Vec4 pos; Vec4 vel; char pad30[0x20]; } WormNode;
typedef struct {
    WormNode node[32];
    int xA00;
    char padA04[0xC];
    Vec4 baseRot;
    Vec4 rot[32];
    char padC20[0x128C - 0xC20];
    float x128C;
    char pad1290[8];
    signed char x1298;
} WormWork;
typedef struct { char pad0[8]; char (*mtx)[0x40]; } BaseMotion;
typedef struct {
    int id;
    Vec4 *rot;
    char (*mtx)[0x40];
    void *xC;
    BaseMotion *x10;
    int idx;
    char pad18[0xB4 - 0x18];
    int xB4;
    int xB8;
} HeadCtrl;

extern int D_0017B8C8;
extern Vec4 B_001A5B50;
extern Vec4 YUnitVector;
extern struct { char pad0[0x190]; float x190; } gcGlobalVar;
extern int GetSCRCharaAIWorkPtr(int);
extern char *GetLayoutClass(int);
extern float getRatioFromInterp(float, float);
extern float getValueInterp(float, float, float, float);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void GetQuaternionByAxisDirZX(void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetMotionMatrixOfTargetFromRoot(void *, void *, void *, void *, int, int, int);

static inline void vecSub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void quatNormalize(void *q)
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
                         : : "r"(q) : "memory");
}

static inline float vecLength(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline float dot3(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void axisZ(void *out, void *q)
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

static inline void axisY(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline float absf(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void slerpTo(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p __asm__("$6") = &c;
    Vec4 *dst = dst0;
    float r;
    float dv;

    c.q = dst->q;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
    }
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
    quatNormalize(dst);
}

static inline void slerpTo2(Vec4 *dst0, Vec4 *q, float t)
{
    Vec4 c;
    register Vec4 *p __asm__("$5") = &c;
    register Vec4 *dst __asm__("$4");
    float r;
    float dv;

    dst = dst0;
    __asm__("" : "+r"(dst));
    c.q = dst->q;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(q), "r"(p) : "$2");
    *(volatile float *)&dv = r;
    if (*(volatile int *)&dv < 0) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p), "r"(p), "r"(-1.0f) : "memory");
    }
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(dst), "r"(q), "r"(p), "f"(t) : "$8", "memory");
    quatNormalize(dst);
}

void nico_calcWormGenealogicalNodeHeadBase(HeadCtrl *m)
{
    Vec4 dir;
    int id = m->id;
    WormWork *wk = (WormWork *)((GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);

    D_0017B8C8 = 0;
    wk->node[0].pos.q = *(s128 *)(m->mtx[m->idx] + 0x30);
    if (wk->x1298 != 0) {
        vecSub(&dir, &wk->node[D_0017B8C8].pos, &wk->node[D_0017B8C8 + 1].pos);
        vecNormalize(&dir);
        if (0.0f <= wk->x128C) {
            Vec4 fwd;
            register int *n __asm__("$20");
            char *lay = GetLayoutClass(id);
            float t = wk->x128C;
            float len = vecLength(lay + 0x30);
            float ratio = vecLength(m->x10->mtx[m->idx] + 0x10) * *(float *)(lay + 0x98) / len;

            if (!(0.0f < len))
                ratio = t * 10.0f;
            n = &D_0017B8C8;
            axisZ(&fwd, &wk->rot[*n]);
            if (t < ratio)
                t = ratio;
            if (wk->xA00 != 0) {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.x190);
                GetQuaternionByAxisDirZX(&q, &fwd, &wk->baseRot);
                slerpTo(&wk->rot[*n], &q, t);
            } else if (0.98f < absf(dot3(&fwd, &YUnitVector))) {
                Vec4 e;

                GetEulerYXZFromQuaternion(&e, &wk->rot[*n]);
                e.f[2] = getValueInterp(e.f[2], 0.0f, t, gcGlobalVar.x190);
                GetQuaternionByEulerYXZ(&wk->rot[*n], e.f[0], e.f[1], e.f[2]);
            } else {
                Vec4 q;

                t = getRatioFromInterp(t, gcGlobalVar.x190);
                GetQuaternionByAxisDirZY(&q, &fwd, &YUnitVector);
                {
                    register char *b __asm__("$2") = (char *)((D_0017B8C8 << 4) + (int)wk);

                    slerpTo2((Vec4 *)(b + 0xA20), &q, t);
                }
            }
        }
        axisY(&B_001A5B50, &wk->rot[D_0017B8C8]);
        GetQuaternionByAxisDirZY(&m->rot[m->idx], &dir, &B_001A5B50);
        wk->xA00 = 0;
    } else {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&wk->baseRot) : "memory");
        wk->xA00 = 0;
    }
    {
        int *n = &D_0017B8C8;

        __asm__("" : : "r"(n));
        wk->rot[*n].q = m->rot[m->idx].q;
        quatNormalize(&wk->rot[*n]);
    }
    GetMotionMatrixOfTargetFromRoot(m->mtx, m->xC, m->x10, m->rot, m->xB4, m->xB8, m->idx);
}
