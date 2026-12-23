#ifndef BOSS_STATUS_H
#define BOSS_STATUS_H

/* An entry of the SH_BossStatusDEFAULT sheet: one for each boss, in the order they are fought. Fields typed
 * BossRef are dld references, resolved when they are read. Positions are relative to the centre of area. */
typedef unsigned int BossRef;

typedef struct {
    char pad0[0x4];
    float cloudPos[3]; /* 0x04 */
    BossRef cloudLayout; /* 0x10 */
    int number; /* 0x14: counted from 1 */
    int flag; /* 0x18: game flag, set while the boss is alive */
    int bootFlag; /* 0x1C: game flag, set once the boss has started */
    int clearFlag; /* 0x20: game flag set by the return to the shrine, or 0 */
    BossRef layout; /* 0x24: its flag (0x0C) is clear for the active boss only */
    BossRef icon; /* 0x28 */
    BossRef icon2; /* 0x2C */
    BossRef deathMotion; /* 0x30: played until the player may look around */
    BossRef deathStageMotion; /* 0x34: played once deathStage is loaded */
    int deathStage; /* 0x38: stage loaded for the end of the death demo, or 0 */
    BossRef deathEffect; /* 0x3C */
    int x40;
    float mapPos[3]; /* 0x44: on the pause menu's map */
    unsigned int moveHorse : 1; /* 0x50: puts the horse at horsePos for the demo */
    unsigned int option1 : 1;
    unsigned int startCloud : 1;
    unsigned char area; /* 0x51: seamless stage area */
    unsigned char variation; /* 0x52: stage variation */
    char pad53[0x1];
    float playerPos[3]; /* 0x54: at the check point */
    float playerYaw;
    float horsePos[3]; /* 0x64 */
    float horseYaw;
    float shrinePos[3]; /* 0x74: the player after the return to the shrine */
    float shrineYaw;
    float shrineHorsePos[3]; /* 0x84 */
    float shrineHorseYaw;
    int shrineStage; /* 0x94 */
    BossRef shrineBgm; /* 0x98 */
    BossRef shrineSeq; /* 0x9C */
    short shrineStage2Limit; /* 0xA0: shrineStage2 plays while jumphokoraFlag[1] is below it */
    short shrineStage2; /* 0xA2 */
    BossRef shrineSeq2; /* 0xA4 */
    int accessories[3]; /* 0xA8 */
    float hp; /* 0xB4: added to the player's maximum when the boss dies */
    float grip;
    float maxHp; /* 0xBC: the player's maximum in time attack */
    float maxGrip;
    float timeLimit; /* 0xC4: time attack */
    float hardTimeLimit;
    int timeAttackFlag; /* 0xCC: game flag set when a time attack is won */
    BossRef leaveArea; /* 0xD0: time attack ends when the player goes through it */
    BossRef bgm; /* 0xD4 */
    int bgmFlag; /* 0xD8: game flag set as bgm starts, or 0 for no music */
    float nearDist; /* 0xDC: within it the player counts as near the boss */
    BossRef battleArea; /* 0xE0: judge volume */
    BossRef battleAreaPart; /* 0xE4 */
    void *gameObject; /* 0xE8 */
} BossStatus;

#ifdef __MINGW32__ /* the port's Game code target (port/CMakeLists.txt) */
/* The sheet's entries are this far apart: a char after bit-fields shares their word. */
_Static_assert(sizeof(BossStatus) == 0xEC, "Game code needs the PS2's bit-field layout");
#endif

#endif /* BOSS_STATUS_H */
