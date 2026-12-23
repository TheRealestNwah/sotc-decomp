#ifndef MANAGER_CHARACTER_MOTION_H
#define MANAGER_CHARACTER_MOTION_H

/* MANAGER character motion change and animation (src/xff/MANAGER/character_motion.c). */

#include "manager/rootfitting.h"

typedef void (*MotionCallback)(void *);

/* A change from one motion to another. frame below 0: when the motion ends; from 100000: counted from the end. */
typedef struct MotionChange {
    unsigned int motion;
    unsigned int kind;
    unsigned int next;
    float frame;
    float blend;
    int x14;
    int x18;
} MotionChange;

/* A motion definition. The references are DLD handles. */
typedef struct Motion {
    char x0[0x8];
    unsigned int rootDyn;
    char xC[0xC];
    unsigned int x18;
    unsigned int x1C;
    char x20[0x4];
    unsigned int x24;
    unsigned int x28;
    char x2C[0x10];
    float x3C;
    float x40;
    char x44[0x4];
    unsigned int x48;
    unsigned int x4C;
    char resource[4];
    unsigned int sync[2];
    int x5C;
    unsigned int shift;
    char x64[0x4];
    unsigned int flags;
    char x6C[0x8];
    int turnSpeed;
    float turnTime;
    char x7C[0x10];
    int angle;
    char x90[0x4];
    MotionCallback enter[5];
    MotionCallback leave[2];
    char xB0[0x24];
    MotionChange *changes;
    int changeCount;
} Motion;

/* The playing state of one animation; table is its frame table info. */
typedef struct CharAnim {
    Motion *motion;
    Motion *prevMotion;
    float frame;
    float prevFrame;
    float x10;
    float x14;
    float total;
    float rate;
    int ended;
    int x24;
    float stretch;
    float invStretch;
    char table[0x10];
} CharAnim;

/* An addition animation. state: -2 free, -1 ended, 0 and above playing. */
typedef struct AdditionSlot {
    int group;
    CharAnim anim;
    int state;
    char x48[0x8];
    float blendLength;
    float blendRatio;
    char x58[0x28];
} AdditionSlot;

/* The speed range a motion can be shifted in. */
typedef struct MotionShift {
    float rateMin;
    float x4;
    float x8;
    float rateMax;
    float x10;
    float x14;
    float x18;
} MotionShift;

/* The motion change that is about to happen. */
typedef struct MotionPrediction {
    void *request;
    void *orient;
    int valid;
    float wait;
    float frame;
    Motion *next;
    void *kind;
    float blend;
    void (*callback)(void *, int);
    int *callbackArg;
    int early;
} MotionPrediction;

/* A requested motion change. */
typedef struct MotionRequest {
    void *kind;
    void *orient;
} MotionRequest;

/* A script control button callback. */
typedef struct ButtonCallback {
    int button;
    void (*press)(int);
    int pressArgument;
    void (*release)(int);
    int releaseArgument;
    void (*cancel)(int);
    int cancelArgument;
} ButtonCallback;

/* One step of a demo motion sequence. */
typedef struct DemoOrient {
    unsigned int motion;
    float frame;
    float start;
} DemoOrient;

/* A motion orientation. */
typedef struct MotionOrient {
    char x0[0xC];
    int index;
} MotionOrient;

/* What CharacterClass.env points to. */
typedef struct CharEnv {
    char x0[0x10];
    Vec4 x10;
    char x20[0x20];
    Vec4 x40;
    float x50;
    char x54[0xC];
    Vec4 x60;
    char x70[0x1E];
    char x8E;
} CharEnv;

/* What CharacterClass.x1140 points to. */
typedef struct CharTuning {
    char x0[0x138];
    float x138;
} CharTuning;

