#ifndef GAMECORE_HORSE_WORK_H
#define GAMECORE_HORSE_WORK_H

#include "port.h"
#include "script_ctrl_work.h"

/* How the horse treats a wall ahead, by gait. Distances from the horse, angles in degrees. */
typedef struct {
    float avoidDist; /* 0x0: turns away */
    float touchDist; /* 0x4 */
    float stopDist; /* 0x8 */
    float stopAngle; /* 0xC: stops only when it faces the wall this closely */
} HorseWallParam;

/* The horse's settings in the edit data. */
typedef struct {
    float yawDeadZone; /* 0x0: yaw input that counts as steering */
    float wallAngle; /* 0x4: kept from the line along a wall */
    float halfWidth; /* 0x8: of the rays that look for walls */
    float slopeAngle; /* 0xC: a slope met more squarely than this is no wall while running */
    float yawFilter; /* 0x10 */
    float slowDownWait; /* 0x14: without input, before slowing down */
    HorseWallParam runWall; /* 0x18 */
    HorseWallParam trotWall; /* 0x28 */
    HorseWallParam walkWall; /* 0x38 */
    float wallStopDist; /* 0x48: always stops when nearer */
    HorseWallParam runSlipWall; /* 0x4C: walls with two special surface kinds */
    HorseWallParam trotSlipWall; /* 0x5C */
    HorseWallParam walkSlipWall; /* 0x6C */
    float slipWallStopDist; /* 0x7C */
    float groundMaxSpeed[3]; /* 0x80: by the attribute of the ground */
    float standWallDist; /* 0x8C */
    float dashWallDist; /* 0x90 */
    float dashWallAngle; /* 0x94 */
    float touchAngle; /* 0x98 */
    float cancelDist; /* 0x9C: a wall nearer and squarer than this cancels the speed up */
    float cancelAngle; /* 0xA0 */
    float accelWindow; /* 0xA4: for three accelerations to count as repeated */
    float overSpeedRate; /* 0xA8 */
    float repeatAccelTime; /* 0xAC */
} HorseParam;

/* The horse's AI work, which GetSCRCharaAIWorkPtr returns for the horse object. Padding is unnamed, not always
 * unused. */
typedef struct {
    char pad0[0x10];
    SCRDataCtrlWork script; /* 0x10 */
    char interest[0x10]; /* 0x41B0 */
    int lastStepValid; /* 0x41C0: stepValid of the last frame */
    HorseParam *param; /* 0x41C4: settings from the edit data */
    float runTime; /* 0x41C8: time spent running */
    char pad41CC[0x4];
    u_long128 runStartPos; /* 0x41D0 */
    int lastTurn; /* 0x41E0 */
    int turn; /* 0x41E4: away from a wall: 1 right, 2 left */
    float turnTime; /* 0x41E8: time turn has been kept */
    float yawInput; /* 0x41EC: of the last frame */
    float slowDownTime; /* 0x41F0 */
    int semiAutomatic; /* 0x41F4 */
    int trotShiftUp; /* 0x41F8: shift up asked for while trotting */
    int walkShiftUp; /* 0x41FC: the same while walking */
    int avoiding; /* 0x4200: a wall ahead overrides the yaw input */
    int advertise; /* 0x4204 */
    EE_LONG forcedKeys; /* 0x4208: script control bits set for one frame */
    float accelTimes[3]; /* 0x4210: since the last accelerations, or negative */
    float repeatAccelTime; /* 0x421C */
    float life; /* 0x4220: 0 to 100 */
    float wallHeading; /* 0x4224: away from the wall ahead */
    float deathAreaTime; /* 0x4228: time spent on the compulsory death area */
    float escapeTime; /* 0x422C */
    char pad4230[0x4];
    float angleFromPlayer; /* 0x4234: or -1 without a player */
    EE_LONG hitAttr; /* 0x4238: collision attribute of the last ray */
    float stillTime; /* 0x4240 */
    int standMotion; /* 0x4244: SCRHorseStand1 to 5, from 0 */
    void *bridle; /* 0x4248 */
    char pad424C[0x4];
} HorseWork; /* 0x4250 bytes */

#endif /* GAMECORE_HORSE_WORK_H */
