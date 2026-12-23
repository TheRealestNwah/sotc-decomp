#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#ifndef GAMECORE_HORSE_MAIN_H
#define GAMECORE_HORSE_MAIN_H

#include "port.h"
#include "skeleton.h"
#include "script_ctrl_def.h"
#include "dld.h"
#include "motion_class.h"
#include "script_class.h"
#include "gc_global.h"
#include "common.h"
#include "stage_layout.h"
#include "gamecore/horse_work.h"
#include "vu0.h"

#define fabsf __builtin_fabsf

typedef float Vec4[4] __attribute__((aligned(16)));
typedef int Quad __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

typedef union {
    s128 q;
    float f[4];
} V4;

/* Stores through these unions may alias other types, keeping the Original load/store order. */
typedef union {
    float f;
    int i;
    void *p;
    u_long128 q;
} FU;

typedef union {
    EE_LONG l;
    int i;
    float f;
} LI;

typedef struct {
    char pad0[8];
    int hold;
    char pad0C[0x54 - 0xC];
    unsigned char lx, ly, rx, ry;
} Pad;

typedef struct {
    int pad0;
    unsigned int bits;
} NodeDef;

typedef struct {
    char pad0[0xC];
    int n;
    unsigned int *list;
} CutCtrlmodeList;

typedef struct {
    char pad[0xC];
    int n;
    int list;
} HydeList;

typedef struct {
    char *area;
    unsigned *cnt;
    char pad[0x1C];
} PathArea;

typedef struct {
    PathArea a[4];
    char pad[0x90 - 4 * 0x24];
    int n;
} PathInfo;

/* horseTurnFromNearestWall and horseTurnFromWall */
typedef struct {
    char pad0[8];
    float f8;
} Slot;

typedef struct {
    char pad0[0x1C0];
    s64 d1C0;
} Owner;

typedef struct {
    int zero;
    void *ctx;
    s64 saved;
} State;

typedef struct {
    char pad[0x40];
    Quad q;
} Geo;

extern Pad padManagerData;
extern Vec4 YUnitVector;
extern char rootPtn[];
extern int D_0017ABC4;
extern int D_0017ABC8;
extern int opflowAdvertiseDemoStat;
extern int SeList_st03_air_0;
extern int SeList_st03_wind1_0;
extern StageLayout *StageLayout_COMPULSION_DEATH_COLI;
extern HydeList SH_PlayerHydeObjListHorseHydeList;
extern CutCtrlmodeList SH_HandleCutCtrlmodeListDEFAULT;
extern const float RO_0017D49C;
extern const float RO_0017D4A0;
extern float RO_0017D4A4;
extern const float RO_0017D4A8;
extern const float RO_0017D4AC;
extern float RO_0017D4E8;
extern float RO_0017D4EC;

extern int ControlMode_PLAYER_DEATH;
extern int ControlMode_HORSE_DEFAULT;
extern int ControlMode_HORSE_RUN;
extern int ControlMode_HORSE_RUN_N;
extern int ControlMode_HORSE_RUN_STOP;
extern int ControlMode_HORSE_RUN_STOP_TURN;
extern int ControlMode_HORSE_TURN;
extern int ControlMode_HORSE_TURN_RUN;
extern int ControlMode_HORSE_TURN_RUN_N;
extern int ControlMode_HORSE_TURN_WALK;
extern int ControlMode_HORSE_WALK;
extern int PHMotionKind_HORSE_DASH_START;
extern int PHMotionKind_HORSE_STAND1;
extern int PHMotionKind_HORSE_STAND2;
extern int PHMotionKind_HORSE_STAND3;
extern int PHMotionKind_HORSE_STAND4;
extern int PHMotionKind_HORSE_STAND5;

