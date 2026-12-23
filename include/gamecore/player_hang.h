#ifndef GAMECORE_PLAYER_HANG_H
#define GAMECORE_PLAYER_HANG_H

#include "script_ctrl_def.h"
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

/* Where the player holds on (hangPoint in PlayerWork). */
typedef struct {
    int valid; /* 0x0: geo is set */
    char pad4[0xC];
    char geo[0x40]; /* 0x10: geometry pointer to the parent surface */
    char link[0x10]; /* 0x50: in the list of the parent object */
    int grip; /* 0x60: 1 edge, 2 hand */
    char pad64[0xC];
    char edge[0x40]; /* 0x70 */
    char hand[0x40]; /* 0xB0 */
} GripWork;

ScriptCtrlDef *tryToCheckCollision6Dir(void *geo, HangVector *pos, HangVector *vec, char *work,
                                        HangVector *src, HangVector *tbl, void *extra, float off);
void player_updateAttrStatusAndFindHangPosWithFallDown(void *obj, GripWork *work, int noFall);
void player_initHangPointWork(GripWork *w);
void player_resetHangPointWork(GripWork *p);
int checkdist(float *d, void *g);
int attrStatusUpdate(void *a, void *b, void *c);

#endif /* GAMECORE_PLAYER_HANG_H */
