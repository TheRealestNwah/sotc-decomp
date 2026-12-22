/* Leg IK of the bosses and creatures: places the feet on the ground or on a pinned target, solves the two leg joints,
 * and the neck and pin helpers around them, in Original order.
 * Built with -fno-strict-aliasing (config/ee_cflags.json). */
#include "gamecore/nico_ik_leg.h"
#include "vu0.h"

typedef struct {
    float x __attribute__((aligned(16)));
    float y, z;
    int w;
} Vec;

typedef union {
    float f;
    int i;
} FloatBits;

/* The per-node blend state of a character class. */
typedef struct {
    char pad0[0x320];
    FloatBits *rate;
    FloatBits *time;
    s128 *quat;
} BlendState;

extern int *DldSysUndefSymbol;
extern int CharIkTypeDef_PINATTACKIK[];
extern char gcGlobalVar[];
extern int ScrIntrDef_DEAD_BOSS;
extern char *GameObject_PROTO_WALL;
extern Vec4 IdentityQuaternion;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern Vec4 ZUnitVectorInv;
extern s128 ZeroPoint;
extern s128 ZeroVector;

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern char *SCRGetBossWork(void *);
extern void scriptIntrSignal(int);
extern void _SCRStartLWS(int, int, int, int);
extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern int GetCharacterClassInitParamNbOptionNodes(void *);
extern int GetCharacterClassOptionNodeLocalQuaternionPos(float *, float *, void *, int, int);
extern void *GetAnimObjResource(void *);
extern int GetMotionResourceFrames(void *);
extern float GetMotionOptionNodeNextSwitchFrameDirectResource(float, void *, void *, unsigned int, int);
extern int GetMotionDirectResourceNodeQuaternionPosFloatFrame(float *, float *, void *, void *, int, float);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void GetMotionRootFloatFrame(float *, void *, float);
extern void GetMotionRootIntFrame(float *, void *, int);
extern int GetMotionRootDirInfo(float *, void *, float);
extern void GetMotionMatrix(char *, char *, void *, char *, int, int);
extern int GetMotionMatrixOfTargetFromRoot();
extern void *GetGeometryPointerCollisionDB(void *);
extern int GetGeometryPointerObject(char *);
extern int GetGeometryPointerObjectParentNodeId(char *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void SetGeometryPointerNodePosState(void *, int, int, float *, float *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);
extern void *GetJudgeVolumeClassObjectGroupById(void *, int);
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(VolInfo *, void *, s128 *);
extern float ClipJudgeVolumeInfo(s128 *, VolInfo *, s128 *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void ExecEff(void *, int, int, int, void *);
extern float GetQuaternionAxisRotInfo(float *, float *);
extern void SetQuaternionByAxisRotateV(VecQ *, short, VecQ *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
extern void SetQuaternionByAxisRotateVWithNoRegularizeRadian(float *, float *, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetQuaternionByDegEulerYXZ(float *, float, float, float);
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, float *, float *);
extern void DivQuaternion(void *, void *, void *);
extern void GetPlaneFittingVector(float *, float *, float *);
extern void RotQuaternionXExact(float *, float *, float);
extern void RotQuaternionZExact(float *, float *, float);
extern float iosGetACosfExact(float);
extern float iosGetATan2fExact(float, float);
extern float iosGetSinf(float);

/* State shared between the IK callbacks of one leg, in calling order. */
static Vec4 B_0018A4E0; /* target of the foot */
static Vec4 B_0018A4F0; /* offset from the leaf up to the current node */
static float B_0018A500; /* roll of the leg */
static Vec4 B_0018A510; /* lower leg vector */
static Vec4 B_0018A520; /* upper leg vector */
static float B_0018A530; /* angle at the knee */
static Vec4 B_0018A540; /* rotation from -z to the lower leg vector */
static Vec4 B_0018A550; /* rotation of the foot about its x axis */
static int B_0018A560; /* foot node */

static void func_00036190(void *boss);
static void T_000361D0(void *character);
static unsigned long func_0003B330(void *surface);

#define CP(d, s) (*(s128 *)(d) = *(s128 *)(s))
#define NODE(f, node) ((MotionNode *)((f)->motion->nodes + (node)))
#define NODE2(f, node) ((MotionNode *)((node) + (int)(f)->motion->nodes))

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline PinAttackIK *getPinAttackIK(char *chr, int node)
{
    if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK && *(int *)(chr + 0x1100) == *CharIkTypeDef_PINATTACKIK)
        return *(PinAttackIK **)(chr + 0x1110) + (node & 0xFFFEFFFF);
    return 0;
}

static inline void matInverse(void *dst, void *src)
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

static inline void quatDirZ(void *out, void *q)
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

static inline void quatDirY(void *out, void *q)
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

static inline void quatConj(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatApply(void *out, void *v, void *q)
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

static inline void quatPosApply(void *out, void *v, void *q, void *pos)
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
                         : : "r"(out), "r"(v), "r"(q), "r"(pos) : "memory");
}

static inline void quatPosApplyKeep(void *out, void *v, void *q, void *pos)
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
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void scaleXZ(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s) : "$8", "memory");
}

static inline float length3(void *a)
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

static inline float distance3(void *a, void *b)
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

static inline float dot4(void *a, void *b)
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

static inline void lerp3(void *out, void *a, void *b, float t)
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

static inline void lerp4(void *out, void *a, void *b, float t)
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

static inline void quatToMatrix(void *out, void *quat)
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

static inline void quatToMatrix3(void *out, void *quat)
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
                         : : "r"(out), "r"(quat) : "memory");
}

