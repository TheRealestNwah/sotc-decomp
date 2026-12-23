#include "gamecore/cerberus_script.h"

typedef float EyeVec[4] __attribute__((aligned(16)));

extern void *SCRGetFirstObj(void *);
extern void scrRun(void);
extern void iosInverseMatrix(float *, float *);
extern float SCRGetXZAngle(float *);
extern float SCRGetYZAngle(float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SCRSetLWSGeometryWithNoParentChange(void *, void *, float *);
extern char IdentityQuaternion[];
extern char YUnitVector[];
extern char XUnitVector[];

typedef struct {
    char pad0[0x180];
    float dt;
    char pad184[0x238 - 0x184];
    char x238[0x2B0 - 0x238];
    char player[1];
} GcGlobal;

typedef struct {
    int pad0;
    unsigned int bits;
    int node;
} NodeDef;

extern char rootPtn[];
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_HEAD;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_NECK1;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_NECK2;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_BACK;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_L;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_R;
extern int SkelFocusDef_LEO_HEAD;
extern int SkelFocusDef_LEO_NECK_B;
extern int SkelFocusDef_LEO_NECK_A;
extern int SkelFocusDef_LEO_CHEST;
extern int SkelFocusDef_LEO_F_MOMO_L;
extern int SkelFocusDef_LEO_F_MOMO_R;
extern GcGlobal gcGlobalVar;
extern Vec ZeroPoint;
extern int *DldSysUndefSymbol;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_LEFT;
extern NodeDef *SkelFocusDef_LEOBone_B_HIP_B_L;
extern NodeDef *SkelFocusDef_LEOBone_B_HIP_B_R;
extern NodeDef *SkelFocusDef_LEOBone_F_JOWAN_L;
extern NodeDef *SkelFocusDef_LEOBone_F_JOWAN_R;
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern char *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern int _SCRSetupLWSWithTargetNodeParent(int, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void SetCharacterObjParentPlaneDiscontinuousJudgeFunc(void *, int (*)(void *));
extern char *GetLayoutClass(void *);
extern char *getSCRDataCtrlWork(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, int, int);
extern long nico_GetGeometryPointerAttr(void *);
extern void *GetGeometryPointerObject(void *);
extern void SendCharaAttackMsg(void *, void *, void *, int, float);
extern float iosGetCosf(float);
extern char *GetSCRCharaAIWorkPtr(); /* unprototyped: attack_hit_by_table passes nothing */
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern int execCondition(void *, void *);
extern char *GetCharacterClass(); /* unprototyped: SCRConditionSendDamageToCollisionObject passes nothing */
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, float, float, float, float, float, float, void *);
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
extern long charrootdyn_getCollisionAttribute(void *geometry);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void setEventLineAttr(void *, int, int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void MakeGeometryPointerCollisionInfo(void *, void *, void *, float, float);
extern void *getPlayerColCont2(void *);

static int attack_hit_by_table(void *obj, Hit *geo, long mask, long match, float angle, unsigned int *h);
static int judge_parent_plane(void *geometry);
static void cerberus_thread(int *boss);
static int clip_accept_other(int a, int b);
static void falldown_shift_callback(void);

static inline void matApply(float *out, float *m, float *v)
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

static inline void quatPosMatrix(void *m0, void *q, void *p)
{
    void *m = m0;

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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(p) : "memory");
}

static inline void sub4(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void quatMul(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(d) : "memory");
}

static inline void rotQuat(float *d, float *a, int ang, void *axis)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, axis);
    quatMul(d, a, r);
}

static inline int negAngle(float angle)
{
    /* Negate in the high half, then sign-extend the 16-bit angle. */
    return (int)-((unsigned int)(int)angle << 16) >> 16;
}

#define ABSF(x) ((x) < 0 ? -(x) : (x))

