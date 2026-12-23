#ifndef MANAGER_CHARACTER_CLASS_H
#define MANAGER_CHARACTER_CLASS_H

/* A MANAGER character object and what it is made of (src/xff/MANAGER/character_class.c). */

#include "port.h"
#include "manager/rootfitting.h"

typedef struct {
    Vec4 r[4];
} Matrix;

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
    unsigned int xC;
    unsigned int x10;
    char x14[0x4];
    unsigned int x18;
    unsigned int x1C;
    char x20[0x4];
    unsigned int x24;
    unsigned int x28;
    char x2C[0x4];
    unsigned int ikEntries;
    int x34;
    char x38[0x4];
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
    char x6C[0x4];
    float x70;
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
    char x70[0x1C];
    char x8C;
    char x8D;
    char x8E;
} CharEnv;

/* What a character's skeleton resource points to. twist is -1 for the nodes below the root. */
typedef struct SkeletonNode {
    char x0[0x38];
    int twist;
    char x3C[0x4];
} SkeletonNode;

/* An option node (a weapon, for example) and where it rests. */
typedef struct OptionNode {
    char x0[0x10];
    Vec4 position;
    Vec4 rotation;
    int x30;
    char x34[0xC];
} OptionNode;

typedef struct Skeleton {
    int x0;
    int nodeCount;
    SkeletonNode *nodes;
    char xC[0x4];
    Vec4 root;
    int optionCount;
    OptionNode *options;
} Skeleton;

typedef struct SkeletonResource {
    char x0[0x20];
    Skeleton *skeleton;
} SkeletonResource;

/* Inverse kinematics state of an option node. */
typedef struct IKInfo {
    char x0[0x40];
    Vec4 position;
    char x50[0x50];
    Vec4 rotation;
    float xB0;
    float xB4;
    float weight;
    float range;
    int xC0;
    char enable;
    char active;
    char xC6[0xA];
} IKInfo;

typedef struct SwingInfo {
    Vec4 x0;
    Vec4 x10;
    Vec4 x20;
    Vec4 x30;
    float x40;
    char x44[0xC];
} SwingInfo;

/* Functions called when a motion starts and ends. */
typedef struct MotionCallbackEntry {
    Motion *motion;
    void (*entry)(void *, Motion *, int, int);
    void (*leave)(void *, Motion *, int, int);
    int arg;
} MotionCallbackEntry;

typedef struct MotionCallbackList {
    int count;
    MotionCallbackEntry *entries;
} MotionCallbackList;

/* A link to the object that a character stands on or holds. */
typedef struct SecureParentInfo {
    char geometry[0x40];
    char link[0xC];
    int valid;
} SecureParentInfo;

typedef struct {
    EE_LONG w[34];
} EdgeInfo;

typedef struct {
    EE_LONG w[12];
} ParentInfo;

typedef struct {
    EE_LONG w[4];
} InterpInfo;

/* A turn left over from a motion change: its axis and angle. */
typedef union {
    EE_LONG w[4];
    struct {
        float axis[4];
        float angle;
    } s;
} TurnInfo;

typedef int SphereFunc(void *, void *, void *, float, void *);
struct CharInitParam;

/* An extra part of a character: how much work memory it needs, and its constructor. */
typedef struct ExtraPart {
    int (*size)(struct CharInitParam *);
    void (*init)(void *, struct CharInitParam *, void *);
} ExtraPart;

/* A character's settings. The references are DLD handles. */
typedef struct CharTuning {
    char pad0[0xA];
    unsigned short xA;
    char padC[0x4];
    unsigned int x10;
    char pad14[0x24];
    unsigned int flags38;
    float drawRange;
    char pad40[0x10];
    int flags50;
    char pad54[0x14];
    float x68;
    float x6C;
    float x70;
    char pad74[0x8];
    float sphereX;
    float sphereY;
    float sphereZ;
    char pad88[0x18];
    float xA0;
    float xA4;
    float xA8;
    char padAC[0x40];
    unsigned int orients;
    char padF0[0x40];
    unsigned int positionMemory;
    unsigned int gaze;
    float x138;
    unsigned int extraParts[4];
    char pad14C[0x8];
    int callbackCount;
    char judgeVolumes[0x4];
} CharTuning;

