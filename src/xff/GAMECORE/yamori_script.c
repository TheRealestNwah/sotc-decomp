#include "gamecore/yamori_script.h"

typedef struct {
    char pad0[0x41CC];
    void *volume;
} CharaAIWork;

/* Picks the player's target position around the colossus arena's centre (RO_00180DB0): finds which angular
 * section and height band the player (or the event position) is in, maps the section through one of two
 * tables, and puts the position at that angle, 19.5 plus the AI's radius out, at the band's height. */
typedef float Vec4[4] __attribute__((aligned(16)));

typedef union { u_long128 q; Vec4 f; } VecQ;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4s;

typedef struct { int sec[4]; int lo, hi; } SecPair;

typedef struct { int band, sec, pad, out; } SecMap;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;

typedef struct {
    char pad0[0x180];
    float f180;
} GcGlobalVar;

typedef struct {
    char pad0[0x41B0];
    float t[4];
} YamoriWork;

typedef struct {
    long long lo, hi;
} V128;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4s;

extern char gcGlobalVar[];
extern const float RO_00180D90;
extern char rootPtn[];
extern const float RO_00180D94;
extern int SkelFocusDef_BOSS_OPT_ATTACK;
extern float YUnitVector[4];
extern int *ScriptCtrlDef_SCRYamori2FallUpward;
extern int *ScriptCtrlDef_SCRYamori2FallUpwardLower;
extern int *ScriptCtrlDef_SCRYamori2FallLeftwardUpper;
extern int *ScriptCtrlDef_SCRYamori2FallRightwardUpper;
extern int *ScriptCtrlDef_SCRYamori2FallLeftward;
extern int *ScriptCtrlDef_SCRYamori2FallRightward;
extern int *ScriptCtrlDef_SCRYamori2FallLeftwardLower;
extern int *ScriptCtrlDef_SCRYamori2FallRightwardLower;
extern int *ScriptCtrlDef_SCRYamori2FallDownward;
extern int *ScriptCtrlDef_SCRYamori2FallDownwardLower;
extern Vec4 IdentityQuaternion;
extern Vec4 ZDirVector;
extern SecPair D_0017B400[];
extern SecMap D_0017B460[];
extern int DldSysUndefSymbol;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern V128 RO_00180DA0;
extern int ControlMode_YAMORI2_ATTACK;
extern const float RO_00180E94;
extern char D_0017B5C0[];
extern char D_0017B5D8[];
extern char D_0017B5F0[];
extern char D_0017B608[];
extern void *isysGetThisSubThread(void);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void updateScriptDataSystem(void *);
extern char *GetDamageClass(void *);
extern int nico_GetCharacterAttackedGPAttr(void *, int);
extern void scrRunM(int);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern char *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern void *GetSCRCharaAIWorkPtr(void *);
extern char *GetCharacterClass(void *);
extern int equipmentInvisibilityCloak(void);
extern char *getSCRDataCtrlWork(void *);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, s128 *);
extern void GetVolumeClippedTargetPos(s128 *, void *, void *, s128 *);
extern float SCRGetXZAngle(float *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern float iosGetATan2fExact(float, float);
extern void iosRotMatrixY(Vec4 *, float);
extern int GetDebugDispType(void);
extern void glColor4f(float, float, float, float);
extern void DebugDispRadiusIndicator(float *, int, float);
extern char *GetLayoutClass(void *);
extern void analyzeMotionProperty(void *, char *, float *, float *, int, float, float);
extern void setAttainMotScaleSlowLegCtrlWork(char *, float);
extern void _sendProgramRotInput(void *, char *, char *, float);
extern void GetMotionNodeQuaternionPos(float *, float *, void *, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int arrowFilter(void *);
extern void updateAimIKWork(void *, void *);
extern void SCRGetCharNodePos(float *, void *, int);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SCRSetupMissile1(void *, float *, float *, int);
extern float iosGetRandom(void);
extern int *GetAnimationClass(void *);
extern void SCRCharaTurnDirectInput(void *, float);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern int nico_GetCharacterAttackedFlag(void *);
extern void setAttainmentPos(void *, void *);
extern int pathJudgeFunc(void);
extern int getPassageNum(int);
extern char *getPassageWork(int, int);
extern int getPathColiGroup(int);
extern int setAttainmentPosAndDir(int, void *, void *);
extern int memcmp(const void *, const void *, unsigned int);
extern void setPosGazeCtrlWork(void *, void *);
extern void setAttainmentPosAndDirAndLock(void *, Vec4 *, Vec4 *);
extern void bootTexAlphaAnim(void *, void *, float, float);
extern s128 *getAimIKWork(void *);

static void yamori_boss_thread(char *w);
static void func_000D15F8(void *obj);
static void func_000D1A80(void *obj, float *out, int useMap, int ev);
static void launch_missile_from_node(void *obj, VecQ *tgt, int node);
static void func_000D3CA8(void);
static void func_000D3CB0(void *obj);

#define GetSCRCharaAIWorkPtrNoArg ((void *(*)(void))GetSCRCharaAIWorkPtr)
#define GetLayoutClassNoArg ((char *(*)(void))GetLayoutClass)
#define CharaCtrlSetScriptCtrlStatus3 ((void (*)(int, int, unsigned int))CharaCtrlSetScriptCtrlStatus)

static inline void focusClipped(void *obj, CharaAIWork *ai, s128 *p, char *work)
{
    s128 *q;

    if (CheckPositionInsideOfJudgeVolumeObject(work, obj, ai->volume, p)) {
        launch_missile_from_node(obj, p, SkelFocusDef_BOSS_OPT_ATTACK);
    } else {
        q = (s128 *)(work + 0x60);
        GetVolumeClippedTargetPos(q, obj, ai->volume, p);
        launch_missile_from_node(obj, q, SkelFocusDef_BOSS_OPT_ATTACK);
    }
}

static inline void quat_to_matrix(float *m, float *q)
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
                         : : "r"(m), "r"(q) : "memory");
}