/* Turns the eye toward the first player object. The pins and empty asm keep the Original's registers. */
void nico_cerberusEye(void)
{
    EyeVec d;
    EyeVec v;
    EyeVec q;
    EyeVec m[4];
    EyeVec inv[4];
    register float *mp asm("$22");
    void *obj = isysGetThisSubThread();
    void *first = SCRGetFirstObj(gcGlobalVar.player);
    char *lay = GetLayoutClass(obj);
    char *tlay = GetLayoutClass(first);
    register char *glay asm("$18");
    void *geo;
    float curX = 0.0f;
    float curY = 0.0f;
    float ax;
    float ay;
    float dx;
    float dy;
    float t;
    float limX = 60.0f;
    float limY = 60.0f;
    float spd = 60.0f;
    register float scale asm("$f28");

    do {
        geo = GetGeometryPointerObject(lay + 0xC0);
        scrRun();
    } while (geo == 0);
    glay = GetLayoutClass(geo);
    mp = m[0];
    scale = 32768.0f;
    asm("" : "+f"(scale));

    for (;;) {
        {
            register void *dst asm("$2");
            float *qq;
            float *pp;

            dst = mp;
            asm("" : "+r"(dst));
            pp = *(float **)(glay + 0x134);
            qq = *(float **)(glay + 0x13C);
            asm("" : "+r"(qq));
            quatPosMatrix(dst, qq, pp);
        }
        iosInverseMatrix(inv[0], m[0]);
        mp = m[0];
        sub4(d, *(float **)(tlay + 0x134), *(float **)(glay + 0x134));
        matApply(v, inv[0], d);
        ax = SCRGetXZAngle(v) * 180.0f / 3.1415926f;
        ay = SCRGetYZAngle(v) * 180.0f / 3.1415926f;
        if (ABSF(ax) > limX)
            ax = ax < 0 ? -limX : limX;
        if (ABSF(ay) > limY)
            ay = ay < 0 ? -limY : limY;
        dx = ax - curX;
        if (ABSF(dx) < spd * gcGlobalVar.dt)
            curX = ax;
        else {
            t = curX + (dx < 0 ? -limX : limX) * gcGlobalVar.dt;
            curX = t;
        }
        dy = ay - curY;
        if (ABSF(dy) < spd * gcGlobalVar.dt)
            curY = ay;
        else {
            t = curY + (dy < 0 ? -limY : limY) * gcGlobalVar.dt;
            curY = t;
        }
        rotQuat(q, (float *)IdentityQuaternion, negAngle(curX * scale / 180.0f), YUnitVector);
        rotQuat(q, q, negAngle(-curY * scale / 180.0f), XUnitVector);
        SCRSetLWSGeometryWithNoParentChange(obj, &ZeroPoint, q);
        scrRun();
    }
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
                         : : "r"(out), "r"(quat), "r"(quat));
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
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

static inline void setPosRow(float *m, void *pos)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos) : "memory");
}

static inline void axisZ(void *out, void *q)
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

static inline void makeMatrix(float (*m)[4], float *q, void *pos)
{
    quatToMatrix(m[0], q);
    setPosRow(m[0], pos);
}

static inline int clipLocal(void *obj, Hit *hit, Vec *from, Vec *to)
{
    float m[4][4] __attribute__((aligned(16)));
    Vec a;
    Vec b;
    char *layout;

    layout = GetLayoutClass(obj);
    makeMatrix(m, *(float **)(layout + 0x13C), *(void **)(layout + 0x134));
    matVec(&a, m, from);
    matVec(&b, m, to);
    return ClipCollisionDirectCallBack(hit, &a, &b, gcGlobalVar.x238, clip_accept_other, 0, 0, 0, *(int *)(getSCRDataCtrlWork(obj) + 0x4078));
}

static inline int attack(void *obj, Hit *hit, long mask, long match, float angle)
{
    long attr = nico_GetGeometryPointerAttr(hit);
    int ok = 1;
    char *layout;
    Vec up;
    Vec dir;
    float c;

    if (mask != -1) {
        if (match != -1)
            ok = (match == (attr & mask));
        else
            ok = ((attr & mask) != 0);
        __asm__("" : : "r"(attr)); /* keeps attr in $v1 */
    }
    if (ok) {
        layout = GetLayoutClass(obj);
        axisZ(&up, *(void **)(layout + 0x13C));
        vsub(&dir, &hit->at, *(void **)(layout + 0x134));
        normalize3(&dir);
        c = iosGetCosf(angle * 0.0174532925f);
        if (c < dot3(&up, &dir)) {
            SendCharaAttackMsg(obj, GetGeometryPointerObject(hit), hit, -1, 0.0f);
            return 1;
        }
    }
    return 0;
}

