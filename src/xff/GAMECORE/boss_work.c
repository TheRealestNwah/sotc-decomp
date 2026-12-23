#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/*
 * The boss work: the life, the parts and the damage of the active boss (getSkeletonGlobalGeo ..
 * effectLeaveWaterThread).
 */
#include "port.h"
#include "damage_class.h"
#include "motion_class.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "script_class.h"
#include "common.h"
#include "gamecore/boss_work.h"
#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

/* The same vector copied as two doublewords. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) V4D;

/* One node of a skeleton. */
typedef struct {
    s128 pad0[2];
    s128 quat;
    int pad30[2];
    int parent;
    int pad3C;
} SkeletonNode;

typedef struct {
    char pad0[8];
    SkeletonNode *nodes;
} Skeleton;

typedef struct {
    void *obj;
    char pad4[0xC];
    Skeleton *skeleton;
    int index;
} SkeletonRef;

typedef struct {
    char pad0[0x134];
    float *pos;
    char pad138[4];
    s128 *quat;
    char pad140[4];
    char **model;
    char pad148[0x5C];
    u8 *entry;
    char pad1A8[4];
    int dead;
} LayoutClass;

typedef struct {
    void *def;
    void *part;
    void *geo;
    int xC;
    int x10;
    int x14;
    void *obj;
    void *func;
    int x20;
    int x24;
    int x28;
} LWSSetup;

extern char rootPtn[];
extern V4 IdentityQuaternion;
extern V4 ZeroPoint;
extern int playerEnableDeath;
extern int ScrIntrDef_DEAD_BOSS;
extern float *ScrParam_bloodSDamage;
extern float *ScrParam_bloodMDamage;
extern int SeList_boss_blow_off;

extern int BossStatus_BIRD;
extern int BossStatus_CERBERUS;
extern int BossStatus_EEL;
extern int BossStatus_EVIS;
extern int BossStatus_KIRIN;
extern int BossStatus_KNIGHT;
extern int BossStatus_LEO;
extern int BossStatus_MAMMOTH;
extern int BossStatus_MINOTOUR;
extern int BossStatus_MINOTOUR_B;
extern int BossStatus_MINOTOUR_C;
extern int BossStatus_NARGA;
extern int BossStatus_POSEIDON;
extern int BossStatus_SNAKE_C;
extern int BossStatus_TORTOISE;
extern int BossStatus_YAMORI_B;
extern int ScriptAnimationObjDef_BOSS_BLOOD;
extern int ScriptAnimationObjDef_BOSS_BLOOD_BOW;
extern int ScriptAnimationObjDef_BOSS_BLOOD_M;
extern int ScriptAnimationObjDef_BOSS_BLOOD_N;
extern int ScriptAnimationObjDef_BOSS_BLOOD_S;
extern int ScriptAnimationObjDef_EEL_BLOOD_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_M_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_M_OUT;
extern int ScriptAnimationObjDef_EEL_BLOOD_OUT;
extern int ScriptAnimationObjDef_EEL_BLOOD_S_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_S_OUT;
extern int ScriptAnimationObjDef_P_CRITICAL_CAM_VIB_TRIGGER;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_BIRD;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_CERBERUS;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_EEL;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_EVIS;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_KIRIN;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_KNIGHT;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_LEO;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_MAMMOTH;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_MINO_A;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_MINO_B;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_MINO_C;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_NARGA;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_POSEIDON;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_SNAKE;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_TORTOISE;
extern int ScriptAnimationObjDef_SE_WEAKPOINT_YAMORI_B;

extern void *memset(void *, int, unsigned int);
extern void *iosMallocAlign(int, int, int);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void *isysGetThisSubThread(void);
extern void isysRequestDeleteObj(void *);
extern void scrRun(void);
extern int createScriptObj(void (*)(int), int, void *, int, int, int, void *, int);
extern void scriptIntrSignal(int);
extern int execCondition(void *, u32 *);

extern LayoutClass *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern MotionState *GetAnimationClass(void *);
extern DamageClass *GetDamageClass(void *);
extern ScriptClass *GetScriptClass(void *);
extern BossAIWork *GetSCRCharaAIWorkPtr(void *);
extern void *SCRGetFirstObj(void *);
extern void SCRGetRoot(float *, void *);
extern void SCRCharaDead(void *);