static inline void set_unit_w(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v));
}

static inline void inverse_matrix(float *m)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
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
                         : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void apply_matrix(float *out, float *m, float *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void normalize(float *v)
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
                         : : "r"(v));
}

static inline void vecNormalizeTo(float *dst, float *src)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
}

static inline void matInverseOut(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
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

static inline void matApplyOut(float *out, float *m, float *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void vecScale(float *out, float *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float secAng(int n)
{
    float r;
    if (n & 1)
        r = (n / 2) * 45.0f + 32.0f;
    else
        r = (n / 2) * 45.0f + 14.0f;
    return r;
}

/* Wind-attack turn for the Yamori B boss: while its current motion is the given one, scales the leg-slow walk by the AI target's distance in the boss's local space (minus off, over the motion length) and sends a program rotation of deg degrees toward it; unless the cloak is on, aims the IK at the player when the BOSS_OPT_ATTACK node has a clear line. The pos-store asm has no "memory" clobber, so the Original's
 * reload order (pos before out, sp+0x10 rematerialised for the inverse) falls out. */
static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline float vecLength(float *v)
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
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void quatPosToMatrixPinned(float *out, float *quat, float *pos)
{
    register float *o __asm__("$3") = out;
    register float *q __asm__("$2") = quat;
    register float *ps __asm__("$4") = pos;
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
                         : : "r"(o), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(o), "r"(ps));
}

static inline float *matInverseRet(float *dst, float *src)
{
    register float *dp __asm__("$2") = dst;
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
                         : "=r"(dp) : "0"(dp), "r"(dp) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    return dp;
}

static inline void matApply(float *out, float *m, float *v)
{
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

static inline void vecDirection(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vsub.xyzw vf6, vf4, vf5\n"
                         "vmul.xyz vf5, vf6, vf6\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsqrt Q, vf5x\n"
                         "vwaitq\n"
                         "vaddq.x vf5, vf0, Q\n"
                         "vdiv Q, vf0w, vf5x\n"
                         "vsub.xyzw vf7, vf0, vf0\n"
                         "vwaitq\n"
                         "vmulq.xyz vf7, vf6, Q\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b));
}

static inline void vecAddXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatDir(float *dst, float *q)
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

static inline void vecNormalize(float *v)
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

static inline void vecSub(float *d, float *a, float *b)
{
    register float *dd __asm__("$2") = d;
    register float *bb __asm__("$3") = b;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dd), "r"(a), "r"(bb) : "memory");
}

static inline void vecZero(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void vecZeroNC(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)
" : : "r"(v));
}

static inline float vecDot(float *a, float *b)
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

static inline void quatToMatrix(float *out, float *quat)
{
    register float *o __asm__("$3") = out;
    register float *qq __asm__("$2") = quat;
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
                         : : "r"(o), "r"(qq) : "memory");
}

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

static inline char *resolve(unsigned int *h)
{
    unsigned int v = *h;
    char *t;
    if (v & 0x3FFFF)
        t = *(char **)((char *)h - (v & 0x3FFFF));
    else
        t = 0;
    if (t != 0 && t != (char *)DldSysUndefSymbol)
        return *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC);
    return 0;
}

static inline void blk1(float *m_, float *pb_, float *pa_)
{
    register float *m __asm__("$6") = m_;
    register float *pb __asm__("$3") = pb_;
    register float *pa __asm__("$4") = pa_;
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
                         : : "r"(m), "r"(pb), "r"(pa) : "memory");
}

static inline void blk1b(float *m_, float *pa_)
{
    register float *m __asm__("$6") = m_;
    register float *pa __asm__("$4") = pa_;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pa));
}

