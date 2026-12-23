#ifndef MANAGER_SHADOW_H
#define MANAGER_SHADOW_H

/* MANAGER shadow.c: screen-space shadows drawn from a model's shadow volume packet. */

#include "port.h"
#include "common.h"

/* The DMA tag calling a shadow model's vertex data. The char member lets the packet stores alias
   the model fields, so the model stores stay after them, as in the original. */
typedef union {
    struct {
        unsigned EE_LONG tag;
        f32 pad8;
        f32 padC;
        unsigned EE_LONG reg;
        s32 pad18;
        s32 pad1C;
    } s;
    char alias;
} ShadowPacket;

typedef struct {
    char pad0[0x10];
    u32 data; /* address of the vertex data */
    s32 size; /* its size in bytes */
    f32 length;
    ShadowPacket *packet;
} ShadowModel;

void shadowReset(void);
void shadowDraw(void);
void *getShadowIntensity(void);
void *getShadowDebug(void);
void setShadowIntensity(s32 intensity);
f32 GetShadowLength(ShadowModel *model);
s32 shadowGetWorkSize(void);
void shadowModelInit(void *ptn, ShadowModel *model, f32 length);
void shadowModelReInit(ShadowModel *model);
void shadowReInit(void);
void shadowInit(void);
void shadowDisp(void *chain, ShadowModel *model, void *a2, void *a3, s32 a4, void *a5, f32 a6,
                void *soft);
void *getShadowDispFlag(void);

#endif /* MANAGER_SHADOW_H */
