/* Player collision fitting for the shoulder, hands, legs and feet: probes collision around the
 * motion nodes, stores the target in B_0018B7B0..B_0018B7F0 and turns the arm or leg chain toward
 * it through func_00091CE0, which leaves its angle in B_0018B800 and B_0018B804. */

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
/* nico_player_edgecolfit_Shoulder's vectors: a 16-byte aligned struct. */
typedef struct { float x, y, z, w; } Vec4f __attribute__((aligned(16)));
/* func_00092958's vectors: 8-byte alignment changes how its struct copies are scheduled, so the
 * type stays separate (every local is aligned(16) explicitly). */
typedef struct { float x, y, z, w; } Vec4d __attribute__((aligned(8)));
typedef struct { Vec4f v; char pad[0x30]; Vec4f pos; char pad2[0x50]; } ColResult;
typedef struct { char pad[0x40]; Vec4f pos; } ColResult2;
typedef struct { char pad[0x40]; s128 pos; } ColHit;
typedef struct { float *p0; float *p1; } EdgePts;
typedef struct { char pad[0xC]; float t; int flag; char pad2[0x2C]; } GeoPtr;
typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;
typedef struct { s128 v; } E16;
typedef struct {
    void *actor;
    int pad[3];
    char *skel;
    int node;
} PendObj;

extern char B_0018B7B0[], B_0018B7C0[], B_0018B7D0[], B_0018B7E0[], B_0018B7F0[];
extern float B_0018B800;
extern int B_0018B804;
extern char XUnitVector[], YUnitVector[], ZUnitVector[], ZUnitVectorInv[], IdentityQuaternion[];
extern unsigned char ZeroPoint[];
extern int *DldSysUndefSymbol;
extern int MotRootDyn_EDGEXZ;
extern int MotRootDyn_EDGEPOINT;

extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern void charrootdyn_setHColFindStatus(void *, int, float);
extern void charrootdyn_setVColFindFlag(void *, void *, float);
extern void charrootdyn_setFallDownLandingOffset(void *, void *);
extern float iosGetACosfExact(float);
extern float iosGetASinfExact(float);
extern void RotQuaternionXExact(float *, float *, float);
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, void *, int, int);
extern void GetGeometryPointerPosition(void *, void *);
extern int GetGeometryPointerCollisionDB(void *);
extern int charrootdyn_detectCharClimbableWall(void *, int, int, void *, void *, void *, float, float, float, float);
extern int charrootdyn_getCyclicCollisionDetectZYOneWayCB(void *, void *, void *, int, int, void *, float, void *, int);
extern void GetCollisionEdgePointerVertexPoint(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern void CompletePlaneD(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);
extern int character_ikcolattrfilter();
extern void nico_IK_getAddSubPosition(void *, int, void *);
extern void *memset(void *, int, unsigned int);

static inline void setGripGeometry(void *character, char *geometry)
{
    float zero = 0.0f;
    charrootdyn_setHColFindStatus(character, (int)geometry, zero);
    charrootdyn_setVColFindFlag(character, geometry, zero);
    charrootdyn_setFallDownLandingOffset(character, geometry);
}

static inline int quatRotateVector(Vec4 *out0, float *quat0, Vec4 *vec0)
{
    register Vec4 *vec __asm__("$4") = vec0;
    register Vec4 *out __asm__("$2") = out0;
    register float *quat __asm__("$3") = quat0;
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline float sqrts(float x)
{
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float lenSq3(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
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

static inline void rotMul(float *dst, void *src, short ang, void *axis)
{
    float t[4] __attribute__((aligned(16)));
    SetQuaternionByAxisRotateVWithNoRegularize(t, ang, axis);
    quatMul(dst, src, t);
}

static inline int dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void axisZ(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void axisY(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void axisX(void *dst, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void scale(void *dst, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(s) : "memory");
}

static inline void add(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void sub(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float dot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void normalize(void *dst, void *src)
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
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void matVec(void *dst, void *m, void *v)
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

static inline void intersect(void *out, void *plane, float *p0, float *p1, Vec4f *d)
{
    float t;

    sub(d, p1, p0);
    t = dot(plane, d);
    if (t < 0.0f ? t < -0.00099999994f : 0.00099999994f < t) {
        scale(d, d, -GetPointDistanceFromPlane(plane, p0) / t);
        add(out, p0, d);
    } else {
        GetPlaneFittingPoint(out, plane, p1);
    }
}

static inline void subXYZW(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float lengthXYZ(void *v)
{
    float len;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2");
    return len;
}

static inline void quatPosTransform(void *dst, void *v, void *pos, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%3)\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "r"(pos), "r"(q) : "memory");
}

static inline void vecMul3(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

void player_setGripHangPointGeometry(void *actor, char *work)
{
    setGripGeometry(GetCharacterClass(actor), work + 0xB0);
}

static float func_00091CE0(char *o, s128 *tgt, char *unused, char *a, char *b, int flip)
{
    Vec4 d __attribute__((aligned(16)));
    float *new_var;
    Vec4 n __attribute__((aligned(16)));
    Vec4 r __attribute__((aligned(16)));
    Vec4 c __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    register float la __asm__("$f23");
    register float lb __asm__("$f24");
    register float ld __asm__("$f22");
    register float sa __asm__("$f26");
    float sb;
    register float sd __asm__("$f20");
    register float ang1 __asm__("$f21");
    register float ang2 __asm__("$f25");
    register char *pos __asm__("$3");

    { register int ix __asm__("$3") = *(int *)(o + 0x14); register char *bs __asm__("$2") = *(char **)(o + 8); ix <<= 6; ix += (int)bs; pos = (char *)ix + 0x30; }

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&d), "r"(tgt), "r"(pos) : "memory");
    la = lenSq3(a);
    sa = sqrts(la);
    lb = lenSq3(b);
    sb = sqrts(lb);
    ld = lenSq3(&d);
    sd = sqrts(ld);
    ang1 = 0.0f;
    ang2 = ang1;
    if (sd < sa + sb) {
        float x1, x2;
        sd = sd + sd;
        x1 = (ld + lb - la) / (sd * sb);
        new_var = &ld;
        sd = sd * sa;
        ang1 = iosGetACosfExact(x1);
        x2 = (*new_var + la - lb) / sd;
        ang2 = iosGetACosfExact(x2);
        ang1 = ang2 + ang1;
        if (flip) {
            ang2 = -ang2;
            ang1 = -ang1;
        }
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(&d), "r"(&n) : "memory");
    {
    register char *ap __asm__("$2") = (char *)(*(int *)(o + 0x14) << 4);
    ap += (int)*(char **)(o + 0xC);
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(&c), "r"(ap) : "memory");
    }
    quatRotateVector(&r, (float *)&c, &n);
    GetDifferencialQuaternionWithNoRegularize(q, (float *)&r, ZUnitVectorInv, o + 0x20);
    quatMul(&(*(E16 **)(o + 4))[*(int *)(o + 0x14)], &(*(E16 **)(o + 4))[*(int *)(o + 0x14)], q);
    RotQuaternionXExact((float *)((*(int *)(o + 0x14) << 4) + *(char **)(o + 4)),
                        (float *)((*(int *)(o + 0x14) << 4) + *(char **)(o + 4)), ang2);
    return ang1;
}

void nico_player_colfit_SetLower(char *c)
{
    float q0[4] __attribute__((aligned(16)));
    char *bone;

    if (B_0018B804 == 0)
        return;
    bone = *(char **)(*(char **)(c + 0x10) + 8) + (*(int *)(c + 0x14) << 6) + 0x20;
    rotMul(q0, IdentityQuaternion, (short)(int)(B_0018B800 * 32768.0f / 3.1415927f), XUnitVector);
    {
        float q2[4] __attribute__((aligned(16)));
        float q3[4] __attribute__((aligned(16)));
        float q4[4] __attribute__((aligned(16)));
        float q5[4] __attribute__((aligned(16)));
        float q6[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(B_0018B7E0), "r"(q3) : "memory");
    GetDifferencialQuaternionWithNoRegularize(q2, (float *)ZUnitVectorInv, q3, YUnitVector);
    quatMul(q0, q0, q2);
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(q5), "r"(bone) : "memory");
    quatMul(q5, q5, q0);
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
                         : : "r"(q6), "r"(q5) : "memory");
    GetDifferencialQuaternionWithNoRegularize(q4, q6, ZUnitVector, YUnitVector);
    quatMul(*(Vec4 **)(c + 4) + *(int *)(c + 0x14), bone, q4);
    }
}

/* Includes the split tail func_00092920. Shoulder edge fit: while the geometry pointer is an edge (type 4) and the root dynamics allow it, offsets the pointer position along the class quaternion axes and tries charrootdyn_detectCharClimbableWall; on a hit it clamps the hit parameter to [0, 1], otherwise it clips the edge parameter against the planes through both edge vertices, intersects the edge with the target plane and the class plane, and pushes the result off any collision found by ClipCollisionFinderCallBack. The object-space offset of B_0018B7C0 (x and w zeroed) is added and func_00091CE0 stores B_0018B800, setting B_0018B804. The detect call goes through a function type with the cc + 0xE20 argument last: EABI still passes it in $t1, and this order puts it in the jal delay slot like the Original. The hit clamp passes p through an opaque asm so w is reloaded through a1, and the zeroed x/w go through one float local, stored w first. */
void nico_player_edgecolfit_Shoulder(int *obj)
{
    Vec4f pos;
    ColResult res;
    Vec4f g, a, b, c;
    EdgePts ev;
    GeoPtr gc;
    Vec4f pl, hp, e;
    ColResult2 res2;
    Vec4f k, m, n;
    int actor;
    char *cc;
    char *cc2;
    register char *gp asm("s5");
    char *h;
    int r;
    int changed;
    int fl;
    Vec4f *p;
    GeoPtr *gq;
    float zero;

    actor = obj[0];
    cc = GetCharacterClass((void *)actor);
    B_0018B804 = 0;
    gp = cc + 0xC0;
    if (*(int *)(cc + 0x124) != 0) {
        h = *(char **)(cc + 0x1C4);
        if (h == 0 || (r = dldResolve((unsigned int *)(h + 8)), !(*(float *)(cc + 0x724) < 1.0f)) || r == MotRootDyn_EDGEXZ || r == MotRootDyn_EDGEPOINT) {
            if (*(int *)(gp + 0x30) == 4) {
                axisZ(&a, *(void **)(cc + 0x13C));
                axisY(&b, *(void **)(cc + 0x13C));
                scale(&a, &a, 0.19999999f);
                scale(&b, &b, 0.19999999f);
                GetGeometryPointerPosition(&g, gp);
                sub(&g, &g, &a);
                add(&g, &g, &b);
                axisX(&c, *(void **)(cc + 0x13C));
                zero = 0.0f;
                if (((int (*)(void *, int, int, void *, void *, float, float, float, float, void *))charrootdyn_detectCharClimbableWall)(&res, GetGeometryPointerCollisionDB(gp), 1, B_0018B7B0, &g, 0.29999999f, 0.5f, 0.5f, zero, cc + 0xE20)) {
                    p = &res.pos;
                    if (!(zero <= p->w))
                        p->w = zero;
                    __asm__ __volatile__("" : "+r"(p));
                    { float w = p->w; __asm__ __volatile__(""); if (!(w <= 1.0f)) p->w = 1.0f; }
                    GetGeometryPointerPosition(&pos, p);
                } else {
                    GetCollisionEdgePointerVertexPoint(&ev, gp);
                    changed = 0;
                    gq = &gc;
                    CopyGeometryPointer(gq, gp);
                    fl = gq->flag;
                    CompletePlaneD(&c, ev.p0);
                    if (GetPointDistanceFromPlane(&c, B_0018B7B0) < zero) {
                        if (fl != 0)
                            gq->t = zero;
                        else
                            gq->t = 1.0f;
                        changed = 1;
                    }
                    CompletePlaneD(&c, ev.p1);
                    if (0.0f < GetPointDistanceFromPlane(&c, B_0018B7B0)) {
                        if (fl != 0)
                            gq->t = 1.0f;
                        else
                            gq->t = 0.0f;
                        changed = 1;
                    }
                    if (changed) {
                        GetGeometryPointerPosition(&pos, gq);
                    } else {
                        CompletePlaneD(&c, B_0018B7B0);
                        intersect(&pos, &c, ev.p0, ev.p1, &pl);
                    }
                    sub(&pl, ev.p0, ev.p1);
                    CompletePlaneD(&pl, *(void **)(cc + 0x134));
                    intersect(&hp, &pl, ev.p0, ev.p1, &e);
                    cc2 = GetCharacterClass((void *)actor);
                    axisY(&k, *(void **)(cc + 0x13C));
                    scale(&k, &k, 0.01f);
                    add(&m, &hp, &k);
                    add(&n, &pos, &k);
                    if (ClipCollisionFinderCallBack(&res2, &m, &n, cc2 + 0xE20, character_ikcolattrfilter, 0)) {
                        sub(&pos, &res2.pos, &k);
                        sub(&k, &m, &n);
                        normalize(&k, &k);
                        scale(&k, &k, 0.034999997f);
                        add(&pos, &pos, &k);
                    }
                }
                matVec(&res.v, (char *)obj + 0x70, B_0018B7C0);
                { float z = 0.0f; res.v.w = z; res.v.x = z; }
                matVec(&res.v, (char *)obj + 0x30, &res.v);
                add(&pos, &pos, &res.v);
                B_0018B800 = func_00091CE0((char *)obj, (s128 *)&pos, B_0018B7B0, B_0018B7F0, B_0018B7E0, 0);
                B_0018B804 = 1;
            }
        }
    }
}

/* Shoulder collision probe: transforms the motion node tool position, B_0018B7B0 and the class origin into object space, casts a cyclic Z/Y one-way collision probe along the class quaternion turned by -0x8000 about Z and -0x2000 about X, and on a hit writes either the hit position or a point rotated by the arcsine of the target direction. nico_player_colfit_Shoulder passes the target B_0018B7B0 as a third argument, which this function doesn't read. The SetQuaternionByAxisRotateVWithNoRegularize destinations pass through an opaque asm so gcc recomputes them, while &qD0 and &q120 are held in pointer variables (s0) like the Original. The probe's float argument is declared before the filter callback (EABI passes it in $f12 either way) so its mov.s is scheduled before the callback's addiu. The &q130 asm comes after its call, which puts the XUnitVector address before the mul.s as in the Original. */
static int func_00092958(s128 *out, int *obj0, char *target)
{
    register int *obj asm("s2") = obj0;
    Vec4d q __attribute__((aligned(16)));
    Vec4d v10 __attribute__((aligned(16)));
    Vec4d v20 __attribute__((aligned(16)));
    Vec4d v30 __attribute__((aligned(16)));
    Vec4d v40 __attribute__((aligned(16)));
    Vec4d v50 __attribute__((aligned(16)));
    Vec4d v60 __attribute__((aligned(16)));
    ColHit res __attribute__((aligned(16)));
    Vec4d vC0 __attribute__((aligned(16)));
    Vec4d qD0 __attribute__((aligned(16)));
    Vec4d qE0 __attribute__((aligned(16)));
    Vec4d qF0 __attribute__((aligned(16)));
    Vec4d v100 __attribute__((aligned(16)));
    Vec4d v110 __attribute__((aligned(16)));
    Vec4d q120 __attribute__((aligned(16)));
    Vec4d q130 __attribute__((aligned(16)));
    int actor;
    char *cc;
    float zero;
    float len;
    char *m;
    void *rq;
    void *pd;

    actor = obj[0];
    cc = GetCharacterClass((void *)actor);
    GetMotionNodeQuaternionPosToolCoord(&q, &v40, (void *)actor, obj[5], 1);
    m = (char *)obj + 0x70;
    matVec(&v20, m, &v40);
    matVec(&v30, m, B_0018B7B0);
    matVec(&v10, m, cc + 0x40);
    zero = 0.0f;
    v60.x = v30.x;
    v60.z = v10.z;
    v60.y = v10.y * zero;
    v60.w = 1.0f;
    v50 = v60;
    matVec(&v60, (char *)obj + 0x30, &v50);
    sub(&vC0, &v30, &v10);
    vC0.x = zero;
    vC0.y = zero;
    __asm__ __volatile__(""); /* bare asm flushes cse before lengthXYZ */
    len = lengthXYZ(&vC0);
    pd = &qD0;
    rq = *(void **)(cc + 0x13C);
    { void *pa = &qE0; __asm__("" : "+r"(pa)); SetQuaternionByAxisRotateVWithNoRegularize(pa, -0x8000, ZUnitVector); }
    quatMul(pd, rq, &qE0);
    { void *pb = &qF0; __asm__ __volatile__("" : "+r"(pb)); SetQuaternionByAxisRotateVWithNoRegularize(pb, -0x2000, XUnitVector); }
    quatMul(pd, pd, &qF0);
    if (charrootdyn_getCyclicCollisionDetectZYOneWayCB(&res, &v60, pd, 4, 1, cc + 0xE20, len, character_ikcolattrfilter, 0) ) {
    matVec(&qE0, m, &res.pos);
    subXYZW(&v100, &qE0, &v50);
    normalize(&qF0, &v100);
    subXYZW(&v110, &v30, &v50);
    normalize(&v110, &v110);
    if (qF0.y > v110.y) {
        *out = res.pos;
        return 1;
    }
    if (qF0.y <= zero) {
        short ang = (short)(int)(iosGetASinfExact(v110.y) * 32768.0f / 3.1415926f);
        void *p120 = &q120;
        rq = *(void **)(cc + 0x13C);
        { void *pc = &q130; SetQuaternionByAxisRotateVWithNoRegularize(pc, ang, XUnitVector); __asm__("" : "+r"(pc)); }
        quatMul(p120, rq, &q130);
        v100.w = 1.0f;
        quatPosTransform(out, &v100, &v60, p120);
        return 1;
    }
    }
    return 0;
}

void nico_player_colfit_GetLower(int arg0)
{
    nico_IK_getAddSubPosition(B_0018B7D0, arg0, B_0018B7D0);
    *(s128 *)B_0018B7E0 = *(s128 *)B_0018B7D0;
}

void nico_player_colfit_GetUpper(int arg0)
{
    nico_IK_getAddSubPosition(B_0018B7F0, arg0, ZeroPoint);
}

void nico_player_edgecolfit_HandEffector(PendObj *obj)
{
    float q[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    int node;
    char *skel;
    char *lc;

    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7B0, actor, obj->node, 1);
    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7C0, actor, obj->node, 0);
    node = obj->node & ~0x10000;
    skel = obj->skel;
    lc = GetLayoutClass(actor);
    vecMul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc + 0x90);
}

void nico_player_colfit_HandEffector(PendObj *obj)
{
    float q[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    int node;
    char *skel;
    char *lc;

    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7C0, actor, obj->node, 0);
    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7B0, actor, obj->node, 1);
    node = obj->node & ~0x10000;
    skel = obj->skel;
    lc = GetLayoutClass(actor);
    vecMul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc + 0x90);
}