static inline void blk2(float *m_)
{
    register float *m __asm__("$2") = m_;
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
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
                         : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void blk3(float *out_, float *v, float *m_)
{
    register float *out __asm__("$3") = out_;
    register float *m __asm__("$2") = m_;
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

static inline char *dldResolveInt(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void vecSubW(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalizeRaw(void *v)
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

static const V4s RO_00180DB0 = { -965.0f, -58.4f, 950.0f, 1.0f };

static const union { unsigned int i; float f; } RO_00180DC0 = { 0xFFFFFFFF };

static const Vec4s RO_00180DD0 = { -965.0f, -69.5f, 950.0f, 1.0f };

static const Vec4s RO_00180DE0 = { -965.0f, -69.5f, 950.0f, 1.0f };

static const Vec4s RO_00180DF0 = { -965.0f, -69.5f, 950.0f, 1.0f };

static const Vec4s RO_00180E00 = { -965.0f, -69.5f, 950.0f, 1.0f };

static void yamori_boss_thread(char *w)
{
    void *th = isysGetThisSubThread();
    char *g = gcGlobalVar;

    while (1) {
        void *cur = isysGetThisSubThread();
        int *d;

        SCRExecBossPreProcess(*(int *)w);
        CharaCtrlResetAllScriptCtrlStatus(cur);
        updateScriptDataSystem(cur);
        d = (int *)GetDamageClass(th);
        if (d != 0 && d[0] == 3
            && (nico_GetCharacterAttackedGPAttr(th, 0x3F0) == 0x160
                || nico_GetCharacterAttackedGPAttr(th, 0x3F0) == 0x180
                || nico_GetCharacterAttackedGPAttr(th, 0x3F0) == 0x170
                || nico_GetCharacterAttackedGPAttr(th, 0x3F0) == 0x190)
            && ((unsigned int)(d[0x18] - 1) < 2 || d[0x18] == 4)) {
            *(int *)(w + 0x41E4) = 0;
            *(int *)(w + 0x41E0) += 1;
        }
        if (*(int *)(w + 0x41E0) > 0)
            *(float *)(w + 0x41E4) += *(float *)(g + 0x180);
        if (*(float *)(w + 0x41E8) < *(float *)(w + 0x41E4)) {
            *(float *)(w + 0x41E4) = RO_00180D90;
            *(int *)(w + 0x41E0) = 0;
        }
        isysGetThisSubThread();
        SCRExecBossPostProcess(*(int *)w);
        scrRunM(1);
    }
}

void nico_yamori2Start(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4233);
    char *c;
    char *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x4200, 0x10);
    *(char **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *(int *)w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    *(int *)(w + 0x41CC) = 0;
    *(int *)(w + 0x41C4) = 0;
    *(int *)(w + 0x41D8) = 0;
    *(float *)(w + 0x41E4) = RO_00180D94;
    *(int *)(w + 0x41DC) = 0;
    *(int *)(w + 0x41D0) = 0;
    *(int *)(w + 0x41D4) = 0;
    *(int *)(w + 0x41E0) = 0;
    *(int *)(w + 0x41E8) = 0;
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    isysJumpSubThread(yamori_boss_thread, w);
}

static void func_000D15F8(void *obj)
{
    CharaAIWork *ai = GetSCRCharaAIWorkPtr(obj);
    char work[0x70] __attribute__((aligned(16)));
    s128 *p = *(s128 **)(GetCharacterClass(obj) + 0x110C);

    if (!equipmentInvisibilityCloak()) {
        focusClipped(obj, ai, p, work);
    } else {
        focusClipped(obj, ai, (s128 *)(getSCRDataCtrlWork(obj) + 0x4030), work);
    }
}

void SCRFuncYamoriBSendFallKey(int obj)
{
    float v[4] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    char *cc = GetCharacterClass((void *)obj);
    float a;
    int *def;

    quat_to_matrix(m, (float *)(cc + 0x470));
    set_unit_w(&m[12]);
    inverse_matrix(m);
    apply_matrix(v, m, YUnitVector);
    v[1] = 0.0f;
    normalize(v);
    a = SCRGetXZAngle(v) * 57.29578f;
    if (__builtin_fabsf(a) <= 22.5f) {
        if ((*(long long *)(GetCharacterClass((void *)obj) + 0x690) & 0x1E00000) == 0x600000)
            CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallUpwardLower[1]);
        else
            CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallUpward[1]);
    } else if (22.5f <= a && a <= 67.5f) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallLeftwardUpper[1]);
    } else if (a <= -22.5f && -67.5f <= a) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallRightwardUpper[1]);
    } else if (67.5f <= a && a <= 112.5f) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallLeftward[1]);
    } else if (a <= -67.5f && -112.5f <= a) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallRightward[1]);
    } else if (112.5f <= a && a <= 157.5f) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallLeftwardLower[1]);
    } else if (a <= -112.5f && -157.5f <= a) {
        CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallRightwardLower[1]);
    } else {
        if ((*(long long *)(GetCharacterClass((void *)obj) + 0x690) & 0x1E00000) == 0x600000)
            CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallDownwardLower[1]);
        else
            CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRYamori2FallDownward[1]);
    }
}