extern int GetSkeletonFocusNode(void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void GetGeometryPointerPosition(float *, void *);
extern void GetGeometryPointerSurfaceAttribute(void *, void *);
extern int GetWaterSurfacePositionY(void *, float *, void *, float, float);

extern void _SCRPlayLWS(int, void *, void *, void *);
extern void *_SCRSetupLWS(int, void *, void *, void *, void *);
extern void _SCRStartLWS(void *, int, int, int);
extern void *_SCRPlayLWSWithTargetAttackedPoint(int, void *);
extern void *CreateScriptAnimationSequence(LWSSetup *);
extern int GetAnimationDefObjLeaveType(int);
extern int boot_camera_lws_animation(char *, void *, int, int, int, float);

extern int getGameHardMode(void);
extern void _gameIWorkSet(int, int);
extern int bossStatGetActiveBoss(void);
extern BossSave *backStageGetBossSaveArea(void);
extern int backStageGobjCheckEntry(u8 *, int);
extern void checkDeadMotionLoadByScriptDataSystem(void *);
extern void BossSprStatusBegin(void);
extern void BossSprStatusEnd(void);
extern int bosslifebar_display(void);
extern void bosslifebar_resethp(float, float);
extern void bosslifebar_sethp(float);
extern void seDelayPlay3DTest(int, float *, int);

extern void MotSpdCtrl_Init(void *, int);
extern void MotSpdCtrl_SetParam(void *, int);
extern int MotSpdCtrl_SetSpeed(void *, void *, float);
extern void MotSpdCtrl_Start(void *, void * PS2_IMPLICIT(, int, int));
extern void MotSpdCtrl_Update(void *, void *);

extern void texScaleClutAlpha(int, float);
extern void initFadeParam(float *, float);
extern int getEffectBloodWorkSize(int);
extern void *effect_blood_init(void *, int, float, float, float, float, float, float);
extern void effect_blood_frame(void *, int);
extern void effect_blood_set(void *, void *, float);
extern void effect_blood_free(void *);
extern void effectClearDamageWork(void *);
extern void effectSetDamageWork(float, void *);
#ifdef TARGET_PC
#define effectSetDamageWork(a0, a1) ((void (*)(int, float))effectSetDamageWork)(a1, a0)
#endif
extern void init_weakpoint_effect(void);
extern void end_weakpoint_effect(void);
extern float getWeakPointEffectIntensity(int);
extern float getTriggerPointEffectIntensity(int);

extern float getPlayerMaxGripRatio(void);
extern float getNowPowerRatio(void);
extern float gStatGetPlayerAccessoriesDamgeRaitoToBoss(void);
extern void resetAttackPower(void);

extern int getDeadPosAndQuaternion(void *, void *, void *, void *, int, float);
extern void ForceUnparentLayoutObj(void *);
extern void ParentLayoutObj(void *, void *);
extern void ResetCharacterClassIKInfo(void *);
extern void ResetCharacterClassDynamicsElement(void *);
extern void ResetCharacterClassPositionMemoryInfo(void *);
extern void SetObjectGeo(void *, void *, void *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern int ClipCollisionDirect(void *, void *, void *, int);

static BossWork B_0018A570;         /* cleared work */
static char B_0018A660[0x20];       /* motion speed control of the boss */

static int watchEffectLeaveWater(void *lws, int def);
static void effectLeaveWaterThread(int def);

/* dldResolve with its mask set up first and kept in $3. */
static inline char *dldResolveMask(u32 *h)
{
    u32 v;
    register u32 mask REGPIN("$3");
    int off;
    int *t;

    mask = 0x3FFFF;
    ASM_BARRIER_VOLATILE("" : "+r"(mask));
    v = *h;
    off = v & mask;
    t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline SkeletonNode *skeletonNode(SkeletonRef *ref)
{
    return (SkeletonNode *)((ref->index << 6) + (int)ref->skeleton->nodes);
}

/* The global rotation of a skeleton node. */
void getSkeletonGlobalGeo(s128 *out, SkeletonRef *ref)
{
    void *obj;
    SkeletonNode *node = skeletonNode(ref);

    obj = ref->obj;
    if (node->parent == -1) {
        LayoutClass *layout = GetLayoutClass(obj);
        s128 *q = &skeletonNode(ref)->quat;

        vu0_quatMul(out, layout->quat, q);
    } else {
        *out = node->quat;
    }
}

/* Plays the active boss's sound for a weak point that is used up. */
static void playWeakPointEndSe(void *obj)
{
    int boss = bossStatGetActiveBoss();
    LayoutClass *l = GetLayoutClass(obj);

    if (BossStatus_MINOTOUR == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_MINO_A, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_MAMMOTH == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_MAMMOTH, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_KNIGHT == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_KNIGHT, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_BIRD == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_BIRD, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_KIRIN == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_KIRIN, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_MINOTOUR_B == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_MINO_B, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_EEL == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_EEL, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_YAMORI_B == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_YAMORI_B, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_TORTOISE == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_TORTOISE, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_NARGA == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_NARGA, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_LEO == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_LEO, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_POSEIDON == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_POSEIDON, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_SNAKE_C == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_SNAKE, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_CERBERUS == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_CERBERUS, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_MINOTOUR_C == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_MINO_C, l->pos, &IdentityQuaternion, obj);
    else if (BossStatus_EVIS == boss)
        _SCRPlayLWS(ScriptAnimationObjDef_SE_WEAKPOINT_EVIS, l->pos, &IdentityQuaternion, obj);
}

/* Shares the life out: a weak point has a fixed life, the other parts split 40% of the boss's by weight. */
static void shareBossLife(BossWork *w, int keep)
{
    float sum = 0.0f;
    float fixed = sum;
    float total = w->lifeMax;
    float lim = total * 0.39999998f;
    int i;

    if (!keep) {
        memset(w->save->damage, 0, w->partNum << 3);
        _gameIWorkSet(0xE, -1);
    }
    for (i = 0; i < w->partNum; i++) {
        BossPart *p = &w->parts[i];

        if (!(p->weak & WEAK_POINT_MASK))
            sum += p->weight;
        else
            fixed += p->fixedLife;
    }
    if (fixed < total)
        w->lifeMax = fixed;
    for (i = 0; i < w->partNum; i++) {
        BossPart *p = &w->parts[i];

        if (!(p->weak & WEAK_POINT_MASK)) {
            if (0.0f < sum)
                p->life = lim * (p->weight / sum);
            else
                p->life = 0.0f;
        } else
            p->life = p->fixedLife;
    }
}

int SCRGetSizeOfBossWork(void *obj)
{
    BossDef *def = (BossDef *)dldResolve(((ObjCharacter *)GetCharacterClass(obj))->params);
    BossParam *param = (BossParam *)dldResolve(&def->params);
    int n = dldCount(&def->effects);

    return n * 4 + getEffectBloodWorkSize(param->bloodNum) + 0x156;
}

/* Allocates and fills the work of the boss obj: its definition, the life left from the save area, effects and life bar. */
BossWork *SCRCharaInitBossWork(int part, void *obj)
{
    int hard = getGameHardMode();
    BossWork *w = iosMallocAlign(part, 0xF0, 0x10);
    int entry;
    int hi;
    int off;
    char *r;
    int i;

    /* hard and entry occupy separate stack slots across the calls below. */
    ASM_BARRIER("" : : "m"(hard));
    ASM_BARRIER_VOLATILE("");
    *w = B_0018A570;
    MotSpdCtrl_Init(B_0018A660, 0);
    w->save = backStageGetBossSaveArea();
    {
        register int mode REGPIN("$8") = hard;
        ASM_BARRIER("" : "+r"(mode));
        hi = mode != 0;
    }
    entry = backStageGobjCheckEntry(GetLayoutClass(obj)->entry, 1);
    {
        char *ch = GetCharacterClass(obj);
        register u32 *ptr REGPIN("$4");

        ASM_BARRIER("" : : "m"(entry));
        ptr = ((ObjCharacter *)ch)->params;
        ASM_BARRIER_VOLATILE("" : "+r"(ptr));
        r = dldResolveMask(ptr);
    }
    w->def = (BossDef *)r;
    /* Keep the resolved definition in a2, separate from the t0 mode reload. */
    ASM_BARRIER("" : : "r"(r) : "$8");
    w->effects = (BossEffect *)dldResolve((u32 *)(r + 8));
    w->effectNum = dldCount((u32 *)(r + 8));
    w->param = (BossParam *)dldResolve((u32 *)(r + 0xC));
    w->parts = (BossPart *)dldResolve((u32 *)r + hi);
    w->partNum = dldCount((u32 *)r + hi);
    w->effectObj = iosMallocAlign(part, w->effectNum * 4, 4);
    w->partLifeMax = 0.0f;
    w->partLifeSum = 0.0f;
    for (i = 0; i < w->partNum; i++) {
        BossPart *p = &w->parts[i];
        if (w->partLifeMax < p->life)
            w->partLifeMax = p->life;
        w->partLifeSum += p->life;
        if (p->weak == 0) {
            int k;
            for (k = 0; k < 4; k++) {
                char *b = dldData(&p->tex[k]);
                if (b != 0)
                    texScaleClutAlpha(*(int *)(b + 0xC), 0.0f);
            }
        }
    }
    {
        register int h REGPIN("$5") = hard;
        register int e REGPIN("$6");
        off = h ? 4 : 0;
        w->lifeMax = *(float *)((char *)w->param + off);
        e = entry;
        if (e) {
            float sum = 0.0f;
            int j;
            for (j = 0; j < w->partNum; j++)
                sum += w->save->damage[j].total;
            w->life = w->lifeMax - sum;
        } else
            w->life = w->lifeMax;
        /* Keep both reloads live through the life calculation. */
        ASM_BARRIER("" : : "r"(h), "r"(e));
        initFadeParam(w->fade, 1.0f);
    }
    {
        /* Keep the six float loads in argument order after the count load. */
        register float b0 REGPIN("$f12") = w->param->blood[0];
        register float b1 REGPIN("$f13") = w->param->blood[1];
        register float b2 REGPIN("$f14") = w->param->blood[2];
        register float b3 REGPIN("$f15") = w->param->blood[3];
        register float b4 REGPIN("$f16") = w->param->blood[4];
        register float b5 REGPIN("$f17") = w->param->blood[5];

        w->blood = effect_blood_init((void *)part, w->param->bloodNum, b0, b1, b2, b3, b4, b5);
    }
    /* The caller passes the character even though the callee ignores it. */
    effectClearDamageWork(obj);
    init_weakpoint_effect();
    BossSprStatusBegin();
    {
        int j;
        for (j = 0; j < w->effectNum; j++)
            w->effectObj[j] = 0;
    }
    shareBossLife(w, entry);
    bosslifebar_resethp(w->lifeMax, w->life);
    w->absoluteDeath = 0;
    w->deadMotionLoaded = 0;
    return w;
}

/* Starts the looped effect p on its node. Returns it, or 0 when it ends by itself. */
static void *startBossLoopEffect(void *obj, BossEffect *p)
{
    char work[0x40];
    V4 pos;
    V4 t;
    LWSSetup s;
    char *def = dldResolve(&p->loopLws);
    void *seq;
    int node;

    if (def != 0) {
        node = GetSkeletonFocusNode(&p->node);
        {
            float z = p->z;
            float y = p->y;
            float x = p->x;
            t.x = x;
            t.y = y;
            t.z = z;
            t.w = 1.0f;
            pos = t;
        }
        SetGeometryPointerNodePosState(work, obj, node, &IdentityQuaternion, &pos);
        s.def = def;
        s.part = rootPtn;
        s.geo = work;
        s.xC = 0;
        s.x10 = 0;
        s.x14 = 0;
        s.obj = obj;
        s.func = 0;
        s.x20 = 0;
        s.x24 = 1;
        s.x28 = -1;
        seq = CreateScriptAnimationSequence(&s);
        _SCRStartLWS(seq, -1, *(int *)(def + 0x1C), 0);
        if (!GetAnimationDefObjLeaveType(*(int *)(def + 0x1C)))
            seq = 0;
        return seq;
    }
    return 0;
}

/* Runs the effects of the motion being played: those whose frame lies between the last frame and this one. */
static int execBossMotionEffects(float *local, BossWork *w, float *root)
{
    V4 pos;
    V4D rp;
    V4 t;
    char work[0x40];
    void *obj = isysGetThisSubThread();
    char *cls = GetCharacterClass(obj);
    BossEffect *arr = w->effects;
    int i;

    for (i = 0; i < w->effectNum; i++) {
        if (w->motion == dldResolve(&arr[i].motion)) {
            BossEffect *p = &arr[i];
            int node;
            t.x = p->x;
            t.y = p->y;
            t.z = p->z;
            t.w = 1.0f;
            rp = *(V4D *)&t;
            node = GetSkeletonFocusNode(&p->node);
            *(s128 *)&pos = *(s128 *)(*(char **)(cls + 0x15C) + node * 64 + 0x30);
            iosApplyRotMatrix(&rp, *(char **)(cls + 0x15C) + node * 64, &rp);
            vu0_add3(&pos, &pos, &rp);
            if (w->prevFrame <= p->start && p->start < w->frame) {
                int o = (int)startBossLoopEffect(obj, p);
                if (o != 0 && w->effectObj[i] != 0)
                    isysRequestDeleteObj((void *)w->effectObj[i]);
                w->effectObj[i] = o;
            }
            if (w->prevFrame <= p->end && p->end < w->frame) {
                if (w->effectObj[i] != 0) {
                    isysRequestDeleteObj((void *)w->effectObj[i]);
                    w->effectObj[i] = 0;
                }
            }
            if (w->prevFrame <= p->playFrame && p->playFrame < w->frame) {
                char *r = dldResolve(&p->playLws);
                *(s128 *)&t = *(s128 *)&pos;
                _SCRPlayLWS((int)r, &t, &IdentityQuaternion, obj);
            }
            if (w->prevFrame <= p->cameraFrame && p->cameraFrame < w->frame) {
                SetGeometryPointerGlobalState(work, (char *)((ObjCharacter *)cls)->nodeQuats + node * 16, &pos);
                boot_camera_lws_animation(dldResolve(&p->cameraLws), work, 0, 0, 0, 0.0f);
            }
        }
    }
    return -1;
}

/* Damage of an attack of the given type on part, and the share of its life the attack can take (rate). */
static float calcBossAttackDamage(void *chara, BossPart *part, int type, float *rate)
{
    float damage = 0.0f;
    float r = damage;

    switch (type) {
    case 5:
        damage = part->swordRate;
        damage *= getPlayerMaxGripRatio();
        if (GetDamageClass(chara)->directDamage == 2.0f)
            damage *= 0.5f;
        else if (GetDamageClass(chara)->directDamage == 3.0f)
            damage *= 3.0f;
        r = 1.0f;
        break;
    case 0:
        damage = part->swordRate;
        damage *= getNowPowerRatio();
        if (GetDamageClass(chara)->directDamage == 2.0f)
            damage *= 0.5f;
        else if (GetDamageClass(chara)->directDamage == 3.0f)
            damage *= 3.0f;
        r = 1.0f;
        break;
    case 2:
        damage = part->rateC;
        r = 0.8f;
        break;
    case 4:
        damage = part->rate10;
        r = 0.8f;
        break;
    case 3:
        damage = 0.0f;
        r = damage;
        break;
    case 1:
        damage = part->bowRate;
        if (GetDamageClass(chara)->directDamage > 0.0f)
            damage *= 0.5f;
        r = 0.2f;
        break;
    case -1:
        damage = part->swordRate;
        r = 1.0f;
        break;
    }
    *rate = r;
    return damage * gStatGetPlayerAccessoriesDamgeRaitoToBoss();
}

/*
 * Applies the hit on part. Attacks of types 1, 2 and 4 cannot take the life below their share, and types 0 and 5 use up
 * the attack power. Signals the boss's death when no life is left. Returns the life.
 */
static float applyBossDamage(void *obj, BossWork *w, BossPart *part, BossDamage *d)
{
    int type = GetDamageClass(obj)->directPower;
    float zero = 0.0f;
    float hp = w->life;

    if (zero < hp) {
        float dmg;
        float diff = part->life - d->total;
        float max = w->lifeMax;
        float ratio;
        float lim;
        float tmp;
        float r;

        r = calcBossAttackDamage(obj, part, type, &tmp);
        ratio = hp / max;
        dmg = part->life * r;
        lim = part->life * (1.0f - tmp);
        if (lim < diff) {
            if ((part->weak & WEAK_POINT_MASK) != 0 || 0.4f < ratio) {
                float t = diff - lim;
                if (!(dmg < t))
                    dmg = t;
            } else {
                dmg = zero;
            }
        } else {
            dmg = zero;
        }
        if (type == 2 || type == 4 || type == 1) {
            float one = 1.0f - tmp;
            if (ratio <= one) {
                dmg = 0.0f;
            } else if ((hp - dmg) / max <= one) {
                dmg = hp - max * one;
            }
        }
        if (type == 5 || type == 0)
            resetAttackPower();
        d->now = dmg;
        d->total = d->total + dmg;
        ASM_BARRIER_VOLATILE(""); /* keeps the absoluteDeath load after the stores */
        if (w->absoluteDeath != 0 && (type == 5 || type == 0)) {
            float t = part->life - d->total;
            if (0.0f < t) {
                d->now = dmg + t;
                d->total = part->life;
            }
        }
        {
            float sum = 0.0f;
            int n = w->partNum;
            if (n > 0) {
                BossDamage *p = w->save->damage;
                do {
                    sum += p->total;
                    p++;
                } while (--n);
            }
            hp = w->lifeMax - sum;
        }
    }
    w->life = hp;
    if (hp <= 0.0f) {
        w->life = 0.0f;
        GetLayoutClass(obj)->dead = 1;
        playerEnableDeath = 0;
        scriptIntrSignal(ScrIntrDef_DEAD_BOSS);
    }
    return w->life;
}

/*
 * Runs the boss work before the boss's own script: effects of the motion, the hit it took (life, blood and sounds) and
 * the glow of the weak and trigger points. Starts the death when no life is left.
 */
void SCRExecBossPreProcess(BossWork *w)
{
    Vec4 root;
    Vec4 root2;
    Vec4 local;
    Vec4 pos;
    u64 attr[2];
    u64 attr2[2];
    void *obj;
    void *player;
    int i;
    int n;

    obj = isysGetThisSubThread();
    player = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    MotSpdCtrl_SetParam(B_0018A660,
                        GetAnimationClass(obj)->motion != 0 ? GetAnimationClass(obj)->motion->speedParams : 0);
    MotSpdCtrl_Update(B_0018A660, obj);
    {
        int j;
        int m = w->partNum;
        for (j = 0; j < m; j++)
            w->save->damage[j].now = 0.0f;
    }
    {
        MotionState *state = (MotionState *)((ObjCharacter *)GetCharacterClass(obj))->anim;
        w->motion = (char *)state->motion;
        w->frame = state->frame;
        w->prevFrame = state->prevFrame;
    }
    if (player == 0)
        return;
    SCRGetRoot(root, obj);
    SCRGetRoot(root2, player);
    execBossMotionEffects(local, w, root2);
    w->time += gcGlobalVar.gameDelta;
    if (gcGlobalVar.pause == 0)
        effect_blood_frame(w->blood, *(int *)(*GetLayoutClass(obj)->model + 0x1C));
    if (GetDamageClass(obj)->state == 3) {
        GetGeometryPointerSurfaceAttribute(attr, GetDamageClass(obj)->hit);
        if (attr[0] & 8) {
            int j;
            int m;
            int kind;
            u64 hit;
            register float dmg REGPIN("$f21");

            GetGeometryPointerSurfaceAttribute(attr2, GetDamageClass(obj)->hit);
            m = w->partNum;
            hit = attr2[0] & 0x3F0;
            kind = GetDamageClass(obj)->directPower;
            for (j = 0; j < m; j++) {
                BossSave *sv = w->save;
                BossPart *pp;
                BossDamage *tp;

                pp = &w->parts[j];
                sv->damage[j].now = 0.0f;
                tp = &sv->damage[j];
                if (hit == pp->attr) {
                    float rest = w->life;
                    applyBossDamage(obj, w, pp, tp);
                    {
                        register float now REGPIN("$f1") = w->life;

                        if (now < rest && kind != 1)
                            MotSpdCtrl_Start(B_0018A660, obj PS2_IMPLICIT(, 0, 0)); /* unused */
                    }
                    goto found;
                }
            }
            j = -1;
        found:
            if (j >= 0) {
                dmg = w->save->damage[j].now;
                if (GetDamageClass(obj)->directPower != 3) {
                    if (dmg > 0.0f) {
                        register float t REGPIN("$f20") = w->parts[j].life;

                        effectSetDamageWork(dmg, obj);
                        t = dmg / t;
                        ASM_BARRIER("" : "+f"(t));
                        effect_blood_set(obj, w->blood, t);
                        GetGeometryPointerPosition(pos, GetDamageClass(obj)->hit);
                        if (BossStatus_EEL == bossStatGetActiveBoss()) {
                            void *h;

                            if (dmg <= ScrParam_bloodSDamage[1]) {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_S_IN, obj);
                                watchEffectLeaveWater(h, ScriptAnimationObjDef_EEL_BLOOD_S_OUT);
                            } else if (dmg <= ScrParam_bloodMDamage[1]) {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_M_IN, obj);
                                watchEffectLeaveWater(h, ScriptAnimationObjDef_EEL_BLOOD_M_OUT);
                            } else {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_IN, obj);
                                watchEffectLeaveWater(h, ScriptAnimationObjDef_EEL_BLOOD_OUT);
                            }
                        } else if (dldResolve(&w->parts[j].lws) != 0) {
                            _SCRPlayLWSWithTargetAttackedPoint((int)dldResolve(&w->parts[j].lws), obj);
                        } else if (GetDamageClass(obj)->directPower == 1) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_BOW, obj);
                        } else if (dmg <= ScrParam_bloodSDamage[1]) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_S, obj);
                        } else if (dmg <= ScrParam_bloodMDamage[1]) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_M, obj);
                        } else {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD, obj);
                        }
                        seDelayPlay3DTest(SeList_boss_blow_off, pos, 0x3C);
                    } else {
                        _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_N, obj);
                    }
                }
                if ((GetDamageClass(obj)->directPower == 0 || GetDamageClass(obj)->directPower == 5)
                    && (w->parts[j].weak & WEAK_POINT_MASK) && dmg > 0.0f)
                    _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_P_CRITICAL_CAM_VIB_TRIGGER, obj);
            }
        }
    }
    bosslifebar_sethp(w->life / w->lifeMax);
    n = w->partNum;
    for (i = 0; i < n; i++) {
        BossPart *p = &w->parts[i];
        u64 f = p->weak;
        float *s = &w->save->damage[i].total;
        int k;
        u32 *tp;

        if (f & WEAK_POINT_MASK) {
            float in = getWeakPointEffectIntensity((int)(((long long)f >> 54) - 1));
            if (p->life - *s > 0.0f) {
                p->alpha = in;
            } else {
                if (p->timer < 0.0f) {
                    p->timer = 0.0f;
                    playWeakPointEndSe(obj);
                }
                if (p->timer < 1.0f) {
                    float v;
                    float a = p->alpha + (2.0f - p->alpha) / (1.0f - p->timer) * gcGlobalVar.gameDelta;
                    p->alpha = a;
                    if (a >= 2.0f)
                        v = 2.0f;
                    else
                        v = a;
                    p->alpha = v;
                } else if (p->timer < 2.0f) {
                    p->alpha = 2.0f;
                } else if (p->timer < 3.0f) {
                    float v;
                    float a = p->alpha + (0.0f - p->alpha) / (3.0f - p->timer) * gcGlobalVar.gameDelta;
                    p->alpha = a;
                    if (a <= 0.0f)
                        v = 0.0f;
                    else
                        v = a;
                    p->alpha = v;
                } else {
                    p->alpha = 0.0f;
                }
                p->timer += gcGlobalVar.gameDelta;
            }
            for (k = 0; k < 4; k++) {
                char *b = dldData(&p->tex[k]);
                if (b != 0)
                    texScaleClutAlpha(*(int *)(b + 0xC), p->alpha);
            }
        } else {
            int kind;
            float in;
            int k2;
            if (f == 0xD80000000ULL || f == 0xE00000000ULL || f == 0xE80000000ULL || f == 0xF00000000ULL
                || f == 0xF80000000ULL) {
                kind = 0;
                switch ((long long)f) {
                case 0xD80000000ULL:
                    kind = 0;
                    break;
                case 0xE00000000ULL:
                    kind = 1;
                    break;
                case 0xE80000000ULL:
                    kind = 2;
                    break;
                case 0xF00000000ULL:
                    kind = 3;
                    break;
                case 0xF80000000ULL:
                    kind = 4;
                    break;
                }
                in = getTriggerPointEffectIntensity(kind);
                for (tp = p->tex, k2 = 0; k2 < 4; k2++, tp++) {
                    char *b = dldData(tp);
                    if (b != 0)
                        texScaleClutAlpha(*(int *)(b + 0xC), in);
                }
            }
        }
    }
    if (w->life <= 0.0f || bosslifebar_display() == 0) {
        if (w->deadMotionLoaded == 0) {
            checkDeadMotionLoadByScriptDataSystem(obj);
            w->deadMotionLoaded = 1;
        }
        SCRCharaDead(obj);
        end_weakpoint_effect();
    }
}

