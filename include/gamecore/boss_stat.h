#ifndef GAMECORE_BOSS_STAT_H
#define GAMECORE_BOSS_STAT_H

#include "port.h"
#include "boss_status.h"

typedef union {
    struct {
        float x, y, z, w;
    };
    EE_LONG l[2];
} Vec;

typedef struct {
    float a, b, c;
} Vec3;

/* bossStatSekibanJumpSetHorsePos's vector. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vector;

void bossStatSetActiveBoss(BossStatus *boss);
BossStatus *bossStatGetFromIconGObj(char *icon, int *idx, int *byArea);
void bossStatStartDemo(void);
void bossStatInitCloudLayout(void);
void bossStatInit(void);
int bossStatLayoutChk(BossStatus *b);
void bossStatSetDeadBoss(BossStatus *boss);
BossStatus *bossStatGetDeadBoss(void);
int bossStatChkDeadBoss(BossStatus *boss);
int bossStatGetDeadBossNum(void);
int bossStatBootChk(void);
BossStatus *bossStatGetActiveBoss(void);
BossStatus *bossStatSrhSheetAliveBoss(void);
void bossStatSekibanJumpSetHorsePos(BossStatus *boss);
void bossStatGetBossCloudPos(float *out, float *in);
void bossStatTimeAttackJumpSekiban(int n);

#endif /* GAMECORE_BOSS_STAT_H */