static void func_000D1A80(void *obj, float *out, int useMap, int ev)
{
    V4s org;
    VecQ p;
    Vec4 m[4];
    VecQ v;
    VecQ d;
    Vec4 rot[4];
    char *ai;
    char *w;
    float ang, lo, hi, a;
    float step, base;
    int sec, band, j;

    sec = 0;
    ai = GetSCRCharaAIWorkPtrNoArg();
    w = getSCRDataCtrlWork(obj);
    org = RO_00180DB0;
    step = 7.5f;
    base = 1.4f;
    a = RO_00180DC0.f;
    quatPosToMatrix(m[0], IdentityQuaternion, &org.x);
    matInverseOut(m[0], m[0]);
    if (ev != 0)
        matApplyOut(p.f, m[0], (float *)(w + 0x4030));
    else
        matApplyOut(p.f, m[0], *(float **)(*(char **)(w + 0x407C) + 0x134));
    d.q = p.q;
    d.f[1] = 0;
    vecNormalizeTo(d.f, d.f);
    ang = 180.0f - iosGetATan2fExact(d.f[0], d.f[2]) * 57.29578f;
    lo = 0.0f;
    hi = 23.0f;
    do {
        if (lo <= ang && ang <= hi) {
            a = secAng(sec);
            break;
        }
        lo = hi;
        hi = lo + 22.5f;
        sec++;
        if (hi > 355.0f)
            hi = 360.0f;
    } while (lo <= 355.0f);
    band = -1;
    if (a == RO_00180DC0.f)
        return;
    __asm__ volatile("");
    v.f[1] = RO_00180DC0.f;
    if (p.f[1] <= 0.0f) {
        v.f[1] = -6.1f;
    } else {
        /* The pin keeps the counter out of $v1, which the Original uses for the loop test. */
        register int next asm("$2") = 0;

    nextBand:
        band = next;
        if (band < 5) {
            next = band + 1;
            if (!(p.f[1] <= next * step))
                goto nextBand;
            v.f[1] = band * step + base;
        }
    }
    if (v.f[1] == RO_00180DC0.f)
        return;
    if (band == -1) {
        for (j = 0; j < 4; j++) {
            if (D_0017B400[j].sec[0] == sec || D_0017B400[j].sec[1] == sec || D_0017B400[j].sec[2] == sec
                || D_0017B400[j].sec[3] == sec) {
                a = (secAng(D_0017B400[j].lo) + secAng(D_0017B400[j].hi)) * 0.5f;
                break;
            }
        }
    } else if (useMap != 0) {
        int k;

        for (k = 0; k < 0x16; k++) {
            if (D_0017B460[k].band == band && D_0017B460[k].sec == sec) {
                a = secAng(D_0017B460[k].out);
                break;
            }
        }
    }
    iosRotMatrixY(rot, -a * 0.017453293f);
    vecScale(v.f, ZDirVector, -(*(float *)(ai + 0x41C4) + 19.5f));
    v.f[3] = 1.0f;
    matApplyOut(v.f, rot[0], v.f);
    v.f[1] = band * step + base;
    vecAdd(out, v.f, &org.x);
    out[3] = 1.0f;
    if (GetDebugDispType() == 3) {
        glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
        DebugDispRadiusIndicator(out, 5, 2.5f);
    }
}

void SCRFuncYamoriBProgramRotForWindAttack(void *obj, int b, int c, int d, int e, int f, unsigned int *mot, float deg, float g, float off)
{
    Vec4 m[4];
    VecQ dir;
    char hit[0x50];
    Vec4 pos;
    Vec4 quat;
    float len;
    char *ai;
    char *w;
    char *anim;
    char *lay;

    ai = GetSCRCharaAIWorkPtrNoArg();
    w = getSCRDataCtrlWork(obj);
    anim = GetCharacterClass(obj) + 0x1C0;
    lay = GetLayoutClass(obj);
    if (dldResolve(mot) == *(char **)anim) {
        analyzeMotionProperty(obj, *(char **)anim, &len, 0, 0, 1.0f, *(float *)(anim + 0xC));
        quatPosToMatrixPinned(m[0], *(float **)(lay + 0x13C), *(float **)(lay + 0x134));
        { float *mi = matInverseRet(m[0], m[0]);
        matApply(dir.f, mi, (float *)(ai + 0x41F0)); }
        ((int *)dir.f)[1] = 0;
        setAttainMotScaleSlowLegCtrlWork(w + 0x3D10, (vecLength(dir.f) - off) / len);
        _sendProgramRotInput(obj, w + 0x3D10, ai + 0x41F0, deg * 0.017453293f);
    }
    if (equipmentInvisibilityCloak() == 0) {
        GetMotionNodeQuaternionPos(quat, pos, obj, *(int *)(SkelFocusDef_BOSS_OPT_ATTACK + 8), 1);
        if (ClipCollisionDirectCallBack(hit, pos, *(void **)(*(char **)(w + 0x407C) + 0x134), gcGlobalVar + 0x230, 0, 0, 0, arrowFilter, 0) == 0)
            updateAimIKWork(obj, *(void **)(*(char **)(w + 0x407C) + 0x134));
    }
}

