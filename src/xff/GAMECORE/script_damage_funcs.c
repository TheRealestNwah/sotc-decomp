/* Script functions for programmed rotation input and sending damage. */
#include "script_ctrl_work.h"
#include "common.h"
#define CHECK_ATTR(attr, mask, val, m) \
    ((mask) == -1 || (((m) = (mask) & (attr)) != 0 && (val) == -1) || (m) == (val))

typedef float Vec4[4] __attribute__((aligned(16)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

typedef union {
    struct { float x, y, z, w; } v;
    int i[4];
} __attribute__((aligned(16))) VecD;


extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern char *GetLayoutClass(void *);
extern char *GetAnimationClass(void *);
extern char *GetCharacterClass(void *);
extern float *getGoalPointDataByAreaIdx(char *, int, int);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void SCRCharaTurnDirectInput(void *, float);
extern void analyzeMotionProperty(void *, char *, float *, float *, int, float, float);
extern void setAttainMotScaleSlowLegCtrlWork(char *, float);
extern char *GetScriptAnimationGlobalBaseInfo(void);
extern int SCRGetFirstObj(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern void glColor4f(float, float, float, float);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int, int);
extern void SendDamageLetter(int, int, char *, void *);
extern int nico_GetPlayerCharacterRidingHorseObject(int);
extern long GetGeometryPointerCharColAttr(void *);
extern void GetGeometryPointerPosition(VecD *, void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern int DldSysUndefSymbol;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern char gcGlobalVar[];

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline float distanceXZ(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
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
                         : : "r"(out), "r"(quat) : "memory");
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

static inline float fabsf(float x) { return __builtin_fabsf(x); }

void SCRFuncProgramRotInputForGP(void *obj, int b, int c, int d, int e, int f, unsigned int *mot1,
        unsigned int *mot2, float deg, float margin)
{
    Vec4 m[4];
    VecQ dir;
    float len1;
    float spd;
    float len2;
    float len3;
    register char *w asm("s3");
    float *goal;
    char *anim;
    char *lay;
    char *chr;
    float dist;
    float a;
    float lim;
    char *m2;

    w = getSCRDataCtrlWork(obj);
    goal = getGoalPointDataByAreaIdx(w, *(int *)(w + 0x3C90), *(int *)(w + 0x3C8C));
    if (goal == 0)
        return;
    anim = GetAnimationClass(obj);
    lay = GetLayoutClass(obj);
    chr = GetCharacterClass(obj);
    dist = distanceXZ(goal, *(void **)(lay + 0x134));
    dist -= margin;
    if (dist < 0.0f)
        dist = 0.0f;
    if (dldResolve(mot1) == *(char **)anim) {
        analyzeMotionProperty(obj, *(char **)anim, &len1, &spd, 0, 1.0f, *(float *)(anim + 0xC));
        m2 = dldResolve(mot2);
        analyzeMotionProperty(obj, m2, &len2, 0, 0, 1.0f, 0.0f);
        setAttainMotScaleSlowLegCtrlWork(w + 0x3D10, dist / (len1 + len2));
        quatPosToMatrix(m[0], *(float **)(lay + 0x13C), *(float **)(lay + 0x134));
        matInverse(m[0], m[0]);
        matApply(dir.f, m[0], goal);
        ((int *)dir.f)[1] = 0;
        vecNormalize(dir.f, dir.f);
        a = iosGetATan2fExact(dir.f[0], dir.f[2]);
        spd = spd / (*(float *)(chr + 0x374) * *(float *)(anim + 0x1C) * *(float *)(chr + 0x524));
        lim = deg * 0.017453293f;
        dist = fabsf(a) / (spd * ((float)*(int *)(*(char **)anim + 0x74) * 0.017453293f));
        dist *= 1.05f;
        if (lim < a) {
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoR[1]);
            SCRCharaTurnDirectInput(obj, dist);
        } else if (a < -lim) {
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoL[1]);
            SCRCharaTurnDirectInput(obj, -dist);
        }
    } else if (dldResolve(mot2) == *(char **)anim && *(char *)(GetCharacterClass(obj) + 0x360) != 0) {
        analyzeMotionProperty(obj, *(char **)anim, &len3, 0, 0, 1.0f, *(float *)(anim + 0xC));
        setAttainMotScaleSlowLegCtrlWork(w + 0x3D10, dist / len3);
    }
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[3] : 0;
}

static inline float dist(void *a, void *b)
{
    float d;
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

void SCRFuncCheckBoneColAndSendDamage(void *actor, int b, int c, int d, int e, unsigned int *bones,
        unsigned int *target, float damage, float radius)
{
    s128 tpos[1];
    float p0[4];
    float p1[4];
    float q[4];
    char col[0x50];
    union { s128 q; float f[4]; } dmg;
    char *info;
    SCRDataCtrlWork *work;
    unsigned int *list;
    int n;
    int obj;
    int j;
    float len;
    void *pp;

    info = GetScriptAnimationGlobalBaseInfo();
    work = getSCRDataCtrlWork(actor);
    list = (unsigned int *)dldResolve(bones);
    n = dldCount(bones);
    obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    if (obj != 0)
        tpos[0] = **(s128 **)(GetLayoutClass((void *)obj) + 0x134);
    else
        tpos[0] = *(s128 *)work->playerLayout->worldPos;
    for (j = 0; j < n - 1; j++) {
        char *b0 = dldResolve(&list[j]);
        char *b1 = dldResolve(&list[j + 1]);
        GetMotionNodeQuaternionPos(q, p0, actor, *(int *)(b0 + 8), 1);
        GetMotionNodeQuaternionPos(q, p1, actor, *(int *)(b1 + 8), 1);
        len = dist(p0, p1) + radius;
        pp = work->playerLayout->worldPos;
        if (dist(p0, pp) < len || dist(p1, pp) < len || dist(p0, tpos) < len || dist(p1, tpos) < len) {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            if (ClipCollisionDirectCallBackDoubleSide(col, p0, p1, gcGlobalVar + 0x238, 1, 0, 0, 0, 0, 0)) {
                dmg.q = *(s128 *)(col + 0x40);
                dmg.f[3] = damage;
                SendDamageLetter(0, *(int *)(info + 8), dldResolve(target), &dmg);
                glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
            }
        }
    }
}

static inline float distanceXYZ(void *a, void *b)
{
    float len;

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
                         : "=f"(len) : "r"(a), "r"(b) : "$2", "memory");
    return len;
}

static inline int getTargetPos(int obj, VecD *pos, long mask, long val)
{
    char *l = GetLayoutClass((void *)obj);
    char *c = GetCharacterClass((void *)obj);

    if (*(int *)(l + 0x124) != 0) {
        long attr = GetGeometryPointerCharColAttr(l + 0xC0);
        long m;
        if ((int)(attr & 1) != 0 && CHECK_ATTR(attr, mask, val, m)) {
            GetGeometryPointerPosition(pos, l + 0xC0);
            return 1;
        }
    }
    if (*(int *)(c + 0xFF0) != 0 && *(int *)(c + 0xFF4) != 0) {
        long attr = *GetCollisionDBAttributeAdr(c + 0xFF8);
        long m;
        if (CHECK_ATTR(attr, mask, val, m)) {
            *(s128 *)pos = *(s128 *)(c + 0x1000);
            return 1;
        }
    }
    return 0;
}

void SCRFuncDamageSendFunc(void *obj, int u1, int u2, long mask, long val, int u5, unsigned int *tbl)
{
    VecD pos;
    char *info;
    SCRDataCtrlWork *w;
    int riding;
    int player;
    int horse;
    char *hl;
    char *pl;
    unsigned int v;
    char *t;
    char *sheet;

    info = GetScriptAnimationGlobalBaseInfo();
    w = getSCRDataCtrlWork(obj);
    riding = nico_GetPlayerCharacterRidingHorseObject((int)w->player) != 0;
    horse = (int)w->player;
    player = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    hl = (char *)w->playerLayout;
    pl = GetLayoutClass((void *)player);
    v = *tbl;
    t = (v & 0x3FFFF) != 0 ? *(char **)((char *)tbl - (v & 0x3FFFF)) : 0;
    sheet = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (!riding) {
        if (getTargetPos(horse, &pos, mask, val)) {
            pos.v.w = distanceXYZ(*(void **)(hl + 0x134), &pos) + 2.0f;
            SendDamageLetter(0, *(int *)(info + 8), sheet, &pos);
        }
    }
    if (getTargetPos(player, &pos, mask, val)) {
        if (riding) {
            pos.v.w = distanceXYZ(*(void **)(hl + 0x134), &pos) + 2.0f;
            SendDamageLetter(0, *(int *)(info + 8), sheet, &pos);
        } else {
            pos.v.w = distanceXYZ(*(void **)(pl + 0x134), &pos) + 2.0f;
            SendDamageLetter(0, *(int *)(info + 8), sheet, &pos);
        }
    }
}
