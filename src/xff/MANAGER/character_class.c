/* The MANAGER character class (CalcNodeInterp .. ReleaseCharacterClassAddMotSyncAnimAll): creates and
 * releases character objects, moves their nodes to the motion's current frame every frame, and
 * reads and sets their state. Functions in Original order. */
#include "port.h"
#include "manager/character_class.h"
#include "vu0_ext.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char x0[0xC];
    int size;
} DldType;

typedef struct {
    char x0[0x8];
    DldType *type;
    int count;
    char *data;
} DldTable;

extern DldTable *DldSysUndefSymbol;
extern Vec4 ZeroPoint, ZeroVector, All1Vector, XUnitVector, YUnitVector, ZUnitVector, IdentityQuaternion;
extern void *MotRootDyn_XZ, *MotRootDyn_XZFIT, *MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB, *MotRootDyn_DIRECTPLAY;
extern void *MotRootDyn_ADDITIONAL, *MotRootDyn_AFTERADD, *MotRootDyn_AFTERPOSADD;
extern void *MotRootDyn_AFTERPOSADD_NOSKEL, *MotRootDyn_AFTERPOSADD_NOSKEL_STEMONLY;
extern EdgeInfo D_001365F0;
extern ParentInfo D_00136700;
extern InterpInfo D_00136760;
/* Debug switches. */
extern int motdebugprint, D_001365D0, D_001365D4, D_001365D8, D_001365DC, D_001365E0, D_001365EC;
extern void AddCharacterClassOptionNodeSubGeometries(void *, void *, void *, int);
extern void AddCharacterClassOptionNodeSubGeometry(void *, void *, void *, void *, int);
extern void AddCharacterClassSubGeometries(void *, void *, void *, void *, void *, float, void *);
#ifdef TARGET_PC
#define AddCharacterClassSubGeometries(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, int, float))AddCharacterClassSubGeometries)(a0, a1, a2, a3, a4, a6, a5)
#endif
extern void AddCharacterClassSubGeometriesOfMatrix(void *, void *, void *, void *, void *, void *,
                                                   void *, float);
extern void AddSubGeometry(void *, void *, void *, void *, void *, void *, void *, float, float,
                           float, void *, void *, void *, void *);
#ifdef TARGET_PC
#define AddSubGeometry(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13) \
    ((int (*)(int, int, int, int, int, int, int, int, int, int, int, float, float, float))AddSubGeometry)(a0, a1, a2, a3, a4, a5, a6, a10, a11, a12, a13, a7, a8, a9)
#endif
extern int AddTwoWayLinkNext(void *, void *);
extern void CalcRootFitting(void *, void *, void *, float, float);
extern void ChangeCharacterObjControlTarget(void *, void *);
extern void ChangeLayoutObjCollisionResourceAttribute(void *, int, int, int, int, int, int);
extern void CharaCtrlResetCtrlStatus(void *);
extern int CheckLegalCollisionGP(void *);
extern void *ClipCollisionFinder(void *, Vec4 *, Vec4 *, void *);
extern void CopyGeometryPointer(void *, void *);
extern void DeleteAllTwoWayLink(void *, void (*)(void *));
extern int DeleteTwoWayLink(void *);
extern void DivQuaternion(void *, void *, void *);
extern void ExecAnimeTableInfo(void *, void *, float);
extern void FinishCharacterObjAllAdditionMotion(void *);
extern void FlushCollisionFinder(void *);
extern void FlushJudgeVolumeObj(void *);
extern void FlushJudgeVolumeObjImmediate(void *);
extern void FlushLayoutObj(void *);
extern void FlushLayoutObjImmediate(void *);
extern void ForceAcceptMotionControlChange(void *, int);
extern void GetCharaRootDynamics(void *, void *, int, int, void *, void *, float, float, float,
                                 float);
extern void GetCharaRootDynamicsAfter(void *, void *, float, float);
extern void GetCharacterClassGazeAddMotions(void *, void *);
extern void GetClothDynamics(void *, float, float, int, void *);
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
extern int GetCollisionEdgeLinkDBWorkSize(int);
extern int GetCollisionFinderWorkSize(int, int, int);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float GetDissolveAnimation(void *, int);
extern void *GetGeometryPointerObject(void *);
extern void GetGeometryPointerSurfaceAttribute(void *, void *);
extern void GetGeometryPointerWithCollisionDBDataGlobalPoint(void *, void *, int);
extern void GetInitialInverseMatrix(void *, void *);
extern int GetJudgeVolumeClassWorkSize(void *);
extern void *GetLayoutClass(void *);
extern void GetLayoutClassWindGeometry(void *, void *);
extern int GetLayoutObjWorkSize(void *);
extern float GetMorphAnimation(void *, float);
extern int GetMotionColSphereInfo(void *, void *, float);
extern void GetMotionFloatFrame(void *, void *, void *, float);
extern int GetMotionGazeDirInfo(void *, void *, float);
extern void GetMotionIntFrame(void *, void *, int, int);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern void GetMotionNodeBasePos(Vec4 *, void *, void *, int);
extern void GetMotionNodeBaseQuaternion(Vec4 *, Skeleton *, Vec4 *, int);
extern void GetMotionNodeParentBaseQuaternion(Vec4 *, void *, void *, int);
extern void GetMotionOptionNodeBooleanInfoFloatFrame(void *, void *, int, float, float);
extern int GetMotionOptionNodeFloatFrame(void *, void *, void *, void *, int, float);
extern int GetMotionOptionNodeParentId(void *, int);
extern int GetMotionOptionNodePhysicalId(void *, int);
extern int GetMotionResourceFrames(void *);
extern int GetMotionResourceOriginalFrames(void *);
extern int GetMotionRootDirInfo(void *, void *, float);
extern void GetMotionRootFloatFrame(void *, void *, float);
extern void GetMotionRootInfo(void *, void *, void *, float, float, float);
extern void GetMotionRootIntFrame(void *, void *, int);
extern int GetMotionVersion(void *);
extern int GetOptionNodePhysicalNodeId(void *, void *, int);
extern float GetQuaternionAxisRotInfo(void *, void *);
extern void *GetScriptCharacterClass(void *);
extern int GetSkeletonFocusNode(void *);
extern void InitAnimationClass(void *, void *);
extern void InitAnimationClassWithFrame(void *, void *, float);
extern int InitCollisionEdgeLinkDB(void *, int);
extern int InitCollisionFinderWithRelyNumber(void *, void *, int, int);
extern void InitDamageClass(void *);
extern void InitGazeAddChannelDef(void *, void *);
extern void InitJudgeVolumeClass(void *, void *, void *);
extern int InitLayoutObj(void *, void *);
extern void InitMotionBoolInfo(void *);
extern void InitScriptControlButtonCallBack(void *);
extern void InitTwoWayLink(void *, void *);
extern void InitViewIntervalClip(void *);
extern void MultiGlobalQuaternionToRootSkeleton(void *, void *, void *);
extern void OptimizeMotionOrient(unsigned int *);
extern void ReleaseCollisionEdgeLinkDB(void *);
extern void ReleaseCollisionFinder(void *);
extern void ResetCharacterClassMotionShiftInfo(void *, void *, float);
extern void ResetCharacterClassPositionMemoryInfo(void *);
extern void ResetClothDynamics(void *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern unsigned int *SetDemoMotionOrientInfo(void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void SetLayoutObjCollisionEnableFlag(void *, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void UpdateLayoutClassGeometry(void *);
extern void UpdateLayoutClassPastGeometry(void *);
extern void _isysCreateSubMsgQueue(void *, void *, int, int);
extern void callEntryFunc(void *, void *, void *);
extern void character_motchange_adjustrootrot(void *, void *, int, void *, float);
extern int charrootdyn_getMotionRootInfo(void *, void *, void *, void *, float);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_resetChainFindStatus(void *);
extern void charrootdyn_resetHColFindFlag(void *);
extern void charrootdyn_resetVColEdgeFindFlag(void *);
extern void charrootdyn_resetVColFindFlag(void *);
extern void charrootdyn_resetkeepcolhitstatus(void *);
extern void entrySyncAnim(void *, void *, void *, int, float);
extern void iosCopyMatrix(void *, void *);
extern float iosFloatModulo(float, float);
extern void iosFree(void *);
extern float iosGetTableCos(short);
extern void iosJumpRecoverPoint(const char *);
extern void *iosMallocAlign(void *, int, int);
extern void isysDeleteGroupAllObj(void *);
extern void isysGroupForExit(void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysInitGroup(void *);
extern void isysRequestDeleteObj(void *);
extern void *memset(void *, int, unsigned int);
extern void resourceRot(void *, void *, void *, int, void *);
extern int strcmp(const char *, const char *);

static void func_00041068(CharacterClass *c);
static void func_00048058(void *object);
static void func_00048360(void *object);

/* out = a * b * c */
#ifdef TARGET_PC
#define quatMul3(out, a, b, c)                              \
    do { \
        vu0_load(29, (char *)(a)); \
        vu0_load(30, (char *)(b)); \
        vu0_mul(&VF(31), VU0_XYZW, VF(29), VF(30)); \
        vu0_add(&VF(31), VU0_X, VF(31), vu0_bc(VF(31), 1)); \
        vu0_add(&VF(31), VU0_X, VF(31), vu0_bc(VF(31), 2)); \
        vu0_sub(&VF(31), VU0_W, VF(31), vu0_bc(VF(31), 0)); \
        vu0_mul(&VF(5), VU0_XYZ, VF(30), vu0_bc(VF(29), 3)); \
        vu0_mul(&VF(6), VU0_XYZ, VF(29), vu0_bc(VF(30), 3)); \
        vu0_opmula(VF(30), VF(29)); \
        vu0_opmsub(&VF(7), VF(29), VF(30)); \
        vu0_add(&VF(31), VU0_XYZ, VF(5), VF(6)); \
        vu0_add(&VF(31), VU0_XYZ, VF(31), VF(7)); \
        vu0_load(30, (char *)(c)); \
        vu0_move(&VF(29), VU0_XYZW, VF(31)); \
        vu0_mul(&VF(31), VU0_XYZW, VF(29), VF(30)); \
        vu0_add(&VF(31), VU0_X, VF(31), vu0_bc(VF(31), 1)); \
        vu0_add(&VF(31), VU0_X, VF(31), vu0_bc(VF(31), 2)); \
        vu0_sub(&VF(31), VU0_W, VF(31), vu0_bc(VF(31), 0)); \
        vu0_mul(&VF(5), VU0_XYZ, VF(30), vu0_bc(VF(29), 3)); \
        vu0_mul(&VF(6), VU0_XYZ, VF(29), vu0_bc(VF(30), 3)); \
        vu0_opmula(VF(30), VF(29)); \
        vu0_opmsub(&VF(7), VF(29), VF(30)); \
        vu0_add(&VF(31), VU0_XYZ, VF(5), VF(6)); \
        vu0_add(&VF(31), VU0_XYZ, VF(31), VF(7)); \
        vu0_store((char *)(out), 31); \
    } while (0)
#else
#define quatMul3(out, a, b, c)                              \
    __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"             \
                         "lqc2 vf30, 0x0(%2)\n"             \
                         "vmul.xyzw vf31, vf29, vf30\n"     \
                         "vaddy.x vf31, vf31, vf31y\n"      \
                         "vaddz.x vf31, vf31, vf31z\n"      \
                         "vsubx.w vf31, vf31, vf31x\n"      \
                         "vmulw.xyz vf5, vf30, vf29w\n"     \
                         "vmulw.xyz vf6, vf29, vf30w\n"     \
                         "vopmula.xyz ACC, vf30, vf29\n"    \
                         "vopmsub.xyz vf7, vf29, vf30\n"    \
                         "vadd.xyz vf31, vf5, vf6\n"        \
                         "vadd.xyz vf31, vf31, vf7\n"       \
                         "lqc2 vf30, 0x0(%3)\n"             \
                         "vmove.xyzw vf29, vf31\n"          \
                         "vmul.xyzw vf31, vf29, vf30\n"     \
                         "vaddy.x vf31, vf31, vf31y\n"      \
                         "vaddz.x vf31, vf31, vf31z\n"      \
                         "vsubx.w vf31, vf31, vf31x\n"      \
                         "vmulw.xyz vf5, vf30, vf29w\n"     \
                         "vmulw.xyz vf6, vf29, vf30w\n"     \
                         "vopmula.xyz ACC, vf30, vf29\n"    \
                         "vopmsub.xyz vf7, vf29, vf30\n"    \
                         "vadd.xyz vf31, vf5, vf6\n"        \
                         "vadd.xyz vf31, vf31, vf7\n"       \
                         "sqc2 vf31, 0x0(%0)\n"             \
                         :                                  \
                         : "r"(out), "r"(a), "r"(b), "r"(c) \
                         : "memory")
#endif

static inline void lerp4(void *out, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
#endif
}

static inline void clearVector(void *v)
{
#ifdef TARGET_PC
    {
        __builtin_memset((char *)(v), 0, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(v) : "memory");
#endif
}

/* v turned by q. */
static inline void rotate(void *d, void *q, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(d), 10);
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
                         :
                         : "r"(d), "r"(q), "r"(v));
#endif
}

/* v turned by q and moved by pos. */
static inline void rotateAndMove(void *out, void *q, void *pos, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(pos));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
#endif
}

/* Goes from b to a by t, along the shorter way. */
static inline void mixQuaternions(void *out, void *a, void *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((Vec4 *)b)->q;
    dot.f = vu0_dot4(a, &tmp);
    if (dot.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

static inline void fillQuaternions(Vec4 *destination, Vec4 *value, int count)
{
    if (count > 0) {
        int remaining = count;
        do {
            destination->q = value->q;
            remaining--;
            destination++;
        } while (remaining != 0);
    }
}

static inline DldTable *dldTable(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(DldTable **)((char *)reference - offset) : 0;
}

static inline int dldCount(unsigned int *reference)
{
    DldTable *table = dldTable(reference);

    return table != 0 && table != DldSysUndefSymbol ? table->count : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    DldTable *table = dldTable(reference);

    return table != 0 && table != DldSysUndefSymbol
               ? table->data + ((*reference >> 18) & 0xFFF) * table->type->size
               : 0;
}

/* The class data of a character object, 0 for other objects. */
static inline CharacterClass *characterClass(void *object)
{
    switch (((unsigned char *)object)[8]) {
    case 9:
        return (CharacterClass *)((char *)object + 0x90);
    case 0x16:
        return (CharacterClass *)((char *)object + 0x90);
    default:
        return 0;
    }
}

static inline void unlinkParent(SecureParentInfo *parent)
{
    if (parent->valid != 0) {
        parent->valid = 0;
        DeleteTwoWayLink(parent->link);
    }
}

/* Stops following another character's motion. */
static inline void unlinkSync(CharacterClass *c)
{
    if (c->source != 0) {
        DeleteTwoWayLink(c->syncLink);
        c->animMode = 0;
        c->source = 0;
        c->xD91 = 0;
    }
}

/* Asks for the deletion of every object in a group, and empties it. */
static inline void releaseGroup(void *group)
{
    void *object = 0;
    void **entry;

    for (entry = isysGroupForFirst(group, 0); entry != 0; entry = isysGroupForNext(entry, 0)) {
        object = *entry;
        isysRequestDeleteObj(object);
    }
    if (object != 0)
        isysGroupForExit(object, 0);
    isysDeleteGroupAllObj(group);
}

static inline unsigned char copiesRootQuat(CharacterClass *c) { return c->geometryFlags & 1; }

static inline void updateGeometry(CharacterClass *c)
{
    UpdateLayoutClassGeometry(c);
    if (c->geometryFlags & 8) {
        int i;

        for (i = 0; i < c->nodeCount; ++i)
            vu0_mulMatrix((void *)(i * 64 + (int)c->x160), (void *)(i * 64 + (int)c->x15C), (void *)(i * 64 + (int)c->inverseMatrices));
    }
    if (copiesRootQuat(c))
        c->x450.q = c->nodeQuats->q;
}

static inline void updateLastGeometry(CharacterClass *c)
{
    c->x500.q = c->rootLastPos->q;
    UpdateLayoutClassPastGeometry(c);
    c->finderLastPos.q = c->finderPos.q;
}

/* The base matrices of a character whose motion is being blended are built on first use. */
static inline void buildBaseMatrices(CharacterClass *c)
{
    if (c->baseMatricesValid == 0) {
        GetMotionMatrix(c->baseMatrices, c->baseMatrixQuats, c->skeleton, c->baseQuats, &c->position,
                        &c->scale);
        c->baseMatricesValid = 1;
    }
}

/* Makes the character the one that controls itself. */
static inline void resetTarget(void *object)
{
    CharacterClass *c = characterClass(object);
    CharacterClass *other = characterClass(object);
    void *current = c->controlTarget;

    characterClass(current)->controlSource = current;
    ChangeCharacterObjControlTarget(object, object);
    other->controlSource = object;
}

static inline void resetInterpRootOfs(CharacterClass *c)
{
    Skeleton *skeleton = c->skeleton;

    c->x6D0.q = ZeroPoint.q;
    if (skeleton)
        c->x6D0.f[1] = skeleton->root.f[1];
}

static inline void resetMotInterp(CharacterClass *c)
{
    c->interpLength = 0.0f;
    c->interpRatio = 1.0f;
    c->x728 = 0.0f;
    c->turnRate = 0.0f;
    c->x73C = 1.0f;
    c->x740 = c->x1140->x138;
    c->x744 = 1.0f;
}

static inline void resetWaterStatus(CharacterClass *c)
{
    c->x361 = 0;
    c->x362 = 0;
    c->x10C8 = 0;
    c->x10C4 = 0;
    c->x10CC = 0.0f;
}

static inline void setColSphereOverride(void *object, void *func, void *arg)
{
    CharacterClass *c = characterClass(object);

    c->sphereFunc = func;
    c->sphereArgument = arg;
}

static inline void setXZFitJudge(void *object, void *func, int flag)
{
    CharacterClass *c = characterClass(object);

    c->xzFitJudge = func;
    c->xzFitJudgeFlag = flag;
}

static inline void resetIKNodeInterp(CharacterClass *c)
{
    int i;
    int n;

    if (c->skeleton == 0)
        return;
    n = c->skeleton->nodeCount;
    for (i = 0; i < n; i++) {
        c->ikBlendTime[i] = 0.0f;
        c->ikBlendDuration[i] = 0.0f;
    }
}

static inline void resetIKState(IKInfo *ik)
{
    ik->enable = 0;
    ik->xB0 = 0.0f;
    ik->weight = 1.0f;
    ik->xB4 = 0.0f;
    ik->active = 0;
    ik->range = 100.0f;
    ik->xC0 = 0;
}

static inline void resetIKInfo(CharacterClass *c)
{
    if (c->skeleton != 0) {
        int n = c->skeleton->optionCount;
        IKInfo *ik = c->ik;

        while (n--) {
            resetIKState(ik);
            ik++;
        }
    }
}

/* A motion's root turn at a frame, scaled by ratio with the node rotations turned along. Returns 0 when
 * the motion has none. */
static inline int scaledTurn(Vec4 *turn, void *motion, float frame, float ratio, Vec4 *quats, Skeleton *skeleton)
{
    if (GetMotionRootDirInfo(turn, motion, frame)) {
        if (ratio != 1.0f) {
            Vec4 q;
            Vec4 axis;
            float angle = GetQuaternionAxisRotInfo(&axis, turn);

            SetQuaternionByAxisRotateVWithNoRegularize(
                &q, (int)(angle * (ratio - 1.0f) * 32768.0f / 3.1415927f), &axis);
            MultiGlobalQuaternionToRootSkeleton(quats, &q, skeleton);
            vu0_quatMul(turn, turn, &q);
        }
        return 1;
    }
    vu0_clear(turn);
    return 0;
}

/* Calls the functions queued for the end of the frame. */
static inline void acceptMotionShift(void *object)
{
    CharacterClass *c = characterClass(object);
    int count = c->shiftFuncCount;

    if (count > 0) {
        int n = count;
        MotionCallback *func = c->shiftFuncs;

        do {
            if (*func != 0) {
                (*func)(object);
                *func = 0;
            }
            n--;
            func++;
        } while (n != 0);
    }
    c->shiftFuncCount = 0;
}

/* Swaps the option node positions of this frame and the last one. */
static inline void flipOptionNodes(CharacterClass *c)
{
    c->x1130 = ((unsigned char)c->x1130 + 1) & 1;
    if (c->x1130) {
        c->optionWorld = c->x2F8;
        c->optionLastWorld = c->x2F4;
    } else {
        c->optionWorld = c->x2F4;
        c->optionLastWorld = c->x2F8;
    }
}

static inline void motionBaseQuaternion(Vec4 *out, CharacterClass *c)
{
    Vec4 temp;
    Vec4 *selected;
    Skeleton *skeleton = c->skeleton;
    int node = c->rootNode;
    int quats = (int)c->nodeQuats;

    if (!skeleton || skeleton->nodes[node].twist == -1) {
        selected = (Vec4 *)(quats + node * 16);
    } else {
        selected = &temp;
        GetMotionNodeBaseQuaternion(selected, skeleton, (Vec4 *)quats, node);
    }
    vu0_quatMul(out, selected, &c->rootNodeQuat);
}

static inline void quatRotF(void *out, void *quat, void *vec)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(vec));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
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
                         : "r"(out), "r"(vec), "r"(quat));
#endif
}

#define mulRotF(OUT, A, T, ANG, AX)                                 \
    {                                                               \
        void *o_ = (OUT);                                           \
        void *a_ = (A);                                             \
        SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); \
        ASM_BARRIER_VOLATILE("" : : "r"(a_));                       \
        vu0_quatMul(o_, a_, &T);                                        \
    }
