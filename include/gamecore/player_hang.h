#ifndef GAMECORE_PLAYER_HANG_H
#define GAMECORE_PLAYER_HANG_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
} HangVector;

typedef struct {
    int start;
    int end;
    int slip;
    int grip;
    int checkWall;
    int copyHit;
} HangDef;

typedef struct {
    int pad0;
    int id;
} HangScriptDef;

typedef struct {
    int valid;
    char pad4[0x10 - 4];
    char geo[0x60 - 0x10];
    int grip;
    char pad64[0x70 - 0x64];
    char edge[0xB0 - 0x70];
    char hand[0x60];
} GripWork;

HangScriptDef *tryToCheckCollision6Dir(void *geo, HangVector *pos, HangVector *vec, char *work,
                                        HangVector *src, HangVector *tbl, void *extra, float off);
void player_updateAttrStatusAndFindHangPosWithFallDown(void *obj, char *work, int noFall);
void player_initHangPointWork(char *w);
void player_resetHangPointWork(char *p);
int checkdist(float *d, void *g);
int attrStatusUpdate(void *a, void *b, void *c);

#endif /* GAMECORE_PLAYER_HANG_H */