static void launch_missile_from_node(void *obj, VecQ *tgt, int node)
{
    VecQ t;
    Vec4 q;
    Vec4 pos;
    Vec4 dir;
    float r;
    float r2;
    char *ai;

    ai = GetSCRCharaAIWorkPtr(obj);
    SCRGetCharNodePos(pos, obj, node);
    r = 0.0f;
    if (*(int *)(ai + 0x41D0) != 0) {
        if (*(int *)(ai + 0x41D4) != 0) {
            r = *(float *)(ai + 0x41DC);
        } else {
            r = *(float *)(ai + 0x41D8);
        }
    }
    if (r == 0.0f) {
        t.q = tgt->q;
    } else {
        r2 = r + r;
        t.f[0] = r2 * iosGetRandom() - r;
        t.f[1] = r2 * iosGetRandom() - r;
        t.f[2] = r2 * iosGetRandom() - r;
        t.f[3] = 1.0f;
        vecAddXYZ(t.f, t.f, tgt->f);
    }
    vecDirection(dir, t.f, pos);
    GetQuaternionByAxisDirZY(q, dir, dir);
    SCRSetupMissile1(obj, pos, q, 4);
}

void SCRFuncYamoriAdjustment(void *obj, float f, int a1, int a2, int a3, int t0, int t1, unsigned int *h)
{
    V4 tgt = { -965.0f, -69.5f, 950.0f, 1.0f };
    char *lay;
    int *anim;
    VecQ to, A, B, dir, sel;
    Vec4 m[4];
    float s, b, len, a, v;

    lay = GetLayoutClass(obj);
    anim = GetAnimationClass(obj);
    if (*anim != (int)resolve(h))
        return;
    quatDir(dir.f, *(float **)(lay + 0x13C));
    dir.f[1] = 0.0f;
    vecNormalize(dir.f);
    { float *p = *(float **)(lay + 0x134); vecSub(to.f, (float *)&tgt, p); }
    to.f[1] = 0.0f;
    vecNormalize(to.f);
    vecZero(A.f);
    vecZero(B.f);
    B.f[0] = to.f[2];
    A.f[2] = to.f[0];
    A.f[0] = -to.f[2];
    B.f[2] = -to.f[0];
    if (vecDot(dir.f, A.f) > vecDot(dir.f, B.f))
        sel.q = A.q;
    else
        sel.q = B.q;
    s = *(float *)((char *)anim + 0x2C);
    b = *(float *)((char *)anim + 8) * s;
    len = ((f - b) * s) / (float)*(int *)(*(char **)anim + 0x5C);
    if (f < b)
        return;
    quatToMatrix(m[0], *(float **)(lay + 0x13C));
    vecZeroNC(m[3]);
    matInverse(m[0], m[0]);
    matApply(sel.f, m[0], sel.f);
    a = iosGetATan2fExact(sel.f[0], sel.f[2]);
    if (!(__builtin_fabsf(a) > 0.017453293f))
        return;
    v = (a / len) / ((float)*(int *)(*(char **)anim + 0x74) * 0.017453293f);
    if (v > 1.0f)
        v = 1.0f;
    else if (v < -1.0f)
        v = -1.0f;
    if (a > 0.0f) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoR[1]);
        SCRCharaTurnDirectInput(obj, v);
    } else {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoL[1]);
        SCRCharaTurnDirectInput(obj, v);
    }
}

void SCRYamori2BeginStand(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_000D3CA8);
}

void SCRYamoriBReadyToBreeze(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_000D15F8);
}

void SCRYamoriBReadyToBreeze2(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_000D3CB0);
}

void SCRFuncYamoriBDamageCheckInit(void *actor)
{
    float *slot;
    int count;

    slot = (float *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x41BC);
    count = 3;
    do {
        count -= 1;
        *slot = -1.0f;
        slot -= 1;
    } while (count >= 0);
}

void SCRFuncYamoriBDamageCheckMain(void *obj, float limit)
{
    YamoriWork *w = (YamoriWork *)GetSCRCharaAIWorkPtr(obj);
    int i;

    if (nico_GetCharacterAttackedFlag(obj)) {
        unsigned int attr = nico_GetCharacterAttackedGPAttr(obj, 0x3F0);
        char *dc = GetDamageClass(obj);
        char *cc = GetCharacterClass(obj);
        if (!(*(unsigned long *)(cc + 0x690) & 0x1E00000)) {
            for (i = 3; i >= 0; i--)
                w->t[i] = -1.0f;
        }
        if (*(int *)(dc + 0x60) != 3) {
            switch (attr) {
            case 0x120:
                w->t[0] = 0;
                break;
            case 0x130:
                w->t[1] = 0;
                break;
            case 0x140:
                w->t[2] = 0;
                break;
            case 0x150:
                w->t[3] = 0;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (0.0f <= w->t[i]) {
            w->t[i] += ((GcGlobalVar *)gcGlobalVar)->f180;
            if (limit < w->t[i])
                w->t[i] = -1.0f;
        }
    }
}

int SCRConditionYamoriBDamageCheckFrontR(void *actor)
{
    char *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f <= *(float *)(w + 0x41B0)))
        r = 0;
    return r;
}

int SCRConditionYamoriBDamageCheckBackR(void *actor)
{
    char *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f <= *(float *)(w + 0x41B4)))
        r = 0;
    return r;
}

