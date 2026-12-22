#include "gamecore/fast_leg_ctrl.h"

typedef union {
    struct { char pad[0x40]; Vec at; } hit;
    Vec v;
} Clip;

typedef struct { char pad0[0x190]; float x190; char pad194[0x238 - 0x194]; char x238[1]; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern int *DldSysUndefSymbol;
extern s128 fltMaxVector;
extern s128 ZeroVector;
extern float chkTime2Int;
extern float RO_00181480;
extern float RO_00181484;
extern float RO_00181488;
extern float RO_0018148C;
extern float RO_00181490;
extern const float RO_001814C0;
extern const float RO_001814C4;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel, *ScriptCtrlDef_SCRBack, *ScriptCtrlDef_SCRDash, *ScriptCtrlDef_SCRFastL, *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL, *ScriptCtrlDef_SCRGoR, *ScriptCtrlDef_SCRJump, *ScriptCtrlDef_SCRSlowDown;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop, *ScriptCtrlDef_SCRStopL, *ScriptCtrlDef_SCRStopR;
extern void setAttainRadPathWork(void *, float);
extern void analyzeMotionProperty(int obj, char *elem, float *len, float *speed, float *yaw, float scale, float from);
extern void _setStopCtrlModeBaseMoveWork(char *, char *);
extern int calcAttainPosForAttainRange(char *, int *, float *, float *, void *, int, int);
extern void calcAttainRangeData(void *, void *, int);
extern float iosGetATan2fExact(float, float);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern float adjustCurveAngleForCollision(void *actor, float angle, float threshold, float distance);
extern float calcTurnTime2(float, void *);
extern int analyzeMotionPropertyFromKey2(void *, int, float *, float *, int);
extern void estimateAttainPos2(void *, Vec *, float);
extern int chkAttainExecOffsetRadius(void *, Vec *, void *, void *, float);
extern void setLockPassageWork(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), void *);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int, int);
extern long nico_GetGeometryPointerAttr(void *);
extern Vec *GetGeometryPointerSurfacePlane(void *);
extern float calcDownSpeedRatio(float, float, float);
extern int GetMotionResourceFrames(void *);
extern float calcProgRotRatioForMove2(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern float calcNextMotRatio(void *, void *, float, float);
extern void SCRSetCharaRootTurnScaleRatio(void *, float);
extern void _initBaseMoveTmpWork(void *, FastLegTmp *, char *, char *);
extern void iosInverseMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern float getValueInterp(float, float, float, float);
extern void _initMovePathWork(FastLegTmp *, void *, float);
extern int _compPassagePos(FastLegTmp *);
extern void CalcFootVec(void *, void *, void *, void *);
extern float CalcDistancePointAndLine(void *, void *, void *);
extern int chkAttainExecLayout(char *, void *, void *, void *);
extern void _setAttainFlagBaseMoveWork(char *, int);
extern void forceSetWayFinish(char *);
extern char *GetCharacterClass(void);
extern void _resetBaseMoveWork(int a, char *p);
extern void iosRotMatrixY(float *, float);
extern int chkEstimatCollisionCore(void *, int, void *, float, float, float);
extern long *GetCollisionDBAttributeAdr(void *);

static void setupAttainRange(char *);
static void stepToPassagePoint(Vec *, Vec *, int, int, int, int, char *);
static void selectTurnStatus(char *, int, int);
static void setStopCommandStatus(FastLegTmp *, int, float);
static void setGoStatus(FastLegTmp *, int);
static void initFastLegCtrlWork(int, char *);
static void resetAttainTarget(char *);
static int isTurnMotion(FastLegTmp *);
static void predictTurnedPos(Vec *, FastLegTmp *);
static int canDash(char *, int);
static int chkRunCollision(char *, int, float, float);
static int isNotJumpWall(void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define H(o) ((unsigned int *)(s + (o)))
#define ABS __builtin_fabsf
#define DEG 0.017453293f

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldElemReread(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline float vlen(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline float vlenMem(void *s)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(s) : "$2", "memory");
    return r;
}

static inline float xzlen(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float xzlenMem(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

static inline float dist3(void *a, void *b)
{
    float r;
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
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float dot3(void *a, void *b)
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

static inline void normalize3(void *d, void *s)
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
                         : : "r"(d), "r"(s) : "memory");
}

static inline void normalize3InOut(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(v) : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void vadd(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void matVec(void *d, void *m, void *v)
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
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline void matMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void unitRow(float *out)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out));
}

static inline void unitRowMem(void *d)
{
    __asm__ __volatile__("sqc2 $vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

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

static inline void quatToMatrixPinned(float *out, float *quat)
{
    register float *o asm("$4") = out;
    register float *q asm("$2") = quat;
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

static inline void setStatus(char *w, ScriptCtrlDef *d)
{
    CharaCtrlSetScriptCtrlStatus(P(w, 8), d->status);
}

static inline float restTime(char *w)
{
    char *m = P(w, 0x1C);
    float t = F(m, 8);
    float n = GetMotionResourceFrames(P(m, 0) + 0x50);
    float d;

    m = P(w, 0x1C);
    d = I(P(m, 0), 0x5C);
    return (n - t) * F(m, 0x2C) / d;
}

/* Builds the fast-leg control work from its DLD definition. */
void createFastLegCtrlWork(int obj, char *w, unsigned int *def, void *path)
{
    char *s = dldBase(def);
    char *e0 = dldElem(H(0x8));
    char *e1 = dldElem(H(0xC));
    char *a, *b;
    float sp[4];

    setAttainRadPathWork(path, 0.087266460f);
    initFastLegCtrlWork(obj, w);
    F(w, 0x7C) = F(e0, 0x0);
    F(w, 0x80) = F(e1, 0xC);
    F(w, 0x84) = F(e0, 0x8);
    F(w, 0x74) = F(s, 0x0) * DEG;
    F(w, 0x78) = F(s, 0x4) * DEG;
    F(w, 0x88) = F(s, 0x10);
    F(w, 0x9C) = F(s, 0x28) * DEG;
    U(w, 0xA0) = (unsigned int)dldElem(H(0x2C));
    U(w, 0xA4) = (unsigned int)dldElem(H(0x30));
    U(w, 0xAC) = (unsigned int)dldElem(H(0x34));
    U(w, 0xB0) = (unsigned int)dldElem(H(0x38));
    U(w, 0xB4) = (unsigned int)dldElem(H(0x3C));
    U(w, 0xB8) = (unsigned int)dldElem(H(0x40));
    U(w, 0xBC) = (unsigned int)dldElem(H(0x64));
    F(w, 0xC0) = F(s, 0x68);
    if (U(w, 0xAC) != 0)
        analyzeMotionProperty(obj, (char *)U(w, 0xAC), 0, 0, (float *)(w + 0xA8), 1.0f, 0.0f);
    else
        *(int *)(w + 0xA8) = 0;
    _setStopCtrlModeBaseMoveWork(w, dldElem(H(0x14)));
    U(w, 0x8C) = (unsigned int)dldElem(H(0x18));
    U(w, 0x90) = (unsigned int)dldElem(H(0x1C));
    U(w, 0x94) = (unsigned int)dldElem(H(0x24));
    U(w, 0x98) = (unsigned int)dldElem(H(0x20));
    if (dldElem(H(0x44)) != 0) {
        analyzeMotionProperty(obj, dldElem(H(0x44)), &sp[0], &sp[1], 0, 1.0f, 0.0f);
        F(w, 0xC4) = sp[0] / sp[1];
    }
    if (dldElem(H(0x48)) != 0) {
        analyzeMotionProperty(obj, dldElem(H(0x48)), &sp[2], &sp[3], 0, 1.0f, 0.0f);
        F(w, 0xC8) = sp[2] / sp[3];
    }
    F(w, 0xCC) = F(s, 0x4C);
    F(w, 0xD0) = F(s, 0x50) * DEG;
    F(w, 0xD4) = F(s, 0x54);
    F(w, 0xD8) = F(s, 0x58) * DEG;
    a = dldElem(H(0x5C));
    b = dldElem(H(0x60));
    if (a != 0)
        analyzeMotionProperty(obj, a, (float *)(w + 0xDC), 0, 0, 1.0f, 0.0f);
    else
        *(int *)(w + 0xDC) = 0;
    if (b != 0)
        analyzeMotionProperty(obj, b, (float *)(w + 0xE0), 0, 0, 1.0f, 0.0f);
    else
        *(int *)(w + 0xE0) = 0;
}

/* Nothing to free. */
void deleteFastLegCtrlWork(void)
{

}

/* Per-frame control: reversed-walk frame, wall clipping and the attainment check. */
void updateFastLegCtrlWork(void *th, char *ctrl, char *lay)
{
    FastLegTmp w;
    union {
        float m[4][4];
        struct { Vec a, b, c; } v;
        Blk save;
    } u __attribute__((aligned(16)));
#define a u.v.a
#define b u.v.b
#define c u.v.c
    FastLegTmp *p = &w;
    FastLegTmp *q = &w;
    int arrived = 0;
    int key;

    _initBaseMoveTmpWork(th, p, ctrl, lay);
    {
        float *m = w.mat[0];
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        unitRow(m);
    }
    matInverse(q->mat[0], q->mat[0]);
    iosInverseMatrix(q->inv, q->mat);
    p->ctrl = (FastLegCtrl *)ctrl;
    setupAttainRange((char *)p);
    if (p->x148 != 0) {
        float len = xzlen(&p->x100, &p->x110);
        float lim = F(lay, 0x3F4) + F(lay, 0x3E8);
        if (p->target == 0 || p->x10 != 0 || !(__builtin_fabsf(p->x130) <= 1.5707963f) || !(len < lim)) {
            iosUnitMatrix(u.m);
            u.m[2][2] = -1.0f;
            matMul(p->mat, u.m, p->mat);
            iosInverseMatrix(p->inv, p->mat);
            setupAttainRange((char *)p);
            p->x144 = 1;
        }
    }
    F(p->chr, 0x5E4) = 1.0f;
    SCRCharaTurnDirectInput(th, 0.0f);
    if (isTurnMotion(p) != 0) {
        float s = F(ctrl, 0x110);
        s = (0.0f <= s && s <= 1.0f) ? s : 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, s);
    } else {
        F(ctrl, 0x110) = 1.0f;
        SCRSetCharaRootTurnScaleRatio(th, 1.0f);
    }
    F(ctrl, 0x114) = getValueInterp(F(ctrl, 0x114), p->x140, 0.15f, gcGlobalVar.x190);
    _initMovePathWork(p, &p->xC0, F(ctrl, 0x88));
    key = I(ctrl, 0xF0);
    if (key != 0 && key != *p->x1C) {
        if (I(ctrl, 0xB4) == key || I(ctrl, 0xB8) == key)
            arrived = 1;
        I(ctrl, 0xF0) = 0;
    }
    if (_compPassagePos(p) != 0) {
        Q(ctrl, 0x10) = Q(p->target, 0);
        resetAttainTarget(ctrl);
    }
    if (F(ctrl, 0x70) == RO_00181480)
        F(ctrl, 0x70) = p->x130;
    if (I(ctrl, 4) == 0) {
        Q(ctrl, 0x10) = fltMaxVector;
        resetAttainTarget(ctrl);
        return;
    }
    if (p->target == 0)
        return;
    if (p->x10 != 0) {
        struct { char hit[0x40]; Vec at; } col __attribute__((aligned(16)));
        int flag;
        int ok;
        Vec *dir;
        Vec *cp;
        float xl, dt;
        int end;

        if (!(0.0f < p->xA4)) {
            selectTurnStatus((char *)p, 0, 0);
            return;
        }
        flag = 0;
        predictTurnedPos(&a, p);
        ok = 1;
        matVec(&b, p->inv, &a);
        if (ClipCollisionDirectCallBackDoubleSide(&col, P(p->obj, 0x134), &b, gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
            float len;

            matVec(&a, p->mat, &col.at);
            cp = &c;
            CalcFootVec(cp, &a, &p->x100, dir = &p->xD0);
            len = vlen(cp);
            if (F(p->chr, 0x3E4) <= len) {
                normalize3InOut(cp);
                scale3(cp, cp, len - F(p->chr, 0x3E4));
                vadd(&a, &a, cp);
                a.v.w = 1.0f;
            } else {
                ok = 0;
                a.q = p->x100.q;
            }
            matVec(&b, p->inv, &a);
        } else {
            cp = &c;
            dir = &p->xD0;
        }
        if (I(p->chr, 0x750) == I(ctrl, 0x94))
            ok = 0;
        if (ok) {
            if (I(ctrl, 0xF4) == 0) {
                float dist = CalcDistancePointAndLine(&a, &p->x100, dir);
                if (dist <= p->xC0) {
                    if (F(ctrl, 0xE8) < F(ctrl, 0x114)) {
                        F(ctrl, 0xE8) = F(ctrl, 0x114);
                        Q(ctrl, 0x100) = b.q;
                    } else {
                        b.q = Q(ctrl, 0x100);
                        matVec(&a, p->mat, &b);
                    }
                    if (F(ctrl, 0xE4) < p->xAC)
                        F(ctrl, 0xE4) = p->xAC;
                    I(ctrl, 0xEC) = 0;
                } else {
                    float f5 = F(ctrl, 0xE8);
                    if (f5 == RO_00181484) {
                        CalcFootVec(cp, &a, &p->x100, dir);
                        scale3(cp, cp, (dist - p->xC0) / dist);
                        vadd(&a, &a, cp);
                        a.v.w = 1.0f;
                        matVec(&b, p->inv, &a);
                        flag = 1;
                        Q(ctrl, 0x100) = b.q;
                    } else {
                        b.q = Q(ctrl, 0x100);
                        matVec(&a, p->mat, &b);
                        if (f5 < F(ctrl, 0x114)) {
                            float f4 = F(ctrl, 0x114);
                            float f1 = F(ctrl, 0xEC);
                            float lim = f4 * f1 + (f5 - f4) / f1 * 0.5f * f1 * f1;
                            if (dist3(&b, P(p->obj, 0x134)) < lim * 1.05f) {
                                if (F(ctrl, 0xE4) < p->xAC * 1.05f || f5 * 1.25f < f4)
                                    flag = 1;
                            }
                        }
                    }
                }
            } else {
                b.q = Q(ctrl, 0x100);
                matVec(&a, p->mat, &b);
            }
        }
        vsub(cp, &a, &p->x110);
        c.v.y = 0.0f;
        xl = vlen(cp);
        scale3(cp, cp, 1.0f / xl);
        dt = dot3(cp, dir);
        end = I(ctrl, 0xF4);
        if (end != 0 || xl < F(lay, 0x3CC) || dt <= 0.0f || xl < F(ctrl, 0x114) * 0.16666666f || !ok) {
            if (ok) {
                I(ctrl, 0xF4) = 1;
                end = 1;
            }
            if (p->xC8 == 0)
                stepToPassagePoint(&p->x100, &p->xE0, flag, end, 0, 0, (char *)p);
            else
                stepToPassagePoint(&p->x100, &p->xF0, flag, end, 0, 0, (char *)p);
        } else {
            stepToPassagePoint(&a, dir, flag, 0, 0, 0, (char *)p);
        }
    } else if (arrived == 0) {
        int r = chkAttainExecLayout(lay, p->target, p->obj, p->chr);
        if (I(lay, 0xE0) == 0)
            setLockPassageWork(lay, 1);
        else if (I(ctrl, 0xB4) != I(ctrl, 0xF0) && I(ctrl, 0xB8) != I(ctrl, 0xF0))
            setLockPassageWork(lay, 0);
        if (I(p->chr, 0x750) == I(ctrl, 0x20) && isTurnMotion(p) == 0 && r == 1
            && (I(lay, 0xA8) == 0 || I(lay, 0xE0) != 0 || __builtin_fabsf(p->x170) < 0.08726646f)) {
            setLockPassageWork(lay, 0);
            _setAttainFlagBaseMoveWork(ctrl, 1);
        } else {
            if (p->x1A0 != 0) {
                Blk *bp = (Blk *)(lay + 0x3E0);
                u.save = *bp;
                *bp = p->x180;
                r = chkAttainExecLayout(lay, &p->x120, p->obj, p->chr);
                *bp = u.save;
            }
            if (!(0.0f < p->xA4)) {
                Q(ctrl, 0x60) = p->x120.q;
                F(ctrl, 0x70) = p->x130;
                selectTurnStatus((char *)p, 1, r);
            } else if (p->x14C != 0) {
                stepToPassagePoint(&p->x100, &p->x160, 0, 0, 1, r, (char *)p);
            } else {
                stepToPassagePoint(&p->x100, &p->xD0, 0, 0, 1, r, (char *)p);
            }
        }
    } else {
        setLockPassageWork(lay, 0);
        forceSetWayFinish(lay);
    }
}
#undef a
#undef b
#undef c

/* Fills the attain target, its angles in the root frame and the judge-volume flag. */
static void setupAttainRange(char *w)
{
    FVec4 d0, d1, d2, d3, p, q;
    char buf[0x60];
    int idx;
    char *own;
    float a;

    *(int *)(w + 0x144) = 0;
    *(int *)(w + 0x148) = 0;
    *(int *)(w + 0x14C) = 0;
    own = *(char **)(w + 0xCC);
    unitRowMem(w + 0x150);
    *(int *)(w + 0x1A0) = 0;
    *(Blk *)(w + 0x180) = *(Blk *)(*(char **)(w + 4) + 0x3E0);
    matVec(d3, w + 0x20, *(char **)(w + 0x18) + 0x30);
    d3[1] = 0.0f;
    *(float *)(w + 0x140) = vlenMem(d3);
    if (*(void **)(w + 0xC) == 0)
        return;
    if (*(void **)(w + 0x10) != 0) {
        (*(Vec *)(w + 0x120)).q = (*(Vec **)(w + 0xC))->q;
        vsub(d0, w + 0x120, *(char **)(w + 4) + 0x30);
        vsub(d1, *(void **)(w + 0x10), *(void **)(w + 0xC));
    } else {
        if (calcAttainPosForAttainRange(w, &idx, p, q, *(void **)(w + 0xC), 0, 0)) {
            *(int *)(w + 0x14C) = 1;
            *(int *)(w + 0x1A0) = 1;
            *(Blk *)(w + 0x180) = *(Blk *)(*(char **)(w + 4) + 0x3E0);
            (*(Vec *)(w + 0x150)).q = (*(Vec *)q).q;
            (*(Vec *)(w + 0x120)).q = (*(Vec *)p).q;
            calcAttainRangeData(w + 0x180, *(char **)(w + 4) + 0x3E0, idx);
        } else {
            (*(Vec *)(w + 0x120)).q = (*(Vec **)(w + 0xC))->q;
            (*(Vec *)(w + 0x150)).q = (*(Vec *)(*(char **)(w + 4) + 0xB0)).q;
            *(int *)(w + 0x14C) = *(int *)(*(char **)(w + 4) + 0xA8);
        }
        vsub(d0, w + 0x120, *(void **)(*(char **)(w + 0x18) + 0x134));
        (*(Vec *)d1).q = (*(Vec *)d0).q;
    }
    d0[3] = 1.0f;
    d1[3] = 1.0f;
    normalize3(d0, d0);
    normalize3(d1, d1);
    vadd(d2, d0, d1);
    d2[3] = 1.0f;
    normalize3(d2, d2);
    matVec(w + 0xE0, w + 0x20, d2);
    matVec(w + 0xD0, w + 0x20, d0);
    matVec(w + 0xF0, w + 0x20, d1);
    matVec(w + 0x100, w + 0x20, w + 0x120);
    matVec(w + 0x110, w + 0x20, *(void **)(*(char **)(w + 0x18) + 0x134));
    *(float *)(w + 0xE4) = 0.0f;
    *(float *)(w + 0xD4) = 0.0f;
    *(float *)(w + 0xF4) = 0.0f;
    normalize3(w + 0xE0, w + 0xE0);
    normalize3(w + 0xD0, w + 0xD0);
    normalize3(w + 0xF0, w + 0xF0);
    a = iosGetATan2fExact(*(float *)(w + 0xE0), *(float *)(w + 0xE8));
    *(float *)(w + 0x130) = iosGetATan2fExact(*(float *)(w + 0xD0), *(float *)(w + 0xD8));
    *(float *)(w + 0x134) = iosGetATan2fExact(*(float *)(w + 0xF0), *(float *)(w + 0xF8));
    *(float *)(w + 0x138) = a - *(float *)(w + 0x130);
    *(float *)(w + 0x13C) = xzlenMem(w + 0x110, w + 0x100);
    matVec(w + 0x160, w + 0x20, w + 0x150);
    *(float *)(w + 0x164) = 0.0f;
    normalize3(w + 0x160, w + 0x160);
    *(float *)(w + 0x170) = iosGetATan2fExact(*(float *)(w + 0x160), *(float *)(w + 0x168));
    if (*(int *)(own + 0x38) != 0
        || (*(void **)(own + 0x24) != 0 && dldElemReread(*(unsigned int **)(own + 0x24)) != 0
            && CheckPositionInsideOfJudgeVolumeObject(buf, *(void **)(w + 8), *(void **)(own + 0x24), w + 0x120))) {
        *(int *)(w + 0x148) = 1;
    }
}

/* One control step towards a passage point: shortcut past walls, turn, stop, jump, slow down. */
static void stepToPassagePoint(Vec *pos, Vec *dir, int flag, int end, int stop, int r, char *w)
{
    Vec local;
    Vec dv;
    Vec d;
    Vec foot;
    Vec e;
    Vec p;
    Vec pd;
    Vec pl;
    Clip hit __attribute__((aligned(16)));
    Clip hit2 __attribute__((aligned(16)));
    Vec t;
    float r0;
    float r1;
    float r2;
    char *lay = P(w, 4);
    char *c = P(w, 0xCC);
    float ang0 = iosGetATan2fExact(dir->v.x, dir->v.z);
    int run = 0;
    int fast = 0;
    int done = 0;
    int avoid = 1;
    int jump;
    float k1, k2, dist0, time0, q, dist, ang, time, turn;

    if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0 && stop != 0 && I(lay, 0xE0) == 0)
        avoid = I(w, 0x14C) == 0;
    vsub(&d, pos, w + 0x110);
    d.v.y = 0.0f;
    dist0 = vlen(&d);
    time0 = dist0 / F(c, 0x114);
    normalize3InOut(&d);
    k1 = dot3(&d, dir);
    vadd(&e, &d, dir);
    normalize3InOut(&e);
    q = dist0 * k1 / dot3(&e, dir);
    scale3(&foot, &e, -q);
    local.q = pos->q;
    q = ABS(q);
    if (avoid) {
        float s;
        for (s = 0.2f; s <= 0.8f; s += 0.1f) {
            float len = q * s;
            float tm = len / F(c, 0x114);
            if (tm < 1.0f || time0 - tm < 1.0f || dist0 - len < 1.0f)
                continue;
            scale3(&p, &foot, s);
            vadd(&p, &p, pos);
            matVec(&pl, w + 0x60, &p);
            if (ClipCollisionDirectCallBack(&hit, P(P(w, 0x18), 0x134), &pl, gcGlobalVar.x238, 0, 0, 0, isNotJumpWall, 0))
                continue;
            vsub(&pd, &p, w + 0x110);
            pd.v.y = 0.0f;
            normalize3InOut(&pd);
            if (calcTurnTime2(iosGetATan2fExact(pd.v.x, pd.v.z) - ang0, w) < tm) {
                local.q = p.q;
                local.v.w = 1.0f;
                break;
            }
        }
    }
    vsub(&dv, &local, w + 0x110);
    dv.v.y = 0.0f;
    dist = vlen(&dv);
    normalize3InOut(&dv);
    ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    if (I(c, 0x48) != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    matVec(c + 0x60, w + 0x60, &local);
    time = dist / F(c, 0x114);
    F(c, 0x70) = ang;
    if (calcTurnTime2(ang, w) <= time) {
        if (F(c, 0x74) == F(w, 0xA4)) {
            if (!(ABS(ang) <= F(c, 0x78) * 0.5f) || !(ABS(ang) <= time * F(c, 0x78)))
                fast = 1;
        } else if (F(w, 0xA4) <= ABS(ang)) {
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) || I(c, 0x44) != 0)
                fast = 1;
        }
        if (ABS(ang) <= F(w, 0xA4) * 0.5f * time)
            run = 1;
    } else if (!(time < chkTime2Int * 10.0f) || !(ABS(ang) <= F(w, 0xA4) * time)) {
        if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) || (I(c, 0x44) != 0 && 1.0471975f <= ABS(ang)))
            fast = 1;
    }
    if (fast && F(c, 0x80) != F(P(w, 0x14), 0x5C4) && canDash(w, stop) != 0 && I(c, 0x44) == 0) {
        fast = 0;
        run = 0;
    }
    if (F(c, 0x50) < F(w, 0xAC))
        run = 0;
    if (stop != 0) {
        if (I(lay, 0xE0) == 0) {
            int key, m, a;
            r0 = 0.0f;
            r1 = 0.0f;
            key = ScriptCtrlDef_SCRStop->status;
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0 && I(w, 0x14C) != 0) {
                if (F(c, 0x4C) < ang0)
                    key = ScriptCtrlDef_SCRStopR->status;
                else if (ang0 < -F(c, 0x4C))
                    key = ScriptCtrlDef_SCRStopL->status;
            }
            m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
            if (m != 0) {
                estimateAttainPos2(w, &hit.v, r1);
                a = chkAttainExecOffsetRadius(lay, &hit.v, P(w, 0x18), P(w, 0x14), r0 * 0.75f);
                if (a == 1 || a == 5)
                    done = 1;
                if (done) {
                    I(c, 0xF0) = m;
                    if (ScriptCtrlDef_SCRStop->status != key) {
                        F(c, 0x110) = RO_00181488;
                        setLockPassageWork(lay, 1);
                    }
                    CharaCtrlSetScriptCtrlStatus(P(w, 8), key);
                } else if (I(c, 0xF0) == m) {
                    done = 1;
                }
            } else if (I(P(w, 0x1C), 0) == m) {
                done = 1;
            }
        } else if (I(lay, 0xE0) == 1) {
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0) {
                if (F(c, 0x4C) < ang)
                    setStatus(w, ScriptCtrlDef_SCRStopR);
                else if (ang < -F(c, 0x4C))
                    setStatus(w, ScriptCtrlDef_SCRStopL);
            }
        }
    }
    jump = 0;
    if (F(c, 0xC0) == 0.0f) {
        if (ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), w + 0x120, gcGlobalVar.x238)) {
            jump = 1;
            if ((nico_GetGeometryPointerAttr(&hit) & 0x7C000000) != 0x34000000)
                jump = 0;
        }
        if (!jump && stop != 0 && ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), P(w, 0xC), gcGlobalVar.x238)
            && (nico_GetGeometryPointerAttr(&hit) & 0x7C000000) == 0x34000000)
            jump = 1;
    } else if (ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), P(w, 0xC), gcGlobalVar.x238)) {
        long at = nico_GetGeometryPointerAttr(&hit) & 0x7C000000;
        if (at == 0x34000000 && xzlen(&hit.hit.at, P(P(w, 0x18), 0x134)) <= F(c, 0xC0)) {
            vsub(&t, P(w, 0xC), &hit.hit.at);
            t.v.y = 0.0f;
            normalize3InOut(&t);
            scale3(&t, &t, 0.05f);
            vadd3(&t, &t, &hit.hit.at);
            t.v.w = 1.0f;
            if (ClipCollisionDirectCallBackDoubleSide(&hit2, &t, P(w, 0xC), gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
                jump = 1;
                if ((nico_GetGeometryPointerAttr(&hit2) & 0x7C000000) != at)
                    jump = 0;
            }
        }
    }
    if (jump) {
        *(s128 *)(c + 0x120) = GetGeometryPointerSurfacePlane(&hit)->q;
        F(c, 0x124) = 0.0f;
        normalize3InOut(c + 0x120);
        scale3(c + 0x120, c + 0x120, -1.0f);
        matVec(&hit2.v, w + 0x20, c + 0x120);
        if (!(ABS(iosGetATan2fExact(hit2.v.v.x, hit2.v.v.z)) < 1.3962634f))
            setStatus(w, ScriptCtrlDef_SCRStop);
        else
            setStatus(w, ScriptCtrlDef_SCRJump);
    } else {
        r2 = 0.0f;
        if (analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->status, &r2, 0, 0) != 0) {
            switch (chkRunCollision(w, stop, r2 * 1.3f, F(c, 0xD0))) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (chkRunCollision(w, stop, r2 * 0.5f, F(c, 0xD0)) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (chkRunCollision(w, stop, F(c, 0xD4) * F(c, 0x114), F(c, 0xD8)) != 0) {
            run = 0;
        }
    }
    if (!done) {
        turn = calcTurnTime2(ang, w);
        if (I(w, 0x148) == 0 && I(P(w, 0x14), 0x750) == I(c, 0x94)) {
            setGoStatus((FastLegTmp *)w, stop);
        } else if (flag != 0 || run == 0) {
            char *chr = P(w, 0x14);
            float ratio = 1.0f;
            float acc = (F(chr, 0x5C8) - F(chr, 0x5C4)) / F(chr, 0x5D0);
            if (F(c, 0x80) == F(chr, 0x5C4) && F(chr, 0x5DC) < F(w, 0xAC)
                && F(w, 0xAC) - F(chr, 0x5DC) <= -(acc * F(w, 0xA0)) && canDash(w, stop) != 0) {
                ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5DC), acc, F(w, 0xA0));
            } else if (F(c, 0x7C) < F(P(w, 0x1C), 0x1C) + acc * F(w, 0xA0)) {
                if (F(c, 0x7C) != F(P(w, 0x14), 0x5C8)) {
                    float dif = F(P(w, 0x14), 0x5DC) - F(P(w, 0x1C), 0x1C);
                    float qq = dif / acc;
                    if (dif < 0.0f && qq + 0.25f < turn) {
                        ratio = dif / restTime(w) / acc;
                        if (ratio < 1.0f)
                            ratio = 1.0f;
                    }
                } else if (F(P(w, 0x14), 0x5C8) < F(w, 0xAC) && F(w, 0xAC) - F(P(w, 0x14), 0x5C8) <= -(acc * F(w, 0xA0))) {
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5C8), acc, F(w, 0xA0));
                } else {
                    ratio = 0.0f;
                }
            }
            if (0.0f < ratio) {
                F(P(w, 0x14), 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (end == 0 && F(c, 0x50) >= F(w, 0xAC)) {
            if (F(c, 0x80) != F(P(w, 0x14), 0x5C4)) {
                float acc = (F(P(w, 0x14), 0x5C4) - F(P(w, 0x14), 0x5C8)) / F(P(w, 0x14), 0x5CC);
                float dif = F(P(w, 0x14), 0x5D8) - F(P(w, 0x1C), 0x1C);
                float qq = dif / acc;
                if (0.0f < dif && qq + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        F(P(w, 0x14), 0x5E4) = ratio;
                }
            }
            setGoStatus((FastLegTmp *)w, stop);
            {
                float cur = F(c, 0xEC);
                if (cur != RO_0018148C)
                    F(c, 0xEC) = cur + F(P(w, 0x14), 0x5D0) * gcGlobalVar.x190;
            }
        }
    } else {
        fast = 0;
    }
    {
        float a = ang;
        float rot;
        if (I(lay, 0xE0) == 0 && r == 1 && I(w, 0x14C) != 0)
            a = ang0;
        if (I(c, 0xBC) == I(P(w, 0x1C), 0)) {
            matVec(&hit.v, w + 0x20, c + 0x120);
            a = iosGetATan2fExact(hit.v.v.x, hit.v.v.z);
        }
        rot = calcProgRotRatioForMove2(w, a);
        if (rot != 0.0f) {
            if (I(P(w, 0x14), 0x750) == I(c, 0x94) && I(w, 0x144) != 0)
                rot = -rot;
            if (0.052359875f < a) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(P(w, 8), rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
            } else if (a < -0.052359875f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(P(w, 8), -rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}

static inline int isTurnMotInline(char *w)
{
    char *q = *(char **)(w + 0xCC);
    int m = **(int **)(w + 0x1C);
    if (*(int *)(q + 0xA0) == m || *(int *)(q + 0xA4) == m || *(int *)(q + 0xAC) == m || *(int *)(q + 0xB0) == m
        || *(int *)(q + 0xB4) == m || *(int *)(q + 0xB8) == m)
        return 1;
    return 0;
}
/* Picks a turn status while standing, or updates the ratio of the current turn. */
static void selectTurnStatus(char *w, int flag, int mode)
{
    FVec4 d;
    FVec4 d2;
    char *p;
    char *lay;
    int *cp;
    int ok;
    int in;
    int r;
    register float len asm("$f23");
    register float ratio asm("$f24");
    register float sel asm("$f0");
    float ang, dang, lim;

    p = *(char **)(w + 0xCC);
    lay = *(char **)(w + 4);
    vsub(d, p + 0x60, *(void **)(*(char **)(w + 0x18) + 0x134));
    d[3] = 1.0f;
    matVec(d, w + 0x20, d);
    d[1] = 0.0f;
    len = vlen(d);
    normalize3InOut(d);
    if (flag != 0 && *(int *)(w + 0x14C) != 0 && mode == 1)
        ang = *(float *)(w + 0x170);
    else
        ang = iosGetATan2fExact(d[0], d[2]);
    if (*(int *)(p + 0x48) != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    dang = (ang - *(float *)(p + 0x70)) / *(float *)((char *)&gcGlobalVar + 0x190);
    dang *= *(float *)(w + 0xA0);

    if (*(float *)(p + 0x84) > *(float *)(p + 0x50))
        sel = *(float *)(p + 0xC8);
    else
        sel = *(float *)(p + 0xC4);
    ratio = len / (sel / *(float *)(w + 0xB0));

    __asm__("" ::: "memory");
    *(float *)(p + 0x70) = ang;
    in = isTurnMotInline(w);
    cp = *(int **)(w + 0x1C);
    if (in == 0) {
        lim = 0.0523598716f;
        if (*(int *)(w + 0x148) != 0 && *(int *)(w + 0x144) != 0) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRBack->status);
            return;
        }
        if (flag == 0)
            lim = *(float *)(p + 0x78) * 0.5f;
        if (canDash(w, flag))
            sel = *(float *)(p + 0xE0);
        else
            sel = *(float *)(p + 0xDC);
        r = chkRunCollision(w, flag, sel * 1.3f, *(float *)(p + 0xD0));
        ok = r == 0;
        if (__builtin_fabsf(ang) / *(float *)(p + 0x78) < ratio && (flag == 0 || *(float *)(lay + 0x3F4) < len)
            && *(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && ok) {
            setGoStatus((FastLegTmp *)w, flag);
            return;
        }
        if (*(int *)(p + 0x3C) == 0) {
            if (*(float *)(p + 0x9C) < ang) {
                *(float *)(p + 0x110) = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastR->status);
                return;
            }
            if (ang < -*(float *)(p + 0x9C)) {
                *(float *)(p + 0x110) = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastL->status);
                return;
            }
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && lim < ang && ang < *(float *)(p + 0xA8)) {
            *(float *)(p + 0x110) = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStopR->status);
            return;
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && ang < -lim && -*(float *)(p + 0xA8) < ang) {
            *(float *)(p + 0x110) = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStopL->status);
            return;
        }
        if (lim < ang && -lim <= ang + dang) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoR->status);
            return;
        }
        if (ang < -lim && ang + dang <= lim) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoL->status);
            return;
        }
        if (flag != 0) {
            if (*(int *)(lay + 0xE0) == 0 && mode == 1) {
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStop->status);
                return;
            }
            setStopCommandStatus((FastLegTmp *)w, mode, ang);
            return;
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20)
            || *(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x98))
            setGoStatus((FastLegTmp *)w, 0);
    } else {
        if (*(float *)(p + 0x110) == RO_00181490) {
            if (*(int *)(p + 0xF0) == *cp) {
                register char *v asm("$2") = lay + 0xB0;
                register void *dst asm("$3") = d2;

                /* Set up both vectors before recomputing the matrix address. */
                __asm__("" : "+r"(w) : "r"(v), "r"(dst));
                matVec(dst, w + 0x20, v);
                d2[1] = 0.0f;
                normalize3InOut(d2);
                ang = iosGetATan2fExact(d2[0], d2[2]);
            }
            *(float *)(p + 0x110) = calcNextMotRatio(*(void **)(w + 8), *(void **)(w + 0x1C), ang, *(float *)(w + 0xB4));
        }
        SCRSetCharaRootTurnScaleRatio(*(void **)(w + 8), *(float *)(p + 0x110));
    }
}

