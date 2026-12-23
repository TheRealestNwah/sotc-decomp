#ifndef GAMECORE_BOSS_WORK_H
#define GAMECORE_BOSS_WORK_H

#include "port.h"
#include "common.h"

/* One part of a boss that can be hit, from the boss's definition. */
typedef struct {
    int attr;         /* surface attribute (bits 0x3F0) that marks the part */
    float swordRate;  /* damage rates by the kind of attack (see calcBossAttackDamage) */
    float bowRate;
    float rateC;
    float rate10;
    float weight;     /* share of the life that the parts without a weak point split */
    float fixedLife;  /* life of a weak point */
    float life;
    u32 lws;          /* effect to play when hit */
    int pad24;
    u64 weak;         /* weak point (bits 54 and 55) or trigger point (from bit 31) */
    float angle;
    char pad34[8];
    float alpha;      /* brightness of the part's textures */
    float timer;      /* seconds since the weak point was used up */
    u32 tex[4];
    u32 condition;    /* turns the trigger point off */
} BossPart;

/* Damage taken by a part; kept in the stage's save area. */
typedef struct {
    float total;
    float now; /* in this frame */
} BossDamage;

typedef struct {
    char pad0[0x24];
    BossDamage damage[1]; /* one per part */
} BossSave;

/* An effect tied to a node of the boss, played at given frames of a motion. */
typedef struct {
    int pad0;
    u32 motion;
    int node;
    float x, y, z;
    float start; /* frames at which the looped effect starts and ends */
    float end;
    u32 loopLws;
    float playFrame;
    u32 playLws;
    float cameraFrame;
    u32 cameraLws;
} BossEffect;

/* The definition a boss's character class points at. */
typedef struct {
    u32 parts[2]; /* normal and hard mode */
    u32 effects;
    u32 params;
} BossDef;

/* Life (normal and hard mode) and blood parameters. */
typedef struct {
    float life[2];
    float blood[6];
    int bloodNum;
} BossParam;

/* Work of the active boss. */
typedef struct {
    BossDef *def;
    BossParam *param;
    int effectNum;
    BossEffect *effects;
    BossPart *parts;
    char *motion; /* the motion being played, its frame and the frame before */
    float frame;
    float prevFrame;
    float time;
    char pad24[0x1C];
    float lifeMax;
    float life;
    int absoluteDeath;
    int pad4C;
    void *blood;
    int partNum;
    int pad58;
    int *effectObj; /* running looped effect of each BossEffect */
    int pad60;
    float partLifeMax;
    float partLifeSum;
    char pad6C[0x64];
    float fade[6];
    BossSave *save;
    int deadMotionLoaded;
} __attribute__((aligned(8))) BossWork;

/* The script AI work of a boss starts with its BossWork. */
typedef struct {
    BossWork *boss;
} BossAIWork;

#define WEAK_POINT_MASK 0xC0000000000000ULL

int SCRGetSizeOfBossWork(void *obj);
BossWork *SCRCharaInitBossWork(int part, void *obj);
void SCRExecBossPreProcess(BossWork *w);
int SCRJumpNearestDeadGeometry(void *obj);
int SCRJumpNearestPointUsingDeadGeometry(void *obj);
float getBossPartsLifeRatio(void *obj, int attr);
float getBossWeakLifeRatio(void *obj, u64 weak);
void SCRSetCharaMotionPlaySpeedRatio(void *obj, float speed);
void SCRReleaseBossWork(BossWork *w);
EE_LONG SCRGetBossCollisionAttribute(void *obj);
float SCRGetBossPartsDamage(BossWork *w, int attr);
int chkBossWeakTexExist(int n);
int chkBossTrigTexExist(int n);
int chkBossTrigTurnOff(int n);
BossWork *SCRGetBossWork(void *obj);
BossDef *SCRGetBossTypeDef(void *obj);
void setBossAbsoluteDeath(void *obj);
int SCRGetBossPartsDamageNum(void *obj);
BossPart *SCRGetBossPartsDamageFromIndex(void *obj, int index);
BossPart *SCRGetBossPartsDamageFromColAttr(int attr, void *obj);
BossDamage *SCRGetBackStageBossPartsDamageFromColAttr(int attr, void *obj);
int SCRGetBossWeakPointIndexFromColAttr(u64 weak, void *obj);
float SCRGetBossWeakPointAngleFromIndex(void *obj, int index);
float getBossPartsCurDamage(void *obj, int attr);
float getBossWeakCurDamage(void *obj, u64 weak);
int IsBossDeathNextAttack(void *chara, BossWork *w, BossPart *part, float *damage, int type);
void SCRExecBossPostProcess(void);
BossPart *SCRGetBossPartsDamageFromWeak(u64 weak, void *obj);
BossDamage *SCRGetBackStageBossPartsDamageFromWeak(u64 weak, void *obj);
float GetBossPartsDamage(BossWork *w, int index);
float GetBossPartsDamagePerParts(BossWork *w, int index);

#endif /* GAMECORE_BOSS_WORK_H */
