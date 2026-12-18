/* GetInitWallFunc: Parked attempt, 113 diffs, same size. Remaining: branch-block float registers (Original uses f0/f1 then moves to f13/f15, type index in v0), YUnitVector high half kept in s5 with addiu per use, gq/rq recomputed with fresh addiu. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char pad0[0x24];
    float scale;
    float size;
    char pad2C[8];
} AnimalType;

typedef struct {
    char pad0[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    Vec4 pos;
    float f10;
    short type;
    char pad16[8];
    unsigned short flags;
    float height;
} KiteParam;

typedef struct {
    long long d[8];
} GeoPtr;

typedef struct {
    GeoPtr g;
    char pad40[0x10];
} ClipHit;

extern AnimalTypeTable SH_SmallAnimalTypeDEFAULT;
extern s128 ZeroPoint;
extern char XUnitVector[], YUnitVector[], ZUnitVectorInv[];
extern char gcGlobalVar[];
extern int AI_JudgeNotCharaObjFunc(void *);
extern int AI_JudgeColAttrFunc(void *);
extern void AI_GetRandomRectOfsXY(float *, float, float, float, float);
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(void *), int, int, int (*)(void *), int);
extern Vec4 *GetCollisionDBPlane(void *);
extern void GetGeometryPointerQuaternion(float *, void *);
extern float iosGetRandom(void);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void DivQuaternion(float *, float *, float *);

#define VU_QUAT_MUL(dst, a, b) \
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n" \
                         "lqc2 vf12, 0x0(%1)\n" \
                         "vmul.xyzw vf13, vf11, vf12\n" \
                         "vaddy.x vf13, vf13, vf13y\n" \
                         "vaddz.x vf13, vf13, vf13z\n" \
                         "vsubx.w vf13, vf13, vf13x\n" \
                         "vmulw.xyz vf14, vf12, vf11w\n" \
                         "vmulw.xyz vf15, vf11, vf12w\n" \
                         "vopmula.xyz ACC, vf12, vf11\n" \
                         "vopmsub.xyz vf16, vf11, vf12\n" \
                         "vadd.xyz vf13, vf14, vf15\n" \
                         "vadd.xyz vf13, vf13, vf16\n" \
                         "sqc2 vf13, 0x0(%2)\n" \
                         : : "r"(a), "r"(b), "r"(dst) : "memory")

static inline void quatRotate(float *v, float *q)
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : "+r"(v) : "r"(q) : "memory");
}

static inline void vecAdd4(float *out, void *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecScale(float *out, float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void setQuatFromGP(float *q, void *gp)
{
    Vec4 plane;
    Vec4 gq;
    Vec4 rq;

    plane.q = GetCollisionDBPlane(gp)->q;
    plane.f[3] = 1.0f;
    GetGeometryPointerQuaternion(gq.f, gp);
    GetDifferencialQuaternionWithNoRegularize(q, plane.f, YUnitVector, XUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(rq.f,
        (int)(iosGetRandom() * 6.2831850051879883f * 32768.0f / 3.14159262f), YUnitVector);
    VU_QUAT_MUL(q, q, rq.f);
    DivQuaternion(q, q, gq.f);
}

void *GetInitWallFunc(s128 *pos, float *rot, GeoPtr *gp, KiteParam *p, int flag, float *dir, float ratio)
{
    Vec4 ofs;
    Vec4 from;
    Vec4 to;
    Vec4 fwd;
    Vec4 back;
    Vec4 q;
    union {
        ClipHit hit;
        struct {
            Vec4 plane;
            Vec4 gq;
            Vec4 rq;
        } s;
    } u;
    AnimalType *types;
    float dist;
    float scale;
    float height;

    types = SH_SmallAnimalTypeDEFAULT.types;
    if (p == 0)
        return 0;
    if (types == 0)
        return 0;
    if ((unsigned short)(p->flags & 1) && !flag) {
        scale = height = 0.0f;
        dist = p->f10;
    } else {
        dist = p->f10;
        height = p->height;
        scale = types[p->type].scale;
        if (!(scale < dist))
            scale = dist;
    }
    AI_GetRandomRectOfsXY(ofs.f, ratio * types[p->type].size, scale, height * types[p->type].size, height);
    GetDifferencialQuaternionWithNoRegularize(q.f, dir, ZUnitVectorInv, YUnitVector);
    quatRotate(ofs.f, q.f);
    vecAdd4(from.f, p, ofs.f);
    to.q = from.q;
    vecScale(fwd.f, dir, dist);
    dist = -dist;
    vecScale(back.f, dir, dist);
    vecAdd(from.f, from.f, back.f);
    vecAdd(to.f, to.f, fwd.f);
    if (ClipCollisionDirectCallBack(&u.hit, from.f, to.f, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0,
                                        AI_JudgeColAttrFunc, 0) == 0)
        return 0;
    *gp = u.hit.g;
    *pos = ZeroPoint;
    u.s.plane.q = GetCollisionDBPlane(gp)->q;
    u.s.plane.f[3] = 1.0f;
    GetGeometryPointerQuaternion(u.s.gq.f, gp);
    GetDifferencialQuaternionWithNoRegularize(rot, u.s.plane.f, YUnitVector, XUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(u.s.rq.f,
        (int)(iosGetRandom() * 6.2831850051879883f * 32768.0f / 3.14159262f), YUnitVector);
    VU_QUAT_MUL(rot, rot, u.s.rq.f);
    DivQuaternion(rot, rot, u.s.gq.f);
    return gp;
}

#endif
