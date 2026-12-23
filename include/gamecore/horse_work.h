#ifndef GAMECORE_HORSE_WORK_H
#define GAMECORE_HORSE_WORK_H

#include "common.h"

/* The horse's AI work, which GetSCRCharaAIWorkPtr returns for the horse object. Padding is unnamed, not always
 * unused. */
typedef struct {
    char pad0[0x10];
    char scriptData[0x41A0]; /* 0x10: what getSCRDataCtrlWork returns */
    char interest[0x10]; /* 0x41B0 */
    int lastStepValid; /* 0x41C0: stepValid of the last frame */
    float *param; /* 0x41C4: settings from the edit data */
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
    long forcedKeys; /* 0x4208: script control bits set for one frame */
    float accelTimes[3]; /* 0x4210: since the last accelerations, or negative */
    float repeatAccelTime; /* 0x421C */
    float life; /* 0x4220: 0 to 100 */
    float wallHeading; /* 0x4224: away from the wall ahead */
    float deathAreaTime; /* 0x4228: time spent on the compulsory death area */
    float escapeTime; /* 0x422C */
    char pad4230[0x4];
    float angleFromPlayer; /* 0x4234: or -1 without a player */
    long hitAttr; /* 0x4238: collision attribute of the last ray */
    float stillTime; /* 0x4240 */
    int standMotion; /* 0x4244: SCRHorseStand1 to 5, from 0 */
    void *bridle; /* 0x4248 */
    char pad424C[0x4];
} HorseWork; /* 0x4250 bytes */

#endif /* GAMECORE_HORSE_WORK_H */