/* Sets the script status for a stop command from chkAttainExecLayout. */
static void setStopCommandStatus(FastLegTmp *c, int command, float angle)
{
    switch (command) {
    case 3:
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRStop->status);
        return;
    case 0:
        if (!(1.5707962f < __builtin_fabsf(angle))) {
            setGoStatus(c, 1);
            return;
        }
        if (!(0 <= angle)) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoL->status);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoR->status);
        return;
    case 2:
        setGoStatus(c, 1);
        return;
    case 5:
        if (0 <= angle) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoR->status);
            return;
        }
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRGoL->status);
        break;
    case 1:
    case 4:
        break;
    }
}

static inline int canDashInline(FastLegTmp *c, int check)
{
    FastLegCtrl *p = c->ctrl;
    int r;

    if (p->x34 == 0) {
        r = 0;
    } else if (c->xC4 != 0 && p->x78 * 0.5f < ABS(c->x130)) {
        r = 0;
    } else if (c->xC8 != 0 && c->x13C / p->xC4 < 1.0f && p->x78 * 0.5f < ABS(c->x134)) {
        r = 0;
    } else {
        r = 1;
        if (check != 0 && p->x30 != 0 && !(c->x13C / p->xC4 > ABS(c->x130) / p->x78))
            r = 0;
    }
    return r;
}
/* Accelerate, dash if allowed, or back. */
static void setGoStatus(FastLegTmp *c, int check)
{
    FastLegCtrl *p = c->ctrl;

    if (c->x148 == 0) {
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRAccel->status);
        if (canDashInline(c, check)) {
            CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRDash->status);
        } else if (p->x50 < c->xAC) {
            *(int *)(c->chr + 0x5E4) = 0;
        }
    } else {
        CharaCtrlSetScriptCtrlStatus(c->x8, ScriptCtrlDef_SCRBack->status);
    }
}

