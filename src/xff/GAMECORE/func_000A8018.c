typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad0[0x40];
    Vec4 pos;
} Geo;
typedef struct {
    char pad0[0x134];
    Vec4 *pos;
    char pad138[4];
    Vec4 *quat;
} Obj;
typedef struct {
    char pad0[0x750];
    int mode;
    char pad754[0xFF0 - 0x754];
    int xFF0;
    char padFF4[4];
    char xFF8[8];
} Chr;
typedef struct {
    char pad0[0x14];
    float x14;
    char pad18[0xF4 - 0x18];
    float xF4;
    float xF8;
    float xFC;
    char pad100[0xC];
    float x10C;
    float x110;
} Param;
typedef struct {
    char pad0[0x190];
    float x190;
    char pad194[0x230 - 0x194];
    char x230[0x10];
} Global;
typedef struct {
    int x0;
    char pad4[0x1C];
    Param *x20;
    void *x24;
    char pad28[0x10];
    int x38;
    int x3C;
    int x40;
    char pad44[0xC];
    char x50;
    char pad51[0x5F];
    char xB0;
    char padB1[0x5F];
    char x110;
    char pad111[0x5F];
    char x170;
    char pad171[0x5F];
    char x1D0;
    char pad1D1[0x5F];
    Vec4 x230;
    Vec4 x240;
    Vec4 x250;
    int x260;
    char pad264[0x10];
    int x274;
    char pad278[0x24];
    float x29C;
    int x2A0;
    char pad2A4[0x40];
    int x2E4;
    char pad2E8[0x3C];
    float x324;
    char pad328[0x8];
    Vec4 x330;
    Vec4 x340;
    char pad350[0x230];
    int x580;
    char pad584[0x4];
    float x588;
    float x58C;
    Vec4 x590;
    Vec4 x5A0;
    Vec4 x5B0;
    Vec4 x5C0;
    Vec4 x5D0;
    Vec4 x5E0;
    char pad5F0[0x10];
    Vec4 x600;
    char pad610[0x4];
    int x614;
    char pad618[0x28];
    Vec4 x640;
    char pad650[0x30];
    Vec4 x680;
    char pad690[0xD4];
    int x764;
    char pad768[0x8];
    Vec4 x770;
    char x780;
    char pad781[0xF];
    float x790;
    char pad794[0x8];
    float x79C;
    float x7A0;
    int x7A4;
    float x7A8;
    float x7AC;
    float x7B0;
    char pad7B4[0x1C];
    char x7D0;
    char pad7D1[0x1B];
    char x7EC;
    char pad7ED[0x53];
    Vec4 x840;
    Vec4 x850;
    Vec4 x860;
} Kite;

extern void *isysGetThisSubThread(void);
extern Obj *GetLayoutClass(void *);
extern Chr *GetCharacterClass(void *);
extern Global gcGlobalVar;
extern Vec4 ZUnitVector;
extern Vec4 All1Vector;
extern const float RO_0017FCEC;
extern int ControlMode_KITE_DEFAULT;
extern int ControlMode_KITE_TAKEOFF;
extern int ControlMode_KITE_FLY;
extern int ControlMode_KITE_SURFING;
extern int ControlMode_KITE_LANDING;
extern int ControlMode_KITE_DEATH;
extern void func_000A7360(Kite *);
extern void func_000A0888(Kite *, void *);
extern void func_000A0B40(Kite *, void *);
extern void func_000A1080(Kite *, void *);
extern void func_000A1AC0(Kite *, Vec4 *, Vec4 *, float);
extern void func_000A7C90(Vec4 *, Vec4 *, void *, Vec4 *, Vec4 *);
extern int AI_UpdateVelocity(void *, float, float);
extern int AI_CheckPathPoint(void *, void *, float, float);
extern float iosGetRandom(void);
extern void *memset(void *, int, unsigned int);
extern int ClipCollisionDirectCallBack(Geo *, Vec4 *, Vec4 *, void *, int (*)(), int, int, int (*)(), void *);
extern void *GetGeometryPointerCollisionDB(Geo *);
extern float *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern void AI_GetHitPosPerpendicular(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int);
extern float AI_GetInterRatio(float, float, float, float, float);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);

static inline void quatRotateVector(Vec4 *out, Vec4 *quat, Vec4 *vec)
{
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
                         : : "r"(vec), "r"(quat), "r"(vec));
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

