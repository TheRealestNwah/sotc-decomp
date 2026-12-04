/* Script functions for Minotaur C (the parthenon boss): its temporary attack target on the
 * corridor walls, the bridge ray checks, the attack count and add/corridor flags, and the
 * weapon drop. Followed by the type-1 missile (the BUDDHA/TTS/PSD/YAMORI shots): its setup,
 * start, launch and flight threads and their collision filters. */

typedef int s128 __attribute__((mode(TI)));
typedef struct { long long x, y; } Pair;
typedef float Vec4[4] __attribute__((aligned(16)));
/* SCRFuncMinoCSetTemporaryTarget's vectors. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4s;
/* T_0006CF58's vectors. */
typedef union { s128 q; float f[4]; } Vec4u;

typedef struct {
    char p0[0x180];
    float frameTime;
    char p184[0x2B0 - 0x184];
    int list[3];
} GcGlobal;

typedef struct { char pad0[0x20]; void *res; } ColInfo;
typedef struct { char pad0[0x184]; ColInfo *col; } LayoutClass;

typedef struct {
    char pad0[0x10];
    int mode;
} MissileWork;

typedef struct { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o; } MParam;


extern GcGlobal gcGlobalVar;
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *getSCRDataCtrlWork(void *);
extern char *GetLayoutClass(void *);
extern int getNearPointPosUserPathWork(void *, void *, void *, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
extern long GetGeometryPointerCharColAttr(void *);
extern int *DldSysUndefSymbol;
extern char *GameObject_PARTHENON_BRIDGE_1;
extern char *GameObject_PARTHENON_BRIDGE_2;
extern char *GetCharacterClass(void *);
extern void RequestCharacterMotionShiftFunc(void *, void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern int _gameFlagChk(int);
extern void _gameFlagSet(int);
extern int SCRGetFirstObj(void *);
extern void *GetScriptAnimationObjChildObjWithName(void *, const char *);
extern void ChangeCollisionResourceAttribute(void *, int, int, int, int, int, int);
extern char *iosgluGetCameraContext(void);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void glLoadMatrixf(float *);
extern void glEnable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glVertex3f(float, float, float);
extern int ZeroPoint[];
extern int IdentityQuaternion[];
extern int RotX90Quaternion[];
extern int YUnitVector[];
extern int D_0017AD34;
extern int D_0017AD38;
extern int DamageDef_BUDDHA_EXPLODE_IMPACT;
extern int ScriptAnimationObjDef_BUDDHA_EXPLODE_NO_DAMAGE;
extern int ScriptAnimationObjDef_BUDDHA_SHOOT;
extern int ScriptAnimationObjDef_PSD_PLS_HIT;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_GROUND;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_PILLAR;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_WATER;
extern int ScriptAnimationObjDef_PSD_PLS_SHOOT;
extern int ScriptAnimationObjDef_TTS_PLS_HIT;
extern int ScriptAnimationObjDef_TTS_PLS_HIT_GROUND;
extern int ScriptAnimationObjDef_TTS_PLS_HIT_WATER;
extern int ScriptAnimationObjDef_TTS_PLS_SHOOT;
extern int ScriptAnimationObjDef_YAMORI_B_BREATH_BALL;
extern int ScriptAnimationObjDef_YAMORI_B_BREATH_HIT;
extern void *isysGetThisSubThread(void);
extern void isysJumpSubThread(void *, void *);
extern int _SCRSetupLWS(int, void *, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void UpdateLayoutClassPastGeometry(char *);
extern void UpdateLayoutClassGeometry(char *);
extern int nico_returnPlayerRidingFlag(int);
extern int GetGeometryPointerObject(void *);
extern void isysRequestDeleteObj(int);
extern void ConvertGeometryPointerZNormalMode(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern long nico_GetGeometryPointerAttr(void *);
extern int getPlayerLastAttrStatus(void);
extern int SCRGetCollisionCallBack(void *, void *, void *, void *, int (*)(), int);
extern char *GetScriptAnimationGlobalBaseInfo(int);
extern void SendDamageLetter(int, int, int, void *);
extern void SCRSetLWSGeometry(int, int, void *, void *);
extern void scrRunM(int);
extern char rootPtn[];
extern int ScriptLayoutObjDef_MISSILE_TYPE1;
extern void *initScriptLayoutObj(void *, int, MParam *, int, int, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern int arrowFilter(void *surface);
extern int iosCreatePartition(void *, int);
extern char *GetScriptLayoutClass(void *);
extern void SetScriptLayoutObjLetterProcMode(void *, int);
extern char *_SCRMallocAlign(int, int, int);

static int func_0006BC58(void *, long *);
static void func_0006BE58(void *);
static void func_0006BE98(void);
static void func_0006BED0(void);
static void func_0006BF08(void);
static void func_0006BF40(void *);
static int func_0006D180(int);
static int func_0006D1B0(void *);
static int func_0006D2A0(void *);
static void func_0006D2E8(void);

#define GC ((char *)&gcGlobalVar)
#define V(p, o) (*(char **)((char *)(p) + (o)))

static inline void normalizeXYZInPlace(void *v)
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

static inline void scaleXYZTo(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

static inline void addXYZTo(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecSubXYZ(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(float *v)
{
    float f;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(f) : "r"(v) : "$2");
    return f;
}

static inline void vecNormalize(float *dst, float *src)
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
                         : : "r"(out), "r"(quat));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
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

static inline float lenXYZ(void *a)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a) : "$2");
    return d;
}

static inline float distXZ2(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float distXYZ2(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void sub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void add4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2 %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void scale4(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2 %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void normalize3(void *out, void *in)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         ".set reorder\n"
                         : : "r"(out), "r"(in) : "memory");
}

void SCRFuncMinoCSetTemporaryTarget(void *obj, int u1, int u2, long long ex, long long ey, float a, float b, float c)
{
    char buf[0x50];
    Pair held;
    char pt[0x10] __attribute__((aligned(16)));
    struct { Vec4s v80; Vec4s nrm; Vec4s vA0; Vec4s vB0; } L;
    char *work;
    char *attain;
    char *ctrl;
    char *grp;
    float scale;

    work = GetSCRCharaAIWorkPtr(obj);
    ctrl = getSCRDataCtrlWork(obj);
    attain = work + 0x10;
    *(s128 *)&L.v80 = **(s128 **)(*(char **)(ctrl + 0x407C) + 0x134);
    held.x = ex;
    held.y = ey;
    getNearPointPosUserPathWork(attain, pt, &L.v80, 1, -1);
    grp = GC + 0x238;
    if (ClipCollisionDirectCallBack(buf, pt, &L.v80, grp, 0, 0, 0, func_0006BC58, &held) == 0)
        goto fail;
    *(volatile s128 *)&L.nrm = *(s128 *)GetGeometryPointerSurfacePlane(buf);
    *(volatile float *)&L.nrm.y = 0.0f;
    normalizeXYZInPlace(&L.nrm);
    scaleXYZTo(&L.vA0, &L.nrm, 30.0f);
    addXYZTo(&L.vA0, &L.v80, &L.vA0);
    L.vA0.w = 1.0f;
    if (ClipCollisionDirectCallBack(buf, &L.vA0, &L.v80, grp, 0, 0, 0, func_0006BC58, &held) == 0)
        goto fail;
    *(volatile s128 *)&L.nrm = *(s128 *)GetGeometryPointerSurfacePlane(buf);
    *(volatile float *)&L.nrm.y = 0.0f;
    normalizeXYZInPlace(&L.nrm);
    {
        long long attr = GetGeometryPointerCharColAttr(buf);
        if ((attr & 0x3F800000000000LL) == 0x2000000000000LL) {
            scaleXYZTo(&L.vA0, &L.nrm, c);
            if (*(int *)(work + 0x41FC) != 2) {
                *(int *)(work + 0x41FC) = 2;
                if (*(int *)(work + 0x41F8) == 0)
                    *(int *)(work + 0x41F8) = 1;
            }
            goto done;
        } else if ((attr & 0x3F800000000000LL) == 0x1800000000000LL) {
            scaleXYZTo(&L.vA0, &L.nrm, b);
            if (*(int *)(work + 0x41FC) != 2) {
                *(int *)(work + 0x41FC) = 2;
                if (*(int *)(work + 0x41F8) == 0)
                    *(int *)(work + 0x41F8) = 1;
            }
            goto done;
        }
    weak:
        scaleXYZTo(&L.vA0, &L.nrm, a);
        if (*(int *)(work + 0x41FC) != 1) {
            *(int *)(work + 0x41FC) = 1;
            if (*(int *)(work + 0x41F8) == 0)
                *(int *)(work + 0x41F8) = 1;
        }
    done:;
    }
    addXYZTo(&L.vA0, buf + 0x40, &L.vA0);
    L.vA0.w = 1.0f;
    scaleXYZTo(&L.vB0, &L.nrm, -1.0f);
    L.vB0.w = 1.0f;
    setAttainmentPosAndDir(attain, &L.vA0, &L.vB0);
    *(int *)(work + 0x41F0) = 1;
    return;
fail:
    *(int *)(work + 0x41F0) = 0;
}

int SCRConditionMinoCBridgeRayChack(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2)
{
    struct { s128 q; char buf[0x50]; Vec4 p70; Vec4 p80; Vec4 p90; Vec4 pa0; Pair held; } L;
    int cnt;
    char *c1;
    char *c2;
    char *r1;
    char *r2;
    char *chr;
    register long long e0 __asm__("$18") = ex0;
    
    
    

    c1 = GetCharacterClass(*(void **)(GameObject_PARTHENON_BRIDGE_1 + 8)) + 0x1C0;
    r1 = dldResolve(key);
    cnt = r1 != *(char **)c1;
    c2 = GetCharacterClass(*(void **)(GameObject_PARTHENON_BRIDGE_2 + 8)) + 0x1C0;
    r2 = dldResolve(key);
    if (r2 != *(char **)c2)
        cnt += 2;
    if (cnt == 3)
        return 1;
    L.held.x = e0;
    L.held.y = ex1;
    {
    void *lp;
    register float *pa __asm__("$18");

    L.q = *(s128 *)(GetCharacterClass(obj) + 0x470);
    pa = L.pa0;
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
                         : : "r"(pa), "r"(&L.q) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f1) : "memory");
    lp = *(void **)(GetLayoutClass(obj) + 0x134);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p70), "r"(lp), "r"(L.p90) : "memory");
    chr = GetCharacterClass(obj) + 0x470;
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
                         : : "r"(pa), "r"(chr) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f2), "r"(L.p70) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f0) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p80), "r"(L.p70), "r"(L.p90) : "memory");
    return ClipCollisionDirectCallBack(L.buf, L.p70, L.p80, GC + 0x238, 0, 0, 0, func_0006BC58, &L.held) == 0;
    }
}

