#ifndef SCRIPT_CTRL_WORK_H
#define SCRIPT_CTRL_WORK_H

#include "port.h"
#include "common.h"
#include "object_class.h"

/* What getSCRDataCtrlWork returns: the script data part of a script-controlled character's AI work, 0x10 bytes into
 * what GetSCRCharaAIWorkPtr returns. The char arrays belong to the source files that update them. */
typedef struct {
    char path[0x3CC0]; /* 0x0: user path work (path_work.h) */
    char gaze[0x50]; /* 0x3CC0 */
    char moveCtrl[0x320]; /* 0x3D10: by moveType; type 4 has its bird part at +0xB0 */
    char perception[0x48]; /* 0x4030 */
    void *player; /* 0x4078: player object, 0 until it is loaded */
    ObjLayout *playerLayout; /* 0x407C */
    float playerDistXZ; /* 0x4080 */
    float playerDist; /* 0x4084 */
    char pad4088[0x8];
    int moveType; /* 0x4090: -1 none, 0 fast leg, 1 slow leg, 2 bird, 3 worm, 4 slow leg and bird, 5 bird 2, 6 horse */
    int modeShifted; /* 0x4094: mode changed this frame */
    char *oldMode; /* 0x4098 */
    char *mode; /* 0x409C: the script mode (orient) being run */
    char *nextMode; /* 0x40A0 */
    float modeTime; /* 0x40A4: since the mode last changed */
    float orientTime; /* 0x40A8: since the mode last started */
    float volumeTime0; /* 0x40AC */
    int modeStarted; /* 0x40B0: the start motion of the mode has come */
    float random; /* 0x40B4: 0 to 1, new every frame */
    char *orientCheckKey; /* 0x40B8: key held until orientCheckMotion plays */
    void *orientCheckMotion; /* 0x40BC */
    char attack[0x18]; /* 0x40C0 */
    char parentRelate[8]; /* 0x40D8 */
    char hint[0x14]; /* 0x40E0 */
    char angry[0xC]; /* 0x40F4: value at +4 */
    char eye[0x60]; /* 0x4100 */
    int tentacleMotion; /* 0x4160: death motion that releases the tentacles */
    int bossBgm; /* 0x4164 */
    char *demo; /* 0x4168: camera demo being started */
    char *deathMode; /* 0x416C: mode entered when a boss dies */
    int deathControlMode; /* 0x4170 */
    unsigned int *releaseFuncs; /* 0x4174: functions run when the character is released */
    unsigned int *x4178;
    unsigned int *releaseStages; /* 0x417C: stages unloaded when the character is released */
    char *motionList; /* 0x4180: motions loaded for a fight already started */
    char arrowThrust[0xC]; /* 0x4184 */
    EE_LONG insideAttr; /* 0x4190: attribute of the target surface the player is on */
    int startedByFlag; /* 0x4198: fight already started when the object was made */
    char pad419C[0x4];
} SCRDataCtrlWork;

#endif /* SCRIPT_CTRL_WORK_H */