/* all-ones compared as a float: no motion ratio yet */
static const int RO_001814B8 = -1;
#define RO_F (*(float *)&RO_001814B8)

/* Stops towards target, turning left or right when it is more than thr radians off. */
int sendStopKeyFastLegCtrlWork(int obj, char *w0, char *target, float thr)
{
    register char *w asm("$18") = w0;
    FVec4 v;
    FVec4 m[4];
    char *cc;
    float ang;
    char *cr;

    cc = GetCharacterClass();
    cr = cc + 0x1C0;
    if (*(int *)(w + 4) != 0)
        return 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(v), "r"(target), "r"(*(char **)(cc + 0x134)) : "memory");
    normalize3(v, v);
    v[3] = 1.0f;
    quatToMatrixPinned(m[0], (float *)(cc + 0x470));
    { register float *p3 asm("$3") = m[3]; __asm__ __volatile__("sqc2 vf0, 0x0(%0)
" : : "r"(p3)); }
    { register float *mm asm("$2") = m[0]; __asm__("" : "+r"(mm)); matInverse(mm, mm); matVec(v, mm, v); }
    ang = iosGetATan2fExact(v[0], v[2]);
    if (*(int *)(cc + 0x750) == *(int *)(w + 0x20)) {
        if (*(float *)(w + 0x110) == RO_F)
            *(float *)(w + 0x110) = calcNextMotRatio((void *)obj, cr, ang, *(float *)(cc + 0x574));
        return 1;
    }
    CharaCtrlSetScriptCtrlStatus((void *)obj, ScriptCtrlDef_SCRStop->status);
    {
        register int a asm("$4");
        register ScriptCtrlDef *s __asm__("$2");

        if (thr < ang) {
            a = obj;
            s = ScriptCtrlDef_SCRStopR;
        } else if (ang < -thr) {
            a = obj;
            s = ScriptCtrlDef_SCRStopL;
        } else
            return 0;
        CharaCtrlSetScriptCtrlStatus((void *)a, s->status);
    }
    *(float *)(w + 0x110) = RO_F;
    __asm__ __volatile__("");
    return 0;
}

void setDashFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x34)) = arg1;
}

void setFinalAttainWalkFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x30)) = arg1;
}

void setAllowMaxSpeedFastLegCtrlWork(void *arg0, float fparg0)
{
    if ((*(float *)((char *)(arg0) + 0x7C)) < fparg0) {
        (*(float *)((char *)(arg0) + 0x50)) = fparg0;
    }
}

void setBackFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x38)) = arg1;
}

void setNotFastTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C)) = arg1;
}

void setRunStopTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x40)) = arg1;
}

void setWalkStopTurnFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x44)) = arg1;
}

void setCurveCollisionFastLegCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x48)) = arg1;
}

float getChkColWidth(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0xCC));
}

/* Takes degrees. */
void setRunStopTurnAngleFastLegCtrlWork(char *p, float f)
{
    *(float *)(p + 0x4C) = f * 0.0174532925f;
}

/* all-ones, stored as the float "unset" value; an int so .rodata keeps 4-byte alignment */
static const int RO_001814BC = 0x7FFFFFFF;

/* Resets the work to its defaults. */
static void initFastLegCtrlWork(int a, char *p)
{
    _resetBaseMoveWork(a, p);
    *(float *)(p + 0x50) = *(const float *)&RO_001814BC;
    *(int *)(p + 0x114) = 0;
    *(int *)(p + 0x34) = 0;
    *(int *)(p + 0x30) = 1;
    *(int *)(p + 0x38) = 0;
    *(int *)(p + 0x3C) = 0;
    *(int *)(p + 0x40) = 0;
    *(int *)(p + 0x44) = 1;
    *(int *)(p + 0xF0) = 0;
    *(int *)(p + 0x48) = 1;
    *(float *)(p + 0x4C) = 3.14159251f;
    *(float *)(p + 0x110) = 1.0f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(p + 0x120) : "memory");
    resetAttainTarget(p);
}