typedef struct { long long x, y; } Pair;

static inline void mkMat(float *mat, float *q)
{
    register float *m REGPIN("$4") = mat;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(q);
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
                             : "+r"(m) : "r"(q) : "memory");
#endif
}

static inline void xformPos(float *mat, float *v)
{
    register float *w REGPIN("$2") = v;
    register float *m REGPIN("$3") = mat;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(w);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(14, EE_ADDR(o0, 0x0));
        vu0_load(15, EE_ADDR(o0, 0x10));
        vu0_load(16, EE_ADDR(o0, 0x20));
        vu0_load(17, EE_ADDR(o0, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o1, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%0)\n"
                             "lqc2 vf15, 0x10(%0)\n"
                             "lqc2 vf16, 0x20(%0)\n"
                             "lqc2 vf17, 0x30(%0)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "sqc2 vf10, 0x0(%1)\n"
                             : : "r"(m), "r"(w) : "memory");
#endif
}

static inline void vecSubSub(float *out, float *a, float *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(out), "r"(a), "r"(b) : "memory");
#endif
}

/*
 * Moves obj to the nearest dead geometry, or to the nearest point in one when point is set, and parents it to the
 * ground there.
 */
static inline int jumpNearest(void *obj, int point)
{
    struct { Vec4 q; Vec4 pos; char buf[0x50]; Vec4 a1; Vec4 a2; Vec4 mat[4]; Vec4 vd0; union { Pair p; float f[4]; } ve0; } L;
    ObjCharacter *chr;
    float *pos;

    if (getDeadPosAndQuaternion(obj, (char *)GetSCRCharaAIWorkPtr(obj) + 0x10, pos = L.pos, L.q, point, 600.0f) != 0) {
        chr = GetCharacterClass(obj);
        ForceUnparentLayoutObj(obj);
        ResetCharacterClassIKInfo(chr);
        ResetCharacterClassDynamicsElement(chr);
        ResetCharacterClassPositionMemoryInfo(chr);
        SetObjectGeo(obj, L.q, pos);
        memset(&L.ve0, 0, 0x10);
        L.ve0.f[1] = chr->finderRadius;
        ((Pair *)L.vd0)->y = L.ve0.p.y;
        ((Pair *)L.vd0)->x = L.ve0.p.x;
        mkMat((float *)L.mat, L.q);
        {
            register float *m3 REGPIN("$3") = L.mat[3];
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(m3);
                vu0_store(EE_ADDR(o0, 0x0), 0);
            }
#else
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m3) : "memory");
#endif
        }
        xformPos((float *)L.mat, L.vd0);
        vu0_add3(L.a1, pos, L.vd0);
        vecSubSub(L.a2, pos, L.vd0);
        {
            char *p = L.buf;
            if (ClipCollisionDirect(p, L.a1, L.a2, (int)chr->finderGroups + chr->type * 4) != 0)
                ParentLayoutObj(obj, p);
        }
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    }
    return 0;
}