static inline void setOrigin(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float sqrtF(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void mul3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float lenSq(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

void SCRBossDebugDeath(void *character)
{
    RequestCharacterMotionShiftFunc(character, func_00036190);
}

void SCRMammothBreaksWall(void *character)
{
    RequestCharacterMotionShiftFunc(character, T_000361D0);
}

static void func_00036190(void *boss)
{
    *(int *)(SCRGetBossWork(boss) + 0x44) = 0;
    *(int *)(SCRGetBossWork(boss) + 0xEC) = 1;
    scriptIntrSignal(ScrIntrDef_DEAD_BOSS);
}

static void T_000361D0(void *character)
{
    _SCRStartLWS(*(int *)(GameObject_PROTO_WALL + 8), -1, 6, 0);
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void quatPosApplyD(void *out, void *v, void *q, void *pos)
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
                         : "r"(out), "r"(v), "r"(q), "r"(pos), "r"(pos), "r"(v));
}

static inline void axisRotate(float *q, int angle, float *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, axis);
}

/* Fires an effect on the collision geometry's motion node: turns the hit rotation and direction into a position and
   rotation local to that node, with the effect's own offset and angles applied. */
static void func_00036200(int character, char *geo, float *rot, float *dir, char *eff)
{
    Vec4 q;
    Vec4 pos;
    Vec4 m[4];
    char st[0x40] __attribute__((aligned(16)));
    Vec4 qa;
    Vec4 z;
    Vec4 qb;
    Vec4 qc;
    Vec4 ofs;
    Vec4 wp;
    Vec4 lp;
    Vec4 qd;
    int *db = GetGeometryPointerCollisionDB(geo);
    int obj;
    int node;

    if (db[1] < 0) {
        node = ((unsigned int)db[1] >> 24) & 0x7F;
        obj = db[0];
        GetMotionNodeQuaternionPosToolCoord(q, pos, obj, node, 0);
        quatPosToMatrix(m[0], q, pos);
        matInverse(m[0], m[0]);
        quatDirZ(z, rot);
        GetQuaternionByAxisDirZY(qa, dir, z);
        __asm__ __volatile__(""); /* keeps the original argument order */
        axisRotate(qb, -0x4000, XUnitVector);
        vu0_quatMul(qa, qa, qb);
        ofs[0] = -*(float *)(eff + 0x44);
        ofs[1] = *(float *)(eff + 0x48);
        ofs[2] = -*(float *)(eff + 0x4C);
        ofs[3] = 1.0f;
        GetQuaternionByDegEulerYXZ(qc, *(float *)(eff + 0x54), -*(float *)(eff + 0x50), *(float *)(eff + 0x58));
        vu0_quatMul(qa, qa, qc);
        {
            float *base = (float *)(geo + 0x40);

            do {
                quatPosApplyD(wp, ofs, qa, base);
            } while (0);
        }
        __asm__ __volatile__(""); /* lets lp reuse the register of qa */
        vu0_apply(lp, m[0], wp);
        DivQuaternion(qd, q, qa);
        SetGeometryPointerNodePosState(st, obj, node, qd, lp);
        ExecEff(eff + 0x40, character, character, 0, st);
    }
}

static inline int clipLine(void *out, float *from, float *to, void *db, int direct)
{
    if (direct)
        return ClipCollisionDirectCallBack(out, from, to, db, 0, 0, 0, character_ikcolattrfilter, 0);
    return ClipCollisionFinderCallBack(out, from, to, db, character_ikcolattrfilter, 0);
}

/* Turns the rotation base around the z axis by angle (in degrees) */
static inline void quatRotateZ(float *q, float *base, float angle)
{
    Vec4 r;
    short a = angle * 32768.0f / 180.0f;

    SetQuaternionByAxisRotateVWithNoRegularize(r, -a, ZUnitVector);
    vu0_quatMul(q, base, r);
    __asm__ __volatile__(""); /* keeps the next address in its original register */
}

static inline int clipArc(void *out, float *v, float sign, float start, float end, float *mtx, void *db, int direct)
{
    Vec4 q;
    Vec4 from;
    Vec4 to;

    quatRotateZ(q, IdentityQuaternion, sign * start);
    quatApply(from, v, q);
    quatRotateZ(q, IdentityQuaternion, sign * end);
    quatApply(to, v, q);
    {
        Vec4 a;
        Vec4 b;

        vu0_apply(a, mtx, from);
        vu0_apply(b, mtx, to);
        return clipLine(out, a, b, db, direct);
    }
}

/* The last half of the last arc is a copy: its 180.0f needs a register pin the other arcs must not have. */
static inline void quatRotateZLast(float *q, float *base, float angle)
{
    Vec4 r;
    register float d __asm__("$f1") = 180.0f;
    short a = angle * 32768.0f / d;

    SetQuaternionByAxisRotateVWithNoRegularize(r, -a, ZUnitVector);
    vu0_quatMul(q, base, r);
    __asm__ __volatile__(""); /* keeps the next address in its original register */
}

static inline int clipArcLast(void *out, float *v, float sign, float start, float end, float *mtx, void *db, int direct)
{
    Vec4 q;
    Vec4 from;
    Vec4 to;

    quatRotateZ(q, IdentityQuaternion, sign * start);
    quatApply(from, v, q);
    quatRotateZLast(q, IdentityQuaternion, sign * end);
    quatApply(to, v, q);
    {
        Vec4 a;
        Vec4 b;

        vu0_apply(a, mtx, from);
        vu0_apply(b, mtx, to);
        return clipLine(out, a, b, db, direct);
    }
}

/* Searches the collision for a foot: along dir from base (mode 0), or along the arc base is turned through (mode 1). */
int character_ikcolsearch(void *out, int mode, float *base, float *dir, float *pos, float *mtx, float *inv, int direct,
                          float near, float far, void *db)
{
    switch (mode) {
    case 0: {
        Vec4 from;
        Vec4 to;

        vu0_scale3(from, dir, near);
        vu0_add3(from, base, from);
        vu0_scale3(to, dir, far);
        vu0_add3(to, base, to);
        return clipLine(out, from, to, db, direct);
    }
    case 1: {
        Vec4 center;
        Vec4 arm;
        float sign = 1.0f;

        vu0_apply(center, inv, pos);
        vu0_apply(arm, inv, base);
        if (arm[0] < 0.0f)
            sign = -1.0f;
        return clipArc(out, arm, sign, near, near * 0.5f, mtx, db, direct) ||
               clipArc(out, arm, sign, near * 0.5f, 0.0f, mtx, db, direct) ||
               clipArc(out, arm, sign, far * 0.0f, far * 0.5f, mtx, db, direct) ||
               clipArcLast(out, arm, sign, far * 0.5f, far, mtx, db, direct);
    }
    }
    return 0;
}

static inline void quatToMatrixQ(float *out, float *quat)
{
__asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         : : "r"(quat));
__asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(out + 12) : "memory");
}