/* Restarts the attain state from the current target. */
static void resetAttainTarget(char *p)
{
    *(s128 *)(p + 0x60) = *(s128 *)(p + 0x10);
    *(float *)(p + 0x70) = RO_001814C0;
    *(int *)(p + 0xE4) = 0;
    *(float *)(p + 0xE8) = RO_001814C4;
    *(float *)(p + 0xEC) = RO_001814C0;
    *(int *)(p + 0xF4) = 0;
    *(s128 *)(p + 0x100) = fltMaxVector;
}

/* Whether the current motion is one of the six turn motions. */
static int isTurnMotion(FastLegTmp *o)
{
    FastLegCtrl *s = o->ctrl;

    if (s->xA0 == *o->x1C || s->xA4 == *o->x1C || s->xAC == *o->x1C || s->xB0 == *o->x1C
        || s->xB4 == *o->x1C || s->xB8 == *o->x1C)
        return 1;
    return 0;
}

/* Where the current step ends up if the turn continues. */
static void predictTurnedPos(Vec *out, FastLegTmp *p)
{
    Vec m[4];
    Vec step;
    float t = 0.0f;
    float vel = p->x138;
    FastLegCtrl *s = p->ctrl;
    float n = __builtin_fabsf(vel) / s->x74;
    float dt = chkTime2Int;

    if (0.0f <= vel)
        iosRotMatrixY(m[0].f, -s->x74 * dt);
    else
        iosRotMatrixY(m[0].f, s->x74 * dt);
    out->q = ZeroVector;
    step.q = p->xE0.q;
    scale3(step.f, step.f, s->x114);
    step.f[0] = -step.f[0];
    step.f[2] = -step.f[2];
    step.f[3] = 1.0f;
    scale3(step.f, step.f, dt);
    while (t < n) {
        vadd(out->f, out->f, step.f);
        t += dt;
        matVec(step.f, m, step.f);
    }
    vadd(out->f, out->f, p->x100.f);
    out->f[3] = 1.0f;
}