#define mulRot(OUT, A, T, ANG, AX)                                  \
    {                                                               \
        void *o_ = (OUT);                                           \
        void *a_ = (A);                                             \
        SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); \
        vu0_quatMul(o_, a_, &T);                                        \
    }

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector4;

/* Node rotations between the previous and the current motion of a character. Returns 0 when the
 * motion change is over and the current motion is used as it is. */
int CalcNodeInterp(void *object, Motion *motion, void *unused, float swing)
{
    int result = 0;
    CharacterClass *c = characterClass(object);
    Vector4 q;
    short rz;
    short rx;
    void *dyn;
    Vec4 *base;
    float ratio;
    Vec4 *in;
    int count;
    Vec4 *out;
    Vec4 *mid;
    SkeletonNode *node;
    int i;

    rz = c->x728 * 32768.0f / 3.14159265f;
    rx = c->x440 * 32768.0f / 3.14159265f;
    memset(&q, 0, 16);
    q.w = 1.0f;
    c->position.q = c->rootPos->q;
    c->rotation.q = c->rootQuat->q;
    dyn = dldEntry(&motion->rootDyn);
    {
        Vector4 t10;
        Vector4 t20;
        Vector4 t30;
        Vector4 t40;

        if (dyn == MotRootDyn_XZ) {
            memset(&t30, 0, 16);
            t30.y = c->x6D0.f[1];
            t20 = t30;
            mulRot(&c->rotation, c->rootQuat, t30, rz, &ZUnitVector);
            quatRotF(&t10, &c->rotation, &t20);
            c->position.f[0] += t10.x;
            c->position.f[2] += t10.z;
            c->position.f[1] -= c->x6D0.f[1] - t10.y;
            mulRotF(&q, &q, t40, rz, &ZUnitVector);
        } else if (dyn == MotRootDyn_XZFIT) {
        } else if (dyn == MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB) {
            mulRotF(&q, &q, t10, rx, &XUnitVector);
            mulRotF(&q, &q, t20, rz, &ZUnitVector);
            vu0_quatMul(&c->rotation, c->rootQuat, &q);
        } else {
            mulRotF(&q, &q, t10, rz, &ZUnitVector);
        }
    }
    base = c->rootQuat;
    ratio = c->interpRatio;
    in = c->motionQuats;
    out = c->blendQuats;
    node = c->skeleton->nodes;
    count = c->skeleton->nodeCount;
    if (!(ratio >= 1.0f)) {
        c->baseMatricesValid = 0;
        mid = c->baseQuats = c->interpQuats;
        i = 0;
    } else {
        c->baseQuats = out;
        for (i = 0; i < count; i++, in++, out++, node++) {
            if (node->twist < 0)
                quatMul3(out, base, &q, in);
            else
                out->q = in->q;
        }
        goto done;
    }
    for (; i < count; i++, mid++, in++, out++, node++) {
        if (node->twist < 0) {
            quatMul3(mid, base, &q, in);
            if (c->xA29 != 0) {
                Vec4 turn;
                void *axis = c->turnFrom.s.axis;
                float angle = c->turnFrom.s.angle;
                float back;

                SetQuaternionByAxisRotateVWithNoRegularize(
                    &turn, angle * swing * 32768.0f / 3.14159265f, axis);
                vu0_quatMul(out, &turn, out);
                back = -(1.0f - ratio) * 49152.0f;
                if (angle < 0.0f)
                    back = -back;
                {
                    /* Shifted by hand, so both halves of the conversion to short stay together. */
                    register int unwind REGPIN("$2") = back;

                    ASM_BARRIER("" : "+r"(unwind));
                    unwind <<= 16;
                    ASM_BARRIER("" : "+r"(unwind));
                    SetQuaternionByAxisRotateVWithNoRegularize(&turn, unwind >> 16, axis);
                }
                vu0_quatMul(mid, &turn, mid);
            }
            mixQuaternions(out, mid, out, ratio);
        } else {
            mid->q = in->q;
            mixQuaternions(out, mid, out, ratio);
        }
        vu0_normalize4To(out, out);
        /* An extra use of out, which gives it the Original's register. */
        ASM_BARRIER("" : : "r"(out));
    }
    result = 1;
done:
    return result;
}

/* What an inverse kinematics solver works on. */
typedef struct IKContext {
    void *object;
    Vec4 *localQuats;
    Matrix *matrices;
    Vec4 *quats;
    Skeleton *skeleton;
    int node;
    void *parameters;
    Vec4 up;
    Matrix world;
    Matrix inverse;
    Vec4 *direction;
    Vec4 *position;
    Vec4 *scale;
} IKContext;

typedef struct {
    unsigned int focus;
    void (*solve)(IKContext *);
    unsigned int parameters;
} IKEntry;

static inline void *dldData(unsigned int *reference)
{
    /* Volatile: the Original reads the reference again for the count. */
    unsigned int offset = *(volatile unsigned int *)reference;
    DldTable *table;

    offset &= 0x3FFFF;
    table = offset != 0 ? *(DldTable **)((char *)reference - offset) : 0;
    return table != 0 && table != DldSysUndefSymbol ? table->data : 0;
}

static inline void setGeometryMatrix(void *dst, void *q, void *t)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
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
                         :
                         : "r"(dst), "r"(q)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(t));
#endif
}

static inline float notNegative(float x)
{
    if (!(x >= 0.0f))
        x = 0.0f;
    return x;
}

static inline void resetIKStateOnce(IKInfo *ik) { resetIKState(ik); }

/* Applies a motion's inverse kinematics to a character's node rotations, and blends out the nodes
 * that inverse kinematics no longer drives. */
void CalcNodeQuaternionWithIK(void *object, Motion *motion, Vec4 *direction, int current,
                              float step,
                              float inverseStep)
{
    CharacterClass *c = characterClass(object);
    unsigned int *reference = &motion->ikEntries;
    IKEntry *entry = dldData(reference);
    int i0, i1, i2, i4, i5;

    if (entry != 0 && c->x52C != 0) {
        int count = dldCount(reference);
        Vec4 *position = &c->position;
        Vec4 *scale = &c->scale;

        GetMotionMatrix(c->nodeMatrices, c->nodeQuats, c->skeleton, c->localQuats, position,
                        scale);
        if (current) {
            c->baseMatrices = c->currentMatrices;
            c->baseMatrixQuats = c->currentQuats;
            c->baseMatricesValid = 0;
        } else {
            c->baseMatrices = c->nodeMatrices;
            c->baseMatrixQuats = c->nodeQuats;
            c->baseMatricesValid = 1;
        }
        {
            int nodes = c->skeleton->nodeCount;
            int optionNodes = c->skeleton->optionCount;
            int nodeUsed[nodes];
            int optionUsed[optionNodes];
            IKContext context;
            Vec4 opposite;

            for (i0 = 0; i0 < nodes; i0++)
                nodeUsed[i0] = 0;
            for (i1 = 0; i1 < optionNodes; i1++)
                optionUsed[i1] = 0;
            context.object = object;
            context.localQuats = c->localQuats;
            context.matrices = c->nodeMatrices;
            context.quats = c->nodeQuats;
            context.skeleton = c->skeleton;
            context.scale = scale;
            context.position = position;
            context.direction = direction;
            {
                register Vec4 *up REGPIN("$5") = &context.up;

                ASM_BARRIER("" : "+r"(up));
                vu0_axisY(up, c->rootQuat);
            }
            {
                Matrix *world = &context.world;
                register Vec4 *origin REGPIN("$3");

                ASM_BARRIER("" : "+r"(world));
                vu0_scale3(&opposite, direction, -1.0f);
                origin = position;
                ASM_BARRIER("" : "+r"(origin));
                setGeometryMatrix(world, &c->motionQuat, origin);
                vu0_apply(&world->r[3], world, &opposite);
                vu0_invert(&context.inverse, world);
            }
            while (count-- != 0) {
                void (*solve)(IKContext *) = entry->solve;

                context.node = GetSkeletonFocusNode(entry);
                context.parameters = &entry->parameters;
                solve(&context);
                if (context.node > 0 && (context.node & 0x10000))
                    optionUsed[context.node & ~0x10000] = 1;
                else
                    nodeUsed[context.node] = 1;
                entry++;
            }
            for (i2 = 0; i2 < optionNodes; i2++) {
                if (optionUsed[i2] == 0) {
                    IKInfo *state = &c->ik[i2];

                    state->position.q = c->baseRoot.q;
                    state->rotation.q = IdentityQuaternion.q;
                    resetIKStateOnce(&c->ik[i2]);
                }
            }
            for (i2 = 0; i2 < nodes; i2++) {
                float *time = &c->ikBlendTime[i2];

                if (nodeUsed[i2] == 0) {
                    if (*time > 0.0f && c->ikBlendDuration[i2] != 0.0f) {
                        mixQuaternions(&c->localQuats[i2], &c->ikBlendQuats[i2],
                                        &c->localQuats[i2], *time);
                        vu0_normalize4(&c->localQuats[i2]);
                        *time -= step / c->ikBlendDuration[i2];
                        *time = notNegative(*time);
                    }
                }
            }
        }
    } else {
        CharacterClass *owner;
        int count;

        if (c->skeleton != 0) {
            int count = c->skeleton->optionCount;
            IKInfo *state = c->ik;

            while (count-- != 0) {
                resetIKState(state);
                state++;
            }
        }
        owner = characterClass(object);
        count = owner->skeleton->optionCount;
        for (i4 = 0; i4 < count; i4++) {
            IKInfo *state = &owner->ik[i4];

            state->position.q = owner->baseRoot.q;
            state->rotation.q = IdentityQuaternion.q;
        }
        if (c->skeleton != 0) {
            int nodes = c->skeleton->nodeCount;

            for (i5 = 0; i5 < nodes; i5++) {
                c->ikBlendTime[i5] = 0.0f;
                c->ikBlendDuration[i5] = 0.0f;
            }
        }
    }
    func_00048058(object);
}