/* Time until the foot's next switch frame in the motion, or -1. out gets the position it will have then. */
static float func_000372D8(float *out, IkLegWork *f, float *opt)
{
    struct {
        VecQ q;
        VecQ pos;
        VecQ mat[4];
        VecQ d60;
        VecQ d70;
        VecQ d80;
        VecQ d90;
        VecQ dA0;
        VecQ dB0;
        VecQ dC0;
        VecQ m2[4];
    } L;
    char *chr = GetCharacterClass(f->obj);
    char **ctrl = (char **)(chr + 0x1C0);
    unsigned int node = f->node & 0xFFFEFFFF;
    char *m = *ctrl;
    char *mot = m + 0x50;
    void *res = GetAnimObjResource(mot);
    float cur = *(float *)((char *)ctrl + 8);
    float frame = GetMotionOptionNodeNextSwitchFrameDirectResource(cur, f->motion, res, node, 1);
    int wraps;
    int frames;
    char *next;
    char *mot2;
    float *quat;
    float *quat2;
    float scale;
    float r;
    float k;
    float s;

    if (0.0f <= frame) {
        wraps = frame < cur;
        frames = wraps ? GetMotionResourceFrames(mot) : 0;
        scale = *(float *)(chr + 0x570);
        quat = *(float **)(chr + 0x13C);
        next = dldResolve((unsigned int *)(m + 0x64));
        if (wraps && next) {
            mot2 = next + 0x50;
            res = GetAnimObjResource(mot2);
            __asm__("" : "+r"(res));
            frame = GetMotionOptionNodeNextSwitchFrameDirectResource(frame, f->motion, res, node, 1);
        } else {
            mot2 = mot;
        }
        quatToMatrixQ(L.mat[0].f, quat);
        L.pos.q = **(s128 **)(chr + 0x134);
        GetMotionDirectResourceNodeQuaternionPosFloatFrame(L.q.f, out, f->motion, res, f->node, frame);
        GetMotionRootFloatFrame(L.d80.f, mot, cur);
        GetMotionRootIntFrame(L.d90.f, mot2, (int)frame);
        if (wraps) {
            GetMotionRootIntFrame(L.dA0.f, mot, frames);
            GetMotionRootIntFrame(L.dC0.f, mot2, 0);
            vu0_sub3(L.dB0.f, L.d90.f, L.dC0.f);
            vu0_add3(L.d70.f, L.dA0.f, L.dB0.f);
        } else {
            L.d70.q = L.d90.q;
        }
        vu0_sub3(L.d60.f, L.d70.f, L.d80.f);
        vu0_scale3(L.d60.f, L.d60.f, scale);
        vu0_apply(L.d60.f, L.mat[0].f, L.d60.f);
        vu0_add3(L.pos.f, L.pos.f, L.d60.f);
        if (GetMotionRootDirInfo(L.d70.f, mot2, frame) != 0 && (r = *(float *)(chr + 0x574)) != 1.0f) {
            k = r - 1.0f;
            SetQuaternionByAxisRotateVWithNoRegularize(
                L.d80.f, (int)(GetQuaternionAxisRotInfo(L.d90.f, L.d70.f) * k * 32768.0f / 3.14159255f), L.d90.f);
            if (wraps) {
                GetMotionRootDirInfo(L.dA0.f, mot, (float)frames);
                SetQuaternionByAxisRotateVWithNoRegularize(
                    L.dB0.f, (int)(GetQuaternionAxisRotInfo(L.d90.f, L.dA0.f) * k * 32768.0f / 3.14159255f), L.d90.f);
                vu0_quatMul(L.d80.f, L.d80.f, L.dB0.f);
            }
            vu0_quatMul(L.d70.f, L.d70.f, L.d80.f);
            {
                float *mtx = L.m2[0].f;

                __asm__("" : : "r"(mtx)); /* the matrix address is worked out again for each use */
                quatToMatrix3(mtx, L.d80.f);
            }
            setOrigin(L.m2[3].f);
            {
                float *mtx = L.m2[0].f;

                __asm__("" : : "r"(mtx));
                vu0_apply(out, mtx, out);
            }
        } else {
            setOrigin(L.d70.f);
        }
        s = *(float *)(chr + 0x90);
        vu0_scale3(out, out, s);
        L.mat[3].q = L.pos.q;
        vu0_apply(out, L.mat[0].f, out);
        quat2 = quat;
        if (opt) {
            vu0_quatMul(L.d70.f, quat2, L.d70.f);
            {
                float *o = L.d80.f;
                register float *q __asm__("$2") = L.d70.f; /* pinned: the copies are in this order in the Original */

                __asm__("" : : "r"(o), "r"(q));
                quatPosApply(o, opt, q, L.pos.f);
            }
            __asm__("");
            vu0_sub4(out, out, L.d80.f);
            scaleXZ(out, out, scale);
            vu0_add3(out, L.d80.f, out);
        }
        {
            float rate = (float)*(int *)(*ctrl + 0x5C);

            return ((frame + (wraps ? (float)frames : 0.0f)) - cur) * 30.0f / rate;
        }
    }
    return -1.0f;
}

static inline void sub3D(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out), "r"(out), "r"(b) : "memory");
}

/* Finds the furthest free point between a and b, both moved along dir by step0: while the line hits something
 * it pushes the middle out by step1 and pulls the end back to the hit, at most ten times. Falls back to b. */
static void func_00037A38(VecQ *out, VecQ *a, VecQ *b, VecQ *dir, int direct, void *finder, float step0, float step1)
{
    VecQ ofs;
    VecQ from;
    VecQ to;
    HitGeo hit;
    VecQ mid;
    VecQ push;
    VecQ next;
    int count;
    int r;

    vu0_scale3(&ofs, dir, step0);
    vu0_add3(&from, a, &ofs);
    vu0_add3(&to, b, &ofs);
    count = 10;
    for (;;) {
        if (direct != 0)
            r = ClipCollisionDirectCallBack(&hit, &from, &to, finder, 0, 0, 0, character_ikcolattrfilter, 0);
        else
            r = ClipCollisionFinderCallBack(&hit, &from, &to, finder, character_ikcolattrfilter, 0);
        if (r == 0) {
            sub3D(out, &to, &ofs);
            return;
        }
        lerp3(&mid, &from, &to, 0.5f);
        vu0_scale3(&push, dir, step1);
        vu0_add3(&next, &mid, &push);
        if (--count != 0) {
            if (direct != 0) {
                if (ClipCollisionDirectCallBack(&hit, &next, &mid, finder, 0, 0, 0, character_ikcolattrfilter, 0) !=
                    0) {
                    vu0_add3(&to, &hit.pos, &ofs);
                    continue;
                }
                out->q = b->q;
                return;
            } else {
                if (ClipCollisionFinderCallBack(&hit, &next, &mid, finder, character_ikcolattrfilter, 0) != 0) {
                    vu0_add3(&to, &hit.pos, &ofs);
                    continue;
                }
                out->q = b->q;
                return;
            }
        } else {
            out->q = b->q;
            return;
        }
    }
}