/* Whether the angles to the target still allow dashing. */
static int canDash(char *p, int flag)
{
    char *c = *(char **)(p + 0xCC);

    if (*(int *)(c + 0x34) != 0) {
        if (*(int *)(p + 0xC4) != 0 && *(float *)(c + 0x78) * 0.5f < ABS(*(float *)(p + 0x130)))
            return 0;
        if (*(int *)(p + 0xC8) != 0 && *(float *)(p + 0x13C) / *(float *)(c + 0xC4) < 1.0f
            && *(float *)(c + 0x78) * 0.5f < ABS(*(float *)(p + 0x134)))
            return 0;
        if (flag == 0)
            return 1;
        if (*(int *)(c + 0x30) == 0)
            return 1;
        if (*(float *)(p + 0x13C) / *(float *)(c + 0xC4) > ABS(*(float *)(p + 0x130)) / *(float *)(c + 0x78))
            return 1;
    }
    return 0;
}

/* Collision estimate, only while in one of the two run motions. */
static int chkRunCollision(char *p, int arg, float a, float b)
{
    int id = *(int *)(*(char **)(p + 0x14) + 0x750);
    char *c = *(char **)(p + 0xCC);

    if (id != *(int *)(c + 0x8C) && id != *(int *)(c + 0x90))
        return 0;
    return chkEstimatCollisionCore(p, arg, p + 0x120, a, b, *(float *)(c + 0xCC));
}

/* Clip filter: skip surfaces of the jumpable attribute. */
static int isNotJumpWall(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x34000000;
}
