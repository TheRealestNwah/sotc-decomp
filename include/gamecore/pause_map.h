#ifndef GAMECORE_PAUSE_MAP_H
#define GAMECORE_PAUSE_MAP_H

#include "common.h"

/* GAMECORE map log and pause map menu (src/xff/GAMECORE/pause_map.c). */

void initSavePoint(void);
void deleteSavePoint(void);
void SetMapLogDispMode(int arg0);
int getSprLogWorkSize(void);
void *getSprLogWorkAddress(void);
int getSprLogStatusSize(void);
void *getSprLogStatusAddress(void);
void *getLogLineColorR(void);
void *getLogLineColorG(void);
void *getLogLineColorB(void);
void *getLogLineColorA(void);
void mapLogReset(void);
void createPauseMenuMap(void);
void initPauseMenuMap(void);
void st_pausemenu_load_omake_chara(int *p);
void setLoadMapOffset(int arg0, int arg1, float fparg0, float fparg1);
void mapScript(void *a);
void PauseMapStart(int a);
void execPause(void);
int isInLoadWait(void);
void LoadWaitCancel(int arg0);
void LoadWaitScript(void);

#endif /* GAMECORE_PAUSE_MAP_H */