static inline char *dldTable(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline char *dldPtr(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Cerberus boss start script: sets up the boss work and the six armor pieces, then starts the boss thread. */
void nico_cerberusRStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4203);
    char *c;
    char *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x41D0, 0x10);
    *(char **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *(int *)w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    *(int *)(w + 0x41C8) = 0;
    *(int *)(w + 0x41B0) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_HEAD, th, SkelFocusDef_LEO_HEAD);
    _SCRStartLWS(*(int *)(w + 0x41B0), -1, 2, 0);
    *(int *)(w + 0x41B4) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_NECK1, th, SkelFocusDef_LEO_NECK_B);
    _SCRStartLWS(*(int *)(w + 0x41B4), -1, 2, 0);
    *(int *)(w + 0x41B8) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_NECK2, th, SkelFocusDef_LEO_NECK_A);
    _SCRStartLWS(*(int *)(w + 0x41B8), -1, 2, 0);
    *(int *)(w + 0x41BC) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_BACK, th, SkelFocusDef_LEO_CHEST);
    _SCRStartLWS(*(int *)(w + 0x41BC), -1, 2, 0);
    *(int *)(w + 0x41C0) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_L, th, SkelFocusDef_LEO_F_MOMO_L);
    _SCRStartLWS(*(int *)(w + 0x41C0), -1, 2, 0);
    *(int *)(w + 0x41C4) = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_R, th, SkelFocusDef_LEO_F_MOMO_R);
    _SCRStartLWS(*(int *)(w + 0x41C4), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41B0), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41B4), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41B8), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41BC), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41C0), -1, 2, 0);
    _SCRStartLWS(*(int *)(w + 0x41C4), -1, 2, 0);
    SetCharacterObjParentPlaneDiscontinuousJudgeFunc(th, judge_parent_plane);
    isysJumpSubThread((void (*)(void))cerberus_thread, w);
}

/* Sends damage to the first object hit by one of three rays (ahead, right, left) whose attribute and direction pass the test. */
int SCRConditionSendDamageToCollisionObject2(void *obj, int a1, int a2, int a3, float angle, float side, float far, long mask, long match)
{
    Hit hit __attribute__((aligned(16)));
    Vec4 p0 = { 0.0f, 0.0f, far, 1.0f };
    Vec4 p1 = { side, 0.0f, far, 1.0f };
    Vec4 p2 = { -side, 0.0f, far, 1.0f };

    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p0)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p1)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p2)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    return 0;
}

/* Sends damage if the hit passes the attribute and angle tests and a table entry matches the two parts. */
static int attack_hit_by_table(void *obj, Hit *geo, long mask, long match, float angle, unsigned int *h)
{
    char *aiw;
    long attr;
    int ok;
    char *lc;
    Vec4 up;
    Vec u;
    float c;
    float d;
    void *go;
    unsigned int *e;
    int cnt;
    int i;
    char *a;
    char *b;

    aiw = GetSCRCharaAIWorkPtr();
    attr = nico_GetGeometryPointerAttr(geo);
    ok = 1;
    if (mask != -1) {
        long m = attr & mask;
        if (match != -1)
            ok = (match == m);
        else
            ok = (m != 0);
    }
    if (ok != 0) {
        lc = GetLayoutClass(obj);
        u.q = *(s128 *)GetGeometryPointerSurfacePlane(geo);
        u.v.y = 0.0f;
        normalize3(&u.v);

        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&u.v), "r"(-1.0f) : "memory");
        u.v.w = -1.0f;
        axisZ(&up, *(void **)(lc + 0x13C));
        c = iosGetCosf(angle * 0.0174532925f);
        d = dot3(&up, &u.v);
        if (!(c < d))
            return 0;
        go = GetGeometryPointerObject(geo);
        e = (unsigned int *)dldTable(h);
        if (e != 0) {
            cnt = dldCount(h);
            for (i = 0; i < cnt; i++, e += 3) {
                a = dldPtr(&e[0]);
                b = dldPtr(&e[1]);
                if (a == 0 || b == 0)
                    continue;
                if (GetLayoutClass(go) == 0 || *(char **)(GetLayoutClass(go) + 0x1A4) != b)
                    continue;
                if (GetLayoutClass(*(void **)(aiw + 0x41C8)) == 0 || *(char **)(GetLayoutClass(*(void **)(aiw + 0x41C8)) + 0x1A4) != a)
                    continue;
                if (execCondition(obj, &e[2])) {
                    SendCharaAttackMsg(obj, go, geo, -1, 0.0f);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Like ...Object2, but filtered by the table of part pairs. */
int SCRConditionSendDamageToCollisionObject3(void *obj, int a1, int a2, int a3, float angle, float side, float far, long mask, long match, int t2, int table)
{
    Hit hit __attribute__((aligned(16)));
    Vec4 p0 = { 0.0f, 0.0f, far, 1.0f };
    Vec4 p1 = { side, 0.0f, far, 1.0f };
    Vec4 p2 = { -side, 0.0f, far, 1.0f };

    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p0) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p1) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p2) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    return 0;
}