/* Follows another character's motion through an addition animation. */
void SetCharacterClassMotionAddSyncMode(CharacterClass *c, void *target)
{
    unlinkSync(c);
    AddTwoWayLinkNext(characterClass(target)->syncLinks, c->syncLink);
    c->animMode = 2;
    c->source = target;
    if (target != 0)
        c->xD91 = *(char *)&characterClass(target)->x1070;
    else
        c->xD91 = 0;
    c->syncLength = 0.0f;
    fillQuaternions(c->syncQuats, &IdentityQuaternion, c->skeleton->nodeCount);
    c->syncPosition.q = ZeroVector.q;
    c->syncShift.q = ZeroVector.q;
}

static inline void lerpNorm(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    vu0_lerp4(out, a, b, t);
    vu0_normalize4(out);
}

/* c: working copy of dst, negated when the two rotations are more than 180 degrees apart. */
static inline void slerpTo(Vec4 *dst, Vec4 *q, Vec4 *c, float t)
{
    union {
        float f;
        int i;
    } dv;

    dv.f = vu0_dot4(q, c);
    if (dv.i < 0)
        vu0_scale4(c, c, -1.0f);
    lerpNorm(dst, q, c, t);
}

/* Blends each parentless option node's rotation and position towards the character's option pose. */
static void func_00041068(CharacterClass *c)
{
    Skeleton *skeleton = c->skeleton;
    int n = 0;
    int i;

    if (skeleton)
        n = skeleton->optionCount;
    for (i = 0; i < n; i++) {
        Vec4 q;
        Vec4 p;
        Vec4 pos;
        Vec4 rot;
        Vec4 cq;
        Vec4 *dq;
        Vec4 *dp;
        float t;

        if (GetMotionOptionNodeParentId(skeleton, i) >= 0)
            continue;
        GetCharacterClassOptionNodeLocalQuaternionPos(&q, &p, c, i, 1);
        vu0_quatMul(&rot, &c->rotation, &q);
        pos.q = p.q;
        dq = c->x2E4 + i;
        t = c->interpRatio;
        dp = c->optionWorld + i;
        if (t < 1.0f) {
            cq.q = dq->q;
            slerpTo(dq, &rot, &cq, t);
            vu0_lerp3(dp, &pos, dp, t);
        } else {
            dq->q = rot.q;
            dp->q = pos.q;
        }
    }
}

/* Updates the character class option nodes: for each option node, takes its motion frame (or the rest
 * pose when the node has no physical id), adds the sub geometries and scales the result. The s3
 * address is built from a base and offset pinned to $v1/$v0, and the frame call's arguments are pinned
 * and set up in the Original's order behind empty asms. */
static void func_00041260(CharacterClass *c_)
{
    register CharacterClass *c REGPIN("$17") = c_;
    s128 buf[1];
    int count = 0;
    volatile char *v90;
    char *bp;

    char *opt = (char *)c->skeleton;
    int i;
    char *s2;
    char *s5;
    char *s4;
    char *s6;
    char *s0;
    register char * s3 REGPIN("$19");
    register int id REGPIN("$2");
    int flag;

    if (opt)
        count = *(int *)(opt + 0x20);
    i = 0;
    s2 = (char *)c->optionPositions;
    s5 = (char *)c->optionQuats;
    s4 = c->optionBools;
    if (count > 0) {
        v90 = (char *)&c->scale;
        s6 = (char *)&c->anim;
        goto first;
        for (;;) {
            opt = (char *)c->skeleton;
            do {
first:
            {
                register char *base REGPIN("$3") = *(char **)(opt + 0x24);
                register int off REGPIN("$2") = i * 64;
                s3 = base + off;
            }
            s0 = *(char **)s6;
            bp = (char *)buf;
            id = -1;
            if (s0 != 0) {
                char *p = s0 + 0x50;
                if (p != 0)
                    id = GetOptionNodePhysicalNodeId(opt, p, i);
            }
            if (id >= 0) {
                {
                    register char *a2 REGPIN("$6") = bp;
                    register char *a3 REGPIN("$7");
                    register int t REGPIN("$8");
                    register float f REGPIN("$f12");

                    f = *(float *)(s6 + 8);
                    ASM_BARRIER("" :: "r"(a2), "f"(f));
                    a3 = s0 + 0x50;
                    ASM_BARRIER("" :: "r"(a3));
                    t = id;
                    GetMotionOptionNodeFloatFrame(s5, s2, a2, a3, t, f);
                }
                flag = c->additionsEnabled;
            } else {
                *(s128 *)s5 = *(s128 *)(s3 + 0x20);
                *(s128 *)s2 = *(s128 *)(s3 + 0x10);
                *(s128 *)bp = All1Vector.q;
                flag = c->additionsEnabled;
            }
            if (flag) {
                AddCharacterClassOptionNodeSubGeometries(s5, s2, c, i);
                if (c->animMode == 2) {
                    if (c->syncAnim.motion != 0 || c->syncRatio < 1.0f)
                        AddCharacterClassOptionNodeSubGeometry(s5, s2, c, &c->syncAnim, i);
                }
            }
#ifdef TARGET_PC
            {
                vu0_load(5, (char *)(s2));
                vu0_load(6, (char *)(v90));
                vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
                vu0_store((char *)(s2), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vmul.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(s2), "r"(v90) : "memory");
#endif
            s0 = 0;
            if (*(int *)s6)
                s0 = *(char **)s6 + 0x50;
            opt = (char *)c->skeleton;
            s4[2] = 0;
            s4[1] = 0;
            s4[0] = 0;
            if (s0) {
                if (*(int *)opt > 0) {
                    if (GetMotionVersion(s0) >= 5) {
                        int pid = GetMotionOptionNodePhysicalId(s0, i);
                        if (pid >= 0)
                            GetMotionOptionNodeBooleanInfoFloatFrame(s4, s0, pid, *(float *)(s6 + 8), *(float *)(s6 + 0xC));
                    }
                }
            }
            i++;
            s2 += 0x10;
            s5 += 0x10;
            s4 += 3;
            if (!(i < count))
                return;
            } while (0);
        }
    }
}

/* point turned by q and moved by pos, in place. */
static inline void movePoint(void *point, void *pos, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(point), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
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
                         : : "r"(point), "r"(pos), "r"(q) : "memory");
#endif
}

/* Sets each option node's position from its local position, walked up through the option node parents.
 * The final transform sits inside the walk loop, after the parent step's continue, so the positions
 * offset is hoisted after the loop's other invariants like the Original. opt is pinned to $s4; the
 * loop test reads the volatile n into a $v1 pin and the compare into $v0. */
static void func_00041488(CharacterClass *c)
{
    Vec4 pos;
    Vec4 quat;
    Vec4 ppos;
    Vec4 pquat;
    volatile int n;
    register int *opt REGPIN("$20");
    int i;
    int p;

    n = 0;
    opt = (int *)c->skeleton;
    if (opt)
        n = opt[8];
    for (i = 0; ({ register int nv REGPIN("$3") = n; register int lt REGPIN("$2") = i < nv; lt; }); i++) {
        if (GetMotionOptionNodeParentId(opt, i) < 0)
            continue;
        p = GetMotionOptionNodeParentId(opt, i);
        GetCharacterClassOptionNodeLocalQuaternionPos(&quat, &pos, c, i, 1);
        for (;;) {
            if (p > 0 && (p & 0x10000)) {
                p &= ~0x10000;
                GetCharacterClassOptionNodeLocalQuaternionPos(&pquat, &ppos, c, p, 1);
                movePoint(&pos, &ppos, &pquat);
                p = GetMotionOptionNodeParentId(opt, p);
                continue;
            }
            vu0_apply(&c->optionWorld[i], c->x15C[p].r, &pos);
            break;
        }
    }
}

/* Moves a character to its motion's current frame: root position and shift, node rotations, sub
 * geometry and the root's turn. */
static int func_00041670(void *object, float rate, float scale)
{
    CharacterClass *c = characterClass(object);
    Skeleton *skeleton = c->skeleton;
    CharAnim *anim = &c->anim;
    int nodeCount = skeleton->nodeCount;
    CharTuning *tuning = c->x1140;
    Motion *motion = anim->motion;
    char *res;
    float frame;
    int blend;
    int root;
    Vec4 *pos;
    Vec4 *shift;
    Vec4 *size;
    Vec4 *turn;

    c->x9E0.q = ZeroVector.q;
    if (motion == 0)
        return 0;
    res = motion->resource;
    frame = anim->frame;
    if (res == 0)
        return 0;
    pos = &c->motionPos;
    shift = &c->motionShift;
    size = &c->scale;
    turn = &c->rootTurn;
    root = 0;
    if (!((motion->flags >> 26) & 1))
        root = c->x53B == 0;
    blend = 0;
    if (!((motion->flags >> 17) & 1))
        blend = c->x53A == 0;
    if (root) {
        if (!charrootdyn_getMotionRootInfo(pos, shift, c, res, scale))
            return 0;
        if (blend) {
            GetMotionFloatFrame(c->motionQuats, res, skeleton, frame);
            resourceRot(c->motionQuats, pos, shift, motion->x34, skeleton);
        } else {
            GetMotionIntFrame(c->motionQuats, res, (int)frame, nodeCount);
        }
    } else {
        if (blend) {
            GetMotionRootInfo(pos, shift, res, frame, anim->prevFrame, scale);
            GetMotionFloatFrame(c->motionQuats, res, skeleton, frame);
            resourceRot(c->motionQuats, pos, shift, motion->x34, skeleton);
        } else {
            int intFrame = (int)frame;

            GetMotionRootIntFrame(pos, res, intFrame);
#ifdef TARGET_PC
            {
                __builtin_memset((char *)(shift), 0, 16);
            }
#else
            __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(shift) : "memory");
#endif
            GetMotionIntFrame(c->motionQuats, res, intFrame, nodeCount);
        }
    }
    if (root) {
        Vec4 *extra;
        float *offset;

        if (c->x144 != 0) {
            *(float *)(c->x144 + 0x244) = GetDissolveAnimation(res, (int)frame);
            *(float *)(c->x144 + 0x24C) = GetMorphAnimation(res, frame);
        }
        extra = &c->x9F0;
        extra->q = ZeroVector.q;
        if (c->additionsEnabled != 0) {
            Vec4 *identity = &IdentityQuaternion;
            char *additional = MotRootDyn_ADDITIONAL;

            if (c->animMode == 2 &&
                (c->syncAnim.motion != 0 || c->syncRatio < 1.0f)) {
                AddSubGeometry(pos, extra, 0, &c->syncAnim, c->skeleton, size,
                               &IdentityQuaternion, scale, 1.0f, c->syncRatio, &c->syncPosition,
                               &c->syncShift, c->syncQuats, 0);
            }
            AddCharacterClassSubGeometries(pos, extra, 0, c, identity, scale, additional);
            vu0_add3(shift, shift, extra);
            vu0_scale4(extra, extra, rate);
        }
        {
            offset = dldEntry(&motion->x10);
            if (offset != 0) {
                Vector v = {offset[0], offset[1], offset[2], 1.0f};

                vu0_add3(pos, pos, &v);
            }
        }
        vu0_mul3(pos, pos, size);
        vu0_mul3(shift, shift, size);
        vu0_scale3(shift, shift, c->x570);
        vu0_scale4(&c->x9E0, shift, rate);
        if ((tuning->flags38 >> 3) & 1) {
            c->x363 = scaledTurn(turn, res, frame, c->x574,
                                                c->motionQuats, skeleton);
        } else {
            vu0_clear(turn);
            c->x363 = 0;
        }
    } else {
        *(int *)(c->x144 + 0x244) = 0;
        c->x363 = 0;
    }
    c->rootDynamics = dldEntry(&motion->rootDyn);
    c->x500.q = c->rootLastPos->q;
    UpdateLayoutClassPastGeometry(c);
    c->finderLastPos.q = c->finderPos.q;
    return 1;
}

/* Allocates the arrays of a character with n nodes and m option nodes. The Original reuses the register
 * of q for the size of the ikBlendTime slice, and that of n for whether the character has swings. */