/* A character object's class data (GetCharacterClass), as far as this file uses it. */
typedef struct CharacterClass {
    char x0[0x30];
    Vec4 velocity;
    char x40[0x80];
    char ground[0x64];
    void *geometry;
    char x128[0x14];
    Vec4 *rootQuat;
    char x140[0x5C];
    CharEnv *env;
    char x1A0[0x20];
    CharAnim anim;
    char x200[0xA0];
    char judgeGroup[4];
    char x2A4[0x24];
    char callbacks[0x40];
    void **additionRequests;
    AdditionSlot *additions;
    char x310[0x48];
    int *x358;
    char x35C[0x4];
    char x360;
    char x361;
    char x362;
    char x363[0x11];
    float x374;
    char x378[0x5C];
    float x3D4;
    char x3D8[0x24];
    int additionCount;
    char x400[0x4];
    float x404;
    char x408[0x28];
    void *lastRequest;
    float requestFrame;
    int x438;
    float x43C;
    char x440[0xE4];
    float x524;
    char x528;
    char x529;
    char x52A;
    signed char x52B;
    char x52C;
    char x52D;
    char x52E[0x8];
    char x536;
    char x537;
    signed char x538;
    char x539[0x3B];
    float x574;
    char x578[0x4];
    int x57C;
    char x580[0x20];
    Vec4 x5A0;
    char x5B0[0x10];
    float savedRate;
    float rateMax;
    float rateMin;
    float x5CC;
    float x5D0;
    float x5D4;
    float x5D8;
    float x5DC;
    signed char x5E0;
    signed char x5E1;
    signed char shiftable;
    char x5E3;
    float x5E4;
    char x5E8[0xC8];
    float x6B0;
    char x6B4[0x1C];
    Vec4 x6D0;
    char x6E0[0x20];
    Vec4 x700;
    char x710[0x10];
    float interpLength;
    float interpRatio;
    float x728;
    float turnRate;
    char x730[0x4];
    float syncRatio;
    float syncLength;
    float x73C;
    float x740;
    float x744;
    char x748[0x8];
    MotionOrient *orient;
    char x754[0x2CC];
    float xA20;
    char xA24[0x2];
    char xA26;
    char xA27;
    char xA28;
    char xA29;
    char xA2A[0x6];
    char rootRot[4];
    char xA34[0x20C];
    signed char requestCount;
    char xC41[0x3];
    MotionRequest request[1];
    char requestHasParam;
    char xC4D[0x3];
    float requestParam;
    int directionMode;
    char xC58[0x8];
    float turnLevel;
    char xC64[0xC];
    Vec4 direction;
    Vec4 rootOffset;
    int playSpeed;
    signed char additionRequestCount;
    signed char windForceMove;
    signed char slip;
    char xC97;
    ButtonCallback pendingButton;
    char xCB4[0x10];
    ButtonCallback activeButton;
    char xCE0[0x20];
    void *source;
    char xD04[0x1C];
    CharAnim syncAnim;
    char xD60[0x20];
    signed char xD80;
    char xD81[0xF];
    unsigned char animMode;
    unsigned char xD91;
    char syncGroup;
    char xD93[0x7D];
    Vec4 xE10;
    char xE20[0x250];
    int x1070;
    char x1074[0xC];
    char demoOrient[0x14];
    DemoOrient *demoStep;
    char x1098[0x8];
    char demoCutFinish;
    char x10A1[0x2B];
    float x10CC;
    char x10D0[0x18];
    unsigned int *x10E8;
    unsigned int *x10EC;
    unsigned int *x10F0;
    char x10F4[0x4];
    unsigned int *x10F8;
    char x10FC[0x44];
    CharTuning *x1140;
} CharacterClass;

void *ForceAcceptMotion(CharacterClass *c, Motion *motion, float frame);
void ResetCharacterClassAnimeFrameTableInfo(CharacterClass *c);
void character_motchange_adjustrootrot(CharacterClass *c, Motion *next, Motion *def, Vec4 *base,
                                       float frame);
void OptimizeMotionOrient(unsigned int *handle);
int SearchSubAnimation(CharacterClass *c, Motion *motion);
void RequestCharacterClassSlip(CharacterClass *c);
void RequestCharacterClassNoClimbableSlip(CharacterClass *c);
void RequestCharacterClassMotionChange(CharacterClass *c, void *kind, void *orient);
void RequestCharacterClassAdditionMotionChange(CharacterClass *c, void *kind);
void RequestCharacterClassMotionChangeWithParam(CharacterClass *c, void *kind, void *orient, float param);
void RequestCharacterClassMotionDirection(CharacterClass *c, Vec4 *direction);
void RequestCharacterClassMotionDirectionByGPTop(CharacterClass *c);
void RequestCharacterClassMotionDirectionByGPTail(CharacterClass *c);
void RequestCharacterClassMotionDirectionByGPAirBalanceDir(CharacterClass *c);
void RequestCharacterClassMotionTurnLevel(CharacterClass *c, float level);
void RequestCharacterClassRootOffset(CharacterClass *c, Vec4 *offset);
void RequestCharacterClassMotionPlaySpeedUp(CharacterClass *c);
void RequestCharacterClassMotionPlaySpeedDown(CharacterClass *c);
void RequestCharacterClassMotionPlaySpeedDown2(CharacterClass *c);
void RequestCharacterClassWindForceMove(CharacterClass *c);
void ResetCharacterClassMotionShiftInfo(CharacterClass *c, Motion *motion, float frame);
int DebugCallCharacterObjMotionLeaveFunc(void *object);
void SetCharacterObjDemoCutFinishFlag(void *object, int flag);
void CancelCharacterClassMotionChange(CharacterClass *c);
float getTurnLimitInterp(float from, float to, float time, float elapsed);
float getRatioFromInterp(float duration, float time);
void PredictMotionChangeState(MotionPrediction *out, void *object, void *kind);
void FinishCharacterObjAllAdditionMotion(void *object);
void *getMotionInterpMode(void);
void *getJumpSpeedLimitEnableFlag(void);
int callEntryFunc(CharacterClass *c, void *object, Motion *motion);
void entrySyncAnim(void *group, void *object, Motion *motion, int slot, float speed);
void SetMotionMinimumSpeed(void *object);
void SetMotionMaximumSpeed(void *object);
void ContinueMotionCurrentSpeed(void *object);
int checkShift(MotionChange *change, MotionPrediction *out, CharacterClass *c, CharAnim *anim);
void SetCharacterObjMotionJumpSpeedLimit(void *object, int limit);
int GetMainAnimation(void *object, float dt);
int GetSubAnimation(void *object, float dt);

#endif /* MANAGER_CHARACTER_MOTION_H */