int SCRConditionYamoriBDamageCheckFrontL(void *actor)
{
    char *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f <= *(float *)(w + 0x41B8)))
        r = 0;
    return r;
}

int SCRConditionYamoriBDamageCheckBackL(void *actor)
{
    char *w = GetSCRCharaAIWorkPtr(actor);
    int r = 1;
    if (!(0.0f <= *(float *)(w + 0x41BC)))
        r = 0;
    return r;
}

void SCRFuncYamoriBSendKLeftStandUpLey(int obj, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *ref)
{
    float v[4] __attribute__((aligned(16)));
    float out[4] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    char *lay = GetLayoutClassNoArg();
    float *pa;
    float *pb;

    register float *m6 __asm__("$6") = m;

    {
    register long long l __asm__("$5") = RO_00180DA0.lo;
    register long long h __asm__("$4") = RO_00180DA0.hi;
    ((V128 *)v)->hi = h;
    ((V128 *)v)->lo = l;
    }
    __asm__ __volatile__("" ::: "memory");
    v[1] = *(float *)(*(char **)(lay + 0x134) + 4);
    __asm__ __volatile__("" ::: "memory");
    pa = *(float **)(lay + 0x134);
    pb = *(float **)(lay + 0x13C);
    blk1(m6, pb, pa);
    blk1b(m, pa);
    blk2(m);
    blk3(out, v, m);
    if (out[2] < 0.0f) {
        unsigned int enc = *ref;
        unsigned int off = enc & 0x3FFFF;
        char *mod = off ? *(char **)((char *)ref - off) : 0;
        char *data;

        if (mod && mod != (void *)DldSysUndefSymbol)
            data = *(char **)(mod + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(mod + 8) + 0xC);
        else
            data = 0;
        if (data)
            CharaCtrlSetScriptCtrlStatus3(obj, *(int *)(data + 4), enc);
    }
}

void SCRFuncYamoriBSetCalcPosOffset(void *actor, float fparg0)
{
    (*(float *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41C4)) = fparg0;
}

void SCRFuncYamoriBSetAttainPointForAttack(void *actor, int a1, int point)
{
    s128 pos;
    char *ai;
    char *work;

    ai = GetSCRCharaAIWorkPtr(actor);
    work = getSCRDataCtrlWork(actor);
    func_000D1A80(actor, &pos, 1, point);
    setAttainmentPos(work, &pos);
    *(s128 *)(ai + 0x41F0) = pos;
    *(int *)(ai + 0x41C8) = 0;
}

int SCRFuncYamoriBSetAttainPointForWindAttack(void *obj, float f)
{
    struct {
        char hit[0x50];
        Vec p60;
        Vec p70;
        Vec p80;
    } L __attribute__((aligned(16)));
    char *ai;
    int data;
    int found;
    char *a;
    char *b;
    char *pos;
    int bits;
    register int r0 __asm__("$2");
    float lim;
    float d;
    register char *p7 __asm__("$2");

    ai = GetSCRCharaAIWorkPtrNoArg();
    data = getSCRDataCtrlWork(obj);
    r0 = *(int *)(ai + 0x41C8);
    if (r0 != 0)
        return r0;
    found = 0;
    if (getPassageNum(data) < 4 && getPassageNum(data) >= 2) {
        a = getPassageWork(data, 0);
        b = getPassageWork(data, 1);
        if (ClipCollisionDirectCallBack(L.hit, a, b, getPathColiGroup(data), 0, 0, 0, pathJudgeFunc, 0) != 0) {
            float m1 = -1.0f;
            register char *dp __asm__("$3") = (char *)&L.p60;
            register char *yv __asm__("$2") = (char *)&YUnitVector;

            __asm__("" : "+r"(dp));
            __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(m1));
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%2)\n"
                                 :
                                 : "r"(yv), "r"(bits), "r"(dp)
                                 : "memory");
            found = 1;
            goto have;
        }
    }
    if (getPassageNum(data) == 1) {
        register char *pp __asm__("$3") = *(char **)(GetLayoutClass(obj) + 0x134);
        register char *q __asm__("$4") = ai + 0x41F0;
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "sqc2 vf7, 0x0(%2)\n"
                             "lqc2 vf5, 0x0(%2)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(q), "r"(pp), "r"(&L.p60)
                             : "memory");
        found = 1;
    }
have:
    p7 = (char *)&L.p70;
    if (found == 0)
        return (int)p7;
    {
        float nf = -f;
        char *s0;
        char *s1;
        char *s3 = (char *)&L.p60;
        int r;

        register int b3 __asm__("$3");

        __asm__ __volatile__("mfc1 %0, %1" : "=r"(b3) : "f"(nf));
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(s3), "r"(b3), "r"(p7)
                             : "memory");
        s1 = (char *)&L.p80;
        s0 = ai + 0x41F0;
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(s0), "r"(p7), "r"(s1)
                             : "memory");
        L.p80.w = 1.0f;
        L.p60.w = 1.0f;
        r = ClipCollisionDirectCallBack(L.hit, s0, s1, getPathColiGroup(data), 0, 0, 0, pathJudgeFunc, 0);
        if (r != 0)
            return r;
        lim = f * 3.0f;
        { register char *pq __asm__("$3") = *(char **)(GetLayoutClass(obj) + 0x134);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             ".word 0x4BA703BD\n"
                             "vwaitq\n"
                             "cfc2.ni %0, $vi22\n"
                             : "=&r"(bits)
                             : "r"(s0), "r"(pq)
                             : "memory"); }
        { register int bb __asm__("$2") = bits; __asm__("mtc1 %1, %0" : "=f"(d) : "r"(bb)); }
        if (d < lim)
            *(int *)(ai + 0x41C8) = 1;
        return setAttainmentPosAndDir(data, s1, s3);
    }
}