int SCRJumpNearestDeadGeometry(void *obj)
{
    return jumpNearest(obj, 0);
}

int SCRJumpNearestPointUsingDeadGeometry(void *obj)
{
    return jumpNearest(obj, 1);
}

static inline BossPart *findPart(void *obj, int attr)
{
    BossPart *p = 0;
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int i;

    attr &= 0x3F0;
    for (i = 0; i < w->partNum; i++) {
        if (attr == w->parts[i].attr) {
            p = &w->parts[i];
            break;
        }
    }
    return p;
}

static inline BossDamage *findDamage(void *obj, int attr)
{
    BossDamage *d = 0;
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int i;

    for (i = 0; i < w->partNum; i++) {
        if (attr == w->parts[i].attr) {
            d = &w->save->damage[i];
            break;
        }
    }
    return d;
}

static inline BossPart *findWeakPart(void *obj, u64 weak)
{
    BossPart *p = 0;
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int i;

    for (i = 0; i < w->partNum; i++) {
        if (weak == w->parts[i].weak) {
            p = &w->parts[i];
            break;
        }
    }
    return p;
}

static inline BossDamage *findWeakDamage(void *obj, u64 weak)
{
    BossDamage *d = 0;
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int i;

    for (i = 0; i < w->partNum; i++) {
        if (weak == w->parts[i].weak) {
            d = &w->save->damage[i];
            break;
        }
    }
    return d;
}

