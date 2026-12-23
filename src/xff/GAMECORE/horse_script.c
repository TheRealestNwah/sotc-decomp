/* The script conditions and functions of the player's horse. */
#include "common.h"
#include "vu0.h"

typedef struct {
    float f[4];
} __attribute__((aligned(16))) Vec4;

typedef union {
    u128 q;
    float f[4];
} VecQ;

typedef struct {
    char unk0[0x180];
    float dt;
    char unk184[0x12C];
    char player[4];
    char unk2B4[4];
    char boss[4];
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;
extern int DldSysUndefSymbol;

extern char *GetSCRCharaAIWorkPtr(void *);
extern char *getSCRDataCtrlWork(void *);
extern void *SCRGetFirstObj(void *);
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern int ClipCollisionDirect(void *, Vec4 *, Vec4 *, void *);
extern long GetGeometryPointerCharColAttr(void *);
extern float iosGetATan2fExact(float, float);
extern void iosGetStabXZVector(float *, float *);
extern int nico_playerCheckNippingWithHorseAndWall(int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsColStatus(void *, long, long);
extern int getNearPointPosUserPathWork(char *, float *, int, int, int);
extern void setAttainmentPos(void *, float *);
extern void setAttainmentObj(char *, int);
extern int execCondition(void *, int);
extern void execSCRBaseFunc(void *, int);
extern int gameflowGetJumpSekiban(void);
extern void gameflowSetJumpSekiban(int);

int SCRConditionOverHorseLife(void *actor, float life)
{
    int r = 1;

    if (!(life <= *(float *)(GetSCRCharaAIWorkPtr(actor) + 0x4220)))
        r = 0;
    return r;
}

int SCRConditionPlayerNippingHorseAndWall(void *actor)
{
    return nico_playerCheckNippingWithHorseAndWall(*(int *)(getSCRDataCtrlWork(actor) + 0x4078)) != 0;
}

void SCRFuncHorseEscapeCounterInit(void *actor, float time)
{
    *(float *)(GetSCRCharaAIWorkPtr(actor) + 0x422C) = time;
}

void SCRFuncHorseEscapeCounterMain(void *actor)
{
    char *ai = GetSCRCharaAIWorkPtr(actor);
    float t = *(float *)(ai + 0x422C);

    if (t > 0.0f)
        *(float *)(ai + 0x422C) = t - gcGlobalVar.dt;
}

int SCRConditionHorseEscapeCounterChack(void *actor)
{
    char *ai = GetSCRCharaAIWorkPtr(actor);
    int r = 1;

    if (!(0.0f < *(float *)(ai + 0x422C)))
        r = 0;
    return r;
}

int SCRConditionHorseNeighPermission(void *actor, float period)
{
    return ((int)(*(float *)(getSCRDataCtrlWork(actor) + 0x40A4) * 10.0f) % (int)(period * 10.0f)) == 0;
}

int SRCConditionHorseBossChackAll(void)
{
    return SCRGetFirstObj(gcGlobalVar.boss) != 0;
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

/* Keeps the horse's yaw angle as seen in the player's frame, or -1 without a player. */
void SRCFuncHorseAngleFromPlayerToHorse(void *obj)
{
    char *ai = GetSCRCharaAIWorkPtr(obj);
    void *pl = SCRGetFirstObj(gcGlobalVar.player);
    float m[4][4] __attribute__((aligned(16)));
    VecQ d;

    if (pl != 0) {
        char *l = GetLayoutClass(pl);
        quatPosToMatrix(m[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
        matInverse(m[0], m[0]);
        vu0_apply(d.f, m[0], *(float **)(GetLayoutClass(obj) + 0x134));
        d.f[1] = 0;
        vu0_normalize3(d.f, d.f);
        *(float *)(ai + 0x4234) = iosGetATan2fExact(d.f[0], d.f[2]);
    } else {
        *(float *)(ai + 0x4234) = -1.0f;
    }
}

int SRCConditionHorseAngleFromPlayerToHorse(void *actor, float lower, float upper)
{
    float angle;
    int result;
    int selected;

    angle = *(float *)((char *)GetSCRCharaAIWorkPtr(actor) + 0x4234);
    result = 0;
    selected = 0;
    if (angle != -1.0f) {
        result = 0;
        if (lower * 0.0174532925f <= angle) {
            if (angle <= upper * 0.0174532925f) {
                selected = 1;
            }
        }
        result = selected;
    }
    return result;
}

/* Casts a ray ahead of the horse (offset sideways) and keeps the attribute of what it hits. */
void SRCFuncHorseRayHitColAttr(void *obj, float fwd, float side)
{
    Vec4 pos;
    Vec4 front;
    Vec4 base;
    Vec4 end;
    Vec4 tmp;
    char buf[0x50];
    Vec4 q;
    Vec4 right;
    char *ai = GetSCRCharaAIWorkPtr(obj);
    char *ch = GetCharacterClass(obj);
    char *l = GetLayoutClass(obj);

    *(u128 *)&pos = **(u128 **)(l + 0x134);
    *(u128 *)&q = *(u128 *)(ch + 0x470);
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
                         : : "r"(&front), "r"(ch + 0x470) : "memory");
    if (side != 0.0f) {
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
                             : : "r"(&right), "r"(&q) : "memory");
        vu0_scale3(&tmp, &right, side);
        vu0_add3(&base, &pos, &tmp);
    } else {
        *(u128 *)&base = *(u128 *)&pos;
    }
    vu0_scale3(&tmp, &front, fwd);
    vu0_add3(&end, &base, &tmp);
    if (ClipCollisionDirect(buf, &base, &end, (char *)&gcGlobalVar + 0x234) == 1) {
        *(long *)(ai + 0x4238) = GetGeometryPointerCharColAttr(buf);
    } else {
        *(long *)(ai + 0x4238) = 0;
    }
}

int SRCConditionHorseHitColAttrChack(void *actor, int a, int b, int c, long mask, long value)
{
    return value == (*(long *)(GetSCRCharaAIWorkPtr(actor) + 0x4238) & mask);
}

int SRCConditionHorseHitColChack(void *actor)
{
    return *(long *)(GetSCRCharaAIWorkPtr(actor) + 0x4238) != 0;
}

void setHorseForceScriptKey(void *actor, int *key)
{
    char *ai = GetSCRCharaAIWorkPtr(actor);

    if (key != 0)
        *(long *)(ai + 0x4208) |= 1L << key[1];
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

void SCRFuncFromHorceToPlayerSendKey(void *obj, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *h)
{
    char *work = GetSCRCharaAIWorkPtr(obj);
    void *player = SCRGetFirstObj(gcGlobalVar.player);
    char *key = dldResolve(h);

    if (0.0f < *(float *)(work + 0x4240)) {
        *(float *)(work + 0x4240) -= gcGlobalVar.dt;
        if (*(float *)(work + 0x4240) < 0.0f)
            *(float *)(work + 0x4240) = 0.0f;
    }
    if (*(float *)(work + 0x4240) <= 0.0f && key != 0)
        CharaCtrlSetOutsideScriptCtrlStatus(player, *(int *)(key + 4));
}

#define PLAYER_COL(w, v) ColCont2_IsColStatus(getPlayerColCont2(*(int *)((w) + 0x4078)), 0xFE00L << 38, (long)(v) << 38)

int SCRFuncSetPlayerAttainForHorse(void *a, int b, int c, int d, int e)
{
    float pos[4];
    char *w = getSCRDataCtrlWork(a);

    if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), d, e)) {
        if (getNearPointPosUserPathWork(w, pos, *(int *)(*(char **)(w + 0x407C) + 0x134), 1, b)) {
            setAttainmentPos(w, pos);
            return;
        }
    } else if (PLAYER_COL(w, 0x9600) || PLAYER_COL(w, 0x9800) || PLAYER_COL(w, 0x9A00) || PLAYER_COL(w, 0x9C00)) {
        if (getNearPointPosUserPathWork(w, pos, *(int *)(*(char **)(w + 0x407C) + 0x134), 1, 0x20)) {
            setAttainmentPos(w, pos);
            return;
        }
    }
    setAttainmentObj(w, *(int *)(w + 0x4078));
}

void SCRFuncHorseEscapeFromBoss(void *obj, float dist)
{
    void *boss = SCRGetFirstObj(gcGlobalVar.boss);
    VecQ v;

    if (boss != 0) {
        void *ctrl = getSCRDataCtrlWork(obj);
        char *lay = GetLayoutClass(obj);
        char *blay = GetLayoutClass(boss);

        vu0_sub4(v.f, *(float **)(lay + 0x134), *(float **)(blay + 0x134));
        iosGetStabXZVector(v.f, v.f);
        vu0_scale3(v.f, v.f, dist);
        vu0_add3(v.f, v.f, *(float **)(GetLayoutClass(obj) + 0x134));
        v.f[3] = 1.0f;
        setAttainmentPos(ctrl, v.f);
    }
}

void SCRFuncHorseBossDetectStop(void *obj)
{
    char *c = GetCharacterClass(obj);
    char *ctrl;

    if (*(int *)(c + 0xFF0) == 0)
        return;
    if (*(int *)(c + 0xFF4) == 0)
        return;
    ctrl = getSCRDataCtrlWork(obj);
    setAttainmentPos(ctrl, *(float **)(GetLayoutClass(obj) + 0x134));
}

void SCRFuncConditionStillnessTimerSet(void *a, float time, int b, int c, int d, int e, int f, int cond, int func)
{
    char *ai = GetSCRCharaAIWorkPtr(a);

    if (execCondition(a, cond)) {
        execSCRBaseFunc(a, func);
        return;
    }
    *(float *)(ai + 0x4240) = time;
}

int SCRConditionHorseForceStandby(void)
{
    int r = gameflowGetJumpSekiban();

    gameflowSetJumpSekiban(0);
    return r;
}