int SCRConditionMinoCBridgeRayChack2(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2)
{
    struct { s128 q; char buf[0x50]; Vec4 p70; Vec4 p80; Vec4 p90; Vec4 pa0; Pair held; } L;
    int cnt;
    char *c1;
    char *c2;
    char *r1;
    char *r2;
    char *chr;
    register long long e0 __asm__("$18") = ex0;
    
    
    

    c1 = GetCharacterClass(*(void **)(GameObject_PARTHENON_BRIDGE_1 + 8)) + 0x1C0;
    r1 = dldResolve(key);
    cnt = r1 != *(char **)c1;
    c2 = GetCharacterClass(*(void **)(GameObject_PARTHENON_BRIDGE_2 + 8)) + 0x1C0;
    r2 = dldResolve(key);
    if (r2 != *(char **)c2)
        cnt += 2;
    if (cnt == 3)
        return 1;
    L.held.x = e0;
    L.held.y = ex1;
    {
    void *lp;
    register float *pa __asm__("$18");

    L.q = *(s128 *)(GetCharacterClass(obj) + 0x470);
    pa = L.pa0;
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
                         : : "r"(pa), "r"(&L.q) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f1) : "memory");
    lp = *(void **)(GetLayoutClass(obj) + 0x134);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p70), "r"(lp), "r"(L.p90) : "memory");
    chr = GetCharacterClass(obj) + 0x470;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z
