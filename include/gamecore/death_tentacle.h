#ifndef GAMECORE_DEATH_TENTACLE_H
#define GAMECORE_DEATH_TENTACLE_H

#include "common.h"

typedef struct { char pad[0x190]; float dt; } GcGlobal;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) TrackVec;

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) ActorVec;

typedef struct { ActorVec r[4]; } Mtx;

typedef union {
    float f[4];
    s128 q;
} Vec4F;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef union {
    struct {
        float x, y, z, w;
    } f;
    s128 q;
} StripVec;

typedef struct {
    char *tbl[2];
    int rows;
    int cols;
    int cur;
} Mesh;

typedef struct {
    float f[4];
} Color __attribute__((aligned(16)));

typedef struct {
    char pad0[0x20];
    union { float f; int i; } uv[4];
    char pad30[0x30 - 0x30];
} Vtx;

typedef struct {
    int f0;
} ScrObj;

typedef struct 
{
  int a;
  int b;
} Pair;

typedef struct {
    Vec4 a; /* 0x0: coefficients of the acceleration */
    Vec4 b; /* 0x10 */
    Vec4 c; /* 0x20 */
    Vec4 startVel; /* 0x30 */
    Vec4 endVel; /* 0x40 */
    Vec4 startPos; /* 0x50 */
    Vec4 endPos; /* 0x60 */
    Vec4 endAccel; /* 0x70 */
    Vec4 pos; /* 0x80: now */
    Vec4 vel; /* 0x90 */
    float duration; /* 0xA0 */
    float elapsed; /* 0xA4 */
    char padA8[0x8];
} Spline;

typedef struct {
    Spline path; /* 0x0 */
    Spline offset; /* 0xB0: of the head from the path */
    Spline offset2; /* 0x160: used after the strand turns away */
    Vec4 lastHead; /* 0x210 */
    Vec4 head; /* 0x220 */
    Vec4 headVel; /* 0x230 */
    int reached; /* 0x240: path points passed on the way back */
    float headStep; /* 0x244: distance moved in the last frame */
    char pad248[0x8];
} Motion;

typedef struct {
    Vec4 pos; /* 0x0 */
    int target; /* 0x10 */
    int pointCount; /* 0x14: of each strand */
    int strandCount; /* 0x18: created */
    int flatCount; /* 0x1C: first strands drawn without meshes */
    int spotCount; /* 0x20: places to start from */
    char *spots; /* 0x24: geometry pointers */
    char pad28[0x8];
    Vec4 interest; /* 0x30: boss interest position */
    int wantedCount; /* 0x40 */
    float *alphas; /* 0x44: one for each point */
    Vtx *vertices; /* 0x48: for the flat strands */
    int meshWorkSize; /* 0x4C */
    int meshCount; /* 0x50 */
    struct Strand *strands; /* 0x54 */
    int ready; /* 0x58 */
    char pad5C[0x4];
} Swarm;

typedef struct Strand {
    int heap; /* 0x0 */
    Swarm *swarm; /* 0x4 */
    int target; /* 0x8 */
    int xC; /* 0xC */
    int flat; /* 0x10 */
    void *meshes[8]; /* 0x14 */
    void *vertices; /* 0x34: when flat */
    int state; /* 0x38 */
    int lastState; /* 0x3C */
    float time; /* 0x40 */
    float stateTime; /* 0x44: length of the state */
    float stateAge; /* 0x48 */
    int done; /* 0x4C */
    Vec4 targetPos; /* 0x50 */
    Vec4 targetVel; /* 0x60 */
    Vec4 *points; /* 0x70: [3] is the width */
    Vec4 *lastPoints; /* 0x74 */
    char pad78[0x4];
    float spacing; /* 0x7C: of the points */
    int x80; /* 0x80 */
    int pointCount; /* 0x84 */
    int taperMoves; /* 0x88 */
    int emerging; /* 0x8C: points still leave the origin */
    int taperIndex; /* 0x90 */
    float taperStart; /* 0x94: narrow before it */
    int outCount; /* 0x98: points outside the origin */
    float taperEnd; /* 0x9C: full width after it */
    Vec4 quat; /* 0xA0 */
    Vec4 origin; /* 0xB0 */
    Vec4 normal; /* 0xC0: of the surface at origin */
    Vec4 center; /* 0xD0: of the swarm */
    Vec4 above; /* 0xE0: 10 above center */
    Vec4 drift; /* 0xF0: random direction */
    Motion motion; /* 0x100 */
    float speed; /* 0x350: of time */
    float lastSpeed; /* 0x354 */
    float pathSpeed; /* 0x358 */
    float offsetSpeed; /* 0x35C */
    float offsetSize; /* 0x360 */
    char pad364[0xC];
    Vec4 interest; /* 0x370 */
    struct Strand *next; /* 0x380 */
    int finished; /* 0x384 */
    char pad388[0x8];
} Strand;

int is_LwsOrientObj(void *arg0);
void CreateDeathTentacle(int target);
int CheckDeathTentacle(void);
int AI_GetDeathTentWorkSize(Swarm *arg0, int arg1);
void GetMeshObjInfo(void *arg0, int arg1, int arg2);
int AI_GetBaseWorkSize(int arg0, int arg1);

#endif
