#ifndef MANAGER_CHARACTER_SUBGEOMETRY_H
#define MANAGER_CHARACTER_SUBGEOMETRY_H

#include "manager/rootfitting.h"

/* MANAGER character sub geometries and gaze additions (src/xff/MANAGER/character_subgeometry.c). */

typedef struct {
    Vec4 row[4];
} Matrix;

/* A node of a skeleton. offset is its bone from the parent; the links are node indices, below 0 for none. */
typedef struct {
    Vec4 x0;
    Vec4 offset;
    Vec4 x20;
    int child;
    int sibling;
    int parent;
    int x3C;
} BoneNode;

typedef struct {
    int x0;
    int count;
    BoneNode *nodes;
} Skeleton;

/* A motion as far as this file reads it. target and source are DLD handles; resource starts the motion data. */
typedef struct {
    char x0[0x8];
    int target;
    char xC[0x1C];
    int source;
    char x2C[0x8];
    int x34;
    char x38[0x18];
    char resource[4];
} SubMotion;

/* The playing state of a motion. */
typedef struct {
    SubMotion *motion;
    int x4;
    float frame;
    float previousFrame;
} MotionReference;

/* One sub geometry (addition animation) of a character. state: -2 free, below 0 not playing. */
typedef struct {
    int x0;
    MotionReference anim;
    char x14[0x30];
    int state;
    char x48[0xC];
    float blend;
    char x58[0x8];
    Vec4 lastMove;
    Vec4 lastDelta;
} SubSlot;

/* A gaze direction and the motion that poses it. */
typedef struct {
    float x;
    float y;
    char *motion;
    int xC;
} Gaze;

/* What the sub geometries are filtered by. */
typedef struct {
    char x0[0xC];
    int flags;
} SubTarget;

/* A character object's class data (GetCharacterClass), as far as this file uses it. */
typedef struct {
    char x0[0x90];
    Vec4 scale;
    char xA0[0x264];
    Vec4 **lastPose;
    char x308[0x4];
    SubSlot *subs;
    char x310[0x24];
    Gaze *gazes;
    char x338[0x20];
    Skeleton *skeleton;
    char x35C[0xA0];
    int subCount;
    char x400[0x18];
    int x418;
    int gazeCount;
} SubCharacter;

void AddCharacterClassOptionNodeSubGeometry(Vec4 *rot, Vec4 *pos, SubCharacter *chr, MotionReference *node,
                                            int index);
void AddCharacterClassSubGeometries(Vec4 *position, Vec4 *delta, Vec4 *quats, SubCharacter *cls, void *rotation,
                                    SubTarget *target, float scale);
void SetCharacterClassGazeAdditionChannelInfo(SubCharacter *chr, unsigned int *channel, float x, float y);
int GetOptionNodePhysicalNodeId(Skeleton *options, void *motion, int node);
void AddCharacterClassOptionNodeSubGeometries(Vec4 *rot, Vec4 *pos, SubCharacter *character, int index);
int AddSubGeometry(Vec4 *position, Vec4 *delta, Vec4 *quats, MotionReference *reference, Skeleton *skeleton,
                   void *scale, void *rotation, Vec4 *lastMove, Vec4 *lastDelta, Vec4 *lastPose, int adjust,
                   float rootScale, float weight, float blend);
void AddCharacterClassSubGeometriesOfMatrix(void *mats, void *quats, SubCharacter *cls, Skeleton *skeleton,
                                            void *unused, void *rests, SubTarget *target, float scale);
void GetCharacterClassGazeAddMotions(Vec4 *pose, SubCharacter *c);

#endif /* MANAGER_CHARACTER_SUBGEOMETRY_H */
