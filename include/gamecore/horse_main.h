#ifndef GAMECORE_HORSE_MAIN_H
#define GAMECORE_HORSE_MAIN_H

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
    long l;
    int i;
    float f;
} LI;

typedef struct ScriptCtrlDef {
    int pad0;
    int status; /* bit number in the control word */
} ScriptCtrlDef;

typedef struct GlobalVar {
    char pad0[0x180];
    float delta; /* 0x180 */
    char pad184[0xC];
    float dt; /* 0x190 */
    char pad194[0x314 - 0x194];
    int key[10]; /* 0x314: game button bit numbers */
} GlobalVar;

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
    int pad0[2];
    int node;
} FocusDef;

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

/* func_0005BB30 and func_0005ABD8 */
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

extern GlobalVar gcGlobalVar;
extern Pad padManagerData;
extern Vec4 YUnitVector;
extern char rootPtn[];
extern int *DldSysUndefSymbol;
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
extern FocusDef *SkelFocusDef_HORSEBone_KOSI;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_A_L;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_B_L;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_A_R;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_B_R;
extern FocusDef *SkelFocusDef_HORSEBone_MUNE;
extern FocusDef *SkelFocusDef_HORSEBone_F_KATA_L;
extern FocusDef *SkelFocusDef_HORSEBone_F_JOWAN_L;
extern FocusDef *SkelFocusDef_HORSEBone_F_KATA_R;
extern FocusDef *SkelFocusDef_HORSEBone_F_JOWAN_R;
extern FocusDef *SkelFocusDef_HORSEBone_KUBI_A;
extern FocusDef *SkelFocusDef_HORSEBone_KUBI_B;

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
extern char **GetAnimationClass(int);
extern char *GetScriptClass(int);
extern char *GetScriptCharacterClass(int);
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
extern int checkScriptControlDef(unsigned long, char *, int, char *);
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
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void GetCollisionDBNext3Direct(int *, int *);
extern void SetObjectGeoAndUnparent(int, int, void *);
extern void DebugSetObjectGeometry(int, int, void *);
extern int GetGeometryPointerObject(void *);
extern int GetGeometryPointerCharColAttr(void *);
extern long nico_GetGeometryPointerAttr(void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(void *, void *);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern float GetPlaneSlopeDegree(float *);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern float adjustAnglePI(float);
extern float getValueInterp(float, float, float, float);
extern float calcProgRotRatio(float, float, float, float, float);

extern int GetDebugDispType(void);
extern void DebugDispRadiusIndicator(void *, int, float);
extern void DebugDispBox(float *, int);
extern void glLoadIdentity(void);
extern void glColor4f(float, float, float, float);

/* The script control definition or object a packed DLD reference points at (0 if unresolved). */
static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* The same with a volatile read of the handle, so func_0005A028 reloads it at every check like the Original. */
static inline char *dldResolveVolatile(unsigned int *h)
{
    unsigned int v = *(volatile unsigned int *)h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Entry count of the table behind a DLD reference. */
static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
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

/* func_00058000's clamps; their operand order differs from MIN and MAX. */
static inline float maxf(float a, float b)
{
    return a <= b ? b : a;
}

static inline float minf(float a, float b)
{
    return b <= a ? b : a;
}

static inline void maskFlags(unsigned long *f, unsigned long m)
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
    __asm__("" : : "r"(list));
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

/* v = (0, 0, 0, 1) */
static inline void vzero(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

/* Rows 0-2 of out = the rotation matrix of quat. */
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

/* The same with pos as row 3. */
static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    quatToMatrix(out, quat);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
}

/* dst = inverse of the rigid transform src */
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

static inline float vecDist(float *a, float *b)
{
    float length;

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
    return length;
}

/* func_0005A750 keeps its own copies: register pins, a "memory" clobber on the quaternion matrix and vsqrt
   as a raw word. */
static inline float vdist(float *a, float *b)
{
    float r;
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
    return r;
}

static inline void vecNormalizePinned(float *dst_, float *src_)
{
    register float *dst __asm__("$2") = dst_;
    register float *src __asm__("$2") = src_;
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

static inline void quatToMatrixPinned(float *out_, float *quat_)
{
    register float *out __asm__("$4") = out_;
    register float *quat __asm__("$3") = quat_;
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

static inline void matInversePinned(float *dst_, float *src_)
{
    register float *dst __asm__("$3") = dst_;
    register float *src __asm__("$3") = src_;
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

static inline void matApplyPinned(float *out_, float *m_, float *v_)
{
    register float *out __asm__("$2") = out_;
    register float *m __asm__("$3") = m_;
    register float *v __asm__("$2") = v_;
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
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif /* GAMECORE_HORSE_MAIN_H */