"
                         "vaddx.y vf6, vf0, vf6x
"
                         "vsuby.x vf6, vf0, vf5y
"
                         "vsubz.x vf6, vf6, vf5z
"
                         "vaddw.z vf6, vf8, vf8w
"
                         "vsub.w vf6, vf6, vf6
"
                         "vsub.w vf6, vf0, vf0
"
                         "vadd.w vf5, vf0, vf0
"
                         "vmulw.xyz vf6, vf6, vf5w
"
                         "vaddw.x vf6, vf6, vf0w
"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(pa), "r"(chr) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f2), "r"(L.p70) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f0) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p80), "r"(L.p70), "r"(L.p90) : "memory");
    return ClipCollisionDirectCallBack(L.buf, L.p70, L.p80, GC + 0x238, 0, 0, 0, func_0006BC58, &L.held) == 0;
    }
}

void SCRMinotourCFallWeapon(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006BE58);
}

void SCRMinotourCSetFallWeaponFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006BE98);
}

static int func_0006BC58(void *collision, long *mask)
{
    return mask[1] == (*(long *)GetCollisionDBAttributeAdr(collision) & mask[0]);
}

int SCRConditionMinoCTargetWallChangeChack(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F8));
}

void SCRFuncMinoCTargetWallReset(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F8)) = 0;
}

