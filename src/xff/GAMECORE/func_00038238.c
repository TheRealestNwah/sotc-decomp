typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    short id;
    signed int direct : 1;
    signed int toolQuat : 1;
    signed int land : 1;
    signed int arc : 1;
    float step;
    int mode;
    float near;
    float far;
    float turnTime;
    float moveTime;
    float holdTime;
    float slip;
    char pad24[4];
    float maxAngle;
    char pad2C[4];
    float swingTime;
    float swing;
    float swingRate;
    unsigned int motion;
    unsigned int effect;
} FootPrm;

typedef struct {
    Vec4 node[2];
    Vec4 quat;
    int parent;
    char pad34[0xC];
} MotionNode;

typedef struct {
    int object;
    char pad4[8];
    s128 *quats;
    char *motion;
    int node;
    unsigned int *ref;
    char pad1C[4];
    Vec4 down;
    Vec4 mtx30[4];
    Vec4 mtx[4];
} FootIK;

typedef struct {
    Vec4 p0;
    Vec4 t0;
    Vec4 t1;
    Vec4 p1;
    float len;
    char pad44[0xC];
} FootArc;

typedef struct {
    char geo[0x40];
    Vec4 ground;
    Vec4 hold;
    char pad60[0x10];
    Vec4 rot;
    Vec4 plane;
    Vec4 nodeQuat;
    Vec4 turn;
    float left;
    float swing;
    float slip;
    float time;
    float angle;
    signed char locked;
    signed char hit;
    char padC6[0xA];
} FootWork;

extern void *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern Vec4 IdentityQuaternion;
extern Vec4 ZUnitVector;
extern s128 ZeroPoint;
extern Vec4 B_0018A4E0;
extern s128 B_0018A4F0;
extern float B_0018A500;
extern char *GetCharacterClass(int);
extern int GetCharacterClassOptionNodeLocalQuaternionPos(float *, float *, void *, int, int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void *GetAnimObjResource(void *);
extern int GetMotionDirectResourceNodeQuaternionPosFloatFrame(float *, float *, void *, void *, int, float);
extern float func_000372D8(float *, FootIK *, float *);
extern int character_ikcolsearch(void *, int, float *, float *, float *, float *, float *, int, float, float, void *);
extern int func_00037C90(float *, float *, float *, float *, float *, float *, float *, int, void *, float, float);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void func_00036200(int, void *, float *, s128 *, void *);
extern void GetPlaneFittingVector(float *, float *, float *);
extern float iosGetACosfExact(float);
extern float iosGetSinf(float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

#define NODE(f, node) ((MotionNode *)(*(char **)((f)->motion + 0x24) + (node)))
#define NODE2(f, node) ((MotionNode *)((node) + *(int *)((f)->motion + 0x24)))
#define CP(d, s) (*(s128 *)(d) = *(s128 *)(s))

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

static inline void quatDirZ(float *out, float *q)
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

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(m) : "memory");
}

static inline void quatMul(float *out, float *a, float *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatPosApply(float *out, float *v, float *q, float *pos)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         :
                         : "r"(out), "r"(v), "r"(q), "r"(pos));
}

static inline void quatApply(float *out, float *v, float *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         :
                         : "r"(out), "r"(v), "r"(q));
}

static inline void add3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(float *out, float *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void scale4(float *out, float *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void normalize3(float *v)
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

static inline void scaleXZ(float *out, float *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s) : "$8", "memory");
}

