#ifndef OBJECT_CLASS_H
#define OBJECT_CLASS_H

#include "port.h"

/* What GetLayoutClass and GetCharacterClass return, as code outside their own files sees it. MANAGER's
 * manager/layoutobj.h and manager/character_class.h have the full types; the names here follow them. A field
 * named xNN is at offset 0xNN and its meaning is unknown. */

/* An object placed in the world. */
typedef struct {
    float pos[4]; /* 0x0 */
    float x10[4]; /* 0x10 */
    float x20[4]; /* 0x20 */
    float vel[4]; /* 0x30 */
    float x40[4]; /* 0x40 */
    float x50[4]; /* 0x50 */
    float localQuat[4]; /* 0x60: relative to the parent */
    float localPos[4]; /* 0x70: relative to the parent */
    float x80[4]; /* 0x80 */
    float scale[4]; /* 0x90: [3] is the largest element */
    float inverseScale[4]; /* 0xA0 */
    float prevInverseScale[4]; /* 0xB0 */
    char parentPoint[0x40]; /* 0xC0: geometry pointer */
    char pad100[0x24];
    int hasParent; /* 0x124 */
    char pad128[0x8];
    char *name; /* 0x130 */
    float *worldPos; /* 0x134 */
    float *lastWorldPos; /* 0x138 */
    float *worldQuat; /* 0x13C */
    void *geo; /* 0x140: sort and display block */
    char *model; /* 0x144 */
    char pad148[0x4];
    void *debugReset; /* 0x14C */
    char pad150[0x1];
    char deleted; /* 0x151 */
    char pad152[0x2];
    float *nodeQuats; /* 0x154 */
    char *matrices; /* 0x158: one matrix a node */
    char pad15C[0x8];
    char *inverseMatrices; /* 0x164 */
    char *lastMatrices; /* 0x168 */
    char pad16C[0x8];
    int collisionWork; /* 0x174: negative while a task creates it */
    void *clothWork; /* 0x178 */
    void *collisionGroup; /* 0x17C */
    int hasCloth; /* 0x180 */
    char *collision; /* 0x184 */
    char pad188[0x8];
    void *release; /* 0x190 */
    void *source; /* 0x194: object whose matrices are shared, or 0 */
    void *lightParent; /* 0x198 */
    char *dynamics; /* 0x19C */
    char pad1A0[0x4];
    void *releaseArg; /* 0x1A4 */
    char *switches; /* 0x1A8 */
    int cameraId; /* 0x1AC: extra camera to use while this is the boss */
    char pad1B0[0x4];
    short nodeCount; /* 0x1B4 */
    char pad1B6[0x2];
    signed char accessSwitch; /* 0x1B8 */
    char pad1B9[0x1];
    signed char flushed; /* 0x1BA */
    signed char collisionEnable; /* 0x1BB */
    unsigned char matrixFlags; /* 0x1BC */
    char pad1BD[0x3];
} ObjLayout;