void SCRFuncMinoCAtkCountInit(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41E8)) = 0;
}

void SCRFuncMinoCAddAtkCount(void *actor)
{
    void *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    (*(int *)((char *)(temp_v0) + 0x41E8)) = (int) ((*(int *)((char *)(temp_v0) + 0x41E8)) + 1);
}

int SCRConditionMinoCAtkCountChack(int a, int n)
{
    return n < *(int *)(((char *)GetSCRCharaAIWorkPtr((void *)a)) + 0x41E8);
}

void SCRMinoCSetAddFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006BED0);
}

void SCRMinoCResetAddFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006BF08);
}

int SCRConditionMinoCAddFlagChack(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41EC));
}

int SCRConditionMinoCWallCaseFlagChack(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F0));
}

void SCRFuncMinoCSetPlayerInCorridorFlag(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F4)) = 1;
}

void SCRFuncMinoCResetPlayerInCorridorFlag(void *actor)
{
    (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F4)) = 0;
}

int SCRFuncMinoCPlayerInCorridorFlagChack(void *actor)
{
    return (*(int *)((char *)(GetSCRCharaAIWorkPtr(actor)) + 0x41F4));
}

void SCRMinotourCResetWeaponCameraFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0006BF40);
}

static void func_0006BE58(void *obj)
{
    char *w;

    w = GetSCRCharaAIWorkPtr(obj);
    if (!_gameFlagChk(0x13F)) {
        *(int *)(w + 0x4200) = 1;
    }
}

static void func_0006BE98(void)
{
    if (!_gameFlagChk(0x13F)) {
        _gameFlagSet(0x13F);
    }
}

static void func_0006BED0(void)
{
    void *obj;

    obj = (void *)SCRGetFirstObj(GC + 0x2B8);
    if (obj != 0) {
        *(int *)(GetSCRCharaAIWorkPtr(obj) + 0x41EC) = 1;
    }
}

static void func_0006BF08(void)
{
    void *obj;

    obj = (void *)SCRGetFirstObj(GC + 0x2B8);
    if (obj != 0) {
        *(int *)(GetSCRCharaAIWorkPtr(obj) + 0x41EC) = 0;
    }
}

static void func_0006BF40(void *character)
{
    void *obj = *(void **)(GetSCRCharaAIWorkPtr(character) + 0x41E4);

    if (obj) {
        LayoutClass *l = (LayoutClass *)GetLayoutClass(GetScriptAnimationObjChildObjWithName(obj, "minotaur_C_weapon"));

        ChangeCollisionResourceAttribute(l->col->res, 1, 1, 1, 1, 1, 0);
    }
}

/* Debug draw of a layout's two-point segment (positions at 0x134/0x138): builds a matrix
   looking from the camera along the segment (GetQuaternionByAxisDirZY, quatPosToMatrix) and
   draws a fading two-colour strip. Same shape as func_00033680 without the layer push and the
   mode-5 offset. */
static void func_0006BFB0(void *layout)
{
    Vec4 m[4];
    Vec4 axis;
    Vec4 quat;
    Vec4 inv[4];
    Vec4 dir;
    Vec4 inv2[4];
    Vec4 lp;
    char *lc;

    lc = GetLayoutClass(layout);
    matInverse(inv[0], (float *)(iosgluGetCameraContext() + 0x1A0));
    vecSubXYZ(dir, inv[3], *(float **)(lc + 0x134));
    vecNormalize(dir, dir);
    vecSub(axis, *(float **)(lc + 0x134), *(float **)(lc + 0x138));
    vecScale(axis, axis, 1.0f / vecLength(axis));
    GetQuaternionByAxisDirZY(quat, axis, dir);
    quatPosToMatrix(m[0], quat, *(float **)(lc + 0x138));
    glLoadMatrixf(m[0]);
    glEnable(3);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(5);
    matInverse(inv2[0], m[0]);
    matApply(lp, inv2[0], *(float **)(lc + 0x134));
    glColor4f(0.7f, 0.7f, 0.7f, 0.0f);
    glVertex3f(-0.01f, 0.0f, 0.0f);
    glVertex3f(0.01f, 0.0f, 0.0f);
    glColor4f(0.7f, 0.7f, 0.7f, 1.0f);
    glVertex3f(-0.01f, 0.0f, lp[2]);
    glVertex3f(0.01f, 0.0f, lp[2]);
    glEnd();
}