static inline float slope(Vec4 *a, Vec4 *b)
{
    float d = dist3(a, b);

    return (a->f[1] - b->f[1]) / d;
}

static inline int findGround(Vec4 *out, Vec4 *from, Vec4 *to, float minSlope)
{
    Geo hit;

    if (ClipCollisionDirectCallBack(&hit, from, to, gcGlobalVar.x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)
        && GetCollisionDBPlane(GetGeometryPointerCollisionDB(&hit))[1] > minSlope) {
        out->q = hit.pos.q;
        return 1;
    }
    return 0;
}

static inline void setTargets(Kite *w)
{
    addXYZ(&w->x590, &w->x600, &w->x5D0);
    addXYZ(&w->x5A0, &w->x680, &w->x5E0);
    addXYZ(&w->x5B0, &w->x640, &w->x5D0);
}

/* Puts pos on the line from a to b as seen from above, at the height the line has there. */
static inline void projectOnLine(Vec4 *out, Vec4 *pos, Vec4 *a, Vec4 *b, float y)
{
    Vec4 flatA;
    Vec4 flatB;
    Vec4 hit;
    float height;
    float whole;
    float part;

    flatA.q = a->q;
    flatB.q = b->q;
    pos->f[1] = y;
    height = pos->f[1];
    flatA.f[1] = height;
    flatB.f[1] = height;
    AI_GetHitPosPerpendicular(&hit, pos, &flatA, &flatB, 1);
    whole = dist3(&flatA, &flatB);
    part = dist3(&hit, &flatB);
    hit.f[1] = AI_GetInterRatio(part, height, whole, b->f[1], a->f[1]);
    out->q = hit.q;
}