int CharacterClassMalloc(void *ptn, CharacterClass *c, int n, int m)
{
    if (n != 0) {
        char *p = iosMallocAlign(ptn, n * 0x108, 0x10);
        char *q;
        int i;

        c->localQuats = (void *)p;
        p += n * 16;
        c->currentMatrices = (void *)p;
        p += n * 64;
        c->currentQuats = (void *)p;
        p += n * 16;
        c->inverseMatrices = (void *)p;
        p += n * 64;
        c->x2D4 = (void *)p;
        p += n * 16;
        c->blendQuats = (void *)p;
        p += n * 16;
        c->interpQuats = (void *)p;
        p += n * 16;
        c->syncQuats = (void *)p;
        p += n * 16;
        c->motionQuats = (void *)p;
        p += n * 16;
        q = (char *)c->motionQuats;
        if (n > 0) {
            i = n;
            do {
                vu0_clear(q);
                q += 16;
            } while (--i);
        }
        c->ikBlendQuats = (void *)p;
        p += n * 16;
        c->ikBlendTime = (void *)p;
        q = (char *)(n * 4);
        p += (int)q;
        c->ikBlendDuration = (void *)p;
    }
    c->baseQuats = c->interpQuats;
    c->baseMatrices = c->currentMatrices;
    c->baseMatrixQuats = c->currentQuats;
    if (m != 0) {
        char *p;
        char *a;
        char *b;
        int i;

        n = c->x1140->flags38 >> 6;
        n &= 1;
        p = iosMallocAlign(ptn, (n ? m * 47 : m * 37) * 8, 0x10);

        c->ik = (void *)p;
        p += m * 208;
        c->x2F4 = (void *)p;
        p += m * 16;
        c->x2F8 = (void *)p;
        p += m * 16;
        if (n) {
            c->swing = (void *)p;
            p += m * 80;
        } else {
            c->swing = 0;
        }
        c->optionPositions = (void *)p;
        p += m * 16;
        c->optionQuats = (void *)p;
        p += m * 16;
        c->x2E4 = (void *)p;
        p += m * 16;
        c->x33C = (void *)p;
        p += m * 4;
        c->optionBools = (void *)p;
        p += m * 3;
        c->x330 = (void *)p;
        b = (char *)c->optionQuats;
        a = (char *)c->optionPositions;
        for (i = m - 1; i != -1; i--) {
            vu0_clear(b);
            *(s128 *)a = ZeroPoint.q;
            b += 16;
            a += 16;
        }
    }
    return 1;
}

static inline int partWork(int nodes, int parts) { return (nodes * 0x10 + 0x80) * parts; }

static inline int volumeWork(CharTuning *tuning)
{
    return tuning->callbackCount != 0 ? tuning->callbackCount * 0x10 + 0x33 : 0;
}

static inline int finderSlots(CharInitParam *param, CharTuning *tuning)
{
    if (tuning->flags50 & 1)
        return param->finderCount != 0 ? param->finderCount * 4 : 0;
    return param->finderCount;
}

/* Work size of a character object: the layout object, node and part work, the collision finders, the
 * extra parts and the judge volumes. */
int GetCharacterObjWorkSize(CharInitParam *param)
{
    int nodes;
    int options;
    int layout;
    int finders;
    int parts;
    int size;
    int total;
    int i;
    int big;
    ExtraPart *part;

    if (param->skeleton != 0)
        nodes = param->skeleton->skeleton->nodeCount;
    else
        nodes = param->nodeCount;
    options = -1;
    if (param->skeleton != 0)
        options = param->skeleton->skeleton->optionCount;
    param->nodeCount = nodes;
    layout = GetLayoutObjWorkSize(param);
    finders = finderSlots(param, param->tuning);
    big = (param->tuning->flags38 >> 6) & 1;
    parts = param->additionCount;
    size = nodes * 0x108 + 0x33;
    if (parts != 0) {
        int t = size + parts * 8;

        t += partWork(nodes, parts);
        size = t + 0x66;
    }
    if (options != 0)
        size = size + (big ? options * 0x17A : options * 0x12A) + 0x33;
    size += 0x333;
    size += GetCollisionFinderWorkSize(finders, parts, finders);
    total = layout + size;
    total += nodes * 2 + 0x33;
    total += dldCount(&param->tuning->gaze) * 0x10 + 0x33;
    total += dldCount(&param->tuning->positionMemory) * 0x10 + 0x33;
    for (i = 0; i < 4; i++) {
        part = dldEntry(&param->tuning->extraParts[i]);
        if (part != 0 && part->size != 0)
            total += (*part->size)(param);
    }
    total += GetJudgeVolumeClassWorkSize(param->tuning->judgeVolumes);
    total += volumeWork(param->tuning);
    total += volumeWork(param->tuning);
    if (param->tuning->flags50 & 2)
        total += GetCollisionEdgeLinkDBWorkSize(param->finderCount);
    return total;
}

static inline void applyGeometry(void *out, void *rot, void *pos, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(rot));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                         "lqc2 vf18, 0x0(%2)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(rot), "r"(pos), "r"(v));
#endif
}

/* The rotation and matrix of a skeleton node, from the base pose or the current motion. The motion
 * matrices are built on first use. */
static inline Vec4 *getSkeletonNode(Matrix **matrix, CharacterClass *c, int node, int base)
{
    register Vec4 *rot REGPIN("$3");
    Vec4 *result;
    register Matrix **out REGPIN("$16") = matrix;

    if (base) {
        rot = c->nodeQuats;
    } else {
        buildBaseMatrices(c);
        rot = c->baseMatrixQuats;
    }
    result = rot + node;
    *out = (base ? c->nodeMatrices : c->baseMatrices) + node;
    return result;
}

/* An option node's geometry at a motion frame, or its rest geometry when the motion lacks it. */
static inline void getLocalGeometry(Vec4 *r, Vec4 *p, Vec4 *scale, Motion *motion, int id,
                                    CharAnim *anim, OptionNode *rest)
{
    if (id >= 0) {
        GetMotionOptionNodeFloatFrame(r, p, scale, motion->resource, id, anim->frame);
    } else {
        r->q = rest->rotation.q;
        p->q = rest->position.q;
        scale->q = All1Vector.q;
    }
}

static inline void addSubGeometries(Vec4 *r, Vec4 *p, CharacterClass *c, int node)
{
    if (c->additionsEnabled != 0) {
        AddCharacterClassOptionNodeSubGeometries(r, p, c, node);
        if (c->animMode == 2 &&
            (c->syncAnim.motion != 0 || c->syncRatio < 1.0f)) {
            AddCharacterClassOptionNodeSubGeometry(r, p, c, &c->syncAnim, node);
        }
    }
}

/* World geometry of an option node (a weapon, for example): its parent's geometry times its own. Register
 * pins and empty asm statements here only steer register choice and scheduling. */
void GetCharacterClassOptionNodeGeo(Vec4 *rot, Vec4 *pos, Vec4 *scale, CharacterClass *c, int node,
                                    int base)
{
    Vec4 localRot;
    Vec4 localPos;
    Vec4 r;
    Vec4 p;
    int parent = GetMotionOptionNodeParentId(c->skeleton, node);

    if (parent < 0) {
        if (base) {
            applyGeometry(pos, &c->rotation, &c->position,
                          &c->optionWorld[node]);
            {
                register Vec4 *rest REGPIN("$4") = c->x2E4;
                rot->q = rest[node].q;
            }
        } else {
            localPos.q = c->optionPositions[node].q;
            localRot.q = c->optionQuats[node].q;
            applyGeometry(pos, &c->rotation, &c->position, &localPos);
            vu0_quatMul(rot, &c->rotation, &localRot);
        }
    } else {
        localPos.q = c->optionPositions[node].q;
        localRot.q = c->optionQuats[node].q;
        if (parent > 0 && (parent & 0x10000)) {
            Vec4 *rr = &r;
            Vec4 *pp = &p;

            ASM_BARRIER("" : "+r"(rr));

            GetCharacterClassOptionNodeGeo(rr, pp, scale, c, parent & ~0x10000, base);
            applyGeometry(pos, rr, pp, &localPos);
            {
                register Vec4 *qr REGPIN("$2") = &r;
                ASM_BARRIER("" : "+r"(qr));
                vu0_quatMul(rot, qr, &localRot);
            }
        } else {
            struct {
                Matrix *m;
                Matrix *unused;
            } s;
            Vec4 *parentRot = getSkeletonNode(&s.m, c, parent, base);

            {
                register Matrix *m REGPIN("$3") = s.m;
                ASM_BARRIER_VOLATILE("" : "+r"(m));
                vu0_apply(pos, m, &localPos);
            }
            vu0_quatMul(rot, parentRot, &localRot);
        }
    }
    if (scale != 0) {
        OptionNode *rest;
        CharAnim *anim = &c->anim;
        Skeleton *skeleton = c->skeleton;
        Vec4 *pp = &p;
        Motion *motion = anim->motion;
        int id = -1;

        rest = skeleton->options + node;

        if (motion != 0) {
            char *res = motion->resource;

            if (res != 0)
                id = GetOptionNodePhysicalNodeId(skeleton, res, node);
        }
        getLocalGeometry(&r, &p, scale, motion, id, anim, rest);
        addSubGeometries(&r, &p, c, node);
        vu0_mul3(pp, pp, &c->scale);
        vu0_mul3(scale, scale, &c->scale);
    }
}

/* Starts the character's demo motion, or goes back to its normal motion when there is none. */
#ifdef TARGET_PC
int SetCharacterObjDemoMotionMode(void *object, void *reference, void *origin, float rate)
#else
int SetCharacterObjDemoMotionMode(void *object, float rate)
#endif
{
    CharacterClass *cls = characterClass(object);
    unsigned int *info;
    Motion *motion;

    if (cls) {
#ifdef TARGET_PC
        info = ((unsigned int *(*)(void *, void *, void *))SetDemoMotionOrientInfo)(cls->demoOrient, reference,
            origin);
#else
        info = SetDemoMotionOrientInfo(cls->demoOrient);
#endif
        ReleaseCharacterClassMotSyncAnim(object);
        if (info) {
            motion = dldEntry(info);
            if (motion) {
                entrySyncAnim(&cls->syncGroup, object, motion, -1, 0.0f);
                callEntryFunc(cls, object, motion);
            }
            ResetCharacterClassMotionShiftInfo(cls, motion, rate);
            {
                char *gaze = cls->gaze;
                unsigned int *ref = &cls->x1140->gaze;
                int n = dldCount(ref);
                if (n) {
                    char *def;
                    def = dldEntry(ref);
                    while (n--) {
                        InitGazeAddChannelDef(gaze, def);
                        gaze += 0x10;
                        def += 0x14;
                    }
                }
            }
            FinishCharacterObjAllAdditionMotion(object);
            cls->x1070 = 1;
            cls->x360 = 0;
        } else {
            CharAnim *anim = &cls->anim;

            if (anim->motion)
                character_motchange_adjustrootrot(cls, cls->defaultMotion->resource, (int)anim->motion, &IdentityQuaternion,
                                                  anim->frame);
            {
                CharacterClass *c = characterClass(object);
                if (c) {
                    c->x1070 = 0;
                    resetInterpRootOfs(c);
                }
            }
            ResetCharacterClassMotionShiftInfo(cls, cls->defaultMotion, rate);
            ForceAcceptMotionControlChange(cls, (int)cls->orients);
            cls->x578 = 0;
        }
    }
    return 0;
}

typedef struct {
    int b0 : 1;
} Bit0;

static inline void initGazeAdd(void *ptn, CharacterClass *c, CharTuning *tuning)
{
    unsigned int *ref = &tuning->gaze;
    int size = dldCount(ref);

    if (size) {
        char *gaze;
        int n;

        c->gaze = iosMallocAlign(ptn, size * 16, 4);
        gaze = c->gaze;
        n = dldCount(ref);
        if (n) {
            char *res = dldEntry(ref);

            while (n--) {
                InitGazeAddChannelDef(gaze, res);
                gaze += 0x10;
                res += 0x14;
            }
        }
    }
}

/* The frame a character starts its first motion at. */
static inline float startFrame(Motion *motion, int time)
{
    float frame;

    if (motion == 0 || time == 0)
        return 0.0f;
    frame = time * motion->x5C * 3 * (1.0f / 30.0f);
    return iosFloatModulo(frame, GetMotionResourceOriginalFrames(motion->resource));
}

static inline void initFinder(void *obj, float radius, int n, int rely)
{
    CharacterClass *c = characterClass(obj);

    c->finderRadius = radius;
    c->xE3C = n;
    if (!InitCollisionFinderWithRelyNumber(c->finder, *(void **)obj, rely ? (n ? n * 4 : 0) : n,
                                           rely ? n * 2 : -1))
        iosJumpRecoverPoint("char: InitCharacterObj: "
                            "CollisionFinder\275\351\264\374\262\275\244\307\244\255\244\272\n");
}

static inline void copyFront(Vec4 *d, CharacterClass *c)
{
    d->q = c->rootLastPos->q;
}

static inline void clearParent(SecureParentInfo *parent) { parent->valid = 0; }

static inline int isDirect(void **root)
{
    return *root == MotRootDyn_DIRECTPLAY;
}

static inline void clearFinder(char *f)
{
    f[0] = 0;
}

static inline void copyVec(Vec4 *d, Vec4 *a)
{
    d->q = a->q;
}

static inline void setParentPlaneJudge(void *obj, int func)
{
    CharacterClass *c = characterClass(obj);

    c->parentPlaneJudge = func;
}

static inline void setControlCallBack(void *obj, int func)
{
    CharacterClass *c = characterClass(obj);

    c->controlCallBack = func;
}

static inline void setControlBypass(void *obj, int func)
{
    CharacterClass *c = characterClass(obj);

    c->controlBypass = func;
}

static inline void resetFallDown(CharacterClass *c)
{
    c->fallDownPrev = 0;
    c->fallDown = 0;
    c->fallDownLanding = 0;
    c->fallDownTime = 0;
    c->fallDownPos.q = c->rootPos->q;
}

static inline void resetDemo(void *obj)
{
    CharacterClass *c = characterClass(obj);

    if (c) {
        c->x1070 = 0;
        resetInterpRootOfs(c);
    }
}

static inline void resetOptionNodes(CharacterClass *c)
{
    if (c->skeleton != 0) {
        int n = c->skeleton->optionCount;
        int i;

        for (i = 0; i < n; i++) {
            vu0_clear(c->x2E4 + i);
            c->optionWorld[i].q = ZeroPoint.q;
        }
    }
}

static inline void resetOptionNodeQuats(void *obj)
{
    CharacterClass *c = characterClass(obj);
    int n = c->skeleton->optionCount;
    int i;

    for (i = 0; i < n; i++) {
        IKInfo *ik = &c->ik[i];

        ik->position.q = c->baseRoot.q;
        ik->rotation.q = IdentityQuaternion.q;
    }
}

static inline void resetSwing(CharacterClass *c)
{
    SwingInfo *p = c->swing;
    int n = c->skeleton->optionCount;
    int i;

    if (p) {
        for (i = 0; i < n; i++) {
            p->x0.q = ZeroPoint.q;
            p->x10.q = ZeroVector.q;
            p->x20.q = ZeroVector.q;
            p->x30.q = ZeroPoint.q;
            p->x40 = -1.0f;
        }
    }
    for (i = 0; i < n; i++)
        c->x330[i] = -1;
}