static inline void rotateAdd(VecQ *out, VecQ *v, VecQ *q, VecQ *pos)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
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
                         : : "r"(pos), "r"(q), "r"(v));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void place(VecQ *out, VecQ *quat, VecQ *arm, VecQ *axis, short angle, VecQ *pos)
{
    SetQuaternionByAxisRotateV(quat, angle, axis);
    rotateAdd(out, arm, quat, pos);
}

static inline short findAngle(VecQ *pos, VecQ *diff, VecQ *axis, int direct, void *finder, float s)
{
    VecQ arm;
    VecQ hinge;
    VecQ quat;
    VecQ tip;
    HitGeo hit;
    short ang;
    short step;
    int i;
    int r;

    ang = 0x2000;
    step = 0x2000;
    vu0_scale3(&arm, diff, s);
    vu0_scale3(&hinge, axis, -s);
    arm.f[3] = 1.0f;
    for (i = 4; i != -1; i--) {
        SetQuaternionByAxisRotateV(&quat, ang, &hinge);
        quatPosApplyKeep(&tip, &arm, &quat, pos);
        step >>= 1;
        if (direct != 0)
            r = ClipCollisionDirectCallBack(&hit, pos, &tip, finder, 0, 0, 0, character_ikcolattrfilter, 0);
        else
            r = ClipCollisionFinderCallBack(&hit, pos, &tip, finder, character_ikcolattrfilter, 0);
        if (r != 0)
            ang += step;
        else
            ang -= step;
    }
    return ang;
}

/* Finds how far the arms from a and from b can swing towards each other before hitting something: each side is
 * a five-step angle search, and the two results place outA and outB. */
