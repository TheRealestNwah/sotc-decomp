#ifndef BACK_STAGE_H
#define BACK_STAGE_H

#include "common.h"
#include "stage_layout.h"

typedef struct {
    u8 unk00[0xE];
    u16 id;
    u32 resource;
} BackStageObject;

#endif /* BACK_STAGE_H */