/* func_0006C328: projectile thread for the BUDDHA/TTS/PSD/YAMORI shots: sets up the shot LWS, homes the type-2 shot toward the player, moves it by the frame time, clips against the player and the world, then plays the hit LWS and sends the buddha explode damage. The lws argument of GetScriptAnimationGlobalBaseInfo is pinned to $a0 behind an empty asm so reorg fills the collision-result branch with the $a0 move as a plain bnez, as in the Original. The 4.3f store goes through an int/float union so gcc keeps the info+8 load after it. */
static void func_0006C328(int *arg0)
{
    struct {
        float v10[4];
        float v20[4];
        float v30[4];
        char geo[0x40];
        float v80[4];
        float v90[4];
        char col[0x40];
        float vE0[4];
        float vF0[4];
    } L __attribute__((aligned(16)));
    int self;
    int hitPlayer;
    int hit;
    char *pl;
    register char *s4 asm("s4");
    float *vel;
    float t;
    int lws;

    lws = 0;
    self = (int)isysGetThisSubThread();
    s4 = GetLayoutClass((void *)self);
    t = 0.0f;
    GetLayoutClass((void *)self);
    if (arg0[4] == -1)
        isysJumpSubThread(func_0006D2E8, arg0);
    switch (arg0[4]) {
    case 2:
    case 3:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_BUDDHA_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 0:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 1:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 4:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_BALL, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    }
    if (lws != 0)
        _SCRStartLWS(lws, -1, 4, 0);
    vel = (float *)(s4 + 0x30);
    for (;;) {
        UpdateLayoutClassPastGeometry(s4);
        if (arg0[4] == 2) {
            int o1 = SCRGetFirstObj(GC + 0x2B0);
            int o0 = SCRGetFirstObj(GC + 0x2B8);
            if (o1 != 0 && o0 != 0) {
                char *l1 = GetLayoutClass((void *)o1);
                char *l0 = GetLayoutClass((void *)o0);
                float len = lenXYZ(vel);
                float k = 3.0f;
                if (((float *)V(l1, 0x134))[1] < ((float *)V(s4, 0x134))[1]
                    && distXZ2(V(l0, 0x134), V(l1, 0x134)) > distXZ2(V(l0, 0x134), V(s4, 0x134))
                    && distXYZ2(V(l1, 0x134), V(s4, 0x134)) > 25.0f) {
                    sub4(L.v20, V(l0, 0x134), V(l1, 0x134));
                    L.v20[1] = 0.0f;
                    normalize3(L.v20, L.v20);
                    scale3(L.v20, L.v20, k);
                    add3(L.v30, V(l1, 0x134), L.v20);
                    sub3(vel, L.v30, V(s4, 0x134));
                    normalize3(vel, vel);
                    scale3(vel, vel, len);
                    *(float *)(s4 + 0x3C) = 1.0f;
                }
            }
        }
        scale3(L.v20, vel, gcGlobalVar.frameTime);
        add3(V(s4, 0x134), V(s4, 0x138), L.v20);
        hitPlayer = 0;
        hit = 0;
        {
            int o = SCRGetFirstObj(GC + 0x2B0);
            if (nico_returnPlayerRidingFlag(SCRGetFirstObj(GC + 0x2B0)))
                o = SCRGetFirstObj(GC + 0x2B4);
            pl = GetLayoutClass((void *)o);
        }
        if ((unsigned)arg0[4] < 2) {
            if (ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, 0, 0, 0, func_0006D2A0, 0)) {
                hit = 1;
                if (SCRGetFirstObj(GC + 0x2B0) == GetGeometryPointerObject(L.geo)
                    || SCRGetFirstObj(GC + 0x2B4) == GetGeometryPointerObject(L.geo))
                    hitPlayer = 1;
                if (*(int *)(GetCharacterClass((void *)SCRGetFirstObj(GC + 0x2B8)) + 0x5B4) == GetGeometryPointerObject(L.geo)) {
                    isysRequestDeleteObj(lws);
                    switch (arg0[4]) {
                    case 0:
                        lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT, L.geo, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                        break;
                    case 1:
                        lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT, L.geo, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                        break;
                    }
                    _SCRStartLWS(lws, -1, 3, 0);
                    isysJumpSubThread(func_0006D2E8, arg0);
                }
            }
        } else if (arg0[4] == 4) {
            if (ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, 0, 0, 0, func_0006D2A0, 0)) {
                hit = 1;
                if (SCRGetFirstObj(GC + 0x2B0) == GetGeometryPointerObject(L.geo)
                    || SCRGetFirstObj(GC + 0x2B4) == GetGeometryPointerObject(L.geo))
                    hitPlayer = 1;
            }
        } else {
            D_0017AD34 = SCRGetFirstObj(GC + 0x2B0);
            D_0017AD38 = SCRGetFirstObj(GC + 0x2B4);
            hit = ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, func_0006D180, 0, 0, func_0006D2A0, 0) != 0;
        }
        if (hitPlayer) {
            isysRequestDeleteObj(lws);
            switch (arg0[4]) {
            case 0:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT, 0, V(pl, 0x134), IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 1:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT, 0, V(pl, 0x134), IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 4:
                sub3(L.v20, V(s4, 0x134), V(s4, 0x138));
                L.v20[1] = 0.0f;
                normalize3(L.v20, L.v20);
                L.v20[3] = 1.0f;
                GetQuaternionByAxisDirZY(L.v30, L.v20, YUnitVector);
                lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_HIT, 0, V(pl, 0x134), L.v30, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            _SCRStartLWS(lws, -1, 3, 0);
            isysJumpSubThread(func_0006D2E8, arg0);
        } else if (hit) {
            ConvertGeometryPointerZNormalMode(L.geo, L.geo);
            GetGeometryPointerQuaternion(L.v30, L.geo);
            GetGeometryPointerPosition(L.v90, L.geo);
            DivQuaternion(L.v20, arg0, L.v30);
            isysRequestDeleteObj(lws);
            switch (arg0[4]) {
            case 0:
                if ((nico_GetGeometryPointerAttr(L.geo) & 0x7C00) == 0x3C00)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT_WATER, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT_GROUND, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 1: {
                int attr = nico_GetGeometryPointerAttr(L.geo) & 0x7C00;
                if (attr == 0x3C00)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_WATER, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else if (attr == 0x400)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_PILLAR, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_GROUND, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            case 2:
            case 3:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_BUDDHA_EXPLODE_NO_DAMAGE, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                if ((getPlayerLastAttrStatus() & 0x1E00000) != 0x1A00000) {
                    int o0 = SCRGetFirstObj(GC + 0x2B0);
                    int o1 = SCRGetFirstObj(GC + 0x2B8);
                    if (o0 != 0 && o1 != 0) {
                        char *l0 = GetLayoutClass((void *)o0);
                        char *l1 = GetLayoutClass((void *)o1);
                        scale4(L.vE0, GetGeometryPointerSurfacePlane(L.geo), 0.0499999985f);
                        add4(L.vE0, L.vE0, L.v80);
                        if (distXYZ2(V(l0, 0x134), L.v80) <= 18.489996f
                            && SCRGetCollisionCallBack(L.col, L.vE0, V(l0, 0x134), GC + 0x230, func_0006D1B0, 0) == 0) {
                            char *info; { register int a asm("$4") = lws; __asm__ __volatile__("" : : "r"(a)); info = GetScriptAnimationGlobalBaseInfo(a); }
                            sub4(L.vF0, V(l1, 0x134), V(l0, 0x134));
                            L.vF0[1] = 0.0f;
                            normalize3(L.vF0, L.vF0);
                            scale4(L.vF0, L.vF0, 0.5f);
                            add4(L.vF0, L.vF0, V(l0, 0x134));
                            ((union { int i; float f; } *)&L.vF0[3])->f = 4.2999997138977051f;
                            SendDamageLetter(0, *(int *)(info + 8), DamageDef_BUDDHA_EXPLODE_IMPACT, L.vF0);
                        }
                    }
                }
                break;
            case 4:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_HIT, L.geo, ZeroPoint, L.v20, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            _SCRStartLWS(lws, -1, 3, 0);
            isysJumpSubThread(func_0006D2E8, arg0);
        }
        normalize3(L.v10, vel);
        GetQuaternionByAxisDirZY(arg0, L.v10, YUnitVector);
        if (lws != 0)
            SCRSetLWSGeometry(lws, 0, V(s4, 0x134), arg0);
        {
            char *me = GetLayoutClass((void *)self);
            normalize3(L.v20, me + 0x30);
            GetQuaternionByAxisDirZY(V(me, 0x13C), L.v20, YUnitVector);
        }
        UpdateLayoutClassGeometry(s4);
        t += gcGlobalVar.frameTime;
        if (t > 20.0f)
            isysRequestDeleteObj(self);
        scrRunM(1);
    }
}

static void T_0006CF58(MissileWork *w)
{
    void *th = isysGetThisSubThread();
    char *lay = GetLayoutClass(th);
    float speed = 0.0f;
    Vec4u dir;
    Vec4u n;
    char *l2;

    switch (w->mode) {
    case 0:
        speed = 200.0f;
        break;
    case 1:
        speed = 140.0f;
        break;
    case 2:
    case 3:
        speed = 160.0f;
        break;
    case 4:
        speed = 300.0f;
        break;
    default:
        w->mode = -1;
        break;
    }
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
                         : : "r"(&dir), "r"(*(void **)(lay + 0x13C)) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(lay + 0x30), "r"(&dir), "r"(speed * 1000.0f / 3600.0f) : "memory");
    l2 = GetLayoutClass(th);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&n), "r"(l2 + 0x30) : "memory");
    GetQuaternionByAxisDirZY(*(void **)(l2 + 0x13C), &n, YUnitVector);
    UpdateLayoutClassGeometry(lay);
    scrRunM(1);
    isysJumpSubThread(func_0006C328, w);
}