static inline void initMotionBools(CharacterClass *c)
{
    Skeleton *skeleton = c->skeleton;

    if (skeleton) {
        int n = skeleton->optionCount;
        int i;

        for (i = 0; i < n; i++)
            InitMotionBoolInfo(c->optionBools + i * 3);
    }
}

static inline void initShiftEntries(MotionCallbackList *list, void *ptn, int n)
{
    int i;

    list->count = n;
    if (n) {
        MotionCallbackEntry *e;
        int m;

        list->entries = iosMallocAlign(ptn, n * 16, 4);
        e = list->entries;
        m = list->count;
        for (i = 0; i < m; i++, e++) {
            e->motion = 0;
            e->entry = 0;
            e->leave = 0;
            e->arg = 0;
        }
    } else {
        list->entries = 0;
    }
}

static inline int optionCount(CharInitParam *param)
{
    int n = -1;

    if (param->skeleton)
        n = param->skeleton->skeleton->optionCount;
    return n;
}

/* Sets up a character from its definition: allocates its work memory, fills in every field from the
 * definition and its initial settings, starts its parts, animations and links, and places it in the
 * world. Returns 0 when an allocation fails. */
int InitCharacterObj(void *object, CharInitParam *param)
{
    int hasModel = param->skeleton != 0;
    void *ptn = *(void **)object;
    int nodes =
        param->skeleton ? param->skeleton->skeleton->nodeCount : param->nodeCount;
    int optionNodes = optionCount(param);
    CharacterClass *c = characterClass(object);
    Vec4 *pos = param->position ? param->position : &ZeroPoint;
    Vec4 *scale = param->scale ? param->scale : &All1Vector;
    CharTuning *tuning = param->tuning;
    int i;

    c->gaze = 0;
    c->x1140 = tuning;
    if (param->skeleton) {
        if (CharacterClassMalloc(ptn, c, nodes, optionNodes) == 0)
            goto fail;
        c->skeletonResource = param->skeleton;
        c->skeleton = c->skeletonResource->skeleton;
        if ((c->x300 = iosMallocAlign(ptn, nodes * 2, 2)) == 0)
            goto fail;
        GetInitialInverseMatrix(c->inverseMatrices, c->skeleton);
        initGazeAdd(ptn, c, tuning);
    }
    c->optionWorld = c->x2F8;
    c->x1130 = 1;
    c->optionLastWorld = c->x2F4;
    for (i = 0; i < 4; i++) {
        unsigned int *ref = &param->tuning->extraParts[i];
        ExtraPart *part = dldEntry(ref);

        c->extraPart[i] = part;
        if (part) {
            int (*size)(CharInitParam *) = part->size;
            void (*start)(void *, CharInitParam *, void *) = part->init;
            void *work = size ? iosMallocAlign(ptn, size(param), 0x10) : 0;

            c->extraWork[i] = work;
            if (start)
                start(object, param, work);
        } else {
            c->extraWork[i] = 0;
        }
    }
    {
        int n = 4;
        void **p = c->parts;

        while (n--)
            *p++ = 0;
    }
    c->baseMatricesValid = 0;
    if (hasModel)
        _isysCreateSubMsgQueue(c->messageQueue, iosMallocAlign(ptn, 0x300, 4), 0x60, 8);
    initFinder(object, param->finderRadius * scale->f[2], param->finderCount,
               ((Bit0 *)&param->tuning->flags50)->b0);
    c->edgeLinkDB = tuning->flags50 & 2 ? InitCollisionEdgeLinkDB(*(void **)object, param->finderCount) : 0;
    c->requestCount = 0;
    c->lastRequest = 0;
    c->requestFrame = 0.0f;
    resetInterpRootOfs(c);
    c->x700.q = ZeroPoint.q;
    c->x6E0.q = ZeroPoint.q;
    c->x6F0.q = ZeroVector.q;
    c->x514 = 0;
    c->x518 = 0;
    c->x730 = param->xBC;
    InitTwoWayLink(c->syncLinks, 0);
    InitTwoWayLink(c->syncLink, object);
    c->animMode = 0;
    c->source = 0;
    c->xD91 = 0;
    resetMotInterp(c);
    c->x360 = 0;
    c->requestCount = 0;
    c->requestHasParam = 0;
    c->requestParam = 0.0f;
    c->slip = 0;
    c->x10A4 = 0;
    c->x10A3 = 0;
    c->x10A1 = 0;
    c->x10A2 = 0;
    c->x10A6 = 0;
    c->xA28 = 0;
    c->x570 = 1.0f;
    c->xA25 = 0;
    c->x574 = 1.0f;
    c->xA24 = 1;
    setParentPlaneJudge(object, 0);
    SetCharacterObjDemoCutFinishFlag(object, 0);
    setColSphereOverride(object, 0, 0);
    c->xAA0 = 0;
    clearFinder(&c->xB10);
    c->xB11 = 0;
    c->xB20 = 0;
    c->secureParent.valid = 0;
    InitTwoWayLink(c->secureParent.link, &c->secureParent.valid);
    c->x539 = 1;
    c->x10A5 = dldCount(&tuning->x10) != 0;
    c->additionRequestCount = 0;
    c->x524 = 1.0f;
    c->directionMode = 0;
    c->playSpeed = 0;
    c->x52A = 0;
    c->x578 = 0;
    c->collisionEnabled = 1;
    c->x52B = 1;
    c->x52C = 1;
    c->x532 = tuning->flags38 >> 1 & 1 ? 1 : 0;
    c->x535 = 0;
    c->x537 = 0;
    c->x538 = 0;
    c->x53B = 0;
    c->x53A = 0;
    c->x53C = 0;
    c->x536 = 1;
    c->xE38 = param->x90;
    c->rootNode = param->rootNode;
    c->x370 = param->x80;
    c->x372 = tuning->xA;
    if (c->inverseMatrices) {
        Vec4 up;
        Vec4 front;

        vu0_apply(&up, &c->inverseMatrices[c->rootNode], &YUnitVector);
        vu0_apply(&front, &c->inverseMatrices[c->rootNode], &ZUnitVector);
        GetDifferencialQuaternionWithNoRegularize(&c->rootNodeQuat, &ZUnitVector, &front, &YUnitVector);
    } else {
        vu0_clear(&c->rootNodeQuat);
    }
    {
        Vector v = {tuning->x68, tuning->x6C, tuning->x70, 1.0f};

        c->x3C0.q = *(s128 *)&v;
    }
    c->gazeCount = dldCount(&tuning->gaze);
    c->positionMemoryCount = dldCount(&tuning->positionMemory);
    c->additionCount = param->additionCount;
    c->x3D0 = param->xA8 * scale->f[1];
    c->x3D4 = param->xB8;
    c->x3D8 = param->xAC * scale->f[1];
    c->x374 = param->x9C;
    c->x3E8 = param->xC0;
    c->x3EC = param->xC4;
    c->x3F0 = param->xC8;
    c->x3DC = hasModel
                   ? (param->xB0 < 0.0f ? c->skeleton->root.f[1] : param->xB0)
                   : param->xB0;
    c->x3E0 = param->xB4;
    c->x400 = param->xCC * 0.0174532925f;
    c->x404 = param->xD0;
    c->x408 = dldEntry(param->xD8);
    c->x414 = param->xE8;
    c->x40C = param->xDC;
    c->x418 = param->xD4;
    c->x410 = param->xE0;
    c->x3E4 = param->xA4 * scale->f[1];
    c->sphere.f[0] = tuning->sphereX;
    c->sphere.f[1] = tuning->sphereY;
    c->sphere.f[2] = tuning->sphereZ;
    c->sphere.f[3] = c->x3E4;
    c->x424 = iosGetTableCos((short)(tuning->xA0 * 32768.0f / 180.0f));
    c->x428 = iosGetTableCos((short)(tuning->xA4 * 32768.0f / 180.0f));
    c->x42C = iosGetTableCos((short)(tuning->xA8 * 32768.0f / 180.0f));
    c->xC00 = 0;
    c->x6B0 = 1.0f;
    c->x534 = 1;
    rotate(&c->xE10, &IdentityQuaternion, &c->sphere);
    c->xE10.f[3] *= 0.1f;
    c->finderSphere.q = c->xE10.q;
    c->slide.q = ZeroVector.q;
    if (hasModel)
        vu0_mul3(&c->x390, &c->skeleton->root, scale);
    else
        vu0_mul3(&c->x390, pos, scale);
    c->x3F4 = param->xE4;
    clearVector(&c->x9E0);
    clearVector(&c->x9F0);
    c->xA20 = 0.0f;
    c->windForceMove = 0;
    clearVector(&c->x9D0);
    c->x438 = 0;
    c->x35F = 1;
    c->x43C = 0.0f;
    c->x440 = 0.0f;
    c->x529 = 0;
    c->x531 = 0;
    c->x10C0 = 0;
    c->xCC0 = 0;
    setXZFitJudge(object, 0, 0);
    {
        float *d = c->xA80;

        d[0] = ZeroPoint.f[0];
        d[1] = ZeroPoint.f[1];
        d[2] = ZeroPoint.f[2];
    }
    vu0_clear(&c->xA10);
    vu0_clear(&c->xA70);
    c->xA26 = 0;
    c->xA29 = 0;
    c->shiftFuncCount = 0;
    {
        int j;

        for (j = 0; j < 8; j++)
            c->shiftFuncs[j] = 0;
    }
    c->x57C = param->x10C;
    c->x106C = 0;
    InitTwoWayLink(c->x1060, &c->x106C);
    resetWaterStatus(c);
    vu0_clear(&c->xA00);
    c->x4B0.q = IdentityQuaternion.q;
    c->rootOffset.q = ZeroVector.q;
    c->baseRoot.q = ZeroVector.q;
    c->x450.q = IdentityQuaternion.q;
    c->x9C0 = 0;
    InitScriptControlButtonCallBack(&c->pendingButton);
    InitScriptControlButtonCallBack(&c->activeButton);
    setControlCallBack(object, 0);
    setControlBypass(object, 0);
    c->x6B4 = 0;
    c->x6B8 = 0;
    c->x690 = 0;
    c->x698 = 0;
    c->x6A0.q = YUnitVector.q;
    resetExpressionLocalHeightDiff((void *)c);
    c->edgeInfo = D_001365F0;
    InitTwoWayLink((char *)&c->edgeInfo + 0xE0, (char *)&c->edgeInfo + 0xEC);
    InitTwoWayLink(c->xF60, (char *)&c->edgeInfo + 0x20);
    c->parentInfo = D_00136700;
    clearParent((SecureParentInfo *)&c->parentInfo);
    InitTwoWayLink(((SecureParentInfo *)&c->parentInfo)->link, &((SecureParentInfo *)&c->parentInfo)->valid);
    c->interpInfo = D_00136760;
    c->x530 = 0;
    c->xFF0 = 0;
    c->xFF4 = 0;
    InitTwoWayLink(c->x1010, &c->xFF0);
    c->xDF0 = param->x108;
    c->xDEC = 0;
    InitTwoWayLink(c->xDE0, &c->xDEC);
    c->x9C4 = 1;
    c->x754 = (int)(c->orient = (MotionOrient *)param->x88);
    c->additionsEnabled = 1;
    c->x5E4 = 1.0f;
    c->controlTarget = object;
    c->controlSource = object;
    c->x9C5 = 0;
    c->x52D = 0;
    c->x528 = 0;
    c->shiftable = 0;
    InitDamageClass(c->damage);
    InitAnimationClassWithFrame(&c->anim, param->motion,
                                startFrame(param->motion, param->startTime));
    c->rootDynamics = c->anim.motion ? dldEntry(&c->anim.motion->rootDyn) : 0;
    c->xA27 = 0;
    CharaCtrlResetCtrlStatus(object);
    InitAnimationClass(&c->syncAnim, 0);
    c->xD80 = 0;
    c->x1160 = 1.0f;
    if (c->additionCount) {
        int stride = nodes * 16;
        char *p;

        c->additionRequests = iosMallocAlign(ptn, c->additionCount * 8, 4);
        c->additionQuats = c->additionRequests + c->additionCount;
        p = iosMallocAlign(ptn, (stride + 0x80) * c->additionCount, 0x10);
        c->additions = (AdditionSlot *)p;
        p += c->additionCount * 0x80;
        for (i = 0; i < c->additionCount; i++) {
            InitAnimationClass(&c->additions[i].anim, 0);
            /* By offset: with the member the function has fewer instructions, and two of its stack slots swap. */
            *(int *)((char *)&c->additions[i] + 0x44) = -2;
            c->additionQuats[i] = p;
            p += stride;
            isysInitGroup(&c->additions[i]);
        }
    }
    if (hasModel)
        param->nodeCount = nodes;
    InitLayoutObj(object, param);
    if (isDirect(&c->rootDynamics))
        SetLayoutObjCollisionEnableFlag(object, 0);
    c->motionPos.q = c->x390.q;
    copyVec(&c->motionShift, &ZeroVector);
    {
        CharacterClass *layout = GetLayoutClass(object);

        charrootdyn_getRegularColFinderPosition(&c->finderPos, c, layout->rootQuat,
                                                layout->rootPos);
        c->x500.q = layout->rootLastPos->q;
    }
    c->x1134 = 0;
    c->x1138 = 0;
    c->x113C = 0;
    c->x1150.q = c->rootPos->q;
    if (param->skeleton) {
        int n;

        c->x1150.f[1] -= c->skeleton->root.f[1];
        n = dldCount(&tuning->positionMemory);
        if (n) {
            Vec4 *p;
            Vec4 v;

            c->positionMemory = iosMallocAlign(ptn, n * 16, 0x10);
            p = c->positionMemory;

            v.q = c->rootPos->q;
            v.f[1] = 0.0f;
            while (n--) {
                p->q = v.q;
                p++;
            }
        }
    }
    {
        int j;

        for (j = 1; j < nodes; j++)
            iosCopyMatrix(&c->nodeMatrices[j], c->nodeMatrices);
    }
    updateGeometry(c);
    copyFront(&c->x500, c);
    UpdateLayoutClassPastGeometry(c);
    c->finderLastPos.q = c->finderPos.q;
    updateGeometry(c);
    c->motionQuat.q = c->rootQuat->q;
    c->x480.q = c->rootQuat->q;
    c->x590.q = c->rootQuat->q;
    vu0_clear(&c->rootTurn);
    vu0_clear(&c->x4A0);
    vu0_clear(&c->gazeQuat);
    c->x363 = 0;
    vu0_clear(&c->x5A0);
    resetFallDown(c);
    c->x520 = 0;
    isysInitGroup(c->relationGroup);
    isysInitGroup(&c->syncGroup);
    isysInitGroup(c->xD96);
    resetDemo(object);
    c->x10E8 = param->xF4;
    c->x10EC = param->xF8;
    c->x10F0 = param->xFC;
    c->x10F4 = param->x100;
    c->x10F8 = param->x104;
    InitViewIntervalClip(c);
    {
        int j;

        for (j = 0; j < 5; j++)
            c->x111C[j] = 0;
    }
    {
        void *orients = dldEntry(&tuning->orients);

        if (orients)
            c->orients = orients;
        else
            c->orients = (void *)param->x88;
    }
    c->defaultMotion = param->defaultMotion;
    c->x2B4 = 0;
    c->x2B8 = 0;
    c->x2BC = 0;
    c->x2C4 = 0;
    c->x2C0 = 0;
    if (param->skeleton) {
        resetIKNodeInterp(c);
        resetIKInfo(c);
        resetOptionNodes(c);
        resetOptionNodeQuats(object);
        resetSwing(c);
    }
    flipOptionNodes(c);
    if (param->skeleton)
        resetOptionNodes(c);
    initMotionBools(c);
    OptimizeMotionOrient(c->x10EC);
    OptimizeMotionOrient(c->x10F0);
    initShiftEntries(&c->callbacks, ptn, tuning->callbackCount);
    InitJudgeVolumeClass(c->judgeGroup, tuning->judgeVolumes, ptn);
    c->stepValid = 0;
    c->x1170 = 1;
    return 1;
fail:
    return 0;
}