static inline void sub4(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatDirY(float *out, float *q)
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

static inline void quatConj(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void cross3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dot3(float *a, float *b)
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

static inline float length3(float *a)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float distance3(float *a, float *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float dot4(float *a, float *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp3(float *out, float *a, float *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void lerp4(float *out, float *a, float *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void normalize4(float *q)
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

static inline float *refData(unsigned int *ref)
{
    unsigned int enc = *ref;
    int off = enc & 0x3FFFF;
    char *mod = off ? *(char **)((char *)ref - off) : 0;

    if (mod && mod != DldSysUndefSymbol)
        return (float *)(*(char **)(mod + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(mod + 8) + 0xC));
    return 0;
}

/* Hermite curve from p0 to p1 with the tangent points t0 and t1 */
static inline void arcPoint(float *out, float *p0, float *p1, float *t0, float *t1, float u)
{
    Vec4 h;
    Vec4 v;
    float u2 = u * u;
    float u3 = u * u2;
    float k = u3 + u3 - u2 * 3.0f;

    h[0] = k + 1.0f;
    h[1] = -k;
    h[2] = u3 - (u2 + u2) + u;
    h[3] = u3 - u2;
    scale4(out, p0, h[0]);
    scale4(v, p1, h[1]);
    add3(out, out, v);
    sub3(v, t0, p0);
    scale4(v, v, h[2]);
    add3(out, out, v);
    sub3(v, p1, t1);
    scale4(v, v, h[3]);
    add3(out, out, v);
    out[3] = 1.0f;
}

static inline void *footDB(char *chr, FootPrm *prm)
{
    return prm->direct ? (void *)(*(int **)(chr + 0xE38) + prm->id) : chr + 0xE20;
}

static inline void turnTo(float *out, float *from, float *to, float rate, float *q)
{
    union {
        float f;
        int i;
    } d;

    CP(q, from);
    d.f = dot4(to, q);
    if (d.i < 0)
        scale4(q, q, -1.0f);
    lerp4(out, to, q, rate);
    normalize4(out);
}

static inline float deltaTime(void)
{
    char *g = gcGlobalVar;

    return *(float *)(g + 0x180);
}

static inline float minF(float a, float b)
{
    if (!(a <= b))
        a = b;
    return a;
}

static inline float maxF(float a, float b)
{
    return b <= a ? a : b;
}

static inline void lockRot(FootWork *wk, float *q, float *dir)
{
    Vec4 stand;
    Vec4 now;
    float *rot;

    quatDirZ(dir, q);
    GetQuaternionByAxisDirZY(stand, dir, wk->plane);
    rot = wk->rot;
    GetGeometryPointerQuaternion(now, wk);
    DivQuaternion(rot, stand, now);
}

/* Places one foot of a character's IK: takes the wanted position from the motion or the arc between two steps, drops it
   onto the collision, locks it while it stands and writes the target of the leg. */
static inline int isDirect(FootPrm *prm)
{
    return prm->direct;
}

static void func_00038238(FootIK *f, int keep, FootPrm *prm, float *quat, s128 *pos, int on)
{
    Vec4 ofs;
    Vec4 q;
    Vec4 tgt;
    Vec4 lq;
    Vec4 lp;
    Vec4 mq;
    Vec4 mp;
    Vec4 w;
    Vec4 cur;
    int obj = f->object;
    char *chr = GetCharacterClass(obj);
    int idx = f->node & 0xFFFEFFFF;
    FootWork *wk = *(FootWork **)(chr + 0x31C) + idx;
    float *hold = wk->hold;
    signed char *st = *(signed char **)(chr + 0x2FC) + idx * 3;
    float *time = &wk->time;
    float *data = refData(&prm->motion);
    int node = idx * sizeof(MotionNode);
    float *left;
    signed char *locked;
    float *slip;
    float *swing;
    signed char *arcState;
    float limit;
    int land;
    int found;

    GetCharacterClassOptionNodeLocalQuaternionPos(lq, lp, chr, idx, 0);
    *(s128 *)q = *pos;
    *(s128 *)tgt = *pos;
    GetMotionNodeQuaternionPosToolCoord(mq, mp, obj, NODE2(f, node)->parent, 1);
    quatMul(q, mq, prm->toolQuat ? NODE(f, node)->quat : lq);
    if (data != 0) {
        void *anim = GetAnimObjResource(&prm->motion);

        if (GetMotionDirectResourceNodeQuaternionPosFloatFrame(w, ofs, f->motion, anim, f->node, 0.0f)) {
            scale3(ofs, ofs, *(float *)(chr + 0x90));
            quatPosApply(cur, ofs, (float *)(chr + 0x470), (float *)(chr + 0x40));
            sub4(tgt, tgt, cur);
            scaleXZ(tgt, tgt, *(float *)(chr + 0x570));
            add3(tgt, cur, tgt);
        }
    }
    left = &wk->left;
    locked = &wk->locked;
    arcState = *(signed char **)(chr + 0x330) + idx;
    matApply(w, f->mtx[0], tgt);
    if (!prm->arc || *(FootArc **)(chr + 0x32C) == 0) {
        *arcState = -1;
    } else {
        FootArc *arc = *(FootArc **)(chr + 0x32C) + idx;
        float *p1 = arc->p1;
        float *len = &arc->len;

        if (*arcState < 0) {
            CP(arc->p0, tgt);
            if (*locked)
                *arcState = 0;
        } else {
            if (*arcState != 0 && st[1] == 0) {
                Vec4 hit[5];
                int direct = prm->direct;
                void *db = direct ? (void *)(*(int **)(chr + 0xE38) + prm->id) : chr + 0xE20;

                *len = func_000372D8(p1, f, data != 0 ? ofs : 0);
                if (0.0f < *len) {
                    CP(arc->p0, hold);
                    CP(tgt, arc->p0);
                    if (character_ikcolsearch(hit, prm->mode, p1, f->down, (float *)(chr + 0x40), f->mtx30[0], f->mtx[0], direct, prm->near,
                                              -prm->far, db)) {
                        CP(p1, hit[4]);
                        func_00037C90(arc->t0, arc->t1, arc->p0, p1, f->down, f->mtx30[0], f->mtx[0], direct, db,
                                      prm->step, 0.05f);
                    }
                }
            } else {
                CP(cur, p1);
                cur[1] -= 0.1f;
                if (st[1] == 0) {
                    Vec4 now;
                    float t = func_000372D8(now, f, data != 0 ? ofs : 0) / *len;

                    arcPoint(tgt, arc->p0, arc->p1, arc->t0, arc->t1, 1.0f <= t ? 0.0f : 1.0f - t);
                } else {
                    CP(tgt, cur);
                }
            }
            *arcState = st[1];
        }
    }
    land = prm->land;
    slip = &wk->slip;
    swing = &wk->swing;
    limit = *(float *)(chr + 0x113C);
    if (prm->mode == 0)
        limit = 0.0f <= limit ? 0.0f : limit;
    else
        limit = 0.0f;
    {
        Vec4 hit[5];
        Vec4 drop;
        Vec4 ground;
        Vec4 a;
        Vec4 b;
        Vec4 inv[4];
        Vec4 wa;
        Vec4 wb;
        Vec4 dir;

        scale4(drop, f->down, w[1]);
        {
            float far = limit - prm->far;
            int mode = prm->mode;
            int direct = isDirect(prm);
            float near = prm->near;

            found = character_ikcolsearch(hit, mode, tgt, f->down, (float *)(chr + 0x40), f->mtx30[0], f->mtx[0], direct,
                                          near, far, footDB(chr, prm));
        }
        if (found) {
            s128 *plane = GetGeometryPointerSurfacePlane(hit);
            float *ground0 = wk->ground;
            float rate;

            matInverse(inv[0], f->mtx[0]);
            matApply(a, f->mtx[0], hit[4]);
            matApply(b, f->mtx[0], ground0);
            rate = prm->moveTime <= 0.0f ? 1.0f : deltaTime() / prm->moveTime;
            lerp3(b, a, b, minF(rate, 1.0f));
            b[0] = a[0];
            b[2] = a[2];
            matApply(ground0, inv[0], b);
            CP(ground, hit[4]);
            matApply(wa, f->mtx[0], tgt);
            matApply(wb, f->mtx[0], ground);
            if (wa[1] < wb[1] - limit) {
                CP(cur, ground);
                land = 1;
            } else {
                CP(cur, tgt);
            }
            CP(wk->plane, plane);
            if (land && *locked == 0 && st[1] != 0 && *(float *)(chr + 0x724) == 1.0f &&
                (prm->holdTime == 0.0f || *left == 0.0f) && on) {
                *locked = 1;
                SetGeometryPointerGlobalState(wk, IdentityQuaternion, cur);
                lockRot(wk, q, dir);
                CP(hold, cur);
                *left = prm->holdTime;
                *slip = 1.0f;
                if (*(signed char *)(chr + 0x1B8) && *(float *)(chr + 0x1CC) != 0.0f) {
                    *time = 0.0f;
                    if (refData(&prm->effect))
                        func_00036200(obj, hit, q, plane, prm);
                }
            }
            wk->hit = 1;
        } else {
            CP(cur, tgt);
            wk->hit = 0;
        }
        if (*locked == 0 || st[1] == 0 || !(prm->holdTime == 0.0f || *left == prm->holdTime) ||
            *(int *)(chr + 0x438) == 0) {
            float t = *swing - deltaTime();

            *swing = 0.0f <= t ? t : 0.0f;
            if (*swing == 0.0f)
                wk->angle = 0.0f;
            else
                wk->angle *= *swing / prm->holdTime;
        } else {
            *swing = prm->holdTime;
        }
        if (*locked) {
            if (st[1] == 0 || !(prm->holdTime == 0.0f || *left == prm->holdTime) || *(int *)(chr + 0x438) == 0) {
                float t = *left - deltaTime() * *slip;

                t = minF(maxF(t, 0.0f), prm->holdTime);
                *left = t;
                if (t == 0.0f) {
                    *locked = 0;
                    CP(hold, cur);
                } else {
                    lerp3(hold, hold, cur, t / prm->holdTime);
                }
            } else {
                Vec4 stand;
                Vec4 now;
                Vec4 n;
                Vec4 z;
                Vec4 c;
                Vec4 y;
                float sign;

                GetGeometryPointerPosition(hold, wk);
                GetGeometryPointerQuaternion(now, wk);
                quatMul(stand, now, wk->rot);
                quatDirZ(n, stand);
                quatDirZ(z, q);
                quatDirY(y, q);
                GetPlaneFittingVector(n, y, n);
                normalize3(n);
                cross3(c, n, z);
                sign = 0.0f <= dot3(c, y) ? -1.0f : 1.0f;
                wk->angle = sign * (iosGetACosfExact(dot3(n, z)) <= prm->maxAngle * 0.017453293f
                                        ? iosGetACosfExact(dot3(n, z))
                                        : prm->maxAngle * 0.017453293f);
                if (0.0f < prm->slip) {
                    float d = distance3(hold, cur);

                    d = d <= 0.001f ? 0.001f : d;
                    *slip = prm->slip < d ? 1.0f : prm->slip / d;
                }
            }
        } else {
            CP(hold, cur);
        }
        if (keep == 0) {
            Vec4 stand;
            Vec4 now;
            Vec4 n;
            Vec4 z;

            quatMul(stand, wk->turn, q);
            if (prm->toolQuat) {
                quatDirY(now, stand);
                scale3(now, now, length3(lp));
                add3(B_0018A4E0, hold, now);
            } else {
                quatConj(n, lq);
                quatMul(n, stand, n);
                quatApply(z, lp, n);
                do {
                    sub3(B_0018A4E0, hold, z);
                } while (0);
            }
        } else {
            CP(B_0018A4E0, hold);
        }
    }
    *time += deltaTime();
    if (*time < prm->swingTime) {
        float a = iosGetSinf(*time * (prm->swingRate * 3.1415926f)) * prm->swing * (prm->swingTime - *time) *
                  (1.0f / prm->swingTime);

        if (a < 0.0f)
            a = -a;
        scale3(ofs, f->down, a);
        add3(B_0018A4E0, B_0018A4E0, ofs);
    }
    *(s128 *)wk->nodeQuat = f->quats[NODE2(f, node)->parent];
    {
        float *to;
        float *turn;

        if (wk->hit) {
            to = mq;
            GetDifferencialQuaternionWithNoRegularize(to, wk->plane, f->down, ZUnitVector);
        } else {
            to = IdentityQuaternion;
        }
        turn = wk->turn;
        if (0.0f < prm->turnTime) {
            float rate = deltaTime() / prm->turnTime;

            rate = minF(rate, 1.0f);
            turnTo(turn, turn, to, rate, mp);
        } else {
            CP(turn, to);
        }
    }
    B_0018A4F0 = ZeroPoint;
    B_0018A500 = wk->angle;
}
