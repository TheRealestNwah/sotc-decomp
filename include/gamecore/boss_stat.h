#ifndef GAMECORE_BOSS_STAT_H
#define GAMECORE_BOSS_STAT_H

typedef struct {
    char pad0[0x18];
    int flag;
    char pad1[0x8];
    unsigned int layout;
    char pad2[0x8C];
    float hp;
    float grip;
    char pad3[0x30];
} BossStatus;

typedef union {
    struct {
        float x, y, z, w;
    };
    long l[2];
} Vec;

typedef struct {
    float a, b, c;
} Vec3;

/* bossStatSekibanJumpSetHorsePos's vector. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vector;

void bossStatSetActiveBoss(char *boss);
char *bossStatGetFromIconGObj(char *icon, int *idx, int *byArea);
void bossStatStartDemo(void);
void bossStatInitCloudLayout(void);
void bossStatInit(void);
int bossStatLayoutChk(char *b);
void bossStatSetDeadBoss(void *arg0);
BossStatus *bossStatGetDeadBoss(void);
int bossStatChkDeadBoss(void *arg0);
int bossStatGetDeadBossNum(void);
int bossStatBootChk(void);
char *bossStatGetActiveBoss(void);
char *bossStatSrhSheetAliveBoss(void);
void bossStatSekibanJumpSetHorsePos(char *boss);
void bossStatGetBossCloudPos(float *out, float *in);
void bossStatTimeAttackJumpSekiban(int n);

#endif /* GAMECORE_BOSS_STAT_H */