int SCRConditionYamoriBChangeAttainPointForAttack(void *actor, int a1, int point)
{
    float pos[4] __attribute__((aligned(16)));
    char *work;

    work = GetSCRCharaAIWorkPtr(actor);
    func_000D1A80(actor, pos, 1, point);
    return memcmp(pos, work + 0x41F0, 16) != 0;
}

void SCRFuncYamoriBSetBreathVolume(void *actor, int a, int b, int c, int d, int e, int volume)
{
    *(int *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x41CC) = volume;
}

void SCRFuncYamoriBGounrdAttackMain(void *a)
{
    char *c, *p;
    unsigned long m;
    if (*(int *)(GetLayoutClass(a) + 0x124) == 0)
        return;
    c = GetCharacterClass(a);
    m = *(unsigned long *)(c + 0x690) & 0x1E00000;
    p = *(char **)(c + 0x110C);
    if (m == 0xC00000 || m == 0xA00000)
        *(float *)(p + 0x38) = 0.0f;
    else
        *(float *)(p + 0x38) = 1.0f;
}

void SCRFuncYamoriBSetRandomRadius(void *actor, float fparg0, float fparg1)
{
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    (*(float *)((char *)(temp_v0) + 0x41D8)) = fparg0;
    (*(float *)((char *)(temp_v0) + 0x41DC)) = fparg1;
    (*(int *)((char *)(temp_v0) + 0x41D0)) = 1;
    (*(int *)((char *)(temp_v0) + 0x41D4)) = 0;
}

void SCRFuncYamoriBSetRandomRadius2(void *actor, float first, float second)
{
    void *work;

    work = GetSCRCharaAIWorkPtr(actor);
    *(float *)((char *)work + 0x41D8) = first;
    *(float *)((char *)work + 0x41DC) = second;
    *(volatile int *)((char *)work + 0x41D4) = 1;
    *(volatile int *)((char *)work + 0x41D0) = 1;
}

void SCRFuncYamoriBUnsetRandom(void *actor)
{
    char *w = ((char *)GetSCRCharaAIWorkPtr(actor));

    *(int *)(w + 0x41D0) = 0;
    *(int *)(w + 0x41D4) = 0;
}

void SCRFuncYamoriBSetAttackPosAndGazePosInit(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41C0)) = 0;
}

void SCRFuncYamoriBSetAttackPosAndGazePosMain(void *obj, int a1, int a2, float f22, float f20, float f21, int u1, int u2, int u3, int u4, int u5, unsigned int *key)
{
    struct {
        Vec4s center;
        Vec4s pos;
        char hit[0x50];
        Vec4s dir;
    } L;
    char *ai;
    char *data;
    char *chr;
    char *r;
    float f1;
    int bits;

    ai = GetSCRCharaAIWorkPtrNoArg();
    data = getSCRDataCtrlWork(obj);
    chr = GetCharacterClass(obj);
    L.center = RO_00180DD0;
    func_000D1A80(obj, (float *)&L.pos, a1, a2);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         :
                         : "r"(&L.dir), "r"(&L.center), "r"(*(char **)(*(char **)(data + 0x407C) + 0x134))
                         : "memory");
    L.dir.y = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         :
                         : "r"(&L.dir)
                         : "memory");
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f20));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "qmtc2.ni %1, vf6
"
                         "vmulx.xyz vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         :
                         : "r"(&L.dir), "r"(bits)
                         : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "lqc2 vf6, 0x0(%1)
"
                         "vadd.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%0)
"
                         :
                         : "r"(&L.dir), "r"(*(char **)(*(char **)(data + 0x407C) + 0x134))
                         : "memory");
    L.dir.y += f21;
    L.dir.w = 1.0f;
    if (ClipCollisionDirectCallBack(L.hit, *(char **)(GetLayoutClass(obj) + 0x134), &L.dir, gcGlobalVar + 0x230, 0, 0, 0, arrowFilter, 0) != 0) {
        setPosGazeCtrlWork(data + 0x3CC0, &L.pos);
        *(int *)(ai + 0x41D4) = 0;
    } else {
        setPosGazeCtrlWork(data + 0x3CC0, &L.dir);
        *(int *)(ai + 0x41D4) = 1;
    }
    if (*(int *)(data + 0x3D10) != 0) {
        f1 = *(float *)(ai + 0x41C0);
        if (f1 <= 0.0f) {
            r = dldResolveInt(key);
            if (r != 0)
                CharaCtrlSetScriptCtrlStatus(obj, *(int *)(r + 4));
            *(float *)(ai + 0x41C0) = f22;
            f1 = f22;
        }
        *(float *)(ai + 0x41C0) = f1 - *(float *)(gcGlobalVar + 0x180);
    } else if (ControlMode_YAMORI2_ATTACK != *(int *)(chr + 0x750)) {
        *(int *)(ai + 0x41C0) = 0;
    }
}

