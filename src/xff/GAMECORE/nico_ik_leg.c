#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Leg IK of the bosses and creatures: places the feet on the ground or on a pinned target, solves the two leg joints,
 * and the neck and pin helpers around them, in Original order.
 * Built with -fno-strict-aliasing (config/ee_cflags.json). */
#include "port.h"
#include "motion_class.h"
#include "game_object.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "gamecore/nico_ik_leg.h"
#include "vu0_ext.h"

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

extern int CharIkTypeDef_PINATTACKIK[];
extern int ScrIntrDef_DEAD_BOSS;
extern GameObject *GameObject_PROTO_WALL;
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
extern ObjCharacter *GetCharacterClass(int);
extern ObjLayout *GetLayoutClass(int);
extern int GetCharacterClassInitParamNbOptionNodes(void *);
extern int GetCharacterClassOptionNodeLocalQuaternionPos(float *, float *, void *, int, int);
extern void *GetAnimObjResource(void *);
extern int GetMotionResourceFrames(void *);
extern float GetMotionOptionNodeNextSwitchFrameDirectResource(float, void *, void *, unsigned int, int);
#ifdef TARGET_PC
#define GetMotionOptionNodeNextSwitchFrameDirectResource(a0, a1, a2, a3, a4) \
    ((float (*)(int, int, int, float, int))GetMotionOptionNodeNextSwitchFrameDirectResource)(a1, a2, a3, a0, a4)