void nico_player_colfit_Shoulder(void *o)
{
    s128 v;
    int r = func_00092958(&v, o, B_0018B7B0);
    B_0018B804 = r;
    if (r != 0)
        B_0018B800 = func_00091CE0(o, &v, B_0018B7B0, B_0018B7F0, B_0018B7E0, 0);
}

void nico_player_pendulum_HandEffector(int *p)
{
    s128 q[2];
    void *obj = (void *)p[0];
    char *v = B_0018B7B0;
    GetMotionNodeQuaternionPosToolCoord(q, v, obj, p[5], 1);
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
                         : : "r"(&q[1]), "r"(p + 0x1C), "r"(v) : "memory");
    if (*(int *)(GetLayoutClass(obj) + 0x124) != 0) {
        int idx = p[5] & 0xFFFEFFFF;
        char *m = (char *)p[4];
        char *lc = GetLayoutClass(obj);
        char *s = (char *)((idx << 6) + *(int *)(m + 0x24)) + 0x10;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vmul.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(B_0018B7D0), "r"(s), "r"(lc + 0x90) : "memory");
        B_0018B804 = 1;
    } else {
        B_0018B804 = 0;
    }
}

void nico_player_pendulum_Shoulder(void *object)
{
    s128 sampled;
    s128 position;
    void *actor = *(void **)object;
    if (B_0018B804 != 0) {
        GetGeometryPointerPosition(&sampled, GetLayoutClass(actor) + 0xC0);
        position = sampled;
        B_0018B800 = func_00091CE0(object, &position, B_0018B7B0,
                                 B_0018B7F0, B_0018B7E0, 0);
    }
}