void SCRFuncYamoriBSetBellyDamageParam(void *actor, float fparg0)
{
    (*(float *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41E8)) = fparg0;
}

void SCRFuncYamoriBSetBellyDamageInitWork(void *actor)
{
    void *work;
    float initial;

    work = GetSCRCharaAIWorkPtr(actor);
    initial = RO_00180E94;
    *(int *)((char *)work + 0x41E0) = 0;
    *(float *)((char *)work + 0x41E4) = initial;
}

int SCRConditionYamoriBLessBellyDamageProgress(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41E4)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionYamoriBBellyDamageCheck(void *actor, int damage)
{
    return *(int *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x41E0) >= damage;
}

void SCRFuncYamoriBSetAttainPos(void *obj, int b, int ev)
{
    char *w = getSCRDataCtrlWork(obj);
    Vec4s center = RO_00180DE0;
    Vec4s pos;
    Vec4s dir;

    func_000D1A80(obj, &pos, 1, ev);
    vecSubW(&dir, &pos, &center);
    dir.y = 0.0f;
    vecNormalizeRaw(&dir);
    dir.w = 1.0f;
    setAttainmentPosAndDirAndLock(w, &center, &dir);
}

void SCRFuncYamoriBSetAttainPosForGroundAttack(void *obj)
{
    char *w = getSCRDataCtrlWork(obj);
    Vec4s pos = RO_00180DF0;
    Vec4s dir;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&dir), "r"(w + 0x4030), "r"(&pos) : "memory");
    dir.y = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&dir) : "memory");
    dir.w = 1.0f;
    setPosGazeCtrlWork(w + 0x3CC0, w + 0x4030);
    setAttainmentPosAndDirAndLock(w, &pos.x, &dir.x);
}

void SCRFuncYamoriBAimInit(void *obj, float a, float dist)
{
    char *w = GetSCRCharaAIWorkPtr(obj) + 0x41F0;
    Vec4s center = RO_00180E00;
    Vec4s aim;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&aim), "r"(w), "r"(&center) : "memory");
    aim.y = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&aim) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&aim), "r"(dist) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&aim), "r"(&aim), "r"(w) : "memory");
    aim.w = 1.0f;
    updateAimIKWork(obj, &aim);
}

void nico_yamoriArmRightTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5C0, 0.0f, -0.05f);
}

void nico_yamoriArmRightTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5C0, 1.0f, 0.05f);
}

void nico_yamoriArmLeftTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5D8, 0.0f, -0.05f);
}

void nico_yamoriArmLeftTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5D8, 1.0f, 0.05f);
}

void nico_yamoriLegRightTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5F0, 0.0f, -0.05f);
}

void nico_yamoriLegRightTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B5F0, 1.0f, 0.05f);
}

void nico_yamoriLegLeftTexEnd(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B608, 0.0f, -0.05f);
}

void nico_yamoriLegLeftTexStart(void)
{
    bootTexAlphaAnim(isysGetThisSubThread(), D_0017B608, 1.0f, 0.05f);
}

void nico_yamoriAllTexEnd(void)
{
    void *th = isysGetThisSubThread();

    bootTexAlphaAnim(th, D_0017B5C0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B5D8, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B5F0, 0.0f, -0.05f);
    bootTexAlphaAnim(th, D_0017B608, 0.0f, -0.05f);
}

void nico_yamoriAllTexStart(void)
{
    void *th = isysGetThisSubThread();

    bootTexAlphaAnim(th, D_0017B5C0, 1.0f, 0.05f);
    bootTexAlphaAnim(th, D_0017B5D8, 1.0f, 0.05f);
    bootTexAlphaAnim(th, D_0017B5F0, 1.0f, 0.05f);
    bootTexAlphaAnim(th, D_0017B608, 1.0f, 0.05f);
}

static void func_000D3CA8(void)
{
}

static void func_000D3CB0(void *obj)
{
    CharaAIWork *ai = GetSCRCharaAIWorkPtr(obj);
    char work[0x60];
    s128 pos;
    s128 *p;
    s128 *aim;

    aim = getAimIKWork(obj);
    p = &pos;
    pos = *aim;

    if (CheckPositionInsideOfJudgeVolumeObject(work, obj, ai->volume, p)) {
        launch_missile_from_node(obj, p, SkelFocusDef_BOSS_OPT_ATTACK);
    } else {
        GetVolumeClippedTargetPos(p, obj, ai->volume, p);
        launch_missile_from_node(obj, p, SkelFocusDef_BOSS_OPT_ATTACK);
    }
}