/* Bends the root, hips and front upper arms from the four feet's expression data. */
void nico_leoBodyExpression(void *obj)
{
    char *c = GetCharacterClass(obj);
    void *pp = c + 0x470;
    int exp = *(int *)(c + 0x338);
    int a0 = *(int *)(c + 0x358);
    int a1 = *(int *)(c + 0x2E8);
    float k = 12.0f;
    float fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT->bits >> 18) & 0xFFF);
    float fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT->bits >> 18) & 0xFFF);
    float rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT->bits >> 18) & 0xFFF);
    float rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_LEFT->bits >> 18) & 0xFFF);
    float front = fr + fl;
    float hip = front * k;

    _setRootXYZHPB(a0, a1, pp, c + 0x40, ((fl + rl) - fr - rr) * -0.1f, ((fl + rl) + fr + rr) * 0.2f, (front - rr - rl) * 0.4f, 0.0f, (front - rr - rl) * k, ((fl + rl) - fr - rr) * -3.0f, c + 0x90);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_L->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_R->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_L->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_R->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
}

/* Parent-plane judge: false for geometry with collision attribute 2. */
static int judge_parent_plane(void *geometry)
{
    if (charrootdyn_getCollisionAttribute(geometry) & 2) return 0; return 1;
}

/* Boss thread: runs the boss script once per frame. */
static void cerberus_thread(int *boss)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();

        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

/* Sets attribute 4 on an event line. */
void SCRCerberusEventLineCut(void *actor, int line)
{
    setEventLineAttr((char *)GetSCRCharaAIWorkPtr(actor) + 0x10, line, 4);
}

/* Switches the armor pieces to their broken motions. */
void SCRCerberusArmorBroken(void *a)
{
    char *ai = GetSCRCharaAIWorkPtr(a);

    _SCRStartLWS(*(int *)(ai + 0x41B0), -1, 4, 0);
    _SCRStartLWS(*(int *)(ai + 0x41C0), -1, 4, 0);
    _SCRStartLWS(*(int *)(ai + 0x41C4), -1, 4, 0);
    _SCRStartLWS(*(int *)(ai + 0x41B4), -1, 3, 0);
    _SCRStartLWS(*(int *)(ai + 0x41B8), -1, 3, 0);
    _SCRStartLWS(*(int *)(ai + 0x41BC), -1, 3, 0);
}

/* Asks for a motion shift with a do-nothing callback. */
void SCRCerberusPollFalldown(void *character)
{
    RequestCharacterMotionShiftFunc(character, &falldown_shift_callback);
}

/* Sends damage to the object the character is touching if it is in front. */
int SCRConditionSendDamageToCollisionObject(void *obj, int u1, int u2, int u3, long mask, long match, float angle)
{
    char *cc = GetCharacterClass();
    register char *coll asm("$18");
    long attr;
    int ok;
    char *layout;
    Vec4 up;
    Vec4 dir;
    char info[0x40] __attribute__((aligned(16)));
    float c;
    char *pos;
    float len;

    coll = cc + 0xFF8;
    if (*(int *)(cc + 0xFF0) != 0) {
        ok = 1;
        attr = *GetCollisionDBAttributeAdr(coll);
        if (mask != -1) {
            if (match != -1)
                ok = (match == (attr & mask));
            else
                ok = ((attr & mask) != 0);
        }
        if (ok != 0) {
            layout = GetLayoutClass(obj);
            axisZ(&up, *(void **)(layout + 0x13C));
            pos = cc + 0x1000;
            vsub(&dir, pos, *(void **)(layout + 0x134));
            normalize3(&dir);
            c = iosGetCosf(angle * 0.017453292519943295f);
            len = dot3(&up, &dir);
            if (c < len) {
                MakeGeometryPointerCollisionInfo(info, pos, coll, 0.0f, 0.0f);
                SendCharaAttackMsg(obj, (void *)*(int *)coll, info, -1, 0.0f);
                return 1;
            }
        }
    }
    return 0;
}

/* Clip callback: rejects the second argument itself. */
static int clip_accept_other(int a, int b)
{
    return b != a;
}

/* Remembers the object the player's collision is parented to. */
void SCRFuncCerberusSetPlayerParentObj(void *obj)
{
    char *aiw = GetSCRCharaAIWorkPtr(obj);

    *(int *)(aiw + 0x41C8) = *(int *)((char *)getPlayerColCont2(*(void **)(getSCRDataCtrlWork(obj) + 0x4078)) + 0x10);
}

/* Empty motion shift callback. */
static void falldown_shift_callback(void)
{
}