/* A character: starts with the same fields as ObjLayout. */
typedef struct {
    float pos[4]; /* 0x0 */
    float x10[4]; /* 0x10 */
    float x20[4]; /* 0x20 */
    float vel[4]; /* 0x30 */
    float position[4]; /* 0x40 */
    float x50[4]; /* 0x50 */
    float localQuat[4]; /* 0x60: relative to the parent */
    float localPos[4]; /* 0x70: relative to the parent */
    float x80[4]; /* 0x80 */
    float scale[4]; /* 0x90: [3] is the largest element */
    float inverseScale[4]; /* 0xA0 */
    float prevInverseScale[4]; /* 0xB0 */
    char parentPoint[0x40]; /* 0xC0: geometry pointer */
    char pad100[0x24];
    int hasParent; /* 0x124 */
    char pad128[0x8];
    char *name; /* 0x130 */
    float *worldPos; /* 0x134 */
    float *lastWorldPos; /* 0x138 */
    float *worldQuat; /* 0x13C */
    void *geo; /* 0x140: sort and display block */
    char *model; /* 0x144 */
    char pad148[0x4];
    void *debugReset; /* 0x14C */
    char pad150[0x1];
    char deleted; /* 0x151 */
    char pad152[0x2];
    float *nodeQuats; /* 0x154 */
    char *matrices; /* 0x158: one matrix a node */
    char pad15C[0x8];
    char *inverseMatrices; /* 0x164 */
    char *lastMatrices; /* 0x168 */
    char pad16C[0x8];
    int collisionWork; /* 0x174: negative while a task creates it */
    void *clothWork; /* 0x178 */
    void *collisionGroup; /* 0x17C */
    int hasCloth; /* 0x180 */
    char *collision; /* 0x184 */
    char pad188[0x8];
    void *release; /* 0x190 */
    void *source; /* 0x194: object whose matrices are shared, or 0 */
    void *lightParent; /* 0x198 */
    char *dynamics; /* 0x19C */
    char pad1A0[0x4];
    void *releaseArg; /* 0x1A4 */
    char *switches; /* 0x1A8 */
    char pad1AC[0x8];
    short nodeCount; /* 0x1B4 */
    char pad1B6[0x2];
    signed char accessSwitch; /* 0x1B8 */
    char pad1B9[0x1];
    signed char flushed; /* 0x1BA */
    signed char collisionEnable; /* 0x1BB */
    char pad1BC[0x4];
    char anim[0x40]; /* 0x1C0 */
    char damage[0xA0]; /* 0x200 */
    char judgeGroup[0xC]; /* 0x2A0 */
    void *defaultMotion; /* 0x2AC */
    void *orients; /* 0x2B0 */
    char pad2B4[0x14];
    char callbacks[0x8]; /* 0x2C8 */
    float *motionQuats; /* 0x2D0 */
    char pad2D4[0x4];
    void *motionInverseMatrices; /* 0x2D8 */
    float *blendQuats; /* 0x2DC */
    float *interpQuats; /* 0x2E0 */
    char pad2E4[0x4];
    float *localQuats; /* 0x2E8 */
    float *optionQuats; /* 0x2EC */
    float *optionPositions; /* 0x2F0 */
    char pad2F4[0x8];
    char *optionBools; /* 0x2FC */
    char pad300[0x4];
    void *additionQuats; /* 0x304 */
    void *additionRequests; /* 0x308 */
    void *additions; /* 0x30C */
    void *currentMatrices; /* 0x310 */
    float *currentQuats; /* 0x314 */
    float *syncQuats; /* 0x318 */
    void *ik; /* 0x31C */
    float *ikBlendTime; /* 0x320 */
    float *ikBlendDuration; /* 0x324 */
    float *ikBlendQuats; /* 0x328 */
    void *swing; /* 0x32C */
    char pad330[0x4];
    char *gaze; /* 0x334 */
    float *positionMemory; /* 0x338 */
    char pad33C[0x4];
    float *baseQuats; /* 0x340 */
    void *baseMatrices; /* 0x344 */
    float *baseMatrixQuats; /* 0x348 */
    float *optionWorld; /* 0x34C */
    float *optionLastWorld; /* 0x350 */
    void *skeletonResource; /* 0x354 */
    void *skeleton; /* 0x358 */
    char fallDown; /* 0x35C */
    char fallDownPrev; /* 0x35D */
    char pad35E[0x2];
    signed char motionChanged; /* 0x360: in this frame */
    char pad361[0x1];
    signed char underwater; /* 0x362 */
    char pad363[0xD];
    short type; /* 0x370: 2 player, 3 horse, 4 boss */
    char pad372[0x2];
    float motionRate; /* 0x374 */
    int rootNode; /* 0x378 */
    char pad37C[0x4];
    float rootNodeQuat[4]; /* 0x380 */
    char pad390[0x20];
    float sphere[4]; /* 0x3B0 */
    char pad3C0[0x34];
    unsigned int *params; /* 0x3F4: dld reference to the definition of a boss or the player */
    char pad3F8[0x4];
    int additionCount; /* 0x3FC */
    float wallSlope; /* 0x400: a steeper surface is a wall, in radians */
    char pad404[0x18];
    int gazeCount; /* 0x41C */
    int positionMemoryCount; /* 0x420 */
    char pad424[0xC];
    void *lastRequest; /* 0x430 */
    float requestFrame; /* 0x434 */
    int rootDyn; /* 0x438: MotRootDyn of the motion */
    char pad43C[0x24];
    float baseRoot[4]; /* 0x460 */
    float motionQuat[4]; /* 0x470 */
    char pad480[0x10];
    float rootTurn[4]; /* 0x490 */
    char pad4A0[0x20];
    float finderPos[4]; /* 0x4C0 */
    float finderLastPos[4]; /* 0x4D0 */
    float motionPos[4]; /* 0x4E0 */
    float motionShift[4]; /* 0x4F0 */
    char pad500[0x10];
    void *rootDynamics; /* 0x510 */
    char pad514[0x8];
    int fallDownTime; /* 0x51C */
    char pad520[0x4];
    float motionSpeed; /* 0x524: factor set by scripts */
    char pad528[0x4];
    char callbacksEnabled; /* 0x52C */
    char pad52D[0x1];
    char additionsEnabled; /* 0x52E */
    signed char collisionEnabled; /* 0x52F */
    char pad530[0x3];
    signed char baseMatricesValid; /* 0x533 */
    char pad534[0x9];
    signed char shiftFuncCount; /* 0x53D */
    char pad53E[0x12];
    char shiftFuncs[0x20]; /* 0x550 */
    float rootScale; /* 0x570: of the root movement in a motion */
    float rootTurnScale; /* 0x574: of the root turn in a motion */
    char *motion; /* 0x578 */
    char pad57C[0x4];
    void *sphereArgument; /* 0x580 */
    void *sphereFunc; /* 0x584 */
    char pad588[0x28];
    void *parts[4]; /* 0x5B0 */
    float savedRate; /* 0x5C0 */
    float rateMax; /* 0x5C4 */
    float rateMin; /* 0x5C8 */
    char pad5CC[0x4];
    float rateSlope; /* 0x5D0: slope that changes the motion rate */
    char pad5D4[0xE];
    signed char shiftable; /* 0x5E2 */
    char pad5E3[0x2D];
    int upperEdge; /* 0x610: the surface it is on has an edge above */
    char pad614[0x10];
    float upperEdgeSlope; /* 0x624: degrees, as are the slopes and angles below */
    char pad628[0x48];
    int upperSurface; /* 0x670: the surface it is on has another above */
    char pad674[0x8];
    float upperSurfaceSlope; /* 0x67C */
    char pad680[0x10];
    EE_LONG parentAttr; /* 0x690: attribute of the surface it stands on or holds */
    char pad698[0x1C];
    float surfaceSlope; /* 0x6B4: of the surface it is on */
    float surfaceSlopeMean; /* 0x6B8 */
    float uphillAngle; /* 0x6BC: between its front and the way up the slope */
    float uphillAngleMean; /* 0x6C0 */
    char pad6C4[0xC];
    float parentOffset[4]; /* 0x6D0 */
    char pad6E0[0x30];
    float gazeQuat[4]; /* 0x710 */
    float interpLength; /* 0x720 */
    float interpRatio; /* 0x724 */
    char pad728[0x4];
    float turnRate; /* 0x72C */
    char pad730[0x4];
    float syncRatio; /* 0x734 */
    float syncLength; /* 0x738 */
    char pad73C[0x14];
    int controlMode; /* 0x750 */
    char pad754[0xC];
    char control[0x1F0]; /* 0x760: CharaControl */
    void *controlTarget; /* 0x950 */
    char pad954[0xC];
    void *controlSource; /* 0x960 */
    char pad964[0x64];
    int controlCallBack; /* 0x9C8 */
    int controlBypass; /* 0x9CC */
    char pad9D0[0x60];
    char rootRot[0x20]; /* 0xA30 */
    char turnFrom[0x20]; /* 0xA50 */
    char padA70[0x1C];
    void *xzFitJudge; /* 0xA8C */
    char xzFitJudgeFlag; /* 0xA90 */
    char padA91[0x1F];
    float slide[4]; /* 0xAB0 */
    char secureParent[0x50]; /* 0xAC0 */
    char padB10[0x120];
    int parentPlaneJudge; /* 0xC30 */
    char padC34[0xC];
    signed char requestCount; /* 0xC40 */
    char padC41[0x3];
    char request[0x8]; /* 0xC44 */
    char requestHasParam; /* 0xC4C */
    char padC4D[0x3];
    float requestParam; /* 0xC50 */
    int directionMode; /* 0xC54 */
    char padC58[0x8];
    float turnLevel; /* 0xC60 */
    char padC64[0xC];
    float direction[4]; /* 0xC70 */
    float rootOffset[4]; /* 0xC80 */
    int playSpeed; /* 0xC90 */
    signed char additionRequestCount; /* 0xC94 */
    signed char windForceMove; /* 0xC95 */
    signed char slip; /* 0xC96 */
    char padC97[0x1];
    char pendingButton[0x1C]; /* 0xC98 */
    char padCB4[0x10];
    char activeButton[0x1C]; /* 0xCC4 */
    float step; /* 0xCE0 */
    float inverseStep; /* 0xCE4 */
    char padCE8[0x4];
    char stepValid; /* 0xCEC */
    char padCED[0x13];
    void *syncSource; /* 0xD00 */
    char syncLinks[0xC]; /* 0xD04 */
    char syncLink[0x10]; /* 0xD10 */
    char syncAnim[0x40]; /* 0xD20 */
    float syncPosition[4]; /* 0xD60 */
    float syncShift[4]; /* 0xD70 */
    char padD80[0x10];
    unsigned char animMode; /* 0xD90 */
    char padD91[0x1];
    char syncGroup; /* 0xD92 */
    char padD93[0x6D];
    float finderSphere[4]; /* 0xE00 */
    char padE10[0x10];
    char finder[0x14]; /* 0xE20 */
    float finderRadius; /* 0xE34 */
    int *finderGroups; /* 0xE38: collision groups, by type */
    int finderCount; /* 0xE3C */
    int edgeLinkDB; /* 0xE40 */
    char padE44[0xC];
    char edgeInfo[0x110]; /* 0xE50: ClimbInfo */
    char padF60[0x10];
    char parentInfo[0x60]; /* 0xF70: FloorInfo */
    char interpInfo[0x20]; /* 0xFD0: PinchInfo */
    int touching; /* 0xFF0: another object */
    char padFF4[0x7C];
    int demoMode; /* 0x1070: 1 while a demo moves the character */
    char pad1074[0xC];
    char demoOrient[0x14]; /* 0x1080 */
    void *demoStep; /* 0x1094 */
    char pad1098[0x8];
    char demoCutFinish; /* 0x10A0 */
    char pad10A1[0x6];
    char fallDownLanding; /* 0x10A7 */
    char pad10A8[0x8];
    float fallDownPos[4]; /* 0x10B0 */
    char pad10C0[0x4];
    float waterDepth; /* 0x10C4: under water, from the surface to the ground */
    float waterSurface; /* 0x10C8: its height */
    float waterAboveHead; /* 0x10CC: from the head up to the surface */
    char messageQueue[0x14]; /* 0x10D0 */
    char relationGroup[4]; /* 0x10E4 */
    char pad10E8[0x14];
    void *extraPart[4]; /* 0x10FC */
    void *extraWork[4]; /* 0x110C */
    void *weaponParams[2]; /* 0x111C: ScrParam_player_weapon */
    char pad1124[0x1C];
    char *tuning; /* 0x1140 */
    char pad1144[0x2C];
    int areaCheck; /* 0x1170: only runs while its stage area is loaded */
} ObjCharacter;