void ReleaseCharacterClassMotSyncAnim(void *object)
{
    releaseGroup(&characterClass(object)->syncGroup);
    releaseGroup(characterClass(object)->xD96);
}

/* Releases a character object's memory, links and groups. */
void FlushCharacterObjImmediate(void *object)
{
    CharacterClass *c = characterClass(object);
    CharacterClass *w;
    int i;

    if (c->controlTarget != object)
        resetTarget(object);
    if (c->controlSource != object)
        resetTarget(c->controlSource);
    ResetCharacterClassPositionMemoryInfo(c);
    unlinkParent(&c->secureParent);
    {
        MotionCallbackList *callbacks = &c->callbacks;

        if (callbacks->entries != 0) {
            iosFree(callbacks->entries);
            callbacks->count = 0;
            callbacks->entries = 0;
        }
    }
    unlinkSync(c);
    DeleteAllTwoWayLink(c->syncLinks, func_00048360);
    FlushCollisionFinder(c->finder);
    ReleaseCharacterClassMotSyncAnim(object);
    w = characterClass(object);
    for (i = 0; i < w->additionCount; i++)
        releaseGroup((void *)(i * 0x80 + (int)w->additions));
    isysDeleteGroupAllObj(characterClass(object)->relationGroup);
    FlushLayoutObjImmediate(object);
    FlushJudgeVolumeObjImmediate(object);
}

typedef struct {
    char pad0[0xC];
    int (*fn)(void *, void *);
    int x10;
} ClothCB;

typedef struct {
    char x0[0x178];
    ClothCB *callback;
    char x17C[0x4];
    int clothCount;
} ClothLayout;

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quaternion));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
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
                         :
                         : "r"(out), "r"(quaternion), "r"(point)
                         : "memory");
#endif
}

static inline void blendQuaternion(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f) {
        out->q = a->q;
    } else {
        Vec4 tmp;
        Vec4 *from;
        union {
            float f;
            int i;
        } dot;

        from = &tmp;
        tmp.q = b->q;
        dot.f = vu0_dot4(a, &tmp);
        if (dot.i < 0)
            vu0_scale4(&tmp, &tmp, -1.0f);
        vu0_lerp4(out, a, from, t);
        vu0_normalize4To(out, out);
    }
}

/* The collision sphere that a wall fitting motion sets itself. */
static inline int getFittingSphere(Vec4 *sphere, void *dynamics, Motion *motion)
{
    if (dynamics == MotRootDyn_XZFIT) {
        float *fitting = dldEntry(&motion->xC);

        if (fitting != 0 && ((*(unsigned int *)fitting >> 4) & 1)) {
            sphere->f[0] = fitting[1];
            sphere->f[1] = fitting[2];
            sphere->f[2] = fitting[3];
            sphere->f[3] = fitting[4];
            return 1;
        }
    }
    return 0;
}

/* Updates the character's collision sphere: smooths it over time, and lets an override function
 * replace it. none and self are pinned so that they are set before the branches on the calls'
 * results, as in the Original. */
static inline void updateSphere(void *object, CharacterClass *c, CharAnim *playing, Motion *motion,
                                void *resource, void *dynamics, void *position, void *turn,
                                float step)
{
    Vec4 sphere;
    Vec4 *smooth;
    Vec4 *out;

    if (!getFittingSphere(&sphere, dynamics, motion)) {
        int found = GetMotionColSphereInfo(&sphere, resource, playing->frame);
        register void *none REGPIN("$4") = 0;

        if (found) {
            resourceRot(none, &sphere, 0, motion->x34, 0);
            vu0_scale4(&sphere, &sphere, c->scale.f[1]);
            vu0_sub3(&sphere, &sphere, position);
        } else {
            rotatePoint(&sphere, &c->sphere, turn);
        }
    }
    smooth = (Vec4 *)(&c->xE10);
    vu0_lerp4(smooth, &sphere, smooth, c->x73C);
    out = &c->finderSphere;
    if (c->sphereFunc != 0) {
        int kept =
            PS2_CALL(c->sphereFunc, out, object, smooth, step, c->sphereArgument);
        register void *self REGPIN("$4") = object;

        if (kept == 0)
            SetCharacterObjColSphereOverrideFunc(self, 0, 0);
    } else {
        /* Makes gcc form the address again instead of using out. */
        ASM_BARRIER_VOLATILE("" : : "r"(smooth));
        c->finderSphere.q = smooth->q;
    }
}

/* getClothGeometry, inlined. */
static inline void moveCloth(void *cloth, void *obj, float a, float b)
{
    CharacterClass *layout = GetLayoutClass(cloth);
    CharacterClass *chr;
    signed char *flag;
    char *o;
    CharacterClass *c2;
    ClothCB *cb;
    void *p;
    int n;
    int mode;

    if (((ClothLayout *)layout)->clothCount == 0)
        return;
    chr = characterClass(obj);
    if (chr->x53C != 0)
        return;
    if (cloth == obj && layout->geometry != 0) {
        o = GetGeometryPointerObject(layout->ground);
        if (o != 0) {
            c2 = characterClass(o);
            if (c2 != 0 && (c2->x52A & 0x7F))
                chr->x52A = c2->x52A & 0x7F;
        }
    }
    flag = (signed char *)&chr->x52A;
    if (*flag != 0) {
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(&layout->velocity), 0, 16);
        }
#else
        __asm__ volatile("sq $0, 0(%0)" : : "r"(&layout->velocity) : "memory");
#endif
        GetLayoutClassWindGeometry(layout, &ZeroVector);
        GetClothDynamics(cloth, a, b, 1, 0);
        ResetClothDynamics(cloth);
        n = *flag & 0x7F;
        while (n-- != 0)
            GetClothDynamics(cloth, a, b, 1, 0);
        *flag |= 0x80;
    }
    cb = ((ClothLayout *)layout)->callback;
    p = (void *)(chr->xE38 + chr->x370 * 4);
    mode = 2;
    if (cb->x10 == 0) {
        if (cb->fn != 0)
            mode = cb->fn(obj, p) != 0;
        else
            mode = chr->x362 == 0;
    }
    GetClothDynamics(cloth, a, b, mode, p);
}

/* Runs the anime table entries that a motion has passed. */
static inline void runTables(CharAnim *playing, void *object)
{
    ExecAnimeTableInfo(playing->table, object, playing->frame * playing->invStretch);
}

static inline void runAllTables(void *object)
{
    CharacterClass *c = characterClass(object);
    AdditionSlot *sub;
    int n;
    int i;

    runTables(&c->anim, object);
    if (c->animMode == 2 && c->orient->index >= 0) {
        if (c->syncAnim.motion != 0) {
            CharAnim *playing = &c->syncAnim;

            if (playing != 0)
                runTables(playing, object);
        }
    }
    sub = c->additions;
    n = c->additionCount;
    for (i = 0; i < n; i++, sub++) {
        if (sub->state >= 0)
            runTables(&sub->anim, object);
    }
}

static inline int hasAdditions(CharacterClass *c)
{
    return c->additionCount != 0 && c->additionsEnabled != 0;
}

static inline int movesRoot(CharacterClass *c, Motion *motion)
{
    return !((motion->flags >> 26) & 1) && c->x53B == 0;
}

/* Moves the character's nodes to its motion's current frame. */
static inline void moveNodes(void *object, float step, float inverseStep)
{
    int interpolated;
    CharacterClass *c = characterClass(object);
    CharAnim *playing = &c->anim;
    void *skeleton = c->skeleton;
    Motion *motion;
    void *resource;
    CharTuning *tuning;
    Vec4 *position;
    Vec4 *shift;
    Vec4 *turn;
    int gaze;
    void *dynamics;
    Vec4 *direction;
    Vec4 *smooth;
    int add;
    int root;

    flipOptionNodes(c);
    if (playing->motion == 0)
        return;
    c->x578 = playing->motion;
    motion = playing->motion;
    resource = motion->resource;
    if (resource == 0)
        return;
    add = hasAdditions(c);
    root = movesRoot(c, motion);
    tuning = c->x1140;
    position = &c->motionPos;
    shift = &c->motionShift;
    turn = &c->rootTurn;
    gaze = (tuning->flags38 >> 4) & 1;
    dynamics = c->rootDynamics;
    if (root)
        updateSphere(object, c, playing, motion, resource, dynamics, position, turn, step);
    func_00041260(c);
    if (c->x438 != 0) {
        if (root) {
            int collide = 0;

            if ((motion->flags >> 19) & 1)
                collide = c->xE3C != 0;
            GetCharaRootDynamics(
                object, dynamics, collide, (motion->flags >> 20) & 1, position,
                shift, motion->x70, c->interpRatio, step, inverseStep);
        }
    } else {
        c->interpRatio = 1.0f;
    }
    {
        Vec4 back;

        vu0_scale3(&back, position, -1.0f);
        rotateAndMove(&c->baseRoot, c->rootQuat, c->rootPos, &back);
    }
    interpolated = CalcNodeInterp(object, motion, position, step);
    CalcRootFitting(object, motion, position, step, inverseStep);
    if (add) {
        Vec4 *identity = &IdentityQuaternion;
        char *additional = MotRootDyn_ADDITIONAL;
        void *quaternions = c->localQuats;

        if (c->animMode == 2 &&
            (c->syncAnim.motion != 0 || c->syncRatio < 1.0f)) {
            AddSubGeometry(0, 0, quaternions, &c->syncAnim, c->skeleton, &c->scale,
                           identity, inverseStep, 1.0f, c->syncRatio, &c->syncPosition,
                           &c->syncShift, c->syncQuats, 0);
        }
        AddCharacterClassSubGeometries(0, 0, quaternions, c, identity, inverseStep, additional);
    }
    {
        Vec4 *quaternion = c->localQuats;
        int n = c->nodeCount;

        while (n-- != 0) {
            vu0_normalize4To(quaternion, quaternion);
            quaternion++;
        }
    }
    CalcNodeQuaternionWithIK(object, motion, position, interpolated, step, inverseStep);
    func_00041068(c);
    if (add) {
        {
            Vec4 offset;

            AddCharacterClassSubGeometries(&c->position, &offset, c->localQuats, c,
                                           c->rootQuat, inverseStep,
                                           MotRootDyn_AFTERADD);
            AddCharacterClassSubGeometries(&c->position, &offset, c->localQuats, c,
                                           c->rootQuat, inverseStep,
                                           MotRootDyn_AFTERPOSADD);
        }
    }
    direction = &c->motionQuat;
    direction->q = c->rootQuat->q;
    if ((tuning->flags38 >> 3) & 1) {
        Vec4 *blended = &c->x480;
        float ratio = c->interpRatio;

        vu0_quatMul(direction, direction, turn);
        blendQuaternion(blended, direction, blended, ratio);
    }
    if (gaze) {
        Vec4 look;

        if (GetMotionGazeDirInfo(&look, resource, playing->frame)) {
            Vec4 axis;

            SetQuaternionByAxisRotateVWithNoRegularize(
                &look,
                (int)(GetQuaternionAxisRotInfo(&axis, &look) * c->x574 * 32768.0f /
                      3.1415927f),
                &axis);
        } else {
            vu0_clear(&look);
        }
        vu0_quatMul(&look, c->rootQuat, &look);
        smooth = &c->gazeQuat;
        if (c->x744 < 1.0f) {
            mixQuaternions(smooth, &look, smooth, c->x744);
            vu0_normalize4To(smooth, smooth);
            vu0_normalize4To(smooth, smooth);
        } else {
            smooth->q = look.q;
        }
        c->x590.q = smooth->q;
    } else {
        c->x590.q = c->rootQuat->q;
    }
    if (root) {
        GetCharaRootDynamicsAfter(c, dynamics, step, inverseStep);
        c->x438 = (int)dynamics;
    }
    if (gaze)
        GetCharacterClassGazeAddMotions(c->localQuats, c);
    GetMotionMatrix(c->nodeMatrices, c->nodeQuats, skeleton,
                    c->localQuats, &c->position, &c->scale);
    if (add) {
        AddCharacterClassSubGeometriesOfMatrix(
            c->nodeMatrices, c->nodeQuats, c, skeleton, &c->position,
            c->localQuats, MotRootDyn_AFTERPOSADD_NOSKEL, c->x1160);
        AddCharacterClassSubGeometriesOfMatrix(c->nodeMatrices, c->nodeQuats, c,
                                               skeleton, &c->position, c->localQuats,
                                               MotRootDyn_AFTERPOSADD_NOSKEL_STEMONLY,
                                               c->x1160);
    }
    if (interpolated) {
        c->baseMatrices = c->currentMatrices;
        c->baseMatrixQuats = c->currentQuats;
        c->baseMatricesValid = 0;
    } else {
        c->baseMatrices = c->nodeMatrices;
        c->baseMatrixQuats = c->nodeQuats;
        c->baseMatricesValid = 1;
    }
    updateGeometry(c);
    func_00041488(c);
    if (c->demoCutFinish != 0) {
        c->x500.q = c->rootLastPos->q;
        UpdateLayoutClassPastGeometry(c);
        c->finderLastPos.q = c->finderPos.q;
        updateGeometry(c);
        func_00041488(c);
    }
    acceptMotionShift(object);
}

/* Moves a character's nodes, cloth and anime tables for the frame. */
void ExecCharaGeometry(void *object, void *camera)
{
    CharacterClass *c = characterClass(object);
    float step = c->step;
    float inverseStep = c->inverseStep;
    float range;

    moveNodes(object, step, inverseStep);
    moveCloth(object, object, step, inverseStep);
    range = c->x1140->drawRange;
    if (range >= 0.0f) {
        float limit = range * range;

        if (vu0_distSq(camera, c->rootPos) < limit)
            runAllTables(object);
    }
    c->stepValid = 0;
}

