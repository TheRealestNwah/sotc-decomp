#ifndef GAMECORE_BOSS_DEAD_SHAMAN_H
#define GAMECORE_BOSS_DEAD_SHAMAN_H

#include "common.h"

/* GAMECORE boss death and boss status scripts, and the ending's shaman script (src/xff/GAMECORE/boss_dead_shaman.c). */

void st_boss_dead(int arg);
int getBossCloudObj(void);
void bossCloudStart(void);
void YattsukeGetSeamlessAreaCenter(float *center, int area);
void rootscripttest(void);
void bossDemoPlayerBreakDownAccept(void);
void bossDemoPlayerBreakDownEnd(void);
void st_boss_status(void);
void nico_shamanStart(void);

#endif /* GAMECORE_BOSS_DEAD_SHAMAN_H */