/* The share of its life a part has left. */
static inline float lifeRatio(BossPart *p, BossDamage *d)
{
    if (p != 0) {
        float zero = 0.0f;

        if (p->life != zero)
            return (p->life - d->total) / p->life;
        return zero;
    }
    return 0.0f;
}

float getBossPartsLifeRatio(void *obj, int attr)
{
    BossPart *p = findPart(obj, attr);
    BossDamage *d = findDamage(obj, attr & 0x3F0);

    return lifeRatio(p, d);
}

float getBossWeakLifeRatio(void *obj, u64 weak)
{
    BossPart *p = findWeakPart(obj, weak);
    BossDamage *d = findWeakDamage(obj, weak);

    return lifeRatio(p, d);
}

void SCRSetCharaMotionPlaySpeedRatio(void *obj, float speed)
{
    MotSpdCtrl_SetSpeed(B_0018A660, obj, speed);
}

void SCRReleaseBossWork(BossWork *w)
{
    int i;
    int j;

    bosslifebar_sethp(0.0f);
    if (w->blood != 0) {
        effect_blood_free(w->blood);
        w->blood = 0;
    }
    end_weakpoint_effect();
    for (i = 0; i < w->effectNum; ++i) {
        void *effect = (void *)w->effectObj[i];

        if (effect != 0)
            isysRequestDeleteObj(effect);
    }
    for (j = 0; j < w->effectNum; ++j)
        w->effectObj[j] = 0;
    BossSprStatusEnd();
}

