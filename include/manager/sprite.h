#ifndef MANAGER_SPRITE_H
#define MANAGER_SPRITE_H

#include "port.h"
#include "common.h"

/* Texture description, as far as the sprite code reads it. */
typedef struct {
    u32 pad0 : 16;
    u32 tw : 4;
    u32 th : 4;
    u32 pad24 : 8;
} SpriteTexSize;

typedef struct {
    char pad0[0x1C];
    SpriteTexSize size;
} SpriteTexInfo;

typedef struct {
    char pad0[0x20];
    SpriteTexInfo *info;
} SpriteTexture;

/* The flags share their word pair with the rotation, which is the lower word. */
typedef struct {
    unsigned EE_LONG lower : 40;
    unsigned EE_LONG mode : 4;
    unsigned EE_LONG source : 2;
    unsigned EE_LONG destination : 2;
    unsigned EE_LONG uvMode : 1;
    unsigned EE_LONG wrapS : 2;
    unsigned EE_LONG wrapT : 2;
    unsigned EE_LONG upper : 11;
} SpriteFlags;

typedef struct {
    SpriteTexture *tex;
    u8 r, g, b, a;
    f32 fade;
    s32 colorMask;
    s32 u0, v0;
    s32 u1, v1;
    f32 s0, t0;
    f32 s1, t1;
    f32 x, y;
    f32 w, h;
    f32 scaleX, scaleY;
    union {
        f32 rotation;
        SpriteFlags flags;
        unsigned EE_LONG bits;
        struct {
            f32 rotation;
            s8 priority;
        } order;
    } u48;
} Sprite;

void spriteInitObject(Sprite *s, SpriteTexture *tex);
void spriteDrawSpriteTexNoSet(Sprite *s, u32 z, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 rotation,
                              f32 alpha);
void spriteDrawSprite(Sprite *s, u32 z, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 rotation,
                      f32 alpha, s32 layer, s32 cell);
s32 setVertexPos(f32 *v, Sprite *s, s32 mode, f32 scaleX, f32 scaleY);
void spriteDrawSpriteUV(Sprite *s, s32 mode, f32 scaleX, f32 scaleY, f32 alpha);
void spriteDrawSpriteST(Sprite *s, s32 mode, f32 scaleX, f32 scaleY, f32 alpha);
void spriteDrawSpriteUV2(Sprite *s, f32 *v, f32 brightness, f32 alpha);
void spriteDrawSpriteST2(Sprite *s, f32 *v, f32 brightness, f32 alpha);
void *spriteCreateObject(void *heap, SpriteTexture *tex);
void spriteDeleteObject(Sprite *s);
void spriteSetPosition(Sprite *s, f32 x, f32 y);
void spriteSetTextureCoordinateST(Sprite *s, f32 u, f32 v, f32 w, f32 h);
void spriteSetTextureCoordinateSTFromUV(Sprite *s, f32 u, f32 v, f32 w, f32 h);
void spriteSetTextureCoordinateUV(Sprite *s, f32 u, f32 v, f32 w, f32 h);
void spriteSetColor(Sprite *s, s32 r, s32 g, s32 b, s32 a);
void spriteSetScale(Sprite *s, f32 x, f32 y);
void spriteSetRotation(Sprite *s, f32 rotation);
void spriteSetBlendMode(Sprite *s, u32 mode, u32 source, u32 destination);
void spriteSetFade(Sprite *s, f32 fade);
void spriteSetPriority(Sprite *s, s8 priority);
void *getSpriteDispFlag(void);

#endif /* MANAGER_SPRITE_H */