/* Moves a character's cloth. */
void getClothGeometry(void *cloth, void *object, float step, float inverseStep)
{
    moveCloth(cloth, object, step, inverseStep);
}

CharacterClass *GetCharacterClass(void *object)
{
    unsigned char type = ((unsigned char *)object)[8];

    if (type == 9)
        return (CharacterClass *)((char *)object + 0x90);
    if (type == 0x16)
        return (CharacterClass *)((char *)object + 0x90);
    return 0;
}

void FlushCharacterObj(void *object)
{
    CharacterClass *c = characterClass(object);

    charrootdyn_resetHColFindFlag(c);
    charrootdyn_resetVColFindFlag(c);
    charrootdyn_resetVColEdgeFindFlag(c);
    charrootdyn_resetChainFindStatus(c);
    charrootdyn_resetkeepcolhitstatus(c);
    ReleaseCollisionFinder(c->finder);
    ReleaseCollisionEdgeLinkDB(&c->edgeLinkDB);
    FlushLayoutObj(object);
    FlushJudgeVolumeObj(object);
}

/* Returns whether the character has geometry to move this frame. */
int ExecCharaGeometryPreprocess(void *object, float x, float step, float inverseStep)
{
    CharacterClass *c = characterClass(object);
    CharAnim *anim = &c->anim;

    if (step == 0.0f || anim->x24)
        return 0;
    if (func_00041670(object, step, inverseStep)) {
        c->stepValid = 1;
        c->xCE8 = x;
        c->step = step;
        c->inverseStep = inverseStep;
        return 1;
    }
    return 0;
}

void ExecCharaGeometryPostprocess(void *object)
{
    CharacterClass *c = characterClass(object);

    if (c->env != 0)
        c->env->x8C = 0;
    if (c->demoCutFinish != 0) {
        SetCharacterObjDemoCutFinishFlag(object, 0);
        if (c->env != 0)
            c->env->x8C = 1;
    }
}

int GetCharacterClassInitParamNbNodes(CharInitParam *param)
{
    int n;

    if (param->skeleton)
        n = param->skeleton->skeleton->nodeCount;
    else
        n = param->nodeCount;
    return n;
}

int GetCharacterClassInitParamNbOptionNodes(CharInitParam *param)
{
    int n = -1;

    if (param->skeleton)
        n = param->skeleton->skeleton->optionCount;
    return n;
}

void GetCharacterClassBaseQ(Vec4 *out, Vec4 *quats, CharacterClass *c)
{
    Vec4 temp;
    Vec4 *selected;
    Skeleton *skeleton = c->skeleton;
    int node = c->rootNode;

    if (!skeleton || skeleton->nodes[node].twist == -1) {
        selected = (Vec4 *)((int)quats + node * 16);
    } else {
        selected = &temp;
        GetMotionNodeBaseQuaternion(selected, skeleton, quats, node);
    }
    vu0_quatMul(out, selected, &c->rootNodeQuat);
}

void GetCharacterClassMotionTopDirection(Vec4 *out, CharacterClass *c)
{
    Vec4 q;

    motionBaseQuaternion(&q, c);
    vu0_axisY(out, &q);
}

void GetCharacterClassControlFrontDirection(Vec4 *out, CharacterClass *c) { vu0_axisZ(out, &c->motionQuat); }

void GetCharacterClassMotionFrontDirection(Vec4 *out, CharacterClass *c)
{
    Vec4 q;

    motionBaseQuaternion(&q, c);
    vu0_axisZ(out, &q);
}

void GetCharacterClassControlDirection(Vec4 *out, CharacterClass *c, Vec4 *v) { rotate(out, c->rootQuat, v); }

/* An option node's booleans at the motion's current frame. Returns -1 when the motion has none. */
int GetCharacterClassIKNodeBooleanInfo(char *info, CharacterClass *c, int node)
{
    CharAnim *anim = &c->anim;
    Skeleton *skeleton = c->skeleton;
    char *resource = 0;
    int id;

    if (anim->motion != 0)
        resource = anim->motion->resource;
    info[2] = 0;
    info[1] = 0;
    info[0] = 0;
    if (resource == 0)
        return -1;
    if (skeleton->x0 <= 0 || GetMotionVersion(resource) < 5)
        return -1;
    id = GetMotionOptionNodePhysicalId(resource, node);
    if (id < 0)
        return -1;
    GetMotionOptionNodeBooleanInfoFloatFrame(info, resource, id, anim->frame, anim->prevFrame);
    return 0;
}

int GetCharacterClassOptionNodeLocalQuaternionPos(Vec4 *quat, Vec4 *pos, CharacterClass *c, int index,
                                                  int unused)
{
    OptionNode *node = &c->skeleton->options[index];
    s128 position = c->optionPositions[index].q;
    int x30 = node->x30;

    pos->q = position;
    quat->q = c->optionQuats[index].q;
    return x30;
}

void ResetCharacterClassCtrlRelationInfos(CharacterClass *c) { isysDeleteGroupAllObj(c->relationGroup); }

void ResetCharacterClassFallDownInfo(CharacterClass *c)
{
    c->fallDownPrev = 0;
    c->fallDown = 0;
    c->fallDownLanding = 0;
    c->fallDownTime = 0;
    c->fallDownPos.q = c->rootPos->q;
}

void ResetCharacterClassIKInfo(CharacterClass *c) { resetIKInfo(c); }

void ResetCharacterClassWaterStatus(CharacterClass *c) { resetWaterStatus(c); }

void ReleaseCharacterClassMotSyncAnimForceDeleteGroupWithMotChange(void *object)
{
    releaseGroup(characterClass(object)->xD96);
}

void ReleaseCharacterClassAddMotSyncAnim(void *group) { releaseGroup(group); }

/* Lets an object control a target instead of the one it controls now. */
void DebugResetCharacterObjControlTarget(void *object, void *target)
{
    CharacterClass *c = characterClass(object);
    CharacterClass *other = characterClass(target);
    void *current = c->controlTarget;

    characterClass(current)->controlSource = current;
    ChangeCharacterObjControlTarget(object, target);
    other->controlSource = object;
    if (object != target) {
        other->x9C5 = 1;
        CopyGeometryPointer(other->x970, c->ground);
    }
}

void UpdateCharacterClassGeometry(CharacterClass *c) { updateGeometry(c); }

void UpdateCharacterClassPastGeometry(CharacterClass *c) { updateLastGeometry(c); }

/* Queues a function to call when the frame's geometry is done. */
void RequestCharacterMotionShiftFunc(void *object, MotionCallback func)
{
    CharacterClass *c = characterClass(object);
    int n = c->shiftFuncCount;

    if (n < 8) {
        c->shiftFuncCount++;
        c->shiftFuncs[n] = func;
    }
}

/* A node's rotation and position, in the current pose (direct) or the motion's own one. */
void GetCharacterClassNodeQuaternionPos(int *quat, int *pos, CharacterClass *c, int node, int direct)
{
    if (direct) {
        *quat = (int)c->nodeQuats + node * 16;
        *pos = (int)c->nodeMatrices + node * 64 + 0x30;
    } else {
        buildBaseMatrices(c);
        *quat = (int)c->baseMatrixQuats + node * 16;
        *pos = (int)c->baseMatrices + node * 64 + 0x30;
    }
}

int CalcCharacterClassBaseGeo(CharacterClass *c)
{
    int valid = c->baseMatricesValid;

    if (valid == 0) {
        GetMotionMatrix(c->baseMatrices, c->baseMatrixQuats, c->skeleton, c->baseQuats, &c->position,
                        &c->scale);
        c->baseMatricesValid = 1;
    }
    return valid;
}

void ResetCharacterClassSyncMode(CharacterClass *c) { unlinkSync(c); }

/* Follows another character's motion. */
void SetCharacterClassMotionNormalSyncMode(CharacterClass *c, void *target)
{
    unlinkSync(c);
    AddTwoWayLinkNext(characterClass(target)->syncLinks, c->syncLink);
    c->animMode = 1;
    c->source = target;
    if (target != 0)
        c->xD91 = *(char *)&characterClass(target)->x1070;
    else
        c->xD91 = 0;
}

void ResetCharacterClassMotInterpInfo(CharacterClass *c) { resetMotInterp(c); }

void ResetCharacterClassSlideStatus(CharacterClass *c) { c->slide.q = ZeroVector.q; }

void ResetCharacterClassMotionInterpRootOfs(CharacterClass *c) { resetInterpRootOfs(c); }

/* A motion's root turn at a frame, scaled. Returns 0 when the motion has none. */
int GetScalableTurnQuaternionArray(Vec4 *out, Vec4 *quats, void *resource, Skeleton *skeleton, float frame,
                                   float scale)
{
    Vec4 q;
    Vec4 axis;

    if (GetMotionRootDirInfo(out, resource, frame)) {
        if (scale != 1.0f) {
            float angle = GetQuaternionAxisRotInfo(&axis, out);

            SetQuaternionByAxisRotateVWithNoRegularize(
                &q, (int)(angle * (scale - 1.0f) * 32768.0f / 3.1415927f), &axis);
            MultiGlobalQuaternionToRootSkeleton(quats, &q, skeleton);
            vu0_quatMul(out, out, &q);
        }
        return 1;
    }
    vu0_clear(out);
    return 0;
}

/* The motion's root position at its start (0), its current frame (1) or its end (2). */
void GetCharacterClassCurrentAnimationPositionInfo(Vec4 *out, CharacterClass *c, int mode)
{
    CharAnim *anim = &c->anim;
    char *resource = anim->motion->resource;

    switch (mode) {
    case 0:
        GetMotionRootIntFrame(out, resource, 0);
        break;
    case 1:
        GetMotionRootFloatFrame(out, resource, anim->frame);
        break;
    case 2:
        GetMotionRootIntFrame(out, resource, GetMotionResourceFrames(resource));
        break;
    }
}

int GetCharacterClassCurAnimationFrameRate(CharacterClass *c)
{
    Motion *motion = c->anim.motion;

    if (motion == 0)
        return 0;
    return motion->x5C;
}

int GetCharacterClassCurAnimationTotalFrame(CharacterClass *c)
{
    CharAnim *anim = &c->anim;

    if (anim->motion != 0)
        return GetMotionResourceFrames(anim->motion->resource) * anim->invStretch;
    return 0;
}

float GetCharacterClassCurAnimationCurFrame(CharacterClass *c)
{
    CharAnim *anim = &c->anim;

    return anim->frame * anim->invStretch;
}

void regularizeMatAry(Vec4 *m, int n)
{
    while (n-- != 0) {
        vu0_normalize4To(m, m);
        m++;
    }
}

void acceptMotionShiftFunc(void *object) { acceptMotionShift(object); }

int GetCalcNumObjWorkSize(int objs, int chars, int groups, int finder, int extended)
{
    int size = objs * 0x108 + 0x33;

    if (groups != 0)
        size += (groups << 3) + (objs * 0x10 + 0x80) * groups + 0x66;
    if (chars != 0) {
        if (extended != 0)
            size += chars * 0x17A + 0x33;
        else
            size += chars * 0x12A + 0x33;
    }
    size += 0x333;
    return size + ((int (*)(int))GetCollisionFinderWorkSize)(finder);
}

float GetCharSuspension1D(float *vel, float target, float pos, float base,
                          float limit, float damp, float up, float down,
                          float scale, float step, float rate)
{
    float diff = target - pos;
    float r = 1.0f - damp;
    float d30 = diff * 30.0f;
    float t;
    float v = *vel;
    float result;
    float offset;
    if (diff < 0.0f)
        *vel = v + d30 * (damp + up * r);
    else
        *vel = v + d30 * (damp + down * r);
    *vel *= scale;
    result = pos + *vel * step;
    offset = result - base;
    if (offset < 0.0f ? limit < -offset : limit < offset) {
        if (offset < 0.0f) {
            t = -limit;
            result = t + base;
        } else
            result = limit + base;
        *vel = (result - pos) * rate * scale;
    }
    return result;
}

void SetCharacterObjControlCallBackFunc(void *object, int func) { characterClass(object)->controlCallBack = func; }

void SetCharacterObjControlBypassFunc(void *object, int func) { characterClass(object)->controlBypass = func; }

void ChangeCharacterObjCollisionEnableFlag(void *object, int flag)
{
    void **parts = characterClass(object)->parts;
    int i;

    for (i = 3; i != -1; --i) {
        void *part = *parts++;

        if (part != 0)
            SetLayoutObjCollisionEnableFlag(part, flag);
    }
    SetLayoutObjCollisionEnableFlag(object, flag);
}

void ChangeCharacterObjCollisionResourceAttribute(void *object, int a, int b, int c, int d, int e, int f)
{
    void **parts = characterClass(object)->parts;
    int i;

    for (i = 3; i != -1; --i) {
        void *part = *parts++;

        if (part != 0)
            ChangeLayoutObjCollisionResourceAttribute(part, a, b, c, d, e, f);
    }
    ChangeLayoutObjCollisionResourceAttribute(object, a, b, c, d, e, f);
}

void SetCharacterObjCollisionProcFlag(void *object, int flag)
{
    CharacterClass *c = characterClass(object);

    if (c->collisionEnabled != 0 && flag == 0)
        FlushCollisionFinder(c->finder);
    c->collisionEnabled = flag;
}

EE_LONG GetGeometryPointerCharColAttr(void *geometry)
{
    union {
        s128 q;
        EE_LONG l[2];
    } attribute;

    GetGeometryPointerSurfaceAttribute(&attribute, geometry);
    return attribute.l[0];
}

/* The surface attribute of what the object stands on. Returns whether it stands on something. */
int GetParentCharColAttr(EE_LONG *out, void *object)
{
    CharacterClass *layout = (CharacterClass *)GetLayoutClass(object);
    CharacterClass *c;

    if (layout != 0 && layout->geometry != 0) {
        c = characterClass(object);
        if (c != 0) {
            *out = c->x690;
            return 1;
        }
    }
    *out = 0;
    return 0;
}

int DebugGetParentCharColAttr(EE_LONG *out, void *object)
{
    CharacterClass *c = characterClass(object);

    *out = 0;
    if (c && c->geometry) {
        *out = c->x690;
        if ((void *)c->x438 == MotRootDyn_XZFIT) {
            SecureParentInfo *parent = &c->secureParent;

            if (parent->valid && CheckLegalCollisionGP(parent))
                *out = *GetCollisionDBAttributeAdr(parent);
        }
        return 1;
    }
    return 0;
}