static int func_00037C90(VecQ *outA, VecQ *outB, VecQ *a, VecQ *b, VecQ *dir, float *world,
                         float *inv, int direct, void *finder, float step1, float step0)
{
    VecQ from;
    VecQ to;
    VecQ ofs;
    VecQ axis;
    VecQ diff;
    short angA;
    short angB;

    vu0_scale3(&ofs, dir, step0);
    vu0_add3(&from, a, &ofs);
    vu0_add3(&to, b, &ofs);
    vu0_sub3(&diff, &to, &from);
    vu0_cross(&axis, &diff, dir);
    normalize3(&axis);
    angA = findAngle(&from, &diff, &axis, direct, finder, 1.0f);
    angB = findAngle(&to, &diff, &axis, direct, finder, -1.0f);
    {
    VecQ arm;
    VecQ hinge;

    diff.f[3] = 1.0f;
    SetQuaternionByAxisRotateV(&arm, -angA, &axis);
    {
        register VecQ *turn __asm__("$2");

        __asm__("");
        turn = &arm;
        __asm__("" : "+r"(turn));
        rotateAdd(outA, &diff, turn, a);
    }
    vu0_scale3(&hinge, &diff, -1.0f);
    SetQuaternionByAxisRotateV(&arm, angB, &axis);
    rotateAdd(outB, &hinge, &arm, b);
    vu0_scale3(&diff, dir, step1);
    vu0_add3(outA, outA, &diff);
    outB->q = outA->q;
    }
    return 1;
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
    vu0_scale4(out, p0, h[0]);
    vu0_scale4(v, p1, h[1]);
    vu0_add3(out, out, v);
    vu0_sub3(v, t0, p0);
    vu0_scale4(v, v, h[2]);
    vu0_add3(out, out, v);
    vu0_sub3(v, p1, t1);
    vu0_scale4(v, v, h[3]);
    vu0_add3(out, out, v);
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
        vu0_scale4(q, q, -1.0f);
    lerp4(out, to, q, rate);
    vu0_normalize4(out);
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

static void func_00038238(IkLegWork *f, int keep, FootPrm *prm, float *quat, float *pos, int on)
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
    int obj = f->obj;
    char *chr = GetCharacterClass(obj);
    int idx = f->node & 0xFFFEFFFF;
    FootWork *wk = *(FootWork **)(chr + 0x31C) + idx;
    float *hold = wk->hold;
    signed char *st = *(signed char **)(chr + 0x2FC) + idx * 3;
    float *time = &wk->time;
    float *data = (float *)dldResolve(&prm->motion);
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
    *(s128 *)q = *(s128 *)pos;
    *(s128 *)tgt = *(s128 *)pos;
    GetMotionNodeQuaternionPosToolCoord(mq, mp, obj, NODE2(f, node)->parent, 1);
    vu0_quatMul(q, mq, prm->toolQuat ? NODE(f, node)->quat : lq);
    if (data != 0) {
        void *anim = GetAnimObjResource(&prm->motion);

        if (GetMotionDirectResourceNodeQuaternionPosFloatFrame(w, ofs, f->motion, anim, f->node, 0.0f)) {
            vu0_scale3(ofs, ofs, *(float *)(chr + 0x90));
            quatPosApplyKeep(cur, ofs, (float *)(chr + 0x470), (float *)(chr + 0x40));
            vu0_sub4(tgt, tgt, cur);
            scaleXZ(tgt, tgt, *(float *)(chr + 0x570));
            vu0_add3(tgt, cur, tgt);
        }
    }
    left = &wk->left;
    locked = &wk->locked;
    arcState = *(signed char **)(chr + 0x330) + idx;
    vu0_apply(w, f->inv[0], tgt);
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
                    if (character_ikcolsearch(hit, prm->mode, p1, f->dir, (float *)(chr + 0x40), f->world[0],
                                              f->inv[0], direct, prm->near, -prm->far, db)) {
                        CP(p1, hit[4]);
                        func_00037C90((VecQ *)arc->t0, (VecQ *)arc->t1, (VecQ *)arc->p0, (VecQ *)p1,
                                      (VecQ *)f->dir, f->world[0], f->inv[0], direct, db, prm->step, 0.05f);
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

        vu0_scale4(drop, f->dir, w[1]);
        {
            float far = limit - prm->far;
            int mode = prm->mode;
            int direct = isDirect(prm);
            float near = prm->near;

            found = character_ikcolsearch(hit, mode, tgt, f->dir, (float *)(chr + 0x40), f->world[0], f->inv[0], direct,
                                          near, far, footDB(chr, prm));
        }
        if (found) {
            s128 *plane = GetGeometryPointerSurfacePlane(hit);
            float *ground0 = wk->ground;
            float rate;

            matInverse(inv[0], f->inv[0]);
            vu0_apply(a, f->inv[0], hit[4]);
            vu0_apply(b, f->inv[0], ground0);
            rate = prm->moveTime <= 0.0f ? 1.0f : deltaTime() / prm->moveTime;
            lerp3(b, a, b, minF(rate, 1.0f));
            b[0] = a[0];
            b[2] = a[2];
            vu0_apply(ground0, inv[0], b);
            CP(ground, hit[4]);
            vu0_apply(wa, f->inv[0], tgt);
            vu0_apply(wb, f->inv[0], ground);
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
                    if (dldResolve(&prm->effect))
                        func_00036200(obj, (char *)hit, q, (float *)plane, (char *)prm);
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
                vu0_quatMul(stand, now, wk->rot);
                quatDirZ(n, stand);
                quatDirZ(z, q);
                quatDirY(y, q);
                GetPlaneFittingVector(n, y, n);
                normalize3(n);
                vu0_cross(c, n, z);
                sign = 0.0f <= vu0_dot3(c, y) ? -1.0f : 1.0f;
                wk->angle = sign * (iosGetACosfExact(vu0_dot3(n, z)) <= prm->maxAngle * 0.017453293f
                                        ? iosGetACosfExact(vu0_dot3(n, z))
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

            vu0_quatMul(stand, wk->turn, q);
            if (prm->toolQuat) {
                quatDirY(now, stand);
                vu0_scale3(now, now, length3(lp));
                vu0_add3(B_0018A4E0, hold, now);
            } else {
                quatConj(n, lq);
                vu0_quatMul(n, stand, n);
                quatApply(z, lp, n);
                do {
                    vu0_sub3(B_0018A4E0, hold, z);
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
        vu0_scale3(ofs, f->dir, a);
        vu0_add3(B_0018A4E0, B_0018A4E0, ofs);
    }
    *(s128 *)wk->nodeQuat = ((s128 *)f->baseQuats)[NODE2(f, node)->parent];
    {
        float *to;
        float *turn;

        if (wk->hit) {
            to = mq;
            GetDifferencialQuaternionWithNoRegularize(to, wk->plane, f->dir, ZUnitVector);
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
    *(s128 *)B_0018A4F0 = ZeroPoint;
    B_0018A500 = wk->angle;
}

static inline int isInside(void *vol, s128 *pos, VolInfo *info)
{
    return ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(info, vol, pos);
}

static inline float clipToVolume(s128 *clip, VolInfo *info, s128 *pos)
{
    return ClipJudgeVolumeInfo(clip, info, pos);
}

static inline float remainingTime(char *chr)
{
    char *mot = chr + 0x1C0;

    return ((float)GetMotionResourceFrames(*(char **)mot + 0x50) - *(float *)(mot + 8)) /
           (*(float *)(chr + 0x6B0) * 30.0f);
}

/* Moves the pinned foot of a character's IK towards its target: the target is clipped into the judge volumes and onto
   the ground, and the foot follows it with a limited acceleration. */
static void func_000396F0(float *quat, float *pos, IkLegWork *f)
{
    Vec4 inv[4];
    Vec4 want;
    Vec4 world;
    Vec4 cur;
    Vec4 goal;
    int obj = f->obj;
    float *data = (float *)dldResolve(f->ref);
    int node;
    PinAttackIK *ik;
    char *chr;

    node = f->node;
    chr = GetCharacterClass(obj);
    ik = getPinAttackIK(chr, node);
    GetMotionNodeQuaternionPosToolCoord(quat, pos, obj, f->node, 1);
    if (ik != 0) {
        char *chr = GetCharacterClass(obj);
        float *dir = ik->dir.f;
        Vec4 rm[4];
        Vec ofs;

        matInverse(inv[0], f->inv[0]);
        vu0_apply(world, f->inv[0], pos);
        ofs = (Vec){ data[2], data[3], data[4], 0 };
        {
            Vec4 tgt;
            VolInfo best;

            {
                VolInfo info;
                s128 clip[1];
                s128 *goalPos = &ik->target.q;
                int id = ik->node;

                if (id < 0) {
                    *(s128 *)tgt = *goalPos;
                } else {
                    float bestDist = 0.0f;
                    void **it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(chr + 0x2A0, id), 0);
                    int first = 1;
                    void *vol = 0;

                    for (; it != 0; it = isysGroupForNext(it, 0)) {
                        int take;
                        float dist;

                        vol = *it;
                        if (isInside(vol, goalPos, &info)) {
                            *(s128 *)tgt = *goalPos;
                            best = info;
                            break;
                        }
                        take = 0;
                        dist = clipToVolume(clip, &info, goalPos);
                        if (first) {
                            first = 0;
                            take = 1;
                        } else if (dist < bestDist) {
                            take = 1;
                        }
                        if (take) {
                            bestDist = dist;
                            *(s128 *)tgt = clip[0];
                            best = info;
                        }
                    }
                    if (vol)
                        isysGroupForExit(vol, 0);
                }
                if (ik->flag != 0) {
                    s128 hit[5];

                    if (ClipCollisionDirectCallBack(hit, &best, tgt,
                                                    *(int **)(chr + 0xE38) + *(short *)(chr + 0x370), 0, 0, 0,
                                                    func_0003B330, 0))
                        *(s128 *)tgt = hit[4];
                }
            }
            quatToMatrix(rm[0], quat);
            setOrigin(rm[3]);
            vu0_apply(goal, rm[0], &ofs.x);
            vu0_add3(goal, tgt, goal);
            vu0_apply(want, f->inv[0], goal);
            vu0_apply(cur, f->inv[0], ik->pos.f);
            {
                Vec4 next;
                Vec4 step;
                Vec4 acc;
                float left;
                float len;
                float dt;

                left = remainingTime(chr);
                {
                    char *g = gcGlobalVar;

                    dt = *(float *)(g + 0x190);
                }
                vu0_scale3(step, dir, left);
                vu0_add3(next, cur, step);
                next[1] = want[1];
                vu0_sub3(acc, want, next);
                acc[1] = 0.0f;
                len = sqrtF(acc[0] * acc[0] + acc[2] * acc[2]);
                len = len <= data[1] ? len : data[1];
                normalize3(acc);
                vu0_scale3(acc, acc, len);
                vu0_scale3(acc, acc, dt);
                dir[0] += acc[0];
                dir[1] = 0.0f;
                dir[2] += acc[2];
                dir[3] = 0.0f;
                {
                    char *g = gcGlobalVar;

                    vu0_scale4(next, dir, *(float *)(g + 0x190));
                }
                want[0] = cur[0] + next[0];
                want[1] = world[1];
                want[2] = cur[2] + next[2];
                want[3] = 1.0f;
            }
            vu0_apply(pos, inv[0], want);
            ik->pos.q = *(s128 *)pos;
            ik->weight = ik->time = data[5];
        }
    }
}

/* Places a foot, first moving a pinned foot off its pin while the pin fades out. noHit is pinned to $t1 so the final
 * mask stays, and the empty asm keeps the blend rate alive so 1.0f gets the Original's register. */
void nico_IK_footPosCalc(IkLegWork *f)
{
    Vec4 quat;
    Vec4 pos;
    int obj = f->obj;
    int node;
    char *chr;
    PinAttackIK *ik;
    int once;
    char *data;
    float *from;
    register int noHit __asm__("$9");
    int fl;
    int z;

    GetMotionNodeQuaternionPosToolCoord(quat, pos, obj, f->node, 1);
    node = f->node;
    from = pos;
    z = 0;
    ik = (PinAttackIK *)z;
    chr = GetCharacterClass(obj);
    once = 0;
    do {
        if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK &&
            *(int *)(chr + 0x1100) == *CharIkTypeDef_PINATTACKIK)
            ik = *(PinAttackIK **)(chr + 0x1110) + (node & 0xFFFEFFFF);
        noHit = 1;
        if (ik != (PinAttackIK *)z) {
            float *time = &ik->time;
            float *weight = &ik->weight;
            float t = *time;
            if (t >= 0.0f && *weight > 0.0f) {
                t -= *(float *)(gcGlobalVar + 0x180);
                *time = t;
                if (t > 0.0f) {
                    float s = t / *weight;

                    lerp3(&ik->pos, &ik->pos, from, s);
                    ik->pos.f[3] = 1.0f;
                    noHit = 0;
                    __asm__("" : : "f"(s));
                    *(s128 *)pos = ik->pos.q;
                }
            }
            if (noHit) {
                ik->pos.q = *(s128 *)pos;
                ik->dir.q = ZeroVector;
                ik->time = -1.0f;
                ik->weight = -1.0f;
            }
        }
        fl = noHit & 1;
        data = dldResolve(f->ref);
    } while (once);
    func_00038238(f, z, (FootPrm *)data, quat, pos, fl);
}

/* The same for a leaf connected directly to its leg. */
void nico_IK_footPosCalcLeafDirectConnect(IkLegWork *f)
{
    Vec4 quat;
    Vec4 pos;
    int obj = f->obj;
    int node;
    char *chr;
    PinAttackIK *ik;
    int once;
    char *data;
    float *from;
    register int noHit __asm__("$9");
    int fl;
    int z;

    GetMotionNodeQuaternionPosToolCoord(quat, pos, obj, f->node, 1);
    node = f->node;
    from = pos;
    z = 0;
    ik = (PinAttackIK *)z;
    chr = GetCharacterClass(obj);
    once = 0;
    do {
        if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK &&
            *(int *)(chr + 0x1100) == *CharIkTypeDef_PINATTACKIK)
            ik = *(PinAttackIK **)(chr + 0x1110) + (node & 0xFFFEFFFF);
    } while (once);
    noHit = 1;
    if (ik != (PinAttackIK *)z) {
        float *time = &ik->time;
        float *weight = &ik->weight;
        float t = *time;
        if (t >= 0.0f && *weight > 0.0f) {
            t -= *(float *)(gcGlobalVar + 0x180);
            *time = t;
            if (t > 0.0f) {
                float s = t / *weight;

                lerp3(&ik->pos, &ik->pos, from, s);
                ik->pos.f[3] = 1.0f;
                noHit = 0;
                *(s128 *)pos = ik->pos.q;
                __asm__("" : : "f"(s));
            }
        }
        if (noHit) {
            ik->pos.q = *(s128 *)pos;
            ik->dir.q = ZeroVector;
            ik->time = -1.0f;
            ik->weight = -1.0f;
        }
    }
    fl = 1;
    fl = noHit & fl;
    data = dldResolve(f->ref);
    func_00038238(f, 1, (FootPrm *)data, quat, pos, fl);
}

static inline char *dldResolve2(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

void nico_IK_footPosCalc_AimPositionXZ(IkLegWork *f)
{
    Vec4 v[2];
    float *dp;

    func_000396F0(v[0], dp = v[1], f);
    func_00038238(f, 0, (FootPrm *)dldResolve2((unsigned int *)dldResolve(f->ref)), v[0], dp, 1);
}

void nico_IK_footPosCalcLeafDirectConnect_AimPositionXZ(IkLegWork *f)
{
    Vec4 v[2];
    float *dp;

    func_000396F0(v[0], dp = v[1], f);
    func_00038238(f, 1, (FootPrm *)dldResolve2((unsigned int *)dldResolve(f->ref)), v[0], dp, 1);
}

static inline void getAddSubPosition(float *out, IkLegWork *leg, float *v)
{
    Vec4 tmp;
    Vec4 pos;
    int obj = leg->obj;
    char *layout = GetLayoutClass(obj);
    int node = leg->node;

    if (node > 0 && (node & 0x10000)) {
        int n = node & ~0x10000;
        GetCharacterClassOptionNodeLocalQuaternionPos(tmp, out, GetCharacterClass(obj), n, 0);
        return;
    }
    mul3(pos, (float *)(leg->motion->frames + node * 0x40 + 0x10), (float *)(layout + 0x90));
    quatPosApply(out, v, (float *)(leg->quats + leg->node * 0x10), pos);
}

void nico_IK_legGetLower(IkLegWork *leg)
{
    int node;
    int k;

    getAddSubPosition(B_0018A4F0, leg, B_0018A4F0);
    {
        Vec4 axis;
        Vec4 q;

        node = leg->node;
        if (node <= 0 || !(node & 0x10000)) {
            k = *(int *)(leg->motion->frames + node * 0x40 + 0x38);
            quatDirZ(axis, ((Vec4 *)leg->quats)[k]);
            RotQuaternionXExact(q, IdentityQuaternion, iosGetATan2fExact(axis[1], axis[2]));
            vu0_quatMul(B_0018A550, q, ((Vec4 *)leg->quats)[k]);
        } else {
            setOrigin(B_0018A550);
        }
        *(s128 *)B_0018A510 = *(s128 *)B_0018A4F0;
        *(s128 *)B_0018A4F0 = ZeroPoint;
        vu0_normalize3(q, B_0018A510);
        GetDifferencialQuaternionWithNoRegularize(B_0018A540, ZUnitVectorInv, q, YUnitVector);
    }
}

static inline void quatRotate(float *out, float *quat, float *v)
{
    register float *o __asm__("$2") = out;
    register float *vv __asm__("$5") = v;
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         : "+r"(o) : "r"(quat), "r"(vv) : "memory");
}

void nico_IK_legCalcAndSetUpper(IkLegWork *leg)
{
    Vec4 d;
    Vec4 up;
    Vec4 dn;
    Vec4 r;
    Vec4 inv;
    Vec4 dq;
    char *e;
    char *e2;
    char *cc;
    float sq1, sq2, sq3;
    float l1, l2, l3;
    float a, b;

    e = dldResolve(leg->ref);
    sq1 = lenSq(B_0018A520);
    l1 = sqrtF(sq1);
    sq2 = lenSq(B_0018A510);
    l2 = sqrtF(sq2);
    vu0_sub3(d, B_0018A4E0, (float *)(leg->frames + leg->node * 0x40 + 0x30));
    sq3 = lenSq(d);
    l3 = sqrtF(sq3);
    if (l3 < l1 + l2) {
        a = iosGetACosfExact((sq3 + sq2 - sq1) / (2.0f * l3 * l2));
        b = iosGetACosfExact((sq3 + sq1 - sq2) / (2.0f * l3 * l1));
        B_0018A530 = b + a;
        if (*(int *)(e + 0x24) != 0) {
            b = -b;
            B_0018A530 = -B_0018A530;
        }
    } else {
        float z = 0.0f;

        B_0018A530 = z;
        b = z;
    }
    cc = GetCharacterClass(leg->obj);
    quatDirY(up, *(float **)(cc + 0x13C));
    vu0_scale3(dn, d, -1.0f / l3);
    quatConj(inv, (float *)(leg->baseQuats + leg->node * 0x10));
    quatRotate(r, inv, dn);
    GetDifferencialQuaternionWithNoRegularize(dq, r, ZUnitVector, leg->dir);
    vu0_quatMul((float *)(leg->quats + leg->node * 0x10), (float *)(leg->quats + leg->node * 0x10), dq);
    RotQuaternionZExact((float *)(leg->quats + leg->node * 0x10), (float *)(leg->quats + leg->node * 0x10),
                        B_0018A500 * (1.0f - *(float *)(e + 0x2C) * 0.01f));
    RotQuaternionXExact((float *)(leg->quats + leg->node * 0x10), (float *)(leg->quats + leg->node * 0x10), b);
    vu0_normalize4((float *)(leg->quats + leg->node * 0x10));
    cc = GetCharacterClass(leg->obj);
    e2 = dldResolve(leg->ref);
    {
        typedef union { float f; int i; } U;
        ((U *)*(char **)(cc + 0x324))[leg->node].f = *(float *)(e2 + 0x1C);
        ((U *)*(char **)(cc + 0x320))[leg->node].f = 1.0f;
    }
    *(s128 *)(*(char **)(cc + 0x328) + leg->node * 0x10) = *(s128 *)(leg->quats + leg->node * 0x10);
}

void nico_IK_legSetLower(IkLegWork *leg)
{
    Vec4 rot;
    Vec4 dq;
    Vec4 inv;
    Vec4 axis;
    float *base;
    char *cc;
    char *d;

    base = (float *)(leg->motion->frames + leg->node * 0x40 + 0x20);
    RotQuaternionXExact(rot, IdentityQuaternion, -B_0018A530);
    vu0_quatMul(rot, rot, B_0018A540);
    quatConj(inv, base);
    vu0_quatMul(inv, inv, rot);
    quatDirZ(axis, inv);
    GetDifferencialQuaternionWithNoRegularize(dq, axis, ZUnitVector, YUnitVector);
    vu0_quatMul(((Vec4 *)leg->quats)[leg->node], base, dq);
    vu0_quatMul(((Vec4 *)leg->quats)[leg->node], ((Vec4 *)leg->quats)[leg->node], B_0018A550);
    cc = GetCharacterClass(leg->obj);
    d = dldResolve(leg->ref);
    ((BlendState *)cc)->time[leg->node].f = *(float *)(d + 0x1C);
    ((BlendState *)cc)->rate[leg->node].f = 1.0f;
    ((BlendState *)cc)->quat[leg->node] = *(s128 *)((Vec4 *)leg->quats)[leg->node];
}

void nico_IK_legSetLowerFit(IkLegWork *leg)
{
    Vec4 q;
    Vec4 rot;
    Vec4 axis;
    Vec4 inv;
    char *e;
    IkMotion *anim;
    int j;

    e = *(char **)(GetCharacterClass(leg->obj) + 0x31C) + B_0018A560 * 0xD0;
    quatDirY(axis, (float *)(e + 0xA0));
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(rot, axis, -*(float *)(e + 0xC0));
    vu0_quatMul(q, rot, (float *)(e + 0xA0));
    vu0_quatMul(q, q, (float *)(e + 0x90));
    anim = leg->motion;
    j = *(int *)(anim->nodes + B_0018A560 * 0x40 + 0x30);
    quatConj(inv, (float *)(leg->baseQuats + *(int *)(anim->frames + j * 0x40 + 0x38) * 0x10));
    vu0_quatMul((float *)(leg->quats + leg->node * 0x10), inv, q);
}

static inline void rotQuatX(float *d, float *a, int ang)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, XUnitVector);
    vu0_quatMul(d, a, r);
}

void nico_neckFitToParentInvDirIK(IkLegWork *w)
{
    float r0[4] __attribute__((aligned(16)));
    char *cls = GetCharacterClass(w->obj);

    if (*(int *)(cls + 0x124) != 0) {
        char *geom = cls + 0xC0;
        int pobj = GetGeometryPointerObject(geom);
        int node = GetGeometryPointerObjectParentNodeId(geom);
        char *pcls = GetCharacterClass(pobj);
        int j;
        int k;
        s128 *pq;

        if (pcls == 0 || node == -1)
            return;
        j = *(int *)((node << 6) + *(int *)(*(char **)(pcls + 0x358) + 8) + 0x38);
        if (j == -1)
            return;
        pq = (s128 *)((j << 4) + *(int *)(pcls + 0x154));
        k = *(int *)((w->node << 6) + (int)w->motion->frames + 0x38);
        rotQuatX(r0, (float *)pq, -0x8000);
        {
            float r2[4] __attribute__((aligned(16)));
            s128 *bq = (s128 *)((k << 4) + (int)w->baseQuats);

            quatConj(r2, bq);
            vu0_quatMul((s128 *)((w->node << 4) + (int)w->quats), r2, r0);
        }
    }
}

int character_ikcolattrfilter(void *surface)
{
    unsigned long attribute;
    unsigned long kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800UL << 20);
    mode = attribute & (0xF000UL << 30);
    if (kind == 0x30000000 || kind == 0x04000000 || kind == 0x64000000 || kind == 0x68000000 ||
        kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0x8000UL << 20) || flags == (0x8000UL << 18) ||
        flags == (0xB800UL << 20) || flags == (0xC000UL << 18) || flags == (0xA000UL << 19) ||
        flags == (0xE000UL << 18) || flags == (0xA000UL << 18) || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

int getPinAttackIKWorkSize(void *character)
{
    return GetCharacterClassInitParamNbOptionNodes(character) << 6;
}

void initPinAttackIKWork(void *object, void *arg1, PinAttackIK *ik)
{
    int n = *(int *)(*(char **)(GetCharacterClass((int)object) + 0x358) + 0x20);
    int i;

    for (i = 0; i < n; i++) {
        ik->pos.q = ZeroPoint;
        ik->dir.q = ZeroVector;
        ik->time = -1.0f;
        ik->weight = -1.0f;
        ik->node = -1;
        ik->flag = 0;
        ik->target.q = ZeroPoint;
        ik++;
    }
}

void SCRSetCharacterObjPinAttackIKTargetInfo(void *object, int index, const VecQ *target,
                                             const unsigned int *targetObject, int flags)
{
    char *character = GetCharacterClass((int)object);
    PinAttackIK *ik = 0;
    if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK &&
        *(int *)(character + 0x1100) == *CharIkTypeDef_PINATTACKIK) {
        ik = *(PinAttackIK **)(character + 0x1110) + (index & 0xFFFEFFFF);
    }
    if (ik != 0) {
        ik->node = targetObject ? ((*targetObject >> 18) & 0xFFF) : -1;
        ik->flag = flags;
        ik->target.q = target->q;
    }
}

