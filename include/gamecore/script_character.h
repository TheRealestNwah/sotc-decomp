#ifndef GAMECORE_SCRIPT_CHARACTER_H
#define GAMECORE_SCRIPT_CHARACTER_H

#include "common.h"

typedef float ScriptVec4[4] __attribute__((aligned(16)));

typedef union {
    s128 q;
    float f[4];
} ScriptVector;

typedef struct {
    s128 s;
    s128 e;
    char g[0x50];
} ScriptRay;

typedef struct {
    int busy;
    float cur;
    float target;
    float step;
    char *name;
} TexAlphaAnim;

typedef struct {
    char pad[0x90];
    ScriptVector scale;
} ScriptCharacterWork;

typedef struct {
    char pad[0x90];
    ScriptVector scale;
    char padA0[0xC0 - 0xA0];
    char geo[0x124 - 0xC0];
    int parent;
} ScriptLayout;

typedef struct {
    int id;
    void *ptn;
    int a;
    int b;
    int c;
    int d;
    int e;
    void *func;
    int f;
    int g;
    int h;
} ScriptLWSSetup;

typedef struct {
    char pad0[0x170];
    float ignorePauseA;
    float ignorePauseB;
    char pad178[8];
    float animA;
    float scale;
    char pad188[0x270 - 0x188];
    char objectLinks[0x18];
} ScriptCharacterGlobals;

int _SCRGetCollisionTwoBoneRay(void *out, int nodeB, int nodeA, void *cb, int chr, void *f1, void *f2);
void nico_parentAndScaleSync(void);

int getDebugDispType(void);
int getDebugMotionStop(void);
int getDebugScrDataPrintf(void);
int getDebugHorseRoute(void);
int getDebugHorseBikko(void);
int getDebugParentAttrReset(void);
int getDebugTrigerPrintf(void);
int getDebugHorseInsurance(void);
int getDebugHorsePathVirtual(void);
int getDebugViewDisp(void);
int GetDebugDispType(void);
int GetDebugMotionStop(void);
int GetDebugScrDataPrintf(void);
int GetDebugViewDisp(void);

void *_SCRMallocAlign(int partition, int size, int alignment);
void *SCRGetFirstObj(void *list);
void SCRGetTargetPosXZDirOnMyCtrlGeo(float *out, int obj, float *target);
void SCRGetTargetObjXZDirOnMyCtrlGeo(float *out, void *self, void *target);
float SCRGetXZAngle(float *v);
float SCRGetYZAngle(float *v);

void SCRCharaTurn(void *o, float t);
void SCRCharaTurnDirectInput(void *actor, float fparg0);
void SCRPlayableCharaTurnDirectInput(void *actor, float fparg0);
void SCRCharaAccel(void *actor, int control, float delta);
void SCRCharaDead(void *actor);
void SCRCharaStand(void *actor);
void SCRGetCharNodePos(void *c, void *pos, int *node);
void SCRGetRoot(s128 *out, unsigned char *object);
void SCRGetDir(float *out, void *o);
float SCRGetAngle(float *from, float *dir, float *to);
void SCRSetCharaMotionPlaySpeedRatioDirect(void *actor, float fparg0);
void SCRGetLocalDirZ(void *output, void *actor);
void SCRRequestMotionDirect(void *actor, int *request);
int SCRSetRootScaleRatio(void *actor, float ratio);
int SCRSetCharaRootTurnScaleRatio(void *actor, float ratio);

int _SCRPlayLWS(int id, int a, int b, int e);
int _SCRSetupLWSWithTargetNodeParent(int id, int e, int *def);
int _SCRSetupLWS(int id, int a, int b, int c, int e);
int _SCRSetupLWSIgnorePauseSetStackSize(int id, int a, int b, int c, int e, int h);
int _SCRSetupLWSIgnorePause(int id, int a, int b, int c, int e);
int _SCRSetupLWSSetScriptSetStackSize(int id, int a, int b, int c, int e, void *func, int h);
void _SCRStartLWS(void *o, int a, int b, int *done);
void _SCRStartLWSIgnorePause(void *o, int a, int b, int *done);

int SCRSetLWSGeometryWithNoParentChange(void *object, ScriptVector *position, ScriptVector *quaternion);
int SCRSetLWSGeometry(void *object, void *parent, ScriptVector *position, ScriptVector *quaternion);
int SCRSetLWSGeometryWithZY(void *object, void *parent, ScriptVector *position, ScriptVector *z, ScriptVector *y);

int SCRGetCollision(void *out, s128 *a, s128 *b, int d);
int SCRGetCollisionCallBack(void *out, s128 *a, s128 *b, int d, int e, int f);
int _SCRGetCollisionTwoBoneRay3D(void *out, int nodeB, int nodeA, void *cb, int chr, void *f1, void *f2);
int _SCRGetCharaCollision(int a, int ch, float *p0, float *p1);
void _SCRRequestDamageReaction(void *obj, int *status, float x, float y, float z, float deg);
unsigned char *SCRGetGetGeometryPointerLegalParentObj(void *g);
void *SCRCreateScriptCharObj(void *a, char *param);
int SCRDeleteAllActiveScriptAnimationObj(void);

void _setNodeHPBIllegal(int idx, char *obj, char *base, float *q, float h, float p, float b);
void _setNodeHPB(int idx, char *obj, char *base, float *q, int halfPi, float h, float p, float b);
void _setRootXYZHPB(char *obj, char *base, float *q, float *pos, float *scale, float x, float y0, float z, float h, float p, float b);

float getexpressiondatapoint(int arg0, int arg1);
int setGameFlagForGameObj(void *obj);
int chkGameFlagForGameObj(void *obj);

void bootTexAlphaAnim(void *parent, int *st, float a, float b);
void nico_weaponUpdateGeometry(char *c);
void *getBosstatusDispMode(void);
void *getBoneCollisionDebugMode(void);
void SCRSetScriptKeyToWallObject(void *a, unsigned int *h);
void nico_optBoneParentScaleUpdateScript(void);
void nico_updatescript(void);
void SCRSetMyOwnGameFlag(void *a);
void SCRResetMyOwnGameFlag(void *a);
void SCRResetCharacterObj4DDynamicsInfo(void *character);
void nico_demoCharaScaleSync(void);
void nico_parentSync(void);

#endif /* GAMECORE_SCRIPT_CHARACTER_H */
