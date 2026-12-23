#ifndef GAMECORE_BASE_MOVE_CTRL_H
#define GAMECORE_BASE_MOVE_CTRL_H

#include "common.h"

/* GAMECORE base move work and collision probes (src/xff/GAMECORE/base_move_ctrl.c). */

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec4;

typedef struct {
    char pad0[0x74];
    int angle;
    float ratio;
} MoveParam;

typedef struct {
    MoveParam *param;
    char pad4[0x18];
    float x1C;
} MoveInfo;

typedef struct {
    char pad0[0x1C0];
    MoveInfo move;
    char pad1E0[0x374 - 0x1E0];
    float x374;
    char pad378[0x524 - 0x378];
    float x524;
    char pad528[0x570 - 0x528];
    float x570;
    float x574;
    char pad578[0x72C - 0x578];
    float x72C;
} Character;

typedef struct {
    int *state;
    int path;
    int obj;
    int passage0;
    int passage1;
    Character *chr;
    int layout;
    MoveInfo *move;
    char pad020[0x80];
    float dt;
    float xA4;
    float xA8;
    float xAC;
    float xB0;
    float xB4;
    float xB8;
} BaseMoveWork;

typedef struct {
    int pad0;
    int area;
    int pad8;
    int start;
    int end;
} PathWork;

typedef union {
    struct {
        float speed;
        int startLine;
        int endLine;
    } s;
    float f;
} MovePathWork;

int calcAttainPosForAttainRange(BaseMoveWork *w, int *turned, void *out, void *rot, Vec4 *target, int level, int wide);
void calcAttainRangeData(char *out, char *in, int flag);
int chkCurveCollision(BaseMoveWork *o, float f12);
int chkEstimatCollisionCore(BaseMoveWork *w, int check, void *target, float range, float angle, float width);
void _setExecBaseMoveWork(void *arg0, int arg1);
void _setStopCtrlModeBaseMoveWork(void *arg0, int arg1);
int _getStopCtrlModeBaseMoveWork(void *arg0);
void _setBackVolumeBaseMoveWork(void *arg0, int arg1);
void _setSlideVolumeBaseMoveWork(void *arg0, int arg1);
int _resetBaseMoveWork(int a, char *p);
int _sendStopKeyMoveWork(void *o, int *w, int slow);
int _compPassagePos(char **p);
int _getExecBaseMoveWork(void *arg0);
void _setAttainFlagBaseMoveWork(int *arg0, int arg1);
void _initBaseMoveTmpWork(int obj, BaseMoveWork *w, int *state, int path);
int analyzeMotionPropertyFromKey2(char *obj, int a1, int a2, int a3, int t0);
void estimateAttainPos2(char *attain, float *out, float time);
float calcTurnTime2(BaseMoveWork *obj, float angle);
float calcMoveTurnAngle2(BaseMoveWork *p, float a);
float calcProgRotRatioForMove2(BaseMoveWork *obj, float t);
float adjustCurveAngleForCollision(void *actor, float angle, float threshold, float distance);
float calcDownSpeedRatio(float height, float gravity, float time);
int getHitPosWayCollision(int path, Vec4 *out, Vec4 *center, float radius);
int moveCtrlClipCollisionDirect(void *a, void *b, void *c, char *w, char *l);
void _initMovePathWork(PathWork *pw, MovePathWork *mw, float speed);
int moveCtrlWallJudgeFunc(void *col, char *w);

#endif /* GAMECORE_BASE_MOVE_CTRL_H */