EE_LONG SCRGetBossCollisionAttribute(void *obj)
{
    union {
        s128 q;
        EE_LONG l[2];
    } attr;

    GetGeometryPointerSurfaceAttribute(&attr, GetDamageClass(obj)->hit);
    return attr.l[0];
}

/* The damage the part has taken, or -1 when there is no such part. */
float SCRGetBossPartsDamage(BossWork *w, int attr)
{
    int n = w->partNum;
    int i;

    for (i = 0; i < n; i++) {
        if (attr == w->parts[i].attr)
            return w->save->damage[i].total;
    }
    return -1.0f;
}

/* Whether weak point n of the active boss has a texture. */
int chkBossWeakTexExist(int n)
{
    void *boss = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    BossWork *w;
    int i;

    if (boss == 0)
        return 0;
    w = GetSCRCharaAIWorkPtr(boss)->boss;
    for (i = 0; i < w->partNum; i++) {
        if (w->parts[i].weak == (EE_LONG)(n + 1) << 54)
            return dldData(&w->parts[i].tex[0]) != 0;
    }
    return 0;
}

/* The same for trigger point n. */
int chkBossTrigTexExist(int n)
{
    void *boss = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    EE_LONG key = ((EE_LONG)n + 0x1B) << 31;
    BossWork *w;
    int i;

    if (boss == 0)
        return 0;
    w = GetSCRCharaAIWorkPtr(boss)->boss;
    for (i = 0; i < w->partNum; i++) {
        if (key == w->parts[i].weak)
            return dldData(&w->parts[i].tex[0]) != 0;
    }
    return 0;
}

