#ifndef BACK_STAGE_H
#define BACK_STAGE_H

#include "common.h"

/* The layout record copied before applying a saved pose (0x4C bytes). */
typedef struct {
    u32 unk00[6];
    f32 position[3];
    f32 euler[3];
    u32 unk30[7];
} BackStageLayout;

typedef struct {
    u8 unk00[0xE];
    u16 id;
    u32 resource;
} BackStageObject;

#endif /* BACK_STAGE_H */