/* How far a motion moves and turns between two frames; an end below 0 is the last frame. */
void PredictMotionGeometryPotential(Vec4 *rot, Vec4 *trans, Motion *motion_, float start, float end)
{
    register Vec4 *r REGPIN("$19") = rot;
    Vec4 p0;
    Vec4 p1;
    Vec4 q0;
    Vec4 q1;
    void *motion;
    int frames;

    motion = motion_->resource;
    frames = GetMotionResourceFrames(motion);
    if (start < 0.0f) {
        start = 0.0f;
    } else if (frames < start) {
        goto zero;
    }
    GetMotionRootFloatFrame(&p0, motion, start);
    if (GetMotionRootDirInfo(&q0, motion, start) == 0) {
        vu0_clear(&q0);
    }
    if (end < 0.0f || frames <= end) {
        end = frames;
    }
    GetMotionRootFloatFrame(&p1, motion, end);
    if (GetMotionRootDirInfo(&q1, motion, end) == 0) {
        vu0_clear(&q1);
    }
    if (end < start) {
zero:
        trans->q = ZeroVector.q;
        vu0_clear(r);
        return;
    }
    vu0_sub3(trans, &p1, &p0);
    trans->f[3] = 0.0f;
    DivQuaternion(r, &q0, &q1);
}

/* The same, scaled like the object. The empty asm taking &p0 and &p1 gives the stack slots the Original
 * order p0, p1, q0, q1. */
Vec4 *PredictMotionGeometryPotentialWithScaleElem(Vec4 *quat, Vec4 *vel_, void *object, Motion *motion, float t0, float t1)
{
    register Vec4 *vel REGPIN("$16") = vel_;
    s128 p0;
    s128 p1;
    s128 q0;
    s128 q1;
    void *m;
    int frames;
    register float end REGPIN("$f22");
    Vec4 *scale;

    m = motion->resource;
    end = t1;
    frames = GetMotionResourceFrames(m);
    if (t0 < 0.0f) {
        t0 = 0.0f;
    } else if (frames < t0) {
        goto zero;
    }
    ASM_BARRIER_VOLATILE("" : : "X"(&p0), "X"(&p1));
    GetMotionRootFloatFrame(&p0, m, t0);
    if (GetMotionRootDirInfo(&q0, m, t0) == 0) {
        void *q = &q0;
        vu0_clear(q);
    }
    if (t1 < 0.0f || frames <= t1) {
        end = frames;
    }
    GetMotionRootFloatFrame(&p1, m, end);
    if (GetMotionRootDirInfo(&q1, m, end) == 0) {
        void *q = &q1;
        vu0_clear(q);
    }
    if (end < t0) {
zero:
        vel->q = ZeroVector.q;
        vu0_clear(quat);
    } else {
        vu0_sub3(vel, &p1, &p0);
        vel->f[3] = 0.0f;
        DivQuaternion(quat, &q0, &q1);
    }
    scale = &((CharacterClass *)GetLayoutClass(object))->scale;
    vu0_mul3(vel, vel, scale);
    return scale;
}

/* The world position of a node, or of an option node (0x10000 set); -2 is the character's position
 * and -1 its root. Returns whether an option node is shown. */
int GetCharacterClassMotionInterpNodePosition(Vec4 *out, CharacterClass *c, int node)
{
    if (node > 0 && (node & 0x10000)) {
        int option = node & ~0x10000;

        if (GetMotionOptionNodeParentId(c->skeleton, option) < 0)
            rotateAndMove(out, &c->rotation, &c->position, (void *)(option * 16 + (int)c->optionWorld));
        else
            out->q = ((Vec4 *)(option * 16 + (int)c->optionWorld))->q;
        return *(signed char *)(option * 3 + (int)c->optionBools + 1);
    }
    switch (node) {
    case -2:
        out->q = c->rootPos->q;
        break;
    case -1:
        out->q = c->baseRoot.q;
        break;
    default:
        out->q = ((Matrix *)(node * 64 + (int)c->nodeMatrices))->r[3].q;
        break;
    }
    return 1;
}

/* The same in the last frame. */
void GetCharacterClassMotionInterpNodeLastPosition(Vec4 *out, CharacterClass *c, int node)
{
    Matrix inverse;

    if (node > 0 && (node & 0x10000)) {
        int option = node & ~0x10000;

        if (GetMotionOptionNodeParentId(c->skeleton, option) < 0) {
            void *position = c->rootLastPos;
            void *offset = (void *)(option * 16 + (int)c->optionLastWorld);

            vu0_add3(out, position, offset);
        } else {
            out->q = ((Vec4 *)(option * 16 + (int)c->optionLastWorld))->q;
        }
    } else {
        switch (node) {
        case -2:
            out->q = c->rootLastPos->q;
            break;
        case -1:
            out->q = c->baseRoot.q;
            break;
        default:
            vu0_invert(&inverse, (void *)(node * 64 + (int)c->x168));
            out->q = inverse.r[3].q;
            break;
        }
    }
}

int GetCharacterClassMotionPhysicalNodeID(CharacterClass *c, int node)
{
    int id = -1;
    Motion *motion = c->anim.motion;
    Skeleton *skeleton = c->skeleton;

    if (motion != 0) {
        char *resource = motion->resource;

        if (resource != 0)
            id = GetOptionNodePhysicalNodeId(skeleton, resource, node);
    }
    return id;
}

void SetCharacterClassRootQuaternion(CharacterClass *c, Vec4 *q)
{
    SetLayoutClassRootQuaternion(c, q);
    vu0_quatMul(&c->motionQuat, c->rootQuat, &c->rootTurn);
}

/* The same, with the blended node rotations turned along. */
void SetCharacterClassRootQuaternionWithInterpolationGeometry(CharacterClass *c, Vec4 *q)
{
    Vec4 delta;

    DivQuaternion(&delta, q, c->rootQuat);
    MultiGlobalQuaternionToRootSkeleton(c->blendQuats, &delta, c->skeleton);
    SetLayoutClassRootQuaternion(c, q);
    vu0_quatMul(&c->motionQuat, c->rootQuat, &c->rootTurn);
}

int GetCharacterObjMotionShiftCallBackMaxEntry(void *object)
{
    CharacterClass *c = GetCharacterClass(object);

    if (c == 0)
        return -1;
    return c->callbacks.count;
}

int ResetCharacterObjMotionShiftCallBackEntryAll(void *object)
{
    CharacterClass *c = GetCharacterClass(object);

    if (c != 0) {
        MotionCallbackList *list = &c->callbacks;
        int n = list->count;
        MotionCallbackEntry *entry = list->entries;
        int i;

        for (i = 0; i < n; i++, entry++) {
            entry->motion = 0;
            entry->entry = 0;
            entry->leave = 0;
            entry->arg = 0;
        }
        return 0;
    }
    return -1;
}

int SetCharacterObjMotionShiftCallBackEntry(void *object, int index, Motion *motion, void *entry, void *leave, int arg)
{
    CharacterClass *c = GetCharacterClass(object);

    if (c) {
        MotionCallbackEntry *callback = (MotionCallbackEntry *)(index * 16 + (int)c->callbacks.entries);

        callback->motion = motion;
        callback->entry = entry;
        callback->leave = leave;
        callback->arg = arg;
        return 0;
    }
    return -1;
}

void SetCharacterObjParentPlaneDiscontinuousJudgeFunc(void *object, int func)
{
    characterClass(object)->parentPlaneJudge = func;
}

void SetCharacterObjParentPointXZFitGpChangeJudgeFunc(void *object, void *func, int flag)
{
    setXZFitJudge(object, func, flag);
}

void SetCharacterObjColSphereOverrideFunc(void *object, void *func, void *arg)
{
    setColSphereOverride(object, func, arg);
}

void SetInertiaRotInterpMode(void *object)
{
    CharacterClass *c = characterClass(object);

    if (c->xA26 != 0) {
        c->xA29 = 1;
        c->turnFrom = c->rootRot;
    }
}

int DebugDispCharacterStatus(void *object, char *name)
{
    CharacterClass *c = characterClass(object);
    Vec4 dir[2];

    if (strcmp(c->name, name) == 0) {
        vu0_axisZ(&dir[0], c->rootQuat);
        vu0_axisZ(&dir[1], &c->x60);
        return 1;
    }
    return 0;
}

int CallMotShiftCallBackElemLeaveFunc(MotionCallbackList *list, Motion *motion, void *object)
{
    int i;
    MotionCallbackEntry *entry = list->entries;

    for (i = 0; i < list->count; i++, entry++) {
        if (entry->motion == motion && entry->leave != 0) {
            entry->leave(object, motion, i, entry->arg);
            return 0;
        }
    }
    return -1;
}

int CallMotShiftCallBackElemEntryFunc(MotionCallbackList *list, Motion *motion, void *object)
{
    int n = list->count;
    MotionCallbackEntry *entry;
    int i;

    if (n != 0) {
        entry = list->entries;
        for (i = 0; i < n; i++, entry++) {
            if (entry->motion == motion && entry->entry != 0) {
                entry->entry(object, motion, i, entry->arg);
                return 0;
            }
        }
    }
    return -1;
}

void SetCharacterObjScriptKeyEnableFlagOnDemoOrient(void *object, int flag) { characterClass(object)->x537 = flag; }

void UnlinkSecureParentInfo(SecureParentInfo *parent) { unlinkParent(parent); }

void LinkSecureParentInfoByGP(SecureParentInfo *parent, void *geometry)
{
    CharacterClass *layout = GetLayoutClass(GetGeometryPointerObject(geometry));

    CopyGeometryPointer(parent, geometry);
    parent->valid = 1;
    AddTwoWayLinkNext((char *)layout + 0x118, parent->link);
}

void LinkSecureParentInfoByDBPos(SecureParentInfo *parent, void **object, int position)
{
    CharacterClass *layout = GetLayoutClass(*object);

    GetGeometryPointerWithCollisionDBDataGlobalPoint(parent, object, position);
    parent->valid = 1;
    AddTwoWayLinkNext((char *)layout + 0x118, parent->link);
}

void ResetCharacterObj4DDynamicsInfo(void *object)
{
    CharacterClass *c = characterClass(object);

    updateLastGeometry(c);
    updateGeometry(c);
    func_00041488(c);
}

void InitSecureParentInfo(SecureParentInfo *parent)
{
    parent->valid = 0;
    InitTwoWayLink(parent->link, &parent->valid);
}

int *getMotionDebugPrintMode(void) { return &motdebugprint; }

int *getAddMotionEnableFlag(void) { return &D_001365D0; }

int *getIkControlEnableFlag(void) { return &D_001365D4; }

int *getRootMoveDisableFlag(void) { return &D_001365D8; }

int *dispCollisionFinderFlag(void) { return &D_001365E0; }

int *dispCollisionKeepAreaFlag(void) { return &D_001365DC; }

int *getCollisionDisableAtDirectPlayFlag(void) { return &D_001365EC; }

void GetCharacterClassMotionBaseQ(Vec4 *out, CharacterClass *c) { motionBaseQuaternion(out, c); }

/* Turns a node so that it points at what the collision finder hits near it. */
void fittingwithrot(Vec4 *qs, Vec4 *rq, Vec4 *ofs, Skeleton *skeleton, int node, int idx, Vec4 *mtx, Vec4 *dir, Vec4 *range, float *h, void *opt)
{
    Vec4 base;
    Vec4 sum;
    Vec4 lo;
    Vec4 hi;
    Vec4 local;
    Vec4 col[5];
    Vec4 tmp;
    Vec4 ndir;
    Vec4 dq;
    Vec4 crq;
    Vec4 r;
    Vec4 pq;
    Vec4 cpq;

    GetMotionNodeBasePos(&base, skeleton, qs, node);
    vu0_apply(&local, mtx, &base);
    vu0_add3(&sum, ofs, &local);
    vu0_add3(&hi, &sum, range);
    vu0_sub3(&lo, &sum, range);
    if (ClipCollisionFinder(col, &hi, &lo, opt)) {
        vu0_scale4(&tmp, dir, base.f[1] + h[1]);
        vu0_add3(&col[4], &tmp, &col[4]);
        vu0_sub3(&col[4], &col[4], ofs);
        vu0_normalize3(&col[4], &col[4]);
        vu0_normalize3(&ndir, &local);
        GetDifferencialQuaternionWithNoRegularize(&dq, &col[4], &ndir, &YUnitVector);
        GetMotionNodeParentBaseQuaternion(&pq, skeleton, qs, idx);
        vu0_quatConj(&cpq, &pq);
        vu0_quatConj(&crq, rq);
        vu0_quatMul(&r, &cpq, &crq);
        vu0_quatMul(&r, &r, &dq);
        vu0_quatMul(&r, &r, rq);
        vu0_quatMul(&r, &r, &pq);
        vu0_quatMul(&qs[idx], &r, &qs[idx]);
    }
}

void ResetCharacterClassIKNodeInterpInfo(CharacterClass *c) { resetIKNodeInterp(c); }

/* Calls the script character's own handler, if it has one. */
static void func_00048058(void *object)
{
    char *script = GetScriptCharacterClass(object);
    void (*handler)(void *);

    if (script != 0) {
        handler = *(void (**)(void *))(script + 0x11F8);
        if (handler != 0)
            handler(object);
    }
}

int getoptnodephysicalnodeid(void *unused, Skeleton *skeleton, Motion *motion, int node)
{
    int id = -1;

    if (motion != 0) {
        char *resource = motion->resource;

        if (resource != 0)
            id = GetOptionNodePhysicalNodeId(skeleton, resource, node);
    }
    return id;
}

void GetCharacterClassNodeMatQuaternionPos(int *matrix, int *quat, int *pos, CharacterClass *c, int node,
                                           int direct)
{
    if (direct) {
        *quat = (int)c->nodeQuats + node * 16;
        *pos = (int)c->nodeMatrices + node * 64 + 0x30;
    } else {
        buildBaseMatrices(c);
        *quat = (int)c->baseMatrixQuats + node * 16;
        *pos = (int)c->baseMatrices + node * 64 + 0x30;
    }
    if (direct)
        *matrix = (int)c->nodeMatrices + node * 64;
    else
        *matrix = (int)c->baseMatrices + node * 64;
}

void EnableCharacterObjAdditionMotion(void *object) { characterClass(object)->additionsEnabled = 1; }

void DisableCharacterObjAdditionMotion(void *object) { characterClass(object)->additionsEnabled = 0; }

void DisableCharacterObjAddParentVelocity(void *object) { characterClass(object)->xA28 = 1; }

void EnableCharacterObjAddParentVelocity(void *object) { characterClass(object)->xA28 = 0; }

void ReleaseCharacterClassAddMotSyncAnimAll(void *object)
{
    CharacterClass *c = characterClass(object);
    int i;

    for (i = 0; i < c->additionCount; i++)
        releaseGroup((char *)c->additions + i * 0x80);
}

/* Called for every character that follows a character that goes away. */
static void func_00048360(void *object)
{
    CharacterClass *c = characterClass(object);

    if (c->source) {
        DeleteTwoWayLink(c->syncLink);
        c->xD91 = 0;
        do {
        } while (0); /* keeps the original store order */
        c->animMode = 0;
        c->source = 0;
    }
}
