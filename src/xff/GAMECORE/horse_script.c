/* The script conditions and functions of the player's horse. */
#include "script_ctrl_work.h"
#include "gamecore/horse_work.h"
#include "object_class.h"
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

extern HorseWork *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern void *SCRGetFirstObj(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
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

    if (!(life <= GetSCRCharaAIWorkPtr(actor)->life))
        r = 0;
    return r;
}

int SCRConditionPlayerNippingHorseAndWall(void *actor)
{
    return nico_playerCheckNippingWithHorseAndWall((int)getSCRDataCtrlWork(actor)->player) != 0;
}

void SCRFuncHorseEscapeCounterInit(void *actor, float time)
{
    GetSCRCharaAIWorkPtr(actor)->escapeTime = time;
}

void SCRFuncHorseEscapeCounterMain(void *actor)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(actor);
    float t = ai->escapeTime;

    if (t > 0.0f)
        ai->escapeTime = t - gcGlobalVar.dt;
}

int SCRConditionHorseEscapeCounterChack(void *actor)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(actor);
    int r = 1;

    if (!(0.0f < ai->escapeTime))
        r = 0;
    return r;
}

int SCRConditionHorseNeighPermission(void *actor, float period)
{
    return ((int)(getSCRDataCtrlWork(actor)->modeTime * 10.0f) % (int)(period * 10.0f)) == 0;
}

int SRCConditionHorseBossChackAll(void)
{
    return SCRGetFirstObj(gcGlobalVar.boss) != 0;
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

/* Keeps the horse's yaw angle as seen in the player's frame, or -1 without a player. */
void SRCFuncHorseAngleFromPlayerToHorse(void *obj)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(obj);
    void *pl = SCRGetFirstObj(gcGlobalVar.player);
    float m[4][4] __attribute__((aligned(16)));
    VecQ d;

    if (pl != 0) {
        ObjLayout *l = GetLayoutClass(pl);
        quatPosToMatrix(m[0], l->worldQuat, l->worldPos);
        vu0_invert(m[0], m[0]);
        vu0_apply(d.f, m[0], GetLayoutClass(obj)->worldPos);
        d.f[1] = 0;
        vu0_normalize3(d.f, d.f);
        ai->angleFromPlayer = iosGetATan2fExact(d.f[0], d.f[2]);
    } else {
        ai->angleFromPlayer = -1.0f;
    }
}

int SRCConditionHorseAngleFromPlayerToHorse(void *actor, float lower, float upper)
{
    float angle;
    int result;
    int selected;

    angle = GetSCRCharaAIWorkPtr(actor)->angleFromPlayer;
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
    HorseWork *ai = GetSCRCharaAIWorkPtr(obj);
    ObjCharacter *ch = GetCharacterClass(obj);
    ObjLayout *l = GetLayoutClass(obj);

    *(u128 *)&pos = *(u128 *)l->worldPos;
    *(u128 *)&q = *(u128 *)ch->motionQuat;
    vu0_axisZ(&front, ch->motionQuat);
    if (side != 0.0f) {
        vu0_axisY(&right, &q);
        vu0_scale3(&tmp, &right, side);
        vu0_add3(&base, &pos, &tmp);
    } else {
        *(u128 *)&base = *(u128 *)&pos;
    }
    vu0_scale3(&tmp, &front, fwd);
    vu0_add3(&end, &base, &tmp);
    if (ClipCollisionDirect(buf, &base, &end, (char *)&gcGlobalVar + 0x234) == 1) {
        ai->hitAttr = GetGeometryPointerCharColAttr(buf);
    } else {
        ai->hitAttr = 0;
    }
}

int SRCConditionHorseHitColAttrChack(void *actor, int a, int b, int c, long mask, long value)
{
    return value == (GetSCRCharaAIWorkPtr(actor)->hitAttr & mask);
}

int SRCConditionHorseHitColChack(void *actor)
{
    return GetSCRCharaAIWorkPtr(actor)->hitAttr != 0;
}

void setHorseForceScriptKey(void *actor, int *key)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(actor);

    if (key != 0)
        ai->forcedKeys |= 1L << key[1];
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
    HorseWork *work = GetSCRCharaAIWorkPtr(obj);
    void *player = SCRGetFirstObj(gcGlobalVar.player);
    char *key = dldResolve(h);

    if (0.0f < work->stillTime) {
        work->stillTime -= gcGlobalVar.dt;
        if (work->stillTime < 0.0f)
            work->stillTime = 0.0f;
    }
    if (work->stillTime <= 0.0f && key != 0)
        CharaCtrlSetOutsideScriptCtrlStatus(player, *(int *)(key + 4));
}

#define PLAYER_COL(w, v) ColCont2_IsColStatus(getPlayerColCont2((int)(w)->player), 0xFE00L << 38, (long)(v) << 38)

int SCRFuncSetPlayerAttainForHorse(void *a, int b, int c, int d, int e)
{
    float pos[4];
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);

    if (ColCont2_IsColStatus(getPlayerColCont2((int)w->player), d, e)) {
        if (getNearPointPosUserPathWork(w, pos, (int)w->playerLayout->worldPos, 1, b)) {
            setAttainmentPos(w, pos);
            return;
        }
    } else if (PLAYER_COL(w, 0x9600) || PLAYER_COL(w, 0x9800) || PLAYER_COL(w, 0x9A00) || PLAYER_COL(w, 0x9C00)) {
        if (getNearPointPosUserPathWork(w, pos, (int)w->playerLayout->worldPos, 1, 0x20)) {
            setAttainmentPos(w, pos);
            return;
        }
    }
    setAttainmentObj(w, (int)w->player);
}

void SCRFuncHorseEscapeFromBoss(void *obj, float dist)
{
    void *boss = SCRGetFirstObj(gcGlobalVar.boss);
    VecQ v;

    if (boss != 0) {
        SCRDataCtrlWork *ctrl = getSCRDataCtrlWork(obj);
        ObjLayout *lay = GetLayoutClass(obj);
        ObjLayout *blay = GetLayoutClass(boss);

        vu0_sub4(v.f, lay->worldPos, blay->worldPos);
        iosGetStabXZVector(v.f, v.f);
        vu0_scale3(v.f, v.f, dist);
        vu0_add3(v.f, v.f, GetLayoutClass(obj)->worldPos);
        v.f[3] = 1.0f;
        setAttainmentPos(ctrl, v.f);
    }
}

void SCRFuncHorseBossDetectStop(void *obj)
{
    char *c = GetCharacterClass(obj);
    SCRDataCtrlWork *ctrl;

    if (((ObjCharacter *)c)->touching == 0)
        return;
    if (*(int *)(c + 0xFF4) == 0)
        return;
    ctrl = getSCRDataCtrlWork(obj);
    setAttainmentPos(ctrl, GetLayoutClass(obj)->worldPos);
}

void SCRFuncConditionStillnessTimerSet(void *a, float time, int b, int c, int d, int e, int f, int cond, int func)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(a);

    if (execCondition(a, cond)) {
        execSCRBaseFunc(a, func);
        return;
    }
    ai->stillTime = time;
}

int SCRConditionHorseForceStandby(void)
{
    int r = gameflowGetJumpSekiban();

    gameflowSetJumpSekiban(0);
    return r;
}