static void func_000A8018(Kite *w)
{
    Vec4 s10;
    Vec4 s20;
    Vec4 s30;
    Vec4 s40;
    Vec4 s50;
    Vec4 s60;
    Obj *tgt;
    Obj *me;
    void *th;
    int mode;
    int sel;
    float len;
    float v;

    th = isysGetThisSubThread();
    tgt = GetLayoutClass(w->x24);
    me = GetLayoutClass(th);
    mode = GetCharacterClass(isysGetThisSubThread())->mode;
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
    w->x260 = sel;
    quatRotateVector(&w->x230, me->quat, &ZUnitVector);
    w->x240.q = w->x230.q;
    w->x240.f[1] = 0.0f;
    normalize(&w->x240, &w->x240);
    conjugate(&w->x250, me->quat);
    subXYZ(&w->x340, tgt->pos, &w->x330);
    if (gcGlobalVar.x190 > 0.0f)
        vecScale(&w->x340, &w->x340, 1.0f / gcGlobalVar.x190);
    else
        setZero(&w->x340);
    len = length3(&w->x340);
    w->x324 = len;
    if (len > 50.0f) {
        setZero(&w->x340);
        w->x324 = 0.0f;
    }
    func_000A7360(w);
    if (w->x274 == 7) {
        Vec4 *a = &w->x590;
        Vec4 *b = &w->x5A0;
        Vec4 *c = &w->x5B0;

        AI_UpdateVelocity(&w->x7EC, w->x324, 5.0f);
        func_000A0888(w, &w->x7D0);
        func_000A0B40(w, &w->x7D0);
        func_000A1080(w, &w->x7D0);
        a->q = w->x840.q;
        b->q = w->x850.q;
        c->q = w->x860.q;
    } else if (w->x274 == 9 && w->x38 == 0 && w->x3C != 0x24) {
        void *self = isysGetThisSubThread();
        Vec4 *a = &w->x590;
        Vec4 *b = &w->x5A0;
        Vec4 *c = &w->x5B0;

        if (AI_CheckPathPoint(self, a, 5.0f, 100.0f)) {
            float r = iosGetRandom() * 10.0f + 10.0f;

            w->x5E0.q = w->x5D0.q;
            w->x5D0.f[0] = iosGetRandom();
            w->x5D0.f[1] = iosGetRandom();
            w->x5D0.f[2] = iosGetRandom();
            vecScale(&w->x5D0, &w->x5D0, 2.0f);
            subXYZ(&w->x5D0, &w->x5D0, &All1Vector);
            normalize(&w->x5D0, &w->x5D0);
            vecScale(&w->x5D0, &w->x5D0, w->x20->x14);
            w->x5D0.f[3] = iosGetRandom();
            b->q = GetLayoutClass(self)->pos->q;
            func_000A1AC0(w, a, &w->x5D0, r);
            addXYZ(c, &w->x640, &w->x5D0);
            w->x2A0 = 0;
            w->x29C = 3.0f;
        }
    } else if (w->x274 == 0 || w->x274 == 10) {
        setTargets(w);
        {
        void *self = isysGetThisSubThread();
        float range = w->x790 * 0.5f;
        Obj *obj = GetLayoutClass(self);

        range *= range;
        if (!(xzDistSq(&w->x590, obj->pos) <= range))
            func_000A7C90(&w->x590, &w->x5A0, &w->x780, &w->x590, &w->x5B0);
        }
    } else if (w->x274 == 12) {
        float minSlope = 0.70710665f;

        setTargets(w);
        if (w->x20->xF4 > 0.0f) {
            Obj *obj;
            Chr *chr;
            void *self;
            float ground;
            float lim;
            float top;
            Vec4 pos;
            Vec4 start;
            int found;

            obj = GetLayoutClass(isysGetThisSubThread());
            memset(&start, 0, 0x10);
            start.f[1] = w->x7A0;
            pos = start;
            s50.q = s60.q = obj->pos->q;
            s60.f[1] -= w->x20->xF8;
            found = findGround(&pos, &s50, &s60, minSlope);
            ground = pos.f[1];
            if (found)
                w->x7A0 = ground;
            self = isysGetThisSubThread();
            chr = GetCharacterClass(self);
            obj = GetLayoutClass(self);
            if (chr->xFF0 != 0 && GetCollisionDBPlane(chr->xFF8)[1] < minSlope) {
                w->x2E4 = 0;
                if (w->x7A4 == 0)
                    w->x79C = obj->pos->f[1];
                w->x7A4 = 1;
            } else {
                w->x7A4 = 0;
                w->x79C = RO_0017FCEC;
            }
            v = ground + w->x20->xF4;
            top = me->pos->f[1];
            lim = w->x20->xFC * 0.7f;
            if (lim < top - v)
                v = top - lim;
            w->x5B0.f[1] = w->x590.f[1] = w->x5A0.f[1] = v;
        }
    } else if (w->x274 == 13) {
        float *speed;
        float accel;

        setTargets(w);
        s60.q = me->pos->q;
        projectOnLine(&s50, &s60, &w->x600, &w->x680, 0.0f);
        if (s50.f[1] < w->x7AC)
            w->x7AC = s50.f[1];
        if (w->x20->xF4 > 0.0f)
            w->x5B0.f[1] = w->x590.f[1] = w->x5A0.f[1] = w->x7AC;
        speed = &w->x7A8;
        v = w->x20->x10C;
        accel = -w->x20->x110;
        if (v < 0.0f)
            v = -v;
        AI_UpdateVelocity(speed, accel, v);
        w->x7B0 += *speed * gcGlobalVar.x190;
        w->x5A0.f[1] += w->x7B0;
        w->x590.f[1] += w->x7B0;
        w->x5B0.f[1] += w->x7B0;
    } else if (w->x274 != 14) {
        setTargets(w);
    }
    addXYZ(&s40, &w->x600, &w->x5D0);
    if (w->x40 == 0 || !(w->x20->xF4 > 0.0f)) {
        if (w->x0 == 6) {
            w->x79C = RO_0017FCEC;
        } else {
            w->x7A4 = 0;
            w->x79C = RO_0017FCEC;
        }
    }
    s10.q = w->x590.q;
    if (w->x580 != 0 && w->x614 >= 0) {
        Vec4 flat;
        float y = 0.0f;

        flat.q = me->pos->q;
        projectOnLine(&s60, &flat, &w->x590, &w->x5A0, y);
        w->x5C0.q = s60.q;
        s30.q = s60.q;
    }
    if (w->x764 != 0)
        s20.q = w->x770.q;
    else
        s20.q = w->x590.q;
    AI_GetSmallAnimalAIParam(&w->x50, tgt->pos, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x1D0, &s30, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->xB0, &s20, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x110, &s10, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x170, &s40, me->pos, &w->x250, &w->x230, &w->x240);
    w->x58C = slope(&w->x590, &w->x5A0);
    {
        float t = slope(&w->x590, &w->x5A0);

        w->x588 = fsqrt(1.0f - t * t);
    }
}