static unsigned long func_0003B330(void *surface)
{
    return (*GetCollisionDBAttributeAdr(surface) >> 46) & 1;
}

void GetVolumeClippedTargetPos(s128 *out, int obj, unsigned int *ref, s128 *pos)
{
    VolInfo best;
    VolInfo info;
    s128 clip[1];
    VolInfo *pBest;
    char *chr = GetCharacterClass(obj);
    int id = (*ref >> 18) & 0xFFF;
    void **it;
    void *vol;
    float bestDist;
    float dist;
    int first;
    int take;

    pBest = &best;
    if (id < 0) {
        *out = *pos;
        return;
    }
    bestDist = 0.0f;
    it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(chr + 0x2A0, id), 0);
    first = 1;
    vol = 0;
    for (; it != 0; it = isysGroupForNext(it, 0)) {
        vol = *it;
        if (isInside(vol, pos, &info)) {
            *out = *pos;
            *pBest = info;
            break;
        }
        take = 0;
        dist = clipToVolume(clip, &info, pos);
        if (first) {
            first = 0;
            take = 1;
        } else if (dist < bestDist) {
            take = 1;
        }
        if (take) {
            bestDist = dist;
            *out = clip[0];
            *pBest = info;
        }
    }
    if (vol)
        isysGroupForExit(vol, 0);
}