extern char *MotOriKind_ADD_ROOTPOS_OFFSET;
extern char *MotOriKind_AIRRESIST_MOVE;
extern char *MotOriKind_CTRLCHANGE;
extern char *MotOriKind_CURRENTOBJECTSELECTOR;
extern char *MotOriKind_GLOBAL_XM;
extern char *MotOriKind_GLOBAL_XP;
extern char *MotOriKind_GLOBAL_ZM;
extern char *MotOriKind_GLOBAL_ZP;
extern char *MotOriKind_MOTPLAYSPEEDDOWN;
extern char *MotOriKind_MOTPLAYSPEEDDOWN2;
extern char *MotOriKind_MOTPLAYSPEEDUP;
extern char *MotOriKind_NOCLIMBABLESLIP;
extern char *MotOriKind_RADICON_TURN;
extern char *MotOriKind_RADICON_TURN_INVERSE;
extern char *MotOriKind_SLIP;
extern char *MotOriKind_SLOPEHEAD_TURN;
extern char *MotOriKind_SLOPETAIL_TURN;
extern char *MotOriKind_TURN;
extern char *MotOriKind_WALLATTACKTURN;
extern char *MotOriKind_WALLAVOIDTURN;
extern char *MotOriKind_WINDDIR;
extern char *MotOriKind_WINDINVDIR;

extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDash;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoF;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseDash;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseKicked;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseNeigh;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseRepeateAccele;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseShiftUp;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnLeft;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnNone;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnRight;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand1;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand2;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand3;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand4;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand5;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSuperShiftUp;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTired;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTouchWallL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTouchWallR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseWallStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseWallStopR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerBreakDown;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLifeEmpty;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerWeaponChangeExec;
extern ScriptCtrlDef *ScriptCtrlDef_SCRSlowDown;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopR;

extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_REAR_LEFT;
extern SkelFocusDef *SkelFocusDef_HORSEBone_KOSI;
extern SkelFocusDef *SkelFocusDef_HORSEBone_B_HIP_A_L;
extern SkelFocusDef *SkelFocusDef_HORSEBone_B_HIP_B_L;
extern SkelFocusDef *SkelFocusDef_HORSEBone_B_HIP_A_R;
extern SkelFocusDef *SkelFocusDef_HORSEBone_B_HIP_B_R;
extern SkelFocusDef *SkelFocusDef_HORSEBone_MUNE;
extern SkelFocusDef *SkelFocusDef_HORSEBone_F_KATA_L;
extern SkelFocusDef *SkelFocusDef_HORSEBone_F_JOWAN_L;
extern SkelFocusDef *SkelFocusDef_HORSEBone_F_KATA_R;
extern SkelFocusDef *SkelFocusDef_HORSEBone_F_JOWAN_R;
extern SkelFocusDef *SkelFocusDef_HORSEBone_KUBI_A;
extern SkelFocusDef *SkelFocusDef_HORSEBone_KUBI_B;

extern int isysGetThisSubThread(void);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int iosCreatePartition(void *, int);
extern float iosGetRandom(void);
extern float iosGetCosf(float);
extern float iosGetATan2fExact(float, float);
extern void iosTransMatrixF(float *, float *, float, float, float);
extern void iosScaleMatrixV(float *, float *, float *);
extern void scrInit(int);
extern void scrRun(void);
extern void scrRunM(int);
extern int sePlayStageEnv(int, int, int);

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern MotionState *GetAnimationClass(int);
extern ScriptClass *GetScriptClass(int);
extern ScriptCharacter *GetScriptCharacterClass(int);
extern HorseWork *GetSCRCharaAIWorkPtr(int);
extern SCRDataCtrlWork *getSCRDataCtrlWork(int);
extern char *_SCRMallocAlign(int, int, int);
extern int SCRGetFirstObj(void *);
extern int getEditWorkInitData(int);
extern int execCondition(int, int);
extern void initScriptDataSystem(int, int);
extern void updateScriptDataSystem(int);
extern void CharaCtrlResetCtrlStatus(int);
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern void SetCharacterObjControlBypassFunc(int, void (*)(void));
extern int CheckControlDef(int, char *, char *, char *);
extern int checkScriptControlDef(unsigned EE_LONG, char *, int, char *);
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, void *, float, float, float, float, float, float);
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
extern void parseHydeObject(void *, int, int, int, int);

