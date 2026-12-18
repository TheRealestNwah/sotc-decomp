/* func_000A8018: Parked attempt, 496 diffs, same size. Archived draft (dropped at 528) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define V(p, o) ((Vec4 *)((char *)(p) + (o)))

typedef union { struct { Vec4 a; Vec4 b; } v; struct { char pad[0x40]; Vec4 pos; } c; } ClipResult;

extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern char gcGlobalVar[];
extern Vec4 ZUnitVector;
extern Vec4 All1Vector;
extern float RO_0017FCEC;
extern int ControlMode_KITE_DEFAULT;
extern int ControlMode_KITE_TAKEOFF;
extern int ControlMode_KITE_FLY;
extern int ControlMode_KITE_SURFING;
extern int ControlMode_KITE_LANDING;
extern int ControlMode_KITE_DEATH;
extern void func_000A7360(char *);
extern void func_000A0888(char *, char *);
extern void func_000A0B40(char *, char *);
extern void func_000A1080(char *, char *);
extern void func_000A1AC0(char *, Vec4 *, Vec4 *, float);
extern void func_000A7C90(Vec4 *, Vec4 *, void *, Vec4 *, Vec4 *);
extern int AI_UpdateVelocity(void *, float, float);
extern int AI_CheckPathPoint(void *, void *, float, float);
extern float iosGetRandom(void);
extern void *memset(void *, int, unsigned int);
extern int ClipCollisionDirectCallBack(ClipResult *, Vec4 *, Vec4 *, void *, int (*)(), int, int, int (*)(), void *);
extern void *GetGeometryPointerCollisionDB(ClipResult *);
extern float *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern void AI_GetHitPosPerpendicular(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int);
extern float AI_GetInterRatio(float, float, float, float, float);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);

static inline void quatRotateVector(Vec4 *out, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *vec asm("$2") = vec0;
    register Vec4 *quat asm("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize(Vec4 *v0, Vec4 *v1)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v0), "r"(v1) : "memory");
}

static inline void conjugate(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vecScale(Vec4 *out, Vec4 *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void setZero(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline float length3(Vec4 *a)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a) : "$2");
    return d;
}

static inline float dist3(Vec4 *a, Vec4 *b)
{
    float d;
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline float slope(Vec4 *a, Vec4 *b)
{
    float d = dist3(a, b);
    return (a->f[1] - b->f[1]) / d;
}

static inline float xzDistSq(Vec4 *a, Vec4 *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void setTargets(char *w)
{
    addXYZ(V(w, 0x590), V(w, 0x600), V(w, 0x5D0));
    addXYZ(V(w, 0x5A0), V(w, 0x680), V(w, 0x5E0));
    addXYZ(V(w, 0x5B0), V(w, 0x640), V(w, 0x5D0));
}

static void func_000A8018(char *w)
{
    Vec4 s10;
    Vec4 s20;
    Vec4 s30;
    Vec4 s40;
    Vec4 s50;
    Vec4 s60;
    Vec4 s70;
    Vec4 s80;
    ClipResult s90;
    void *th;
    char *tgt;
    register char * me asm("$23");
    int mode;
    int sel;
    int st;
    register float len asm("$21");
    float f;
    float r;
    float y;
    float lim;
    float py;
    float v;
    int hit;
    char *ch;
    char *l3;
    Vec4 *pos;
    Vec4 *flat;

    th = isysGetThisSubThread();
    tgt = GetLayoutClass(P(w, 0x24));
    me = GetLayoutClass(th);
    mode = I(GetCharacterClass(isysGetThisSubThread()), 0x750);
    if (mode == ControlMode_KITE_DEFAULT)
        sel = 0x1C;
    else if (mode == ControlMode_KITE_TAKEOFF)
        sel = 0x1D;
    else if (mode == ControlMode_KITE_FLY)
        sel = 0x1E;
    else if (mode == ControlMode_KITE_SURFING)
        sel = 0x1F;
    else if (mode == ControlMode_KITE_LANDING)
        sel = 0x20;
    else if (mode == ControlMode_KITE_DEATH)
        sel = 0x21;
    else
        sel = 0x1C;
    I(w, 0x260) = sel;
    quatRotateVector(V(w, 0x230), (Vec4 *)P(me, 0x13C), &ZUnitVector);
    Q(w, 0x240) = Q(w, 0x230);
    I(w, 0x244) = 0;
    normalize(V(w, 0x240), V(w, 0x240));
    conjugate(V(w, 0x250), (Vec4 *)P(me, 0x13C));
    subXYZ(V(w, 0x340), (Vec4 *)P(tgt, 0x134), V(w, 0x330));
    if (F(gcGlobalVar, 0x190) > 0.0f)
        vecScale(V(w, 0x340), V(w, 0x340), 1.0f / F(gcGlobalVar, 0x190));
    else
        setZero(V(w, 0x340));
    len = length3(V(w, 0x340));
    F(w, 0x324) = len;
    if (len > 50.0f) {
        setZero(V(w, 0x340));
        F(w, 0x324) = 0.0f;
    }
    func_000A7360(w);
    st = I(w, 0x274);
    if (st == 7) {
        AI_UpdateVelocity(w + 0x7EC, F(w, 0x324), 5.0f);
        __asm__ volatile("");
        func_000A0888(w, w + 0x7D0);
        func_000A0B40(w, w + 0x7D0);
        func_000A1080(w, w + 0x7D0);
        Q(w, 0x590) = Q(w, 0x840);
        Q(w, 0x5A0) = Q(w, 0x850);
        Q(w, 0x5B0) = Q(w, 0x860);
    } else if (st == 9 && I(w, 0x38) == 0 && I(w, 0x3C) != 0x24) {
        void *th2 = isysGetThisSubThread();
        if (AI_CheckPathPoint(th2, V(w, 0x590), 5.0f, 100.0f)) {
            r = iosGetRandom() * 10.0f + 10.0f;
            Q(w, 0x5E0) = Q(w, 0x5D0);
            F(w, 0x5D0) = iosGetRandom();
            F(w, 0x5D4) = iosGetRandom();
            F(w, 0x5D8) = iosGetRandom();
            vecScale(V(w, 0x5D0), V(w, 0x5D0), 2.0f);
            subXYZ(V(w, 0x5D0), V(w, 0x5D0), &All1Vector);
            normalize(V(w, 0x5D0), V(w, 0x5D0));
            vecScale(V(w, 0x5D0), V(w, 0x5D0), F(P(w, 0x20), 0x14));
            F(w, 0x5DC) = iosGetRandom();
            Q(w, 0x5A0) = *(s128 *)P(GetLayoutClass(th2), 0x134);
            func_000A1AC0(w, V(w, 0x590), V(w, 0x5D0), r);
            addXYZ(V(w, 0x5B0), V(w, 0x640), V(w, 0x5D0));
            I(w, 0x2A0) = 0;
            F(w, 0x29C) = 3.0f;
        }
    } else if (st == 0 || st == 10) {
        setTargets(w);
        f = F(w, 0x790) * 0.5f;
        f = f * f;
        if (!(xzDistSq(V(w, 0x590), (Vec4 *)P(GetLayoutClass(isysGetThisSubThread()), 0x134)) <= f))
            func_000A7C90(V(w, 0x590), V(w, 0x5A0), w + 0x780, V(w, 0x590), V(w, 0x5B0));
    } else if (st == 12) {
        float c = 0.70710665f;
        setTargets(w);
        if (F(P(w, 0x20), 0xF4) > 0.0f) {
            char *lay = GetLayoutClass(isysGetThisSubThread());
            memset(&s80, 0, 16);
            s80.f[1] = F(w, 0x7A0);
            s70 = s80;
            s50.q = s60.q = *(s128 *)P(lay, 0x134);
            s60.f[1] -= F(P(w, 0x20), 0xF8);
            hit = 0;
            if (ClipCollisionDirectCallBack(&s90, &s50, &s60, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0,
                                            AI_JudgeColAttrFunc, 0) &&
                GetCollisionDBPlane(GetGeometryPointerCollisionDB(&s90))[1] > c) {
                hit = 1;
                s70.q = s90.c.pos.q;
            }
            f = s70.f[1];
            if (hit)
                F(w, 0x7A0) = f;
            th = isysGetThisSubThread();
            ch = GetCharacterClass(th);
            l3 = GetLayoutClass(th);
            if (I(ch, 0xFF0) != 0 && GetCollisionDBPlane(ch + 0xFF8)[1] < c) {
                I(w, 0x2E4) = 0;
                if (I(w, 0x7A4) == 0)
                    F(w, 0x79C) = F(P(l3, 0x134), 4);
                I(w, 0x7A4) = 1;
            } else {
                I(w, 0x7A4) = 0;
                F(w, 0x79C) = RO_0017FCEC;
            }
            y = f + F(P(w, 0x20), 0xF4);
            lim = F(P(w, 0x20), 0xFC) * 0.7f;
            py = F(P(me, 0x134), 4);
            if (lim < py - y)
                y = py - lim;
            F(w, 0x5B4) = F(w, 0x5A4) = F(w, 0x594) = y;
        }
    } else if (st == 13) {
        setTargets(w);
        s60.q = *(s128 *)P(me, 0x134);
        s60.f[1] = 0.0f;
        s70.q = Q(w, 0x600);
        s80.q = Q(w, 0x680);
        f = s60.f[1];
        s70.f[1] = f;
        s80.f[1] = f;
        AI_GetHitPosPerpendicular(&s90.v.a, &s60, &s70, &s80, 1);
        s90.v.a.f[1] = AI_GetInterRatio(dist3(&s90.v.a, &s80), f, dist3(&s70, &s80), F(w, 0x684),
                                            F(w, 0x604));
        s50.q = s90.v.a.q;
        if (s50.f[1] < F(w, 0x7AC))
            F(w, 0x7AC) = s50.f[1];
        if (f < F(P(w, 0x20), 0xF4))
            F(w, 0x5B4) = F(w, 0x5A4) = F(w, 0x594) = F(w, 0x7AC);
        v = F(P(w, 0x20), 0x10C);
        if (v < f)
            v = -v;
        AI_UpdateVelocity(w + 0x7A8, -F(P(w, 0x20), 0x110), v);
        F(w, 0x7B0) += F(w, 0x7A8) * F(gcGlobalVar, 0x190);
        F(w, 0x5B4) += F(w, 0x7B0);
        F(w, 0x5A4) += F(w, 0x7B0);
        F(w, 0x594) += F(w, 0x7B0);
    } else if (st != 14) {
        setTargets(w);
    }
    addXYZ(&s40, V(w, 0x600), V(w, 0x5D0));
    if (I(w, 0x40) == 0 || !(F(P(w, 0x20), 0xF4) > 0.0f)) {
        if (I(w, 0) != 6)
            I(w, 0x7A4) = 0;
        F(w, 0x79C) = RO_0017FCEC;
    }
    s10.q = Q(w, 0x590);
    if (I(w, 0x580) != 0 && I(w, 0x614) >= 0) {

        s70.q = *(s128 *)P(me, 0x134);
        s80.q = Q(w, 0x590);
        s90.v.a.q = Q(w, 0x5A0);
        f = 0.0f;
        s70.f[1] = f;
        s80.f[1] = f;
        s90.v.a.f[1] = f;
        AI_GetHitPosPerpendicular(&s90.v.b, &s70, &s80, &s90.v.a, 1);
        s90.v.b.f[1] = AI_GetInterRatio(dist3(&s90.v.b, &s90.v.a), f, dist3(&s80, &s90.v.a), F(w, 0x5A4),
                                    F(w, 0x594));
        s30 = s90.v.b;
        s60 = s90.v.b;
        Q(w, 0x5C0) = s90.v.b.q;
    }
    if (I(w, 0x764) != 0)
        s20.q = Q(w, 0x770);
    else
        s20.q = Q(w, 0x590);
    AI_GetSmallAnimalAIParam(w + 0x50, P(tgt, 0x134), P(me, 0x134), w + 0x250, w + 0x230, w + 0x240);
    AI_GetSmallAnimalAIParam(w + 0x1D0, &s30, P(me, 0x134), w + 0x250, w + 0x230, w + 0x240);
    AI_GetSmallAnimalAIParam(w + 0xB0, &s20, P(me, 0x134), w + 0x250, w + 0x230, w + 0x240);
    AI_GetSmallAnimalAIParam(w + 0x110, &s10, P(me, 0x134), w + 0x250, w + 0x230, w + 0x240);
    AI_GetSmallAnimalAIParam(w + 0x170, &s40, P(me, 0x134), w + 0x250, w + 0x230, w + 0x240);
    F(w, 0x58C) = slope(V(w, 0x590), V(w, 0x5A0));
    {
        float t = slope(V(w, 0x590), V(w, 0x5A0));
        F(w, 0x588) = fsqrt(1.0f - t * t);
    }
}

#endif