void nico_IK_getParentPoint(IkLegWork *w)
{
    GetGeometryPointerPosition(B_0018A4E0, GetLayoutClass(w->obj) + 0xC0);
    *(s128 *)B_0018A4F0 = ZeroPoint;
}

void nico_IK_getAddSubPosition(float *out, IkLegWork *leg, float *v)
{
    Vec4 tmp;
    Vec4 pos;
    int obj = leg->obj;
    char *layout = GetLayoutClass(obj);
    int node = leg->node;

    if (node > 0 && (node & 0x10000)) {
        int n = node & ~0x10000;
        GetCharacterClassOptionNodeLocalQuaternionPos(tmp, out, GetCharacterClass(obj), n, 0);
        return;
    }
    mul3(pos, (float *)(leg->motion->frames + node * 0x40 + 0x10), (float *)(layout + 0x90));
    quatPosApply(out, v, (float *)(leg->quats + leg->node * 0x10), pos);
}

void nico_IK_legAddSubPosition(IkLegWork *leg)
{
    getAddSubPosition(B_0018A4F0, leg, B_0018A4F0);
}

void nico_IK_legGetUpper(IkLegWork *leg)
{
    getAddSubPosition(B_0018A4F0, leg, B_0018A4F0);
    *(s128 *)B_0018A520 = *(s128 *)B_0018A4F0;
}

void nico_IK_leafSetWithMotion(void)
{
}

void nico_IK_recomputeAll(IkLegWork *w)
{
    GetMotionMatrix(w->frames, w->baseQuats, w->motion, w->quats, w->matA, w->matB);
}

void nico_IK_idDetect(IkLegWork *w)
{
    B_0018A560 = w->node & 0xFFFEFFFF;
}

int nico_IK_TargetFromRoot(IkLegWork *w)
{
    return GetMotionMatrixOfTargetFromRoot(w->frames, w->baseQuats, w->motion, w->quats, w->matA, w->matB, w->node);
}

void nico_neckFitToParentInvDirIKBankReverse(IkLegWork *w)
{
    float r[4] __attribute__((aligned(16)));
    s128 *q;

    nico_neckFitToParentInvDirIK(w);
    q = (s128 *)((w->node << 4) + (int)w->quats);
    SetQuaternionByAxisRotateVWithNoRegularize(r, -0x8000, ZUnitVector);
    vu0_quatMul(q, q, r);
}