/* What a character is created from. */
typedef struct CharInitParam {
    char pad0[0x4];
    int nodeCount;
    char pad8[0x24];
    Vec4 *position;
    char pad30[0x4];
    Vec4 *scale;
    char pad38[0x44];
    Motion *motion;
    unsigned short x80;
    char pad82[0x2];
    SkeletonResource *skeleton;
    int x88;
    int rootNode;
    int x90;
    int finderCount;
    int additionCount;
    float x9C;
    float finderRadius;
    float xA4;
    float xA8;
    float xAC;
    float xB0;
    float xB4;
    float xB8;
    float xBC;
    float xC0;
    float xC4;
    float xC8;
    float xCC;
    float xD0;
    int xD4;
    unsigned int *xD8;
    float xDC;
    float xE0;
    int xE4;
    int xE8;
    int startTime;
    char padF0[0x4];
    unsigned int *xF4;
    unsigned int *xF8;
    unsigned int *xFC;
    int x100;
    unsigned int *x104;
    int x108;
    int x10C;
    Motion *defaultMotion;
    char pad114[0x4];
    CharTuning *tuning;
} CharInitParam;

/* A character object's class data (GetCharacterClass). */
typedef struct CharacterClass {
    char pad0[0x30];
    Vec4 velocity;
    Vec4 position;
    char pad50[0x10];
    Vec4 x60;
    Vec4 x70;
    Vec4 rotation;
    Vec4 scale;
    char padA0[0x20];
    char ground[0x64];
    void *geometry;
    char pad128[0x8];
    char *name;
    Vec4 *rootPos;
    Vec4 *rootLastPos;
    Vec4 *rootQuat;
    char pad140[0x4];
    char *x144;
    char pad148[0xC];
    Vec4 *nodeQuats;
    Matrix *nodeMatrices;
    Matrix *x15C;
    Matrix *x160;
    char pad164[0x4];
    Matrix *x168;
    char pad16C[0x30];
    CharEnv *env;
    char pad1A0[0x14];
    short nodeCount;
    char pad1B6[0x6];
    char geometryFlags;
    char pad1BD[0x3];
    CharAnim anim;
    char damage[0xA0];
    char judgeGroup[0xC];
    Motion *defaultMotion;
    void *orients;
    char x2B4;
    char pad2B5[0x3];
    int x2B8;
    int x2BC;
    int x2C0;
    int x2C4;
    MotionCallbackList callbacks;
    Vec4 *motionQuats;
    Vec4 *x2D4;
    Matrix *inverseMatrices;
    Vec4 *blendQuats;
    Vec4 *interpQuats;
    Vec4 *x2E4;
    Vec4 *localQuats;
    Vec4 *optionQuats;
    Vec4 *optionPositions;
    Vec4 *x2F4;
    Vec4 *x2F8;
    char *optionBools;
    void *x300;
    void **additionQuats;
    void **additionRequests;
    AdditionSlot *additions;
    Matrix *currentMatrices;
    Vec4 *currentQuats;
    Vec4 *syncQuats;
    IKInfo *ik;
    float *ikBlendTime;
    float *ikBlendDuration;
    Vec4 *ikBlendQuats;
    SwingInfo *swing;
    char *x330;
    char *gaze;
    Vec4 *positionMemory;
    int *x33C;
    Vec4 *baseQuats;
    Matrix *baseMatrices;
    Vec4 *baseMatrixQuats;
    Vec4 *optionWorld;
    Vec4 *optionLastWorld;
    SkeletonResource *skeletonResource;
    Skeleton *skeleton;
    char fallDown;
    char fallDownPrev;
    char pad35E[0x1];
    char x35F;
    char x360;
    char x361;
    char x362;
    char x363;
    char pad364[0xC];
    short x370;
    short x372;
    float x374;
    int rootNode;
    char pad37C[0x4];
    Vec4 rootNodeQuat;
    Vec4 x390;
    char pad3A0[0x10];
    Vec4 sphere;
    Vec4 x3C0;
    float x3D0;
    float x3D4;
    float x3D8;
    float x3DC;
    float x3E0;
    float x3E4;
    float x3E8;
    float x3EC;
    float x3F0;
    int x3F4;
    char pad3F8[0x4];
    int additionCount;
    float x400;
    float x404;
    void *x408;
    float x40C;
    float x410;
    int x414;
    int x418;
    int gazeCount;
    int positionMemoryCount;
    float x424;
    float x428;
    float x42C;
    void *lastRequest;
    float requestFrame;
    int x438;
    float x43C;
    float x440;
    char pad444[0xC];
    Vec4 x450;
    Vec4 baseRoot;
    Vec4 motionQuat;
    Vec4 x480;
    Vec4 rootTurn;
    Vec4 x4A0;
    Vec4 x4B0;
    Vec4 finderPos;
    Vec4 finderLastPos;
    Vec4 motionPos;
    Vec4 motionShift;
    Vec4 x500;
    void *rootDynamics;
    int x514;
    int x518;
    int fallDownTime;
    int x520;
    float x524;
    char x528;
    char x529;
    char x52A;
    signed char x52B;
    char x52C;
    char x52D;
    char additionsEnabled;
    signed char collisionEnabled;
    char x530;
    char x531;
    char x532;
    signed char baseMatricesValid;
    char x534;
    char x535;
    char x536;
    char x537;
    signed char x538;
    char x539;
    char x53A;
    char x53B;
    signed char x53C;
    signed char shiftFuncCount;
    char pad53E[0x12];
    MotionCallback shiftFuncs[8];
    float x570;
    float x574;
    Motion *x578;
    int x57C;
    void *sphereArgument;
    SphereFunc *sphereFunc;
    char pad588[0x8];
    Vec4 x590;
    Vec4 x5A0;
    void *parts[4];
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
    char pad5E8[0xA8];
    EE_LONG x690;
    EE_LONG x698;
    Vec4 x6A0;
    float x6B0;
    int x6B4;
    int x6B8;
    char pad6BC[0x14];
    Vec4 x6D0;
    Vec4 x6E0;
    Vec4 x6F0;
    Vec4 x700;
    Vec4 gazeQuat;
    float interpLength;
    float interpRatio;
    float x728;
    float turnRate;
    float x730;
    float syncRatio;
    float syncLength;
    float x73C;
    float x740;
    float x744;
    char pad748[0x8];
    MotionOrient *orient;
    int x754;
    char pad758[0x1F8];
    void *controlTarget;
    char pad954[0xC];
    void *controlSource;
    char pad964[0xC];
    char x970[0x50];
    int x9C0;
    char x9C4;
    char x9C5;
    char pad9C6[0x2];
    int controlCallBack;
    int controlBypass;
    Vec4 x9D0;
    Vec4 x9E0;
    Vec4 x9F0;
    Vec4 xA00;
    Vec4 xA10;
    float xA20;
    char xA24;
    char xA25;
    char xA26;
    char xA27;
    char xA28;
    char xA29;
    char padA2A[0x6];
    TurnInfo rootRot;
    TurnInfo turnFrom;
    Vec4 xA70;
    float xA80[3];
    void *xzFitJudge;
    char xzFitJudgeFlag;
    char padA91[0xF];
    char xAA0;
    char padAA1[0xF];
    Vec4 slide;
    SecureParentInfo secureParent;
    char xB10;
    char xB11;
    char padB12[0xE];
    char xB20;
    char padB21[0x33];
    int xB54;
    char padB58[0xA8];
    int xC00;
    char padC04[0xC];
    Vec4 xC10;
    char padC20[0x10];
    int parentPlaneJudge;
    char padC34[0xC];
    signed char requestCount;
    char padC41[0x3];
    MotionRequest request[1];
    char requestHasParam;
    char padC4D[0x3];
    float requestParam;
    int directionMode;
    char padC58[0x8];
    float turnLevel;
    char padC64[0xC];
    Vec4 direction;
    Vec4 rootOffset;
    int playSpeed;
    signed char additionRequestCount;
    signed char windForceMove;
    signed char slip;
    char xC97;
    ButtonCallback pendingButton;
    char padCB4[0xC];
    int xCC0;
    ButtonCallback activeButton;
    float step;
    float inverseStep;
    float xCE8;
    char stepValid;
    char padCED[0x13];
    void *source;
    char syncLinks[0xC];
    char syncLink[0x10];
    CharAnim syncAnim;
    Vec4 syncPosition;
    Vec4 syncShift;
    signed char xD80;
    char padD81[0xF];
    unsigned char animMode;
    unsigned char xD91;
    char syncGroup;
    char padD93[0x3];
    char xD96[4];
    char padD9A[0x46];
    char xDE0[0xC];
    int xDEC;
    int xDF0;
    char padDF4[0xC];
    Vec4 finderSphere;
    Vec4 xE10;
    char finder[0x14];
    float finderRadius;
    int xE38;
    int xE3C;
    int edgeLinkDB;
    char padE44[0xC];
    EdgeInfo edgeInfo;
    char xF60[0x10];
    ParentInfo parentInfo;
    InterpInfo interpInfo;
    int xFF0;
    int xFF4;
    char padFF8[0x18];
    char x1010[0x10];
    char pad1020[0x40];
    char x1060[0xC];
    int x106C;
    int x1070;
    char pad1074[0xC];
    char demoOrient[0x14];
    DemoOrient *demoStep;
    char pad1098[0x8];
    char demoCutFinish;
    char x10A1;
    char x10A2;
    char x10A3;
    char x10A4;
    char x10A5;
    char x10A6;
    char fallDownLanding;
    char pad10A8[0x8];
    Vec4 fallDownPos;
    char x10C0;
    char pad10C1[0x3];
    int x10C4;
    int x10C8;
    float x10CC;
    char messageQueue[0x14];
    char relationGroup[4];
    unsigned int *x10E8;
    unsigned int *x10EC;
    unsigned int *x10F0;
    int x10F4;
    unsigned int *x10F8;
    ExtraPart *extraPart[4];
    void *extraWork[4];
    int x111C[5];
    char x1130;
    char pad1131[0x3];
    int x1134;
    int x1138;
    int x113C;
    CharTuning *x1140;
    char pad1144[0xC];
    Vec4 x1150;
    float x1160;
    char pad1164[0xC];
    int x1170;
} CharacterClass;