#endif
extern int GetMotionDirectResourceNodeQuaternionPosFloatFrame(float *, float *, void *, void *, int, float);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void GetMotionRootFloatFrame(float *, void *, float);
extern void GetMotionRootIntFrame(float *, void *, int);
extern int GetMotionRootDirInfo(float *, void *, float);
extern void GetMotionMatrix(char *, char *, void *, char *, int, int);
extern int GetMotionMatrixOfTargetFromRoot();
#ifdef TARGET_PC
#define GetMotionMatrixOfTargetFromRoot(...) (((void (*)())GetMotionMatrixOfTargetFromRoot)(__VA_ARGS__), 0)
#endif
extern void *GetGeometryPointerCollisionDB(void *);
extern int GetGeometryPointerObject(char *);
extern int GetGeometryPointerObjectParentNodeId(char *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void SetGeometryPointerNodePosState(void *, int, int, float *, float *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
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

static void deadBossShiftCallBack(void *boss);
static void protoWallShiftCallBack(void *character);
static unsigned EE_LONG footGroundColJudge(void *surface);

#define CP(d, s) (*(s128 *)(d) = *(s128 *)(s))
#define NODE(f, node) ((OptionNode *)((char *)(f)->skeleton->options + (node)))
#define NODE2(f, node) ((OptionNode *)((node) + (int)(f)->skeleton->options))

static inline PinAttackIK *getPinAttackIK(ObjCharacter *chr, int node)
{
    if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK && (int)chr->extraPart[1] == *CharIkTypeDef_PINATTACKIK)
        return (PinAttackIK *)chr->extraWork[1] + (node & 0xFFFEFFFF);
    return 0;
}

static inline void quatApply(void *out, void *v, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void quatPosApply(void *out, void *v, void *q, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        EeReg o3 = EE_REG(pos);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(18, EE_ADDR(o3, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void quatPosApplyKeep(void *out, void *v, void *q, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        EeReg o3 = EE_REG(pos);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(18, EE_ADDR(o3, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void scaleXZ(void *out, void *a, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG((float)(s));
        EeReg r8 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        r8 = o2;
        vu0_qmtc2(6, r8);
        vu0_mul(&VF(5), VU0_X | VU0_Z, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s) : "$8", "memory");
#endif
}

static inline void quatToMatrix(void *out, void *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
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
#endif
}

void SCRBossDebugDeath(void *character)
{
    RequestCharacterMotionShiftFunc(character, deadBossShiftCallBack);
}

void SCRMammothBreaksWall(void *character)
{
    RequestCharacterMotionShiftFunc(character, protoWallShiftCallBack);
}

static void deadBossShiftCallBack(void *boss)
{
    *(int *)(SCRGetBossWork(boss) + 0x44) = 0;
    *(int *)(SCRGetBossWork(boss) + 0xEC) = 1;
    scriptIntrSignal(ScrIntrDef_DEAD_BOSS);
}

static void protoWallShiftCallBack(void *character)
{
    _SCRStartLWS((int)GameObject_PROTO_WALL->obj, -1, 6, 0);
}

static inline void quatPosApplyD(void *out, void *v, void *q, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(q);
        EeReg o3 = EE_REG(pos);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(18, EE_ADDR(o3, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

static inline void axisRotate(float *q, int angle, float *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, angle, axis);
}

/* Fires an effect on the collision geometry's motion node: turns the hit rotation and direction into a position and
   rotation local to that node, with the effect's own offset and angles applied. */
static void playFootHitEffect(int character, char *geo, float *rot, float *dir, FootPrm *prm)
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
        vu0_quatPosMatrix(m[0], q, pos);
        vu0_invert(m[0], m[0]);
        vu0_axisZ(z, rot);
        GetQuaternionByAxisDirZY(qa, dir, z);
        ASM_BARRIER_VOLATILE(""); /* keeps the original argument order */
        axisRotate(qb, -0x4000, XUnitVector);
        vu0_quatMul(qa, qa, qb);
        ofs[0] = -prm->effectOffset[0];
        ofs[1] = prm->effectOffset[1];
        ofs[2] = -prm->effectOffset[2];
        ofs[3] = 1.0f;
        GetQuaternionByDegEulerYXZ(qc, prm->effectAngle[1], -prm->effectAngle[0], prm->effectAngle[2]);
        vu0_quatMul(qa, qa, qc);
        {
            float *base = (float *)(geo + 0x40);

            do {
                quatPosApplyD(wp, ofs, qa, base);
            } while (0);
        }
        ASM_BARRIER_VOLATILE(""); /* lets lp reuse the register of qa */
        vu0_apply(lp, m[0], wp);
        DivQuaternion(qd, q, qa);
        SetGeometryPointerNodePosState(st, obj, node, qd, lp);
        ExecEff(&prm->effect, character, character, 0, st);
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
    ASM_BARRIER_VOLATILE(""); /* keeps the next address in its original register */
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
    register float d REGPIN("$f1") = 180.0f;
    short a = angle * 32768.0f / d;

    SetQuaternionByAxisRotateVWithNoRegularize(r, -a, ZUnitVector);
    vu0_quatMul(q, base, r);
    ASM_BARRIER_VOLATILE(""); /* keeps the next address in its original register */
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
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(quat);
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
    vu0_load(11, EE_ADDR(o0, 0x0));
    vu0_mr32(&VF(14), VU0_W, VF(0));
    vu0_mr32(&VF(15), VU0_W, VF(0));
    vu0_mr32(&VF(16), VU0_W, VF(0));
    vu0_opmula(VF(11), VF(12));
    vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
    vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
    vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
    vu0_opmula(VF(11), VF(10));
    vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
    vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
    vu0_opmula(VF(13), VF(12));
    vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
    vu0_opmula(VF(15), VF(12));
    vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
    vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
    vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
    vu0_move(&VF(14), VU0_Y, VF(16));
    vu0_move(&VF(16), VU0_Y, VF(15));
    vu0_move(&VF(15), VU0_Y, VF(17));
    vu0_move(&VF(14), VU0_Z, VF(15));
    vu0_move(&VF(15), VU0_Z, VF(16));
    vu0_move(&VF(16), VU0_Z, VF(17));
}
#else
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
#endif
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    vu0_store(EE_ADDR(o0, 0x0), 14);
    vu0_store(EE_ADDR(o0, 0x10), 15);
    vu0_store(EE_ADDR(o0, 0x20), 16);
}
#else
__asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
#endif
vu0_clear(out + 12);
}

/* Time until the foot's next switch frame in the motion, or -1. out gets the position it will have then. */
static float getFootSwitchTime(float *out, IkLegWork *f, float *opt)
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
    ObjCharacter *chr = GetCharacterClass(f->obj);
    char **ctrl = (char **)(chr->anim);
    unsigned int node = f->node & 0xFFFEFFFF;
    char *m = *ctrl;
    char *mot = m + 0x50;
    void *res = GetAnimObjResource(mot);
    float cur = ((MotionState *)ctrl)->frame;
    float frame = GetMotionOptionNodeNextSwitchFrameDirectResource(cur, f->skeleton, res, node, 1);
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
        scale = chr->rootScale;
        quat = chr->worldQuat;
        next = dldResolve((unsigned int *)(m + 0x64));
        if (wraps && next) {
            mot2 = next + 0x50;
            res = GetAnimObjResource(mot2);
            ASM_BARRIER("" : "+r"(res));
            frame = GetMotionOptionNodeNextSwitchFrameDirectResource(frame, f->skeleton, res, node, 1);
        } else {
            mot2 = mot;
        }
        quatToMatrixQ(L.mat[0].f, quat);
        L.pos.q = *(s128 *)chr->worldPos;
        GetMotionDirectResourceNodeQuaternionPosFloatFrame(L.q.f, out, f->skeleton, res, f->node, frame);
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
        if (GetMotionRootDirInfo(L.d70.f, mot2, frame) != 0 && (r = chr->rootTurnScale) != 1.0f) {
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

                ASM_BARRIER("" : : "r"(mtx)); /* the matrix address is worked out again for each use */
                vu0_quatToRotation(mtx, L.d80.f);
            }
            vu0_clear(L.m2[3].f);
            {
                float *mtx = L.m2[0].f;

                ASM_BARRIER("" : : "r"(mtx));
                vu0_apply(out, mtx, out);
            }
        } else {
            vu0_clear(L.d70.f);
        }
        s = chr->scale[0];
        vu0_scale3(out, out, s);
        L.mat[3].q = L.pos.q;
        vu0_apply(out, L.mat[0].f, out);
        quat2 = quat;
        if (opt) {
            vu0_quatMul(L.d70.f, quat2, L.d70.f);
            {
                float *o = L.d80.f;
                register float *q REGPIN("$2") = L.d70.f; /* pinned: the copies are in this order in the Original */

                ASM_BARRIER("" : : "r"(o), "r"(q));
                quatPosApply(o, opt, q, L.pos.f);
            }
            ASM_BARRIER("");
            vu0_sub4(out, out, L.d80.f);
            scaleXZ(out, out, scale);
            vu0_add3(out, L.d80.f, out);
        }
        {
            float rate = (float)((MotionDef *)*ctrl)->framesPerSecond;

            return ((frame + (wraps ? (float)frames : 0.0f)) - cur) * 30.0f / rate;
        }
    }
    return -1.0f;
}

static inline void sub3D(void *out, void *a, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(a);
        EeReg o1 = EE_REG(b);
        EeReg o2 = EE_REG(out);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o2, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out), "r"(out), "r"(b) : "memory");
#endif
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
        vu0_lerp3(&mid, &from, &to, 0.5f);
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(pos);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(v);
        vu0_load(8, EE_ADDR(o2, 0x0));
        vu0_load(18, EE_ADDR(o0, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
#endif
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
static int findFreeArcEnds(VecQ *outA, VecQ *outB, VecQ *a, VecQ *b, VecQ *dir, float *world,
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
    vu0_unit3(&axis);
    angA = findAngle(&from, &diff, &axis, direct, finder, 1.0f);
    angB = findAngle(&to, &diff, &axis, direct, finder, -1.0f);
    {
    VecQ arm;
    VecQ hinge;

    diff.f[3] = 1.0f;
    SetQuaternionByAxisRotateV(&arm, -angA, &axis);
    {
        register VecQ *turn REGPIN("$2");

        ASM_BARRIER("");
        turn = &arm;
        ASM_BARRIER("" : "+r"(turn));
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

static inline void *footDB(ObjCharacter *chr, FootPrm *prm)
{
    return prm->direct ? (void *)(chr->finderGroups + prm->id) : chr->finder;
}

static inline void turnTo(float *out, float *from, float *to, float rate, float *q)
{
    union {
        float f;
        int i;
    } d;

    CP(q, from);
    d.f = vu0_dot4(to, q);
    if (d.i < 0)
        vu0_scale4(q, q, -1.0f);
    vu0_lerp4(out, to, q, rate);
    vu0_normalize4(out);
}

static inline float deltaTime(void)
{
    GcGlobalVar *g = &gcGlobalVar;

    return g->gameDelta;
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

    vu0_axisZ(dir, q);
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

static void updateFootArc(IkLegWork *f, int keep, FootPrm *prm, float *quat, float *pos, int on)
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
    ObjCharacter *chr = GetCharacterClass(obj);
    int idx = f->node & 0xFFFEFFFF;
    FootWork *wk = (FootWork *)chr->ik + idx;
    float *hold = wk->hold;
    signed char *st = (signed char *)chr->optionBools + idx * 3;
    float *time = &wk->time;
    float *data = (float *)dldResolve(&prm->motion);
    int node = idx * sizeof(OptionNode);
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

        if (GetMotionDirectResourceNodeQuaternionPosFloatFrame(w, ofs, f->skeleton, anim, f->node, 0.0f)) {
            vu0_scale3(ofs, ofs, chr->scale[0]);
            quatPosApplyKeep(cur, ofs, (float *)(chr->motionQuat), (float *)(chr->position));
            vu0_sub4(tgt, tgt, cur);
            scaleXZ(tgt, tgt, chr->rootScale);
            vu0_add3(tgt, cur, tgt);
        }
    }
    left = &wk->left;
    locked = &wk->locked;
    arcState = *(signed char **)((char *)chr + 0x330) + idx;
    vu0_apply(w, f->inv[0], tgt);
    if (!prm->arc || (FootArc *)chr->swing == 0) {
        *arcState = -1;
    } else {
        FootArc *arc = (FootArc *)chr->swing + idx;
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
                void *db = direct ? (void *)(chr->finderGroups + prm->id) : chr->finder;

                *len = getFootSwitchTime(p1, f, data != 0 ? ofs : 0);
                if (0.0f < *len) {
                    CP(arc->p0, hold);
                    CP(tgt, arc->p0);
                    if (character_ikcolsearch(hit, prm->mode, p1, f->dir, (float *)(chr->position), f->world[0],
                                              f->inv[0], direct, prm->near, -prm->far, db)) {
                        CP(p1, hit[4]);
                        findFreeArcEnds((VecQ *)arc->t0, (VecQ *)arc->t1, (VecQ *)arc->p0, (VecQ *)p1,
                                        (VecQ *)f->dir, f->world[0], f->inv[0], direct, db, prm->step, 0.05f);
                    }
                }
            } else {
                CP(cur, p1);
                cur[1] -= 0.1f;
                if (st[1] == 0) {
                    Vec4 now;
                    float t = getFootSwitchTime(now, f, data != 0 ? ofs : 0) / *len;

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
    limit = *(float *)((char *)chr + 0x113C);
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

            found = character_ikcolsearch(hit, mode, tgt, f->dir, (float *)(chr->position), f->world[0], f->inv[0], direct,
                                          near, far, footDB(chr, prm));
        }
        if (found) {
            s128 *plane = GetGeometryPointerSurfacePlane(hit);
            float *ground0 = wk->ground;
            float rate;

            vu0_invert(inv[0], f->inv[0]);
            vu0_apply(a, f->inv[0], hit[4]);
            vu0_apply(b, f->inv[0], ground0);
            rate = prm->moveTime <= 0.0f ? 1.0f : deltaTime() / prm->moveTime;
            vu0_lerp3(b, a, b, minF(rate, 1.0f));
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
            if (land && *locked == 0 && st[1] != 0 && chr->interpRatio == 1.0f &&
                (prm->holdTime == 0.0f || *left == 0.0f) && on) {
                *locked = 1;
                SetGeometryPointerGlobalState(wk, IdentityQuaternion, cur);
                lockRot(wk, q, dir);
                CP(hold, cur);
                *left = prm->holdTime;
                *slip = 1.0f;
                if (chr->accessSwitch && ((MotionState *)chr->anim)->prevFrame != 0.0f) {
                    *time = 0.0f;
                    if (dldResolve(&prm->effect))
                        playFootHitEffect(obj, (char *)hit, q, (float *)plane, prm);
                }
            }
            wk->hit = 1;
        } else {
            CP(cur, tgt);
            wk->hit = 0;
        }
        if (*locked == 0 || st[1] == 0 || !(prm->holdTime == 0.0f || *left == prm->holdTime) ||
            chr->rootDyn == 0) {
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
            if (st[1] == 0 || !(prm->holdTime == 0.0f || *left == prm->holdTime) || chr->rootDyn == 0) {
                float t = *left - deltaTime() * *slip;

                t = minF(maxF(t, 0.0f), prm->holdTime);
                *left = t;
                if (t == 0.0f) {
                    *locked = 0;
                    CP(hold, cur);
                } else {
                    vu0_lerp3(hold, hold, cur, t / prm->holdTime);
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
                vu0_axisZ(n, stand);
                vu0_axisZ(z, q);
                vu0_axisY(y, q);
                GetPlaneFittingVector(n, y, n);
                vu0_unit3(n);
                vu0_cross(c, n, z);
                sign = 0.0f <= vu0_dot3(c, y) ? -1.0f : 1.0f;
                wk->angle = sign * (iosGetACosfExact(vu0_dot3(n, z)) <= prm->maxAngle * 0.017453293f
                                        ? iosGetACosfExact(vu0_dot3(n, z))
                                        : prm->maxAngle * 0.017453293f);
                if (0.0f < prm->slip) {
                    float d = vu0_dist3(hold, cur);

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
                vu0_axisY(now, stand);
                vu0_scale3(now, now, vu0_length3(lp));
                vu0_add3(B_0018A4E0, hold, now);
            } else {
                vu0_quatConj(n, lq);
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

static inline float remainingTime(ObjCharacter *chr)
{
    char *mot = chr->anim;

    return ((float)GetMotionResourceFrames(*(char **)mot + 0x50) - ((MotionState *)mot)->frame) /
           (*(float *)((char *)chr + 0x6B0) * 30.0f);
}

/* Moves the pinned foot of a character's IK towards its target: the target is clipped into the judge volumes and onto
   the ground, and the foot follows it with a limited acceleration. */
static void updatePinnedFoot(float *quat, float *pos, IkLegWork *f)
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
    ObjCharacter *chr;

    node = f->node;
    chr = GetCharacterClass(obj);
    ik = getPinAttackIK(chr, node);
    GetMotionNodeQuaternionPosToolCoord(quat, pos, obj, f->node, 1);
    if (ik != 0) {
        ObjCharacter *chr = GetCharacterClass(obj);
        float *dir = ik->dir.f;
        Vec4 rm[4];
        Vec ofs;

        vu0_invert(inv[0], f->inv[0]);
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
                    void **it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(((ObjCharacter *)chr)->judgeGroup, id), 0);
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
                                                    chr->finderGroups + chr->type, 0, 0, 0,
                                                    footGroundColJudge, 0))
                        *(s128 *)tgt = hit[4];
                }
            }
            quatToMatrix(rm[0], quat);
            vu0_clear(rm[3]);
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
                    char *g = (char *)&gcGlobalVar;

                    dt = ((GcGlobalVar *)g)->animeDelta;
                }
                vu0_scale3(step, dir, left);
                vu0_add3(next, cur, step);
                next[1] = want[1];
                vu0_sub3(acc, want, next);
                acc[1] = 0.0f;
                len = vu0_sqrt(acc[0] * acc[0] + acc[2] * acc[2]);
                len = len <= data[1] ? len : data[1];
                vu0_unit3(acc);
                vu0_scale3(acc, acc, len);
                vu0_scale3(acc, acc, dt);
                dir[0] += acc[0];
                dir[1] = 0.0f;
                dir[2] += acc[2];
                dir[3] = 0.0f;
                {
                    char *g = (char *)&gcGlobalVar;

                    vu0_scale4(next, dir, ((GcGlobalVar *)g)->animeDelta);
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
    ObjCharacter *chr;
    PinAttackIK *ik;
    int once;
    char *data;
    float *from;
    register int noHit REGPIN("$9");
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
            (int)chr->extraPart[1] == *CharIkTypeDef_PINATTACKIK)
            ik = (PinAttackIK *)chr->extraWork[1] + (node & 0xFFFEFFFF);
        noHit = 1;
        if (ik != (PinAttackIK *)z) {
            float *time = &ik->time;
            float *weight = &ik->weight;
            float t = *time;
            if (t >= 0.0f && *weight > 0.0f) {
                t -= gcGlobalVar.gameDelta;
                *time = t;
                if (t > 0.0f) {
                    float s = t / *weight;

                    vu0_lerp3(&ik->pos, &ik->pos, from, s);
                    ik->pos.f[3] = 1.0f;
                    noHit = 0;
                    ASM_BARRIER("" : : "f"(s));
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
    updateFootArc(f, z, (FootPrm *)data, quat, pos, fl);
}

/* The same for a leaf connected directly to its leg. */
void nico_IK_footPosCalcLeafDirectConnect(IkLegWork *f)
{
    Vec4 quat;
    Vec4 pos;
    int obj = f->obj;
    int node;
    ObjCharacter *chr;
    PinAttackIK *ik;
    int once;
    char *data;
    float *from;
    register int noHit REGPIN("$9");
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
            (int)chr->extraPart[1] == *CharIkTypeDef_PINATTACKIK)
            ik = (PinAttackIK *)chr->extraWork[1] + (node & 0xFFFEFFFF);
    } while (once);
    noHit = 1;
    if (ik != (PinAttackIK *)z) {
        float *time = &ik->time;
        float *weight = &ik->weight;
        float t = *time;
        if (t >= 0.0f && *weight > 0.0f) {
            t -= gcGlobalVar.gameDelta;
            *time = t;
            if (t > 0.0f) {
                float s = t / *weight;

                vu0_lerp3(&ik->pos, &ik->pos, from, s);
                ik->pos.f[3] = 1.0f;
                noHit = 0;
                *(s128 *)pos = ik->pos.q;
                ASM_BARRIER("" : : "f"(s));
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
    updateFootArc(f, 1, (FootPrm *)data, quat, pos, fl);
}

void nico_IK_footPosCalc_AimPositionXZ(IkLegWork *f)
{
    Vec4 v[2];
    float *dp;

    updatePinnedFoot(v[0], dp = v[1], f);
    updateFootArc(f, 0, (FootPrm *)dldResolveReload((unsigned int *)dldResolve(f->ref)), v[0], dp, 1);
}

void nico_IK_footPosCalcLeafDirectConnect_AimPositionXZ(IkLegWork *f)
{
    Vec4 v[2];
    float *dp;

    updatePinnedFoot(v[0], dp = v[1], f);
    updateFootArc(f, 1, (FootPrm *)dldResolveReload((unsigned int *)dldResolve(f->ref)), v[0], dp, 1);
}

static inline void getAddSubPosition(float *out, IkLegWork *leg, float *v)
{
    Vec4 tmp;
    Vec4 pos;
    int obj = leg->obj;
    ObjLayout *layout = GetLayoutClass(obj);
    int node = leg->node;

    if (node > 0 && (node & 0x10000)) {
        int n = node & ~0x10000;
        GetCharacterClassOptionNodeLocalQuaternionPos(tmp, out, GetCharacterClass(obj), n, 0);
        return;
    }
    vu0_mul3(pos, leg->skeleton->nodes[node].pos, (float *)(layout->scale));
    quatPosApply(out, v, leg->quats[leg->node], pos);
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
            k = leg->skeleton->nodes[node].parent;
            vu0_axisZ(axis, leg->quats[k]);
            RotQuaternionXExact(q, IdentityQuaternion, iosGetATan2fExact(axis[1], axis[2]));
            vu0_quatMul(B_0018A550, q, leg->quats[k]);
        } else {
            vu0_clear(B_0018A550);
        }
        *(s128 *)B_0018A510 = *(s128 *)B_0018A4F0;
        *(s128 *)B_0018A4F0 = ZeroPoint;
        vu0_normalize3(q, B_0018A510);
        GetDifferencialQuaternionWithNoRegularize(B_0018A540, ZUnitVectorInv, q, YUnitVector);
    }
}

static inline void quatRotate(float *out, float *quat, float *v)
{
    register float *o REGPIN("$2") = out;
    register float *vv REGPIN("$5") = v;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
        EeReg o1 = EE_REG(quat);
        EeReg o2 = EE_REG(vv);
        vu0_load(8, EE_ADDR(o2, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
}

void nico_IK_legCalcAndSetUpper(IkLegWork *leg)
{
    Vec4 d;
    Vec4 up;
    Vec4 dn;
    Vec4 r;
    Vec4 inv;
    Vec4 dq;
    LegPrm *e;
    LegPrm *e2;
    ObjCharacter *cc;
    float sq1, sq2, sq3;
    float l1, l2, l3;
    float a, b;

    e = dldResolve(leg->ref);
    sq1 = vu0_lengthSq3(B_0018A520);
    l1 = vu0_sqrt(sq1);
    sq2 = vu0_lengthSq3(B_0018A510);
    l2 = vu0_sqrt(sq2);
    vu0_sub3(d, B_0018A4E0, leg->matrices[leg->node][3]);
    sq3 = vu0_lengthSq3(d);
    l3 = vu0_sqrt(sq3);
    if (l3 < l1 + l2) {
        a = iosGetACosfExact((sq3 + sq2 - sq1) / (2.0f * l3 * l2));
        b = iosGetACosfExact((sq3 + sq1 - sq2) / (2.0f * l3 * l1));
        B_0018A530 = b + a;
        if (e->invert != 0) {
            b = -b;
            B_0018A530 = -B_0018A530;
        }
    } else {
        float z = 0.0f;

        B_0018A530 = z;
        b = z;
    }
    cc = GetCharacterClass(leg->obj);
    vu0_axisY(up, cc->worldQuat);
    vu0_scale3(dn, d, -1.0f / l3);
    vu0_quatConj(inv, leg->baseQuats[leg->node]);
    quatRotate(r, inv, dn);
    GetDifferencialQuaternionWithNoRegularize(dq, r, ZUnitVector, leg->dir);
    vu0_quatMul(leg->quats[leg->node], leg->quats[leg->node], dq);
    RotQuaternionZExact(leg->quats[leg->node], leg->quats[leg->node],
                        B_0018A500 * (1.0f - e->untwist * 0.01f));
    RotQuaternionXExact(leg->quats[leg->node], leg->quats[leg->node], b);
    vu0_normalize4(leg->quats[leg->node]);
    cc = GetCharacterClass(leg->obj);
    e2 = dldResolve(leg->ref);
    {
        typedef union { float f; int i; } U;
        ((U *)(char *)cc->ikBlendDuration)[leg->node].f = e2->blendTime;
        ((U *)(char *)cc->ikBlendTime)[leg->node].f = 1.0f;
    }
    *(s128 *)((char *)cc->ikBlendQuats + leg->node * 0x10) = *(s128 *)leg->quats[leg->node];
}

void nico_IK_legSetLower(IkLegWork *leg)
{
    Vec4 rot;
    Vec4 dq;
    Vec4 inv;
    Vec4 axis;
    float *base;
    char *cc;
    LegPrm *d;

    base = leg->skeleton->nodes[leg->node].quat;
    RotQuaternionXExact(rot, IdentityQuaternion, -B_0018A530);
    vu0_quatMul(rot, rot, B_0018A540);
    vu0_quatConj(inv, base);
    vu0_quatMul(inv, inv, rot);
    vu0_axisZ(axis, inv);
    GetDifferencialQuaternionWithNoRegularize(dq, axis, ZUnitVector, YUnitVector);
    vu0_quatMul(leg->quats[leg->node], base, dq);
    vu0_quatMul(leg->quats[leg->node], leg->quats[leg->node], B_0018A550);
    cc = GetCharacterClass(leg->obj);
    d = dldResolve(leg->ref);
    ((BlendState *)cc)->time[leg->node].f = d->blendTime;
    ((BlendState *)cc)->rate[leg->node].f = 1.0f;
    ((BlendState *)cc)->quat[leg->node] = *(s128 *)leg->quats[leg->node];
}

void nico_IK_legSetLowerFit(IkLegWork *leg)
{
    Vec4 q;
    Vec4 rot;
    Vec4 axis;
    Vec4 inv;
    FootWork *e;
    Skeleton *anim;
    int j;

    e = (FootWork *)GetCharacterClass(leg->obj)->ik + B_0018A560;
    vu0_axisY(axis, e->turn);
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(rot, axis, -e->angle);
    vu0_quatMul(q, rot, e->turn);
    vu0_quatMul(q, q, e->nodeQuat);
    anim = leg->skeleton;
    j = anim->options[B_0018A560].parent;
    vu0_quatConj(inv, leg->baseQuats[anim->nodes[j].parent]);
    vu0_quatMul(leg->quats[leg->node], inv, q);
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
    ObjCharacter *cls = GetCharacterClass(w->obj);

    if (cls->hasParent != 0) {
        char *geom = cls->parentPoint;
        int pobj = GetGeometryPointerObject(geom);
        int node = GetGeometryPointerObjectParentNodeId(geom);
        ObjCharacter *pcls = GetCharacterClass(pobj);
        int j;
        int k;
        s128 *pq;

        if (pcls == 0 || node == -1)
            return;
        j = ((Skeleton *)pcls->skeleton)->nodes[node].parent;
        if (j == -1)
            return;
        pq = (s128 *)((j << 4) + (int)pcls->nodeQuats);
        k = w->skeleton->nodes[w->node].parent;
        rotQuatX(r0, (float *)pq, -0x8000);
        {
            float r2[4] __attribute__((aligned(16)));
            s128 *bq = (s128 *)((k << 4) + (int)w->baseQuats);

            vu0_quatConj(r2, bq);
            vu0_quatMul((s128 *)((w->node << 4) + (int)w->quats), r2, r0);
        }
    }
}

int character_ikcolattrfilter(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    kind = attribute & 0x7C000000;
    flags = attribute & (0xF800ULL << 20);
    mode = attribute & (0xF000ULL << 30);
    if (kind == 0x30000000 || kind == 0x04000000 || kind == 0x64000000 || kind == 0x68000000 ||
        kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0x8000ULL << 20) || flags == (0x8000ULL << 18) ||
        flags == (0xB800ULL << 20) || flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) ||
        flags == (0xE000ULL << 18) || flags == (0xA000ULL << 18) || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

int getPinAttackIKWorkSize(void *character)
{
    return GetCharacterClassInitParamNbOptionNodes(character) << 6;
}

void initPinAttackIKWork(void *object, void *arg1, PinAttackIK *ik)
{
    int n = ((Skeleton *)GetCharacterClass((int)object)->skeleton)->optionCount;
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
    ObjCharacter *character = GetCharacterClass((int)object);
    PinAttackIK *ik = 0;
    if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK &&
        (int)character->extraPart[1] == *CharIkTypeDef_PINATTACKIK) {
        ik = (PinAttackIK *)character->extraWork[1] + (index & 0xFFFEFFFF);
    }
    if (ik != 0) {
        ik->node = targetObject ? ((*targetObject >> 18) & 0xFFF) : -1;
        ik->flag = flags;
        ik->target.q = target->q;
    }
}

static unsigned EE_LONG footGroundColJudge(void *surface)
{
    return (*GetCollisionDBAttributeAdr(surface) >> 46) & 1;
}

void GetVolumeClippedTargetPos(s128 *out, int obj, unsigned int *ref, s128 *pos)
{
    VolInfo best;
    VolInfo info;
    s128 clip[1];
    VolInfo *pBest;
    ObjCharacter *chr = GetCharacterClass(obj);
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
    it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(chr->judgeGroup, id), 0);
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
    GetGeometryPointerPosition(B_0018A4E0, GetLayoutClass(w->obj)->parentPoint);
    *(s128 *)B_0018A4F0 = ZeroPoint;
}

void nico_IK_getAddSubPosition(float *out, IkLegWork *leg, float *v)
{
    Vec4 tmp;
    Vec4 pos;
    int obj = leg->obj;
    ObjLayout *layout = GetLayoutClass(obj);
    int node = leg->node;

    if (node > 0 && (node & 0x10000)) {
        int n = node & ~0x10000;
        GetCharacterClassOptionNodeLocalQuaternionPos(tmp, out, GetCharacterClass(obj), n, 0);
        return;
    }
    vu0_mul3(pos, leg->skeleton->nodes[node].pos, (float *)(layout->scale));
    quatPosApply(out, v, leg->quats[leg->node], pos);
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
    GetMotionMatrix(w->matrices, w->baseQuats, w->skeleton, w->quats, w->matA, w->matB);
}

void nico_IK_idDetect(IkLegWork *w)
{
    B_0018A560 = w->node & 0xFFFEFFFF;
}

int nico_IK_TargetFromRoot(IkLegWork *w)
{
    return GetMotionMatrixOfTargetFromRoot(w->matrices, w->baseQuats, w->skeleton, w->quats, w->matA, w->matB, w->node);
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