/* Whether trigger point n of the active boss is off. */
int chkBossTrigTurnOff(int n)
{
    void *boss = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    EE_LONG key = ((EE_LONG)n + 0x1B) << 31;
    BossWork *w;
    int i;

    if (boss == 0)
        return 0;
    w = GetSCRCharaAIWorkPtr(boss)->boss;
    for (i = 0; i < w->partNum; i++) {
        if (key == w->parts[i].weak)
            return execCondition(boss, &w->parts[i].condition);
    }
    return 1;
}

BossWork *SCRGetBossWork(void *obj)
{
    return GetSCRCharaAIWorkPtr(obj)->boss;
}

BossDef *SCRGetBossTypeDef(void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;

    if (w == 0)
        return 0;
    return w->def;
}

void setBossAbsoluteDeath(void *obj)
{
    GetSCRCharaAIWorkPtr(obj)->boss->absoluteDeath = 1;
}

int SCRGetBossPartsDamageNum(void *obj)
{
    return GetSCRCharaAIWorkPtr(obj)->boss->partNum;
}

BossPart *SCRGetBossPartsDamageFromIndex(void *obj, int index)
{
    return &GetSCRCharaAIWorkPtr(obj)->boss->parts[index];
}

BossPart *SCRGetBossPartsDamageFromColAttr(int attr, void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int n = w->partNum;
    BossPart *ret = 0;
    int i;

    attr &= 0x3F0;
    for (i = 0; i < n; i++) {
        if (attr == w->parts[i].attr) {
            ret = &w->parts[i];
            break;
        }
    }
    return ret;
}