int CalcNodeInterp(void *object, Motion *motion, void *unused, float swing);
void CalcNodeQuaternionWithIK(void *object, Motion *motion, Vec4 *direction, int current, float step, float inverseStep);
void SetCharacterClassMotionAddSyncMode(CharacterClass *c, void *target);
int CharacterClassMalloc(void *ptn, CharacterClass *c, int n, int m);
int GetCharacterObjWorkSize(CharInitParam *param);
void GetCharacterClassOptionNodeGeo(Vec4 *rot, Vec4 *pos, Vec4 *scale, CharacterClass *c, int node, int base);
#ifdef TARGET_PC
int SetCharacterObjDemoMotionMode(void *object, void *reference, void *origin, float rate);
#else
int SetCharacterObjDemoMotionMode(void *object, float rate);
#endif
int InitCharacterObj(void *object, CharInitParam *param);
void ReleaseCharacterClassMotSyncAnim(void *object);
void FlushCharacterObjImmediate(void *object);
void ExecCharaGeometry(void *object, void *camera);
void getClothGeometry(void *cloth, void *object, float step, float inverseStep);
CharacterClass *GetCharacterClass(void *object);
void FlushCharacterObj(void *object);
int ExecCharaGeometryPreprocess(void *object, float x, float step, float inverseStep);
void ExecCharaGeometryPostprocess(void *object);
int GetCharacterClassInitParamNbNodes(CharInitParam *param);
int GetCharacterClassInitParamNbOptionNodes(CharInitParam *param);
void GetCharacterClassBaseQ(Vec4 *out, Vec4 *quats, CharacterClass *c);
void GetCharacterClassMotionTopDirection(Vec4 *out, CharacterClass *c);
void GetCharacterClassControlFrontDirection(Vec4 *out, CharacterClass *c);
void GetCharacterClassMotionFrontDirection(Vec4 *out, CharacterClass *c);
void GetCharacterClassControlDirection(Vec4 *out, CharacterClass *c, Vec4 *v);
int GetCharacterClassIKNodeBooleanInfo(char *info, CharacterClass *c, int node);
int GetCharacterClassOptionNodeLocalQuaternionPos(Vec4 *quat, Vec4 *pos, CharacterClass *c, int index, int unused);
void ResetCharacterClassCtrlRelationInfos(CharacterClass *c);
void ResetCharacterClassFallDownInfo(CharacterClass *c);
void ResetCharacterClassIKInfo(CharacterClass *c);
void ResetCharacterClassWaterStatus(CharacterClass *c);
void ReleaseCharacterClassMotSyncAnimForceDeleteGroupWithMotChange(void *object);
void ReleaseCharacterClassAddMotSyncAnim(void *group);
void DebugResetCharacterObjControlTarget(void *object, void *target);
void UpdateCharacterClassGeometry(CharacterClass *c);
void UpdateCharacterClassPastGeometry(CharacterClass *c);
void RequestCharacterMotionShiftFunc(void *object, MotionCallback func);
void GetCharacterClassNodeQuaternionPos(int *quat, int *pos, CharacterClass *c, int node, int direct);
int CalcCharacterClassBaseGeo(CharacterClass *c);
void ResetCharacterClassSyncMode(CharacterClass *c);
void SetCharacterClassMotionNormalSyncMode(CharacterClass *c, void *target);
void ResetCharacterClassMotInterpInfo(CharacterClass *c);
void ResetCharacterClassSlideStatus(CharacterClass *c);
void ResetCharacterClassMotionInterpRootOfs(CharacterClass *c);
int GetScalableTurnQuaternionArray(Vec4 *out, Vec4 *quats, void *resource, Skeleton *skeleton, float frame, float scale);
void GetCharacterClassCurrentAnimationPositionInfo(Vec4 *out, CharacterClass *c, int mode);
int GetCharacterClassCurAnimationFrameRate(CharacterClass *c);
int GetCharacterClassCurAnimationTotalFrame(CharacterClass *c);
float GetCharacterClassCurAnimationCurFrame(CharacterClass *c);
void regularizeMatAry(Vec4 *m, int n);
void acceptMotionShiftFunc(void *object);
int GetCalcNumObjWorkSize(int objs, int chars, int groups, int finder, int extended);
float GetCharSuspension1D(float *vel, float target, float pos, float base, float limit, float damp, float up, float down, float scale, float step, float rate);
void SetCharacterObjControlCallBackFunc(void *object, int func);
void SetCharacterObjControlBypassFunc(void *object, int func);
void ChangeCharacterObjCollisionEnableFlag(void *object, int flag);
void ChangeCharacterObjCollisionResourceAttribute(void *object, int a, int b, int c, int d, int e, int f);
void SetCharacterObjCollisionProcFlag(void *object, int flag);
EE_LONG GetGeometryPointerCharColAttr(void *geometry);
int GetParentCharColAttr(EE_LONG *out, void *object);
int DebugGetParentCharColAttr(EE_LONG *out, void *object);
void PredictMotionGeometryPotential(Vec4 *rot, Vec4 *trans, Motion *motion_, float start, float end);
Vec4 *PredictMotionGeometryPotentialWithScaleElem(Vec4 *quat, Vec4 *vel_, void *object, Motion *motion, float t0, float t1);
int GetCharacterClassMotionInterpNodePosition(Vec4 *out, CharacterClass *c, int node);
void GetCharacterClassMotionInterpNodeLastPosition(Vec4 *out, CharacterClass *c, int node);
int GetCharacterClassMotionPhysicalNodeID(CharacterClass *c, int node);
void SetCharacterClassRootQuaternion(CharacterClass *c, Vec4 *q);
void SetCharacterClassRootQuaternionWithInterpolationGeometry(CharacterClass *c, Vec4 *q);
int GetCharacterObjMotionShiftCallBackMaxEntry(void *object);
int ResetCharacterObjMotionShiftCallBackEntryAll(void *object);
int SetCharacterObjMotionShiftCallBackEntry(void *object, int index, Motion *motion, void *entry, void *leave, int arg);
void SetCharacterObjParentPlaneDiscontinuousJudgeFunc(void *object, int func);
void SetCharacterObjParentPointXZFitGpChangeJudgeFunc(void *object, void *func, int flag);
void SetCharacterObjColSphereOverrideFunc(void *object, void *func, void *arg);
void SetInertiaRotInterpMode(void *object);
int DebugDispCharacterStatus(void *object, char *name);
int CallMotShiftCallBackElemLeaveFunc(MotionCallbackList *list, Motion *motion, void *object);
int CallMotShiftCallBackElemEntryFunc(MotionCallbackList *list, Motion *motion, void *object);
void SetCharacterObjScriptKeyEnableFlagOnDemoOrient(void *object, int flag);
void UnlinkSecureParentInfo(SecureParentInfo *parent);
void LinkSecureParentInfoByGP(SecureParentInfo *parent, void *geometry);
void LinkSecureParentInfoByDBPos(SecureParentInfo *parent, void **object, int position);
void ResetCharacterObj4DDynamicsInfo(void *object);
void InitSecureParentInfo(SecureParentInfo *parent);
int *getMotionDebugPrintMode(void);
int *getAddMotionEnableFlag(void);
int *getIkControlEnableFlag(void);
int *getRootMoveDisableFlag(void);
int *dispCollisionFinderFlag(void);
int *dispCollisionKeepAreaFlag(void);
int *getCollisionDisableAtDirectPlayFlag(void);
void GetCharacterClassMotionBaseQ(Vec4 *out, CharacterClass *c);
void fittingwithrot(Vec4 *qs, Vec4 *rq, Vec4 *ofs, Skeleton *skeleton, int node, int idx, Vec4 *mtx, Vec4 *dir, Vec4 *range, float *h, void *opt);
void ResetCharacterClassIKNodeInterpInfo(CharacterClass *c);
int getoptnodephysicalnodeid(void *unused, Skeleton *skeleton, Motion *motion, int node);
void GetCharacterClassNodeMatQuaternionPos(int *matrix, int *quat, int *pos, CharacterClass *c, int node, int direct);
void EnableCharacterObjAdditionMotion(void *object);
void DisableCharacterObjAdditionMotion(void *object);
void DisableCharacterObjAddParentVelocity(void *object);
void EnableCharacterObjAddParentVelocity(void *object);
void ReleaseCharacterClassAddMotSyncAnimAll(void *object);

#endif
