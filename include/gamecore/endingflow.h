#ifndef GAMECORE_ENDINGFLOW_H
#define GAMECORE_ENDINGFLOW_H

#include "gamecore/bgm.h"

typedef struct {
    int startTick;
    int endTick;
    int id;
} AdpcmReq;

typedef struct {
    int pending;
    int release;
    int releaseStarted;
    BgmRequest *bgm;
    AdpcmReq req;
} AdpcmEntry;

void st_endingflow(void);
void endingflowStartAdpcmSeq(AdpcmReq *req);
void endingflowTickAdpcmSeq(int tick);
void endingflowEndAdpcmSeq(int flag);
void endingflowDemoEnd(void);
void *endingflow_create_adpcm_tick_proc(void *parent);
void endingflowDecPlayerHpPersent(float ratio);
void endingflowSetTimePlayerHpMax(float time);

#endif /* GAMECORE_ENDINGFLOW_H */