extern void setExecRayChkPathWork(char *, int);
extern void setSearchPointMax(void *, int);
extern void setFreezeHorseCtrlWork(char *, int);
extern PathInfo *getPathInfo(char *);
extern int getPathDataAddr(char *, int);
extern char *getPassageWork(void *, int);
extern void deletePassageWork(char *, int);
extern u_long128 *getPointDataByAreaIdx(char *, unsigned, int);
extern char *getLineDataByAreaIdx(void *, int, int);
extern int getNearPointPosUserPathWork(void *, void *, void *, int, int);
extern void setAttainmentPosAndDirPos(char *, u_long128 *, void *);
extern void setAttainmentPosAndDirPosAndLock(void *, float *, void *);

extern int StageManagerCheckAreaExist(int);
extern int GetStageAreaNumberByPos(void *);
extern int CheckCollisionInsideOfObjectBoundary(int, void *, float);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackObjAry(void *, void *, void *, int *, int, int, int, int, void *, int);
extern int ClipEdgeLinkDBFinder(void *, void *, void *, int, float);
extern void ReconstructCollisionEdgeLinkDBVWallFinder(int, void *);
extern void SetCollisionEdgeLinkDBFinderCollectStatus(void *, int, int, void *, void (*)(void), float);
extern void MakeCollisionEdgePointer(char *, int *, int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void GetCollisionDBNext3Direct(int *, int *);
extern void SetObjectGeoAndUnparent(int, int, void *);
extern void DebugSetObjectGeometry(int, int, void *);
extern int GetGeometryPointerObject(void *);
extern int GetGeometryPointerCharColAttr(void *);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(void *, void *);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern float GetPlaneSlopeDegree(float *);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern float adjustAnglePI(float);
extern float getValueInterp(float, float, float, float);
extern float calcProgRotRatio(float, float, float, float, float);

extern int GetDebugDispType(void);
#ifdef TARGET_PC
extern void DebugDispRadiusIndicator(void *, float, int);
#else
extern void DebugDispRadiusIndicator(void *, int, float);
#endif
extern void DebugDispBox(float *, int);
extern void glLoadIdentity(void);
extern void glColor4f(float, float, float, float);

/* The same with a volatile read of the handle, so horseSlowDownCheck reloads it at every check like the Original. */
static inline char *dldResolveVolatile(unsigned int *h)
{
    unsigned int v = *(volatile unsigned int *)h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* nico_horseBodyExpression's min and max. */
static inline float MIN(float a, float b)
{
    return (a <= b) ? (a) : (b);
}

static inline float MAX(float a, float b)
{
    return (b <= a) ? (a) : (b);
}

/* horseControl's clamps; their operand order differs from MIN and MAX. */
static inline float maxf(float a, float b)
{
    return a <= b ? b : a;
}

static inline float minf(float a, float b)
{
    return b <= a ? b : a;
}

static inline void maskFlags(unsigned EE_LONG *f, unsigned EE_LONG m)
{
    *f &= m;
}

/* Objects of a group within r of center; -1 if more than max. */
static inline int collectObjs(void *group, int *list, int max, void *center, float r)
{
    int *it = isysGroupForFirst(group, 0);
    int n = 0;
    int o = 0;
    int over = 0;

    for (; it != 0; it = isysGroupForNext(it, 0)) {
        o = *it;
        if (CheckCollisionInsideOfObjectBoundary(o, center, r) != 0) {
            if (n >= max) {
                over = 1;
                break;
            }
            *list++ = o;
            n++;
        }
    }
    ASM_BARRIER("" : : "r"(list));
    if (o != 0)
        isysGroupForExit(o, 0);
    return over ? -1 : n;
}

/* The stand motion index drawn with the given five weights; p receives the probabilities. */
static inline int sel(float *p, float a, float b, float c, float e, float f)
{
    float r = iosGetRandom();
    float acc = 0.0f;
    float sum = a + b + c + e + f;
    int i;

    p[0] = a / sum;
    p[1] = b / sum;
    p[2] = c / sum;
    p[3] = e / sum;
    p[4] = f / sum;
    for (i = 0; i < 5; i++) {
        acc += p[i];
        if (r <= acc)
            return i;
    }
    return 0;
}

static inline int padOn(int b)
{
    return padManagerData.hold & (1 << b);
}

/* d = the facing direction of quaternion q */
static inline void quatDir(void *out, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(q);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
#endif
}

/* Rows 0-2 of out = the rotation matrix of quat. */
static inline void quatToMatrix(float *out, float *quat)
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

/* The same with pos as row 3. */
static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    quatToMatrix(out, quat);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
#endif
}

static inline float vecDist(float *a, float *b)
{
    float length;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(length, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(length) : "r"(a), "r"(b) : "$2");
#endif
    return length;
}

/* horseStopAtWall keeps its own copies: register pins, a "memory" clobber on the quaternion matrix and vsqrt
   as a raw word. */
static inline float vdist(float *a, float *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "vmul.xyz vf7, vf7, vf7
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         ".word 0x4BA703BD
"
                         "vwaitq
"
                         "cfc2.ni $2, $vi22
"
                         "mtc1 $2, %0
"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
#endif
    return r;
}

static inline void vecNormalizePinned(float *dst_, float *src_)
{
    register float *dst REGPIN("$2") = dst_;
    register float *src REGPIN("$2") = src_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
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
#endif
}

static inline void quatToMatrixPinned(float *out_, float *quat_)
{
    register float *out REGPIN("$4") = out_;
    register float *quat REGPIN("$3") = quat_;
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
}

static inline void matInversePinned(float *dst_, float *src_)
{
    register float *dst REGPIN("$3") = dst_;
    register float *src REGPIN("$3") = src_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(src);
        EeReg r8 = {{0}};
        EeReg r9 = {{0}};
        EeReg r10 = {{0}};
        EeReg r11 = {{0}};
        EeReg r12 = {{0}};
        EeReg r13 = {{0}};
        EeReg r14 = {{0}};
        EeReg r15 = {{0}};
        vu0_load(24, EE_ADDR(o1, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&r8, EE_ADDR(o1, 0x0), 16);
        ee_load(&r9, EE_ADDR(o1, 0x10), 16);
        ee_load(&r10, EE_ADDR(o1, 0x20), 16);
        r11 = vu0_qmfc2(0);
        r12 = ee_pextlw(r9, r8);
        r13 = ee_pextuw(r9, r8);
        r14 = ee_pextlw(r11, r10);
        r15 = ee_pextuw(r11, r10);
        r8 = ee_pcpyld(r14, r12);
        r9 = ee_pcpyud(r12, r14);
        r10 = ee_pcpyld(r15, r13);
        r11 = ee_pcpyud(r13, r15);
        vu0_qmtc2(24, r8);
        vu0_qmtc2(25, r9);
        vu0_qmtc2(26, r10);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 24);
        vu0_store(EE_ADDR(o0, 0x10), 25);
        vu0_store(EE_ADDR(o0, 0x20), 26);
        vu0_store(EE_ADDR(o0, 0x30), 29);
    }
#else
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
#endif
}

static inline void matApplyPinned(float *out_, float *m_, float *v_)
{
    register float *out REGPIN("$2") = out_;
    register float *m REGPIN("$3") = m_;
    register float *v REGPIN("$2") = v_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(m);
        EeReg o2 = EE_REG(out);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o1, 0x10));
        vu0_load(16, EE_ADDR(o1, 0x20));
        vu0_load(17, EE_ADDR(o1, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o2, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
#endif
}

#endif /* GAMECORE_HORSE_MAIN_H */