BossDamage *SCRGetBackStageBossPartsDamageFromColAttr(int attr, void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int n = w->partNum;
    BossDamage *ret = 0;
    int i;

    attr &= 0x3F0;
    for (i = 0; i < n; i++) {
        if (attr == w->parts[i].attr) {
            ret = &w->save->damage[i];
            break;
        }
    }
    return ret;
}

int SCRGetBossWeakPointIndexFromColAttr(u64 weak, void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int n = w->partNum;
    int ret = -1;
    int i;

    for (i = 0; i < n; i++) {
        if (weak == w->parts[i].weak) {
            ret = i;
            break;
        }
    }
    return ret;
}

float SCRGetBossWeakPointAngleFromIndex(void *obj, int index)
{
    return GetSCRCharaAIWorkPtr(obj)->boss->parts[index].angle;
}

float getBossPartsCurDamage(void *obj, int attr)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    BossDamage *d = 0;
    int i;

    attr &= 0x3F0;
    for (i = 0; i < w->partNum; i++) {
        if (attr == w->parts[i].attr) {
            d = &w->save->damage[i];
            break;
        }
    }
    if (d != 0)
        return d->now;
    return 0.0f;
}

float getBossWeakCurDamage(void *obj, u64 weak)
{
    BossDamage *d = findWeakDamage(obj, weak);

    if (d != 0)
        return d->now;
    return 0.0f;
}

/* Whether an attack of the given type on part would kill the boss; the same sums as applyBossDamage. */
int IsBossDeathNextAttack(void *chara, BossWork *w, BossPart *part, float *damage, int type)
{
    float hp = w->life;
    float max, diff, ratio, lim, dmg, r, t;
    float rate;

    if (hp <= 0.0f) {
        return 0;
    }
    if (!(part->weak & WEAK_POINT_MASK)) {
        return 0;
    }
    diff = part->life - *damage;
    max = w->lifeMax;
    r = calcBossAttackDamage(chara, part, type, &rate);
    ratio = hp / max;
    lim = part->life * (1.0f - rate);
    dmg = part->life * r;
    if (lim < diff) {
        if ((part->weak & WEAK_POINT_MASK) || 0.4f < ratio) {
            if (!(dmg < diff - lim)) {
                dmg = diff - lim;
            }
        } else {
            dmg = 0.0f;
        }
    } else {
        dmg = 0.0f;
    }
    if (type == 2 || type == 4 || type == 1) {
        t = 1.0f - rate;
        if (ratio <= t) {
            dmg = 0.0f;
        } else if ((hp - dmg) / max <= t) {
            dmg = hp - max * t;
        }
    }
    if (hp - dmg <= 0.0f) {
        return 1;
    }
    return 0;
}

void SCRExecBossPostProcess(void)
{
}

/* Watches the effect lws and swaps it for def when it leaves the water (effectLeaveWaterThread). */
static int watchEffectLeaveWater(void *lws, int def)
{
    if (lws != 0)
        return createScriptObj(effectLeaveWaterThread, def, rootPtn, 0x1800, 0, 4, lws, 0);
}

BossPart *SCRGetBossPartsDamageFromWeak(u64 weak, void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int n = w->partNum;
    BossPart *ret = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (weak == w->parts[i].weak) {
            ret = &w->parts[i];
            break;
        }
    }
    return ret;
}

BossDamage *SCRGetBackStageBossPartsDamageFromWeak(u64 weak, void *obj)
{
    BossWork *w = GetSCRCharaAIWorkPtr(obj)->boss;
    int n = w->partNum;
    BossDamage *ret = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (weak == w->parts[i].weak) {
            ret = &w->save->damage[i];
            break;
        }
    }
    return ret;
}

/* The life part index has left, as a share of the life of all parts. */
float GetBossPartsDamage(BossWork *w, int index)
{
    return (w->parts[index].life - w->save->damage[index].total) / w->partLifeSum;
}

float GetBossPartsDamagePerParts(BossWork *w, int index)
{
    float life = w->parts[index].life;

    return (life - w->save->damage[index].total) / life;
}

/* Script of watchEffectLeaveWater: plays def on the parent object while it is under water. */
static void effectLeaveWaterThread(int def)
{
    char geo[0x40];
    float y;
    void *lws = 0;
    void *self = isysGetThisSubThread();

    scrRun();
    while (1) {
        void *obj = GetScriptClass(self)->parent;
        float *pos = GetLayoutClass(obj)->pos;

        if (GetWaterSurfacePositionY(&y, pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER], pos[1] + 100.0f, pos[1])) {
            if (lws != 0) {
                isysRequestDeleteObj(lws);
                lws = 0;
            }
        } else if (lws == 0) {
            SetGeometryPointerNodePosState(geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
            lws = _SCRSetupLWS(def, geo, &ZeroPoint, &IdentityQuaternion, self);
            if (lws != 0)
                _SCRStartLWS(lws, -1, 5, 0);
        }
        scrRun();
    }
}