void SCRSetupMissile1(void *a, int b, int c, int d)
{
    MParam s;
    void *o;
    s.a = 0;
    s.b = b;
    s.c = c;
    s.d = 0;
    s.i = 0;
    s.e = 0;
    s.f = 0;
    s.g = 0;
    s.h = 1;
    s.j = 0;
    s.k = 0;
    s.l = 1;
    s.m = 0;
    s.n = 0;
    s.o = 0;
    o = initScriptLayoutObj(rootPtn, ScriptLayoutObjDef_MISSILE_TYPE1, &s, d, 4, a, 0);
    if (o != 0)
        isysAddGroupWithLinkParam(o, GC + 0x280, 0, 0);
}

static int func_0006D180(int id)
{
    if (D_0017AD34 == id || D_0017AD38 == id) {
        return 0;
    }
    return 1;
}

static int func_0006D1B0(void *surface)
{
    unsigned long attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned long flags = attribute & (0xF800UL << 20);
    unsigned long material = attribute & 0x7C000000UL;
    unsigned long mode = attribute & (0xF000UL << 30);

    if (material == 0x04000000UL || material == 0x64000000UL || material == 0x68000000UL ||
        material == 0x6C000000UL)
        return 0;
    if (material == 0x24000000UL || flags == (0x8000UL << 18) || flags == (0xB800UL << 20) ||
        flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xE000UL << 18) ||
        flags == (0xA000UL << 18) || flags == (0x8000UL << 17) || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

static int func_0006D2A0(void *surface)
{
    if (arrowFilter(surface) == 0) {
        return 0;
    }
    if (*GetCollisionDBAttributeAdr(surface) & 1) {
        return 0;
    }
    return 1;
}

static void func_0006D2E8(void)
{
    float t = 0.0f;

    isysGetThisSubThread();
    do {
        t += gcGlobalVar.frameTime;
        scrRunM(1);
    } while (t < 5.0f);
}

void nico_missile1start(int arg)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x53);
    char *c;
    char *w;

    *(int *)(GetScriptLayoutClass(th) + 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    c = GetScriptLayoutClass(th);
    w = _SCRMallocAlign(part, 0x20, 0x10);
    *(char **)(c + 0x2D8) = w;
    *(int *)(w + 0x10) = arg;
    isysJumpSubThread(T_0006CF58, w);
}
