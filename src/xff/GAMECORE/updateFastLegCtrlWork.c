/* Matched (758 words), needs -fno-strict-aliasing (config/ee_cflags.json). Fast-leg control update: sibling of updateHorseCtrlWork, with a reversed-walk frame, wall clipping and the attainment check. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct { float x, y, z, w; } v;
    s128 q;
} Vec;
typedef struct { long long a, b, c, d; } Blk;
typedef struct {
    char pad0[0xC];
    char *target;
    int x10;
    char *chr;
    char *obj;
    int *x1C;
    float mat[4][4] __attribute__((aligned(16)));
    float inv[4][4] __attribute__((aligned(16)));
    char padA0[4];
    float xA4;
    char padA8[4];
    float xAC;
    char padB0[0x10];
    float xC0;
    char padC4[4];
    int xC8;
    void *owner;
    Vec xD0;
    Vec xE0;
    Vec xF0;
    Vec x100;
    Vec x110;
    Vec x120;
    float x130;
    char pad134[0xC];
    float x140;
    int x144;
    int x148;
    int x14C;
    char pad150[0x10];
    Vec x160;
    float x170;
    char pad174[0xC];
    Blk x180;
    int x1A0;
    char pad1A4[0xC];
} Tmp;
typedef struct { char pad0[0x190]; float x190; char pad194[0x238 - 0x194]; char x238[1]; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern Vec fltMaxVector;
extern float RO_00181480;
extern float RO_00181484;
extern void _initBaseMoveTmpWork(void *, Tmp *, char *, char *);
extern void iosInverseMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern void SCRCharaTurnDirectInput(void *, float);
extern void SCRSetCharaRootTurnScaleRatio(void *, float);
extern float getValueInterp(float, float, float, float);
extern void _initMovePathWork(Tmp *, void *, float);
extern int _compPassagePos(Tmp *);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int, int);
extern void CalcFootVec(void *, void *, void *, void *);
extern float CalcDistancePointAndLine(void *, void *, void *);
extern int chkAttainExecLayout(char *, void *, void *, void *);
extern void setLockPassageWork(char *, int);
extern void _setAttainFlagBaseMoveWork(char *, int);
extern void forceSetWayFinish(char *);
static void func_00104F20(Tmp *);
static void func_00105498(Vec *, Vec *, int, int, int, int, Tmp *);
static void func_001065D0(Tmp *, int, int);
static void func_001071B0(char *);
static int func_001071F0(Tmp *);
static void func_00107250(Vec *, Tmp *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))

static inline float vlen(void *v)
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

static inline float xzlen(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void normalize3(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(v) : "memory");
}

static inline void quatToMatrix(float *out, float *quat)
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
                         : : "r"(out), "r"(quat));
}

static inline void unitRow(float *out)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out));
}

static inline void matInverse(float *dst, float *src)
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

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void vadd(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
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

static inline void matVec(void *d, void *m, void *v)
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
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline float dist3(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void matMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

void updateFastLegCtrlWork(void *th, char *ctrl, char *lay)
{
    Tmp w;
    union {
        float m[4][4];
        struct { Vec a, b, c; } v;
        Blk save;
    } u __attribute__((aligned(16)));
#define a u.v.a
#define b u.v.b
#define c u.v.c
    Tmp *p = &w;
    Tmp *q = &w;
    int arrived = 0;
    int key;

    _initBaseMoveTmpWork(th, p, ctrl, lay);
    {
        float *m = w.mat[0];
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        unitRow(m);
    }
    matInverse(q->mat[0], q->mat[0]);
    iosInverseMatrix(q->inv, q->mat);
    p->owner = ctrl;
    func_00104F20(p);
    if (p->x148 != 0) {
        float len = xzlen(&p->x100, &p->x110);
        float lim = F(lay, 0x3F4) + F(lay, 0x3E8);
        if (p->target == 0 || p->x10 != 0 || !(__builtin_fabsf(p->x130) <= 1.5707963f) || !(len < lim)) {
            iosUnitMatrix(u.m);
            u.m[2][2] = -1.0f;
            matMul(p->mat, u.m, p->mat);
            iosInverseMatrix(p->inv, p->mat);
            func_00104F20(p);
            p->x144 = 1;
        }
    }
    F(p->chr, 0x5E4) = 1.0f;
    SCRCharaTurnDirectInput(th, 0.0f);
    if (func_001071F0(p) != 0) {
        float s = F(ctrl, 0x110);
        s = (0.0f <= s && s <= 1.0f) ? s : 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, s);
    } else {
        F(ctrl, 0x110) = 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, 1.0f);
    }
    F(ctrl, 0x114) = getValueInterp(F(ctrl, 0x114), p->x140, 0.15f, gcGlobalVar.x190);
    _initMovePathWork(p, &p->xC0, F(ctrl, 0x88));
    key = I(ctrl, 0xF0);
    if (key != 0 && key != *p->x1C) {
        if (I(ctrl, 0xB4) == key || I(ctrl, 0xB8) == key)
            arrived = 1;
        I(ctrl, 0xF0) = 0;
    }
    if (_compPassagePos(p) != 0) {
        Q(ctrl, 0x10) = Q(p->target, 0);
        func_001071B0(ctrl);
    }
    if (F(ctrl, 0x70) == RO_00181480)
        F(ctrl, 0x70) = p->x130;
    if (I(ctrl, 4) == 0) {
        Q(ctrl, 0x10) = fltMaxVector.q;
        func_001071B0(ctrl);
        return;
    }
    if (p->target == 0)
        return;
    if (p->x10 != 0) {
        struct { char hit[0x40]; Vec at; } col __attribute__((aligned(16)));
        int flag;
        int ok;
        Vec *dir;
        Vec *cp;
        float xl, dt;
        int end;

        if (!(0.0f < p->xA4)) {
            func_001065D0(p, 0, 0);
            return;
        }
        flag = 0;
        func_00107250(&a, p);
        ok = 1;
        matVec(&b, p->inv, &a);
        if (ClipCollisionDirectCallBackDoubleSide(&col, P(p->obj, 0x134), &b, gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
            float len;

            matVec(&a, p->mat, &col.at);
            cp = &c;
            CalcFootVec(cp, &a, &p->x100, dir = &p->xD0);
            len = vlen(cp);
            if (F(p->chr, 0x3E4) <= len) {
                normalize3(cp);
                scale3(cp, cp, len - F(p->chr, 0x3E4));
                vadd(&a, &a, cp);
                a.v.w = 1.0f;
            } else {
                ok = 0;
                a.q = p->x100.q;
            }
            matVec(&b, p->inv, &a);
        } else {
            cp = &c;
            dir = &p->xD0;
        }
        if (I(p->chr, 0x750) == I(ctrl, 0x94))
            ok = 0;
        if (ok) {
            if (I(ctrl, 0xF4) == 0) {
                float dist = CalcDistancePointAndLine(&a, &p->x100, dir);
                if (dist <= p->xC0) {
                    if (F(ctrl, 0xE8) < F(ctrl, 0x114)) {
                        F(ctrl, 0xE8) = F(ctrl, 0x114);
                        Q(ctrl, 0x100) = b.q;
                    } else {
                        b.q = Q(ctrl, 0x100);
                        matVec(&a, p->mat, &b);
                    }
                    if (F(ctrl, 0xE4) < p->xAC)
                        F(ctrl, 0xE4) = p->xAC;
                    I(ctrl, 0xEC) = 0;
                } else {
                    float f5 = F(ctrl, 0xE8);
                    if (f5 == RO_00181484) {
                        CalcFootVec(cp, &a, &p->x100, dir);
                        scale3(cp, cp, (dist - p->xC0) / dist);
                        vadd(&a, &a, cp);
                        a.v.w = 1.0f;
                        matVec(&b, p->inv, &a);
                        flag = 1;
                        Q(ctrl, 0x100) = b.q;
                    } else {
                        b.q = Q(ctrl, 0x100);
                        matVec(&a, p->mat, &b);
                        if (f5 < F(ctrl, 0x114)) {
                            float f4 = F(ctrl, 0x114);
                            float f1 = F(ctrl, 0xEC);
                            float lim = f4 * f1 + (f5 - f4) / f1 * 0.5f * f1 * f1;
                            if (dist3(&b, P(p->obj, 0x134)) < lim * 1.05f) {
                                if (F(ctrl, 0xE4) < p->xAC * 1.05f || f5 * 1.25f < f4)
                                    flag = 1;
                            }
                        }
                    }
                }
            } else {
                b.q = Q(ctrl, 0x100);
                matVec(&a, p->mat, &b);
            }
        }
        vsub(cp, &a, &p->x110);
        c.v.y = 0.0f;
        xl = vlen(cp);
        scale3(cp, cp, 1.0f / xl);
        dt = dot3(cp, dir);
        end = I(ctrl, 0xF4);
        if (end != 0 || xl < F(lay, 0x3CC) || dt <= 0.0f || xl < F(ctrl, 0x114) * 0.16666666f || !ok) {
            if (ok) {
                I(ctrl, 0xF4) = 1;
                end = 1;
            }
            if (p->xC8 == 0)
                func_00105498(&p->x100, &p->xE0, flag, end, 0, 0, p);
            else
                func_00105498(&p->x100, &p->xF0, flag, end, 0, 0, p);
        } else {
            func_00105498(&a, dir, flag, 0, 0, 0, p);
        }
    } else if (arrived == 0) {
        int r = chkAttainExecLayout(lay, p->target, p->obj, p->chr);
        if (I(lay, 0xE0) == 0)
            setLockPassageWork(lay, 1);
        else if (I(ctrl, 0xB4) != I(ctrl, 0xF0) && I(ctrl, 0xB8) != I(ctrl, 0xF0))
            setLockPassageWork(lay, 0);
        if (I(p->chr, 0x750) == I(ctrl, 0x20) && func_001071F0(p) == 0 && r == 1
            && (I(lay, 0xA8) == 0 || I(lay, 0xE0) != 0 || __builtin_fabsf(p->x170) < 0.08726646f)) {
            setLockPassageWork(lay, 0);
            _setAttainFlagBaseMoveWork(ctrl, 1);
        } else {
            if (p->x1A0 != 0) {
                Blk *bp = (Blk *)(lay + 0x3E0);
                u.save = *bp;
                *bp = p->x180;
                r = chkAttainExecLayout(lay, &p->x120, p->obj, p->chr);
                *bp = u.save;
            }
            if (!(0.0f < p->xA4)) {
                Q(ctrl, 0x60) = p->x120.q;
                F(ctrl, 0x70) = p->x130;
                func_001065D0(p, 1, r);
            } else if (p->x14C != 0) {
                func_00105498(&p->x100, &p->x160, 0, 0, 1, r, p);
            } else {
                func_00105498(&p->x100, &p->xD0, 0, 0, 1, r, p);
            }
        }
    } else {
        setLockPassageWork(lay, 0);
        forceSetWayFinish(lay);
    }
}