/* What a character finds around it each frame. The names are from the labels debug_control.c shows for them. */
typedef struct {
    char pad0[0x20];
    int edge; /* 0x20: found a wall to climb */
    char edgeLink[0x10]; /* 0x24: collision edge */
    float edgeSlope; /* 0x34: degrees */
    float edgeHeight; /* 0x38 */
    char pad3C[0x4];
    char edgePoint[0x40]; /* 0x40: geometry pointer */
    int top; /* 0x80: there is a surface above the edge */
    char pad84[0x8];
    float topSlope; /* 0x8C */
    char pad90[0x8];
    float x98;
    char pad9C[0x4];
    char wallPoint[0x40]; /* 0xA0: geometry pointer */
    char padE0[0xC];
    int wall; /* 0xEC: found a wall */
    EE_LONG wallAttr; /* 0xF0: its surface attribute */
    float wallDistance; /* 0xF8 */
    float wallSlope; /* 0xFC */
    char pad100[0x10];
} ClimbInfo;

typedef struct {
    char point[0x40]; /* geometry pointer */
    char pad40[0xC];
    int found; /* 0x4C */
    char pad50[0x10];
} FloorInfo;

/* Surfaces that squeeze it. */
typedef struct {
    int found;
    float distanceSq;
    float slope; /* degrees */
    char padC[0x4];
    float pos[4]; /* 0x10 */
} PinchInfo;

#endif /* OBJECT_CLASS_H */
