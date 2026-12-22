#ifndef GAMECORE_WORM_CTRL_H
#define GAMECORE_WORM_CTRL_H

#include "common.h"

/* GAMECORE worm control: steers a boss with a worm body along its path (src/xff/GAMECORE/worm_ctrl.c). The names of
 * types and fields are descriptive; xNN fields are not understood yet. */

typedef union {
    struct {
        float x, y, z, w;
    } v;
    float f[4];
    int i[4];
    s128 q;
} WormVec;

/* Padded views of the path work, the character class and the layout class. */
typedef struct {
    char pad0[0x20];
    WormVec dir;
    WormVec pos;
    char pad40[0x68];
    int xA8;
    char padAC[4];
    WormVec xB0;
    char padC0[0x20];
    int xE0;
    char padE4[0xC];
    int xF0;
    char padF4[0x2D8];
    float directDist;
    char pad3D0[0x386C];
    float width;
    int x3C40;
} WormPath;

typedef struct {
    char pad0[0x35D];
    signed char onGround;
    char pad35E[0x86];
    float radius;
    char pad3E8[0x18];
    float slopeLimit;
    char pad404[0x10C];
    int rootDyn;
    char pad514[0xA0];
    int avoidObj;
    char pad5B8[0x198];
    int motion;
    char pad754[0x89C];
    int wallHit;
    char padFF4[4];
    char wallAttr[8];
    WormVec wallNormal;
} WormChar;

typedef struct {
    char pad0[0x134];
    WormVec *pos;
    char pad138[4];
    WormVec *quat;
} WormLayout;

/* The control work kept between frames. It starts with the base move work. */
typedef struct {
    int pad0;
    int x4;
    int pad8[2];
    WormVec target;
    int stopMotion;
    int pad24[3];
    int direct; /* heads for the target without a curve */
    float maxDist;
    int pad38[2];
    WormVec aim; /* the point it heads for before the target, in the world */
    int stopping;
    float pathParam;
    float maxSpeed;
    float accel;
    float accelTime;
    float brake;
    float brakeTime;
    float turnTime;
    float turnLimit; /* radians, as the pitch limits */
    float pitchMin;
    float pitchMax;
    float bodyWidth;
    int fallMotion[2];
    float fallGravity;
    float maxFallSpeed;
    float groundFriction;
    float underFriction;
    float speedRate;
    float speed;
    WormVec rot; /* rotation per second */
    float attainSpeed;
    float fallSpeed;
    float attackRange;
    int offsetMode; /* 1 above the target, 2 and 3 above the ground, 4 and 5 at a fixed height */
    float offset;
    float offsetRay;
    int offsetReached;
    float startY;
    int chkKeepHit;
    int grounded;
    int rotColCheck;
    int middleTarget;
    int obstacle;
    int selfEvasionUp;
    int burying;
    int type;
    void *offsetJudge;
} WormCtrl;

/* The work of one update, set up by _initBaseMoveTmpWork. The vectors up to pathPos are in the worm's space. */
typedef struct {
    int pad0;
    WormPath *path;
    void *obj;
    WormVec *target;
    WormVec *next;
    WormChar *chr;
    WormLayout *layout;
    int pad1C;
    WormVec inv[4]; /* world to worm */
    WormVec mat[4];
    char padA0[0x20];
    float range;
    int padC4;
    int curve;
    WormCtrl *ctrl;
    WormVec dir; /* from the path position to the target; dirNext to the next target, dirMid between both */
    WormVec dirMid;
    WormVec dirNext;
    WormVec targetPos;
    WormVec pos;
    WormVec pathPos;
    float turnRatio;
    int pad134[3];
    WormVec front;
    float frontTurn;
    float frontPitch;
    float dirTurn;
    float dirPitch;
    float turnLimit;
    int inRange;
    int falling;
    int pad16C;
} WormMove;

void createWormCtrlWork(void *obj, WormCtrl *ctrl, void *config, void *path);
void updateWormCtrlWork(void *obj, WormCtrl *ctrl, WormPath *path);
void deleteWormCtrlWork(void);
int setAttainSpeedWormCtrlWork(WormCtrl *ctrl, float speed);
void setAttackParamWormCtrlWork(WormCtrl *ctrl, float range);
void setOffsetParamWormCtrlWork(void *obj, WormCtrl *ctrl, int mode, float offset, float ray);
void setRotParamWormCtrlWork(WormCtrl *ctrl, float time, float limit);
void setChkKeepHitWormCtrlWork(WormCtrl *ctrl, int flag);
void setRotColCheckWormCtrlWork(WormCtrl *ctrl, int flag);
void setMiddleTargetWormCtrlWork(WormCtrl *ctrl, int flag);
void setObstacleWormCtrlWork(WormCtrl *ctrl, int flag);
void setSelfEvasionUpWormCtrlWork(WormCtrl *ctrl, int flag);
void setTypeWormCtrlWork(WormCtrl *ctrl, int type);
void setFallGravCoffWormCtrlWork(WormCtrl *ctrl, float gravity);
void setMaxFallSpeedWormCtrlWork(WormCtrl *ctrl, float speed);
void setGroundFrictionCoffWormCtrlWork(WormCtrl *ctrl, float friction);
void setUnderFrictionCoffWormCtrlWork(WormCtrl *ctrl, float friction);
void setWorldPitchLimitWormCtrlWork(WormCtrl *ctrl, float min, float max);
void resetVelocityWormCtrlWork(void *obj, WormCtrl *ctrl);
void setAcceleParamWormCtrlWork(WormCtrl *ctrl, float accel, float time);
void setColOffsetJudgeFunc(WormCtrl *ctrl, void *judge);
int getBuryingWormCtrlWork(WormCtrl *ctrl);

#endif /* GAMECORE_WORM_CTRL_H */
