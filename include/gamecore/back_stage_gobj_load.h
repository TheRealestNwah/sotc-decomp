#ifndef GAMECORE_BACK_STAGE_GOBJ_LOAD_H
#define GAMECORE_BACK_STAGE_GOBJ_LOAD_H

#include "back_stage.h"

typedef struct {
    f32 position[3];
    f32 euler[3];
} BackStagePose;

typedef struct {
    s32 id;
    BackStagePose transform;
} BackStageSavedPose;

/* backStageInit sets the IDs at 0x00, 0x24 and 0x48 to -1. Only the
 * common prefix is known for the boss save area at 0x48. */
typedef struct {
    BackStageSavedPose pose;
    u32 unk1C[2];
} BackStageSlot;

int backStageGobjLoad(BackStageLayout *dst, BackStageObject *obj, BackStageLayout *src);

#endif /* GAMECORE_BACK_STAGE_GOBJ_LOAD_H */
