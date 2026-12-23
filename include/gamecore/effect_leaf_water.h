#ifndef GAMECORE_EFFECT_LEAF_WATER_H
#define GAMECORE_EFFECT_LEAF_WATER_H

#include "common.h"

/* GAMECORE rock script, fallen-leaf effect and arrow water ripples (src/xff/GAMECORE/effect_leaf_water.c). */

typedef union { s128 q; float f[4]; } Vec4;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef struct { long a[2]; } L2;

typedef union { char *c; float f; } PU;

typedef union { char *c; int i; float f; } PI;

typedef struct {
    float x, y, z, w;
} V4h __attribute__((aligned(8)));

typedef struct {
    long lo;
    long hi;
} Pair;

typedef struct { float x; int y; float z; int w; } __attribute__((aligned(8))) Ofs;

typedef struct {
    Vec4 color; /* 0x0 */
    float sizeMin; /* 0x10 */
    float sizeMax; /* 0x14 */
    float gustSpeed; /* 0x18 */
    float damping; /* 0x1C */
    float response; /* 0x20: of the speed to the force */
    float returnRate; /* 0x24 */
    int turns; /* 0x28: leaves turn along the force */
    float turnRate; /* 0x2C */
    float drawDist; /* 0x30 */
    float emitDist; /* 0x34: from the camera */
    float emitInterval; /* 0x38: distance moved between bursts */
    float emitBySpeed; /* 0x3C */
    float emitMax; /* 0x40: bursts in a row */
    float emitCount; /* 0x44: particles in a burst */
    float lifeTime; /* 0x48 */
    float fadeIn; /* 0x4C */
    float fadeOut; /* 0x50 */
    float level; /* 0x54 */
    float growAccel; /* 0x58 */
    float growSpeed; /* 0x5C */
    float growSpeedMax; /* 0x60 */
    float emitDecay; /* 0x64 */
    float emitMinSpeed; /* 0x68 */
    float emitSpread; /* 0x6C */
    float rippleX; /* 0x70: arrow offset */
    float rippleZ; /* 0x74 */
} LeafSettings;

typedef struct Particle {
    Vec4 pos; /* 0x0 */
    Vec4 rot; /* 0x10: sine and cosine */
    int active; /* 0x20 */
    float level; /* 0x24 */
    float size; /* 0x28 */
    float growSpeed; /* 0x2C */
    float time; /* 0x30 */
    struct Leaf *owner; /* 0x34 */
    struct Particle *next; /* 0x38: free list */
    char pad3C[0x4];
} Particle;

typedef struct {
    Vec4 pos; /* 0x0 */
    float force; /* 0x10 */
    float radius; /* 0x14 */
    char pad18[0x8];
} LeafNode;

typedef struct {
    int count; /* 0x0 */
    Particle *free; /* 0x4 */
} ParticleList;

typedef struct {
    int nodeCount; /* 0x0 */
    char pad4[0xC];
    LeafNode nodes[7]; /* 0x10: character nodes that push leaves */
    float maxDist; /* 0xF0: of a leaf from home */
    int leafCount; /* 0xF4 */
    int textureCount; /* 0xF8 */
    float sizeMin; /* 0xFC */
    float sizeMax; /* 0x100 */
    float gustSpeed; /* 0x104 */
    float damping; /* 0x108 */
    float response; /* 0x10C */
    float returnRate; /* 0x110 */
    LeafSettings *settings; /* 0x114 */
    int drawnLeaves; /* 0x118 */
    int drawnParticles; /* 0x11C */
    int particleCount; /* 0x120 */
    Particle *freeParticles; /* 0x124 */
    char pad128[0x8];
    Vec4 x130; /* 0x130 */
    Vec4 force; /* 0x140: on the leaf being updated */
    int nextRipple; /* 0x150 */
    char pad154[0xC];
} EffectWork;

typedef struct {
    Vec4 vel; /* 0x0 */
    float time; /* 0x10: until it starts or ends */
    float age; /* 0x14 */
    int on; /* 0x18 */
    char pad1C[0x4];
} LeafGust;

typedef struct Leaf {
    EffectWork *work; /* 0x0 */
    float size; /* 0x4: 0 to 1 */
    float moved; /* 0x8: since the last burst */
    float speed; /* 0xC */
    float alpha; /* 0x10: negative while not drawn */
    int bursts; /* 0x14 */
    float turnSpeed; /* 0x18 */
    float angle; /* 0x1C */
    Vec4 pos; /* 0x20 */
    Vec4 rot; /* 0x30: sine and cosine of angle */
    Vec4 home; /* 0x40 */
    Vec4 vel; /* 0x50 */
    LeafGust gust; /* 0x60: random sideways motion */
} Leaf;

typedef struct {
    EffectWork *work; /* 0x0: the one below */
    Leaf *leaves; /* 0x4: follow this struct */
    Particle *particles; /* 0x8 */
    char padC[0x4];
    EffectWork body; /* 0x10 */
} LeafEffect;

typedef struct {
    char pad0[0x8];
    int settings; /* 0x8: edit data */
    char padC[0x10];
    unsigned int res; /* 0x1C */
    float sizeX; /* 0x20: grid cell */
    float sizeZ; /* 0x24 */
    int countX; /* 0x28 */
    int countZ; /* 0x2C */
    int circle; /* 0x30 */
    float radiusMin; /* 0x34 */
    float radiusMax; /* 0x38 */
    int count; /* 0x3C */
} LeafDef;

typedef struct {
    unsigned int textures; /* 0x0 */
    unsigned int particleTexture; /* 0x4 */
    int particleCount; /* 0x8 */
    unsigned int nodes; /* 0xC */
    float maxDist; /* 0x10 */
} LeafRes;

typedef struct {
    unsigned int node; /* 0x0 */
    int list; /* 0x4: object list whose first object is used */
    float force; /* 0x8 */
    float radius; /* 0xC */
    int always; /* 0x10: also pushes above the leaves */
} LeafResNode;

typedef struct {
    char pad0[0x1C];
    LeafDef *def; /* 0x1C */
    Vec4 pos; /* 0x20 */
} LeafObject;

/* One arrow ripple in the water (B_0018AD70). */
typedef struct {
    int on;
    int prev;
    int layout;
    float t;
    int needsPlace;
} ArrowWater;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0x9C];
    char waterFinder[4];
} GcGlobal;

void SCRRockFall(void *character);
void SCRRockReset(void *character);
void fallenLeafInit(LeafObject *obj);
void fallenLeafMain(LeafObject *obj);
void arrowWaterInit(LeafObject *obj);
void arrowWaterMain(LeafObject *obj);

#endif /* GAMECORE_EFFECT_LEAF_WATER_H */