void nico_player_pendulum_FootEffector(PendObj *obj)
{
    float tmp[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    char *skel = obj->skel;
    int node = obj->node & ~0x10000;
    char *lc;

    lc = GetLayoutClass(actor);
    vecMul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc + 0x90);
    memset(tmp, 0, 0x10);
    tmp[2] = -0.15f;
    lc = GetLayoutClass(actor);
    matVec(tmp, *(char **)(lc + 0x158) + *(int *)(*(char **)(obj->skel + 0x24) + node * 64 + 0x30) * 64, tmp);
    add(B_0018B7D0, B_0018B7D0, tmp);
    lc = GetLayoutClass(actor);
    matVec(B_0018B7B0, *(char **)(lc + 0x158) + *(int *)(*(char **)(obj->skel + 0x24) + node * 64 + 0x30) * 64, B_0018B7D0);
}

void nico_player_pendulum_Leg(void *object)
{
    CollisionPoint hit;
    Vec4 start;
    int found;
    char *character = GetCharacterClass(*(void **)object);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&start), "r"(B_0018B7B0), "r"((char *)object + 0x20) : "memory");
    found = ClipCollisionFinderCallBack((char *)&hit, start.f, B_0018B7B0,
        (int *)(character + 0xE20), character_ikcolattrfilter, 0);
    B_0018B804 = found;
    if (found != 0)
        B_0018B800 = func_00091CE0(object, &hit.position.q, B_0018B7B0, B_0018B7F0, B_0018B7E0, 1);
}
