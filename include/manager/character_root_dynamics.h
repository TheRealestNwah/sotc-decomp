#ifndef MANAGER_CHARACTER_ROOT_DYNAMICS_H
#define MANAGER_CHARACTER_ROOT_DYNAMICS_H

/* Character root dynamics (src/xff/MANAGER/character_root_dynamics.c): how a character's root moves each frame
 * against the collision, and the queries around it. Structs are padded views: only the fields the file reads are
 * named. */

#include "port.h"
#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

/* A collision surface: the layout object and the surface index. */
typedef struct {
    int object;
    int index;
} SurfaceKey;

/* One hit of a clip query. */
typedef struct {
    Vec4 position;
    Vec4 normal;
    SurfaceKey layout;                  /* 0x20 */
    char pad28[0x18];
    Vec4 point;                         /* 0x40 */
} ClipHit;

typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

typedef float Vec4f[4] __attribute__((aligned(16)));

typedef struct {
    char pad0[0x78];
    float chainRadius;
} ChainParam;

typedef struct {
    Vec4 vel;      /* 0x00 */
    Vec4 prevVel;  /* 0x10 */
    Vec4 last;     /* 0x20 */
    Vec4 dirVel;   /* 0x30 */
    char pad40[0x48];
    float speed;   /* 0x88 */
    char pad8C[2];
    signed char parented; /* 0x8E */
} RootDyn;

/* The character class (GetCharacterClass). */
typedef struct Character {
    char pad0[0x30 - 0x0];
    Vec4 pos;                           /* 0x30 */
    char pad40[0x60 - 0x40];
    float unk60[4];                     /* 0x60 */
    s128 unk70;                         /* 0x70 */
    char pad80[0xA0 - 0x80];
    float unkA0[4];                     /* 0xA0 */
    char padB0[0xC0 - 0xB0];
    char gp[0x64];                      /* 0xC0 */
    int parent;                         /* 0x124 */
    char pad128[0x134 - 0x128];
    Vec4 *position;                     /* 0x134 */
    char pad138[0x13C - 0x138];
    Vec4 *quaternion;                   /* 0x13C */
    char pad140[0x19C - 0x140];
    RootDyn *dyn;                       /* 0x19C */
    char pad1A0[0x1C0 - 0x1A0];
    char *node;                         /* 0x1C0 */
    char pad1C4[0x53C - 0x1C4];
    char noChain;                       /* 0x53C */
    char pad53D[0x690 - 0x53D];
    EE_LONG attribute;                     /* 0x690 */
    EE_LONG attributeCopy;                 /* 0x698 */
    Vec4 plane;                         /* 0x6A0 */
    char pad6B0[0x6B4 - 0x6B0];
    float slope;                        /* 0x6B4 */
    char pad6B8[0x6BC - 0x6B8];
    float frontAngle;                   /* 0x6BC */
    char pad6C0[0x6D0 - 0x6C0];
    Vec4f unk6D0;                       /* 0x6D0 */
    Vec4f unk6E0;                       /* 0x6E0 */
    char pad6F0[0xA00 - 0x6F0];
    Vec4 prevQuat;                      /* 0xA00 */
    Vec4 relQuat;                       /* 0xA10 */
    float moved;                        /* 0xA20 */
    char padA24[0xA27 - 0xA24];
    char unkA27;                        /* 0xA27 */
    char padA28[0xA80 - 0xA28];
    Vector3 fallDownLandingOffset;      /* 0xA80 */
    char padA8C[0xC80 - 0xA8C];
    Vec4 rootOffset;                    /* 0xC80 */
    char padC90[0xDA0 - 0xC90];
    char parentInfo[0x50];              /* 0xDA0 */
    void *group;                        /* 0xDF0 */
    char padDF4[0xE20 - 0xDF4];
    char clip[0x14];                    /* 0xE20 */
    float nipLength;                    /* 0xE34 */
    char padE38[0x1070 - 0xE38];
    int mode;                           /* 0x1070 */
    char pad1074[0x1080 - 0x1074];
    float unk1080[4];                   /* 0x1080 */
    char pad1090[0x1140 - 0x1090];
    ChainParam *param;                  /* 0x1140 */
} Character;

typedef struct {
    char pad[0x68];
    unsigned int pad0 : 5;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int pad11 : 1;
    unsigned int b12 : 1;
    unsigned int pad13 : 1;
    unsigned int b14 : 1;
    unsigned int pad15 : 1;
    unsigned int b16 : 1;
} CollAttr;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    float f24;
    float f28;
    int pad2C;
    float v30[4];
} CollFilter;

typedef int (*CollDBCallBackF)(void *, void *, void *, void *, int (*)(), int, int, int (*)(), CollFilter *, float);

typedef struct {
    SurfaceKey key;
    int pad[2];
} __attribute__((aligned(16))) EdgePointer;

typedef struct {
    int id;
    int pad;
} Surface;

typedef struct {
    int count;
    int limit;
    int pad;
    Surface *surfaces;
} SurfaceList;

typedef struct {
    char pad0[0x40];
} GeometryPointer;

typedef struct {
    Vec4 pos;
    Vec4 plane;
    Vec4 normal;
} SurfaceHit;

typedef struct {
    int hit;
    float distSq;
    float slope;
    char padC[4];
    Vec4 pos;
} NipPlaneStatus;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4s;

typedef union {
    s128 q;
    Vec4s v;
} QVec;

typedef struct {
    Vec4s position;
    Vec4s normal;
    SurfaceKey layout;
    int pad28[2];
} PlaneHit;

typedef struct {
    PlaneHit hit;
    char pad30[0x20];
} Hit4D;

typedef struct {
    Vec4s position;
    Vec4s moved;
    SurfaceKey layout;
    char pad28[8];
    Vec4s normal;
    char bossInfo[0x30];
    int hasBossInfo;
    char pad74[0xC];
    int highest;
    int lowest;
} SlideResult;

typedef struct {
    long long d0[6];
    int flag;
    int pad34;
    long long d38;
} SlideSub;

typedef struct {
    Vec4 p;
    char pad10[0x20];
    SlideSub sub;
    int lo;
    int hi;
    char pad78[8];
} SlideRes;

/* Which hits may bend the plane: mode picks the test, angle is the steepest slope. */
typedef struct {
    int mode;
    float angle;
    int (*cb)(ClipHit *);
} SlopeFilter;

typedef struct {
    Vec4 position;
    Vec4 previous;
    Vec4 plane;
    Vec4 normal;
    Vec4 entry;
    char pad50[0x30];
    int highest;
    int pad84[3];
} SlideHits;

typedef struct {
    signed char passWater;
    signed char passSoft;
    signed char unk2;
    signed char unk3;
    signed char hit;
} SlideOptions;

typedef struct {
    int a;
    int b;
} Flags;

/* Collision filter plus the object being moved, for func_00064D80. */
typedef struct {
    CollFilter f;
    void *obj;
    void *geom;
} __attribute__((aligned(16))) CollFilterObj;

typedef void DynamicsFunc(void *, Vec4 *, float, Vec4 *, float, float, int, float, int);

/* What to run when a character changes to this kind of root dynamics, per previous kind. */
typedef struct {
    unsigned int from;
    void (*start)(void *, char *, Vec4 *);
    int unk8;
    int unkC;
} DynamicsStart;

typedef void LinkFunc(void *, void *);

typedef struct {
    char pad0[0x34];
    int next;
    char pad38[8];
} Node;

typedef struct {
    int unk0;
    int count;
    Node *nodes;
} Skel;

typedef union {
    s128 vector;
    EE_LONG words[2];
} GeometryAttribute;

typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;

typedef struct Link { struct Link *next; struct Link *prev; } Link;

typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[0x14];
    float unk38;
    float unk3C;
    char pad40[0x40];
    int unk80;
    char pad84[0x8];
    int unk8C;
    char pad90[0x8];
    float unk98;
} EdgeObj;

typedef struct {
    float v[4];
} EdgeInfo;

typedef struct {
    float m[4][4];
} Mat44 __attribute__((aligned(16)));

typedef struct {
    char pad0[0x40];
    int a;
    int b;
} IdPair40;

/* External functions and data. */
extern int AddTwoWayLinkNext(void *, void *);
extern int CheckClothChainDetect(void *, void *, void *, float);
extern int CheckLegalCollisionGP(void *);
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionFinder(void *, void *, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, int (*)(), int);
extern int ClipCollisionFinderWithKeep4DSlopeLimit(void *, void *, void *, void *, void *);
extern int ClipCollisionFinderWithKeep4DSlopeLimitCB(void *, void *, void *, void *, void *);
extern int ClipCollisionFinderWithKeepSlopeLimit(void *, void *, void *, void *, float, int);
extern int ClipCollisionFinderWithKeepSlopeLimitCB(void *, void *, void *, void *, float, void *, void *, void *,
                                                   void *);
extern void CompletePlaneD(void *, void *);
extern void CopyCollisionEdge(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern unsigned char D_00136B00 [ ];
extern unsigned char D_00136B04 [ ];
extern unsigned char D_00136B08 [ ];
extern int DeleteTwoWayLink(void *);
extern int DldSysUndefSymbol;
extern DynamicsFunc edgepoint;
extern DynamicsFunc edgexz;
extern void ExchangeGeometryPointerCollisionEdgeOtherSideInfo(void *, void *);
extern int FlushCollisionWork(void *);
extern void ForceUnparentLayoutObj(void *);
extern void getBossDBInfo(void *, void *);
extern void * GetCharacterClass(void *);
extern unsigned EE_LONG * GetCollisionDBAttributeAdr(void *);
extern int GetCollisionDBCallBack(void *, void *, void *, void *, void *, int, int, int (*)(), void *);
extern void GetCollisionDBCurrentPointOnLastPlane(void *, void *, void *);
extern int GetCollisionDBEdgeInfoNext3(void *, void *);
extern int GetCollisionDBLastPointOnCurrentPlane(void *, void *, void *);
extern int GetCollisionDBNext3(void *, void *);
extern float * GetCollisionDBPlane(void *);
extern void GetCollisionDBSurfBoundary(void *, void *);
extern void * GetCollisionEdgePointerHVPlane(void *, void *, void *, void *, void *);
extern int GetCollisionEdgePointerOtherSideCollisionEdge(void *, void *);
extern int GetCollisionEdgePointerOtherSideDBData(void *, void *);
extern void GetCollisionEdgePointerVertexPoint(void *, void *);
extern void GetCollisionEdgePointerVertexPoint3(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float GetDistanceSquare(void *, void *);
extern void * GetGeometryPointerCollisionDB(void *);
extern void * GetGeometryPointerObject(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerQuatPos(void *, void *);
extern void GetGeometryPointerSurfaceAttribute(void *, void *);
extern Vec4 * GetGeometryPointerSurfacePlane(void *);
extern float GetGeometryPointerSurfaceSlopeDegree(void *, void *);
extern void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(void *, void *);
extern void GetGeometryPointerWithCollisionEdgeGlobalPoint(void *, void *, void *, unsigned);
extern char * GetLayoutClass(void *);
extern void GetLayoutClassWindGeometry(void *, void *);
extern void GetMatrixFromQuatPos(void *, void *);
extern int GetMotionRootDirInfo(void *, int, float);
extern void GetMotionRootInfo(void *, void *, void *, float, float, float);
extern void GetMotionRootShiftInfo(void *, void *, void *, void *, float, float, float, float, float, void *);
extern void GetNormalPlane(void *, void *);
extern void GetPlaneFittingDiffVector(void *, void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern void GetPlaneFittingPointForUnnormalizedPlane(void *, void *, void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern float GetPlaneSlopeDegree(void *);
extern void GetPlaneZTopYPlaneCoordQuaternion(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern float GetPointDistanceSquareFromUnnormalizedPlane(void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern char * GetScrLwsOriClass(void *);
extern void GetStabYRotQuaternion(void *, int);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern int GetVirtualVerticalPlane(void *, void *, void *, void *, int);
extern float GetYHeightOfPlaneXZProjection(void *, void *);
extern float IdentityQuaternion [ 4 ];
extern void iosAbsVector(void *, void *);
extern void iosApplyCurrentMatrix(void *, void *);
extern float iosFastPowf(float, float);
extern float iosGetACosfExact(float);
extern void iosGetStabXZVector(void *, void *);
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern void iosSetCurrentMatrix(void *);
extern char * IsParentCharOrLwsOrient(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysGroupForExit(void *, int);
extern int * isysGroupForFirst(void *, int);
extern int * isysGroupForNext(void *, int);
extern void LinkSecureParentInfoByDBPos(void *, void *, void *);
extern void LinkSecureParentInfoByGP(void *, void *);
extern void * memset(void *, int, unsigned int);
extern unsigned int * MotRootDyn_CHAINHANG;
extern unsigned int * MotRootDyn_CHARNODE_PARENT;
extern unsigned int * MotRootDyn_DIRECTPLAY;
extern unsigned int * MotRootDyn_EDGEPOINT;
extern unsigned int * MotRootDyn_EDGEXZ;
extern unsigned int * MotRootDyn_FALL_WITH_MOTION;
extern unsigned int * MotRootDyn_FREEFALL;
extern unsigned int * MotRootDyn_FREEFALL_FORCESTOP;
extern unsigned int * MotRootDyn_NOROOTDYNAMICS_POS_FREE;
extern unsigned int * MotRootDyn_NOROOTDYNAMICS_VEL;
extern unsigned int * MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB;
extern unsigned int * MotRootDyn_PARENTPOINTXZFIT;
extern unsigned int * MotRootDyn_PENDULUM;
extern void motrootdyn_setupedgepoint(void *);
extern unsigned int * MotRootDyn_SWIM;
extern unsigned int * MotRootDyn_XZ;
extern unsigned int * MotRootDyn_XZFIT;
extern void ParentLayoutObj(void *, void *);
extern DynamicsFunc parentpointxzfit;
extern DynamicsFunc pendulum;
extern void ResetCharacterClassWaterStatus(void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern int SlideCollisionFinder4D(void *, void *, void *, float, float, void *, void *);
extern int SlideCollisionFinder4DCB(void *, void *, void *, float, float, void *, void *, void *, void *);
extern void StabilizeToYRotQuaternion(void *);
extern DynamicsFunc swim;
extern void UnlinkSecureParentInfo(void *);
extern int UpdateLayoutClassParentGeometry(void *);
extern DynamicsFunc xz;
extern DynamicsFunc xzfit;
extern float YUnitVector [ ];
extern float YUnitVectorInv [ 4 ];
extern Vec4 ZeroPoint;
extern s128 ZeroVector;
extern float ZUnitVector [ ];

/* The same symbols under the other signatures that some call sites need to match. */

/* Public functions, in file order. */
void charrootdyn_acceptMotionRootOffset(Vec4 *out, Character *obj, float scale);
int charrootdyn_getCollisionDB(void *a0, void *a1, void *gp, void *a3, void *t0, CollAttr *attr, float r);
void charrootdyn_getParentedEdgeInfo(char *obj, float *plane);
void charrootdyn_updateParentPointGPInfo(char *o);
void charrootdyn_getChainStatus(void *self);
int charrootdyn_getNipPlaneStatus(NipPlaneStatus *out, Character *root, void *geometry);
int GetCharaVCollisionStatus(char *c);
int charrootdyn_HslidecollisionCB(SlideResult *out, Vec4s *from, Vec4s *to, Vec4s *delta, float limit, float keep,
                                  void *finder, void *callback, void *argument, void *argument2,
                                      int (*ignore)(SurfaceKey *, SurfaceKey *));
void charrootdyn_setkeepcolhitstatus(char *self, int *a1, float *a2, float *a3, char *obj, float f);
int charrootdyn_slidecollisionCB(SlideHits *out, Vec4 *pos, Vec4 *pos2, Vec4 *delta, void *db, void *e, void *cb,
                                 float f0, float f1, void *flags);
int getAverageNormal(Vec4 *normal, Vec4 *out, Vec4 *quat, Vec4 *pos, void *db, SlopeFilter *filter, void *plane,
                     float x, float y, float z);
int charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(float *out, char *col, int *hit, void *gp, int p4,
    float *q, float x, float y, float z);
void charrootdyn_setLandingStatus(void *obj, void *gp, float scale);
void charrootdyn_parentHColGp(void *o);
void charnodeparent(void *obj, void *move, float rate, void *a2, float f1, float f2, int collide);
void norootdynamics(void *obj, void *a1, float f0, void *a2, float dt, float f2, int collide, float f3, void *a4);
void GetCharaRootDynamics(void *object, unsigned int *kind, int collide, int wind, Vec4 *move, Vec4 *last,
                          float speed, float t, float dt, float inverseDt);
void GetCharaRootDynamicsAfter(char *c, int kind, float dt, float rate);
int ReparentCharacterObj(void *obj);
int charrootdyn_getCyclicCollisionDetectZYOneWay(void *ctx, Vec4 *pos, Vec4 *quat, int n, void *db, float r);
int charrootdyn_getCyclicCollisionDetectZY(void *g, Vec4 *pos, Vec4 *quat, int n, char *db, float r);
void ResetCharacterClassPositionMemoryInfo(void *character);
void ResetCharacterClassDynamicsElement(char *p);
int charrootdyn_clipNoStopCollisionFinder(int a, int b, int c, int d);
#ifdef TARGET_PC
int charrootdyn_slidecollision(void *a, void *b, void *c, void *d, void *e, void *f, char *o, float f0, float f1);
#else
int charrootdyn_slidecollision(void *a, void *b, void *c, void *d, void *e, void *f, char *o);
#endif
#ifdef TARGET_PC
int charrootdyn_getCollisionDBwithFunc(void *a0, void *a1, void *a2, void *a3, CollAttr *attr, void *arg,
                                       CollFilter *f, float r);
#else
int charrootdyn_getCollisionDBwithFunc(void *a0, void *a1, void *a2, void *a3, CollAttr *attr, void *arg,
                                       CollFilter *f);
#endif
void charrootdyn_getInterpVector(float *out, s128 *a, float *b, float t);
void charrootdyn_getInterpPoint(float *out, s128 *a, float *b, float t);
void charrootdyn_getGPPlaneInfo(Character *root, void *geometry);
void charrootdyn_getGPPlaneInfoWithVPlane(Character *root, void *geometry, Vec4 *plane);
void charrootdyn_getUpperEdgeEffectiveHeight(void *arg0);
int charrootdyn_checkHangableEdgeWall(void *db);
int charrootdyn_detectCharClimbableWall(char *p, void *a, void *b, void *c, void *d, void *e, float x, float y,
                                        float r, float h);
int charrootdyn_detectCharClimbableWallContinue(void *a0, void *a1, void *a2, void *a3, void *a4, float f0,
                                                float f1, void *a5);
int charrootdyn_checkZplane(int arg, char *obj, float height);
void charrootdyn_setHColFindStatus(void *arg0, int arg1, float fparg0);
int charrootdyn_getLandingSurface(void *f, void *a, void *b, Vec4 *pos, float y);
int charrootdyn_slideExceptionJudgeCB(void *gp, int *p);
int *charrootdyn_getSlideCollisionJudgeCBArg(int *out, char *p, int flag);
int charrootdyn_checkUnderWater(Vec4 *out, Vec4 *point, void *surface, int *finder, float height);
char charrootdyn_getWaterStatus(char *chr, Vec4 *out, void *unused, int *finder, Vec4 *point, float height);
int charrootdyn_addSlideElement(float *vel, float *out, float *src, float *pos, char *obj, float a, float b,
                                float pad, float dt);
void ResetCharacterObjGeoDynamics(void *object);
void charrootdyn_getvelocity(float *out, float *a, float *b, float s);
int charrootdyn_addWindDynamicsToRoot(char *chr, float power, float rate);
void charrootdyn_getPlaneYFittingVector(float *out, float *plane, float *v);
void charrootdyn_getLocalOffsetFromParentGP(Vec4 *out, Vec4 *quat, Vec4 *offset, void *geometry);
void charrootdyn_getCompleteFittingYQFromYDir(float *out, float *dir, float *q);
#ifdef TARGET_PC
int charrootdyn_findLocalYGeometryPoint(void *finder, float *q, float *pos, void *db, float depth);
#else
void charrootdyn_findLocalYGeometryPoint(void *finder, float *q, float *pos, float depth);
#endif
#ifdef TARGET_PC
void charrootdyn_findGlobalYGeometryPoint(void *a, void *unused, Vec4 *p, void *db, float y);
#else
void charrootdyn_findGlobalYGeometryPoint(void *a, void *unused, Vec4 *p, float y);
#endif
int charrootdyn_checkIYplane4D(int arg, char *obj, float z, float x);
int charrootdyn_checkIYplane3D(int arg, char *obj, float z, float x);
int charrootdyn_checkIYPlane3DWithPos(int arg, char *obj, Vec4 *pos, float z, float x);
int charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(float *out, void *gp, int p2, float *q, int p4,
    float lim0, float lim1);
int charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(void *plane, Vec4 *out, void *gp, int p3, int p4,
    int p5, float lim0, float lim1);
void charrootdyn_getGPRelativePositionWithQ(float *out, void *geo, float *q, float *v);
void charrootdyn_getLocalYGlobalXZOffsetFromParentGP(Vec4 *local, Vec4 *global, float *q, Vec4 *offset, void *gp);
#ifdef TARGET_PC
void SetCharacterClassWindDynamics(char *layout, void *vel);
#else
void SetCharacterClassWindDynamics(char *layout);
#endif
void charrootdyn_setEdgeUpperPlaneInfoFlag(void *arg0);
void charrootdyn_resetEdgeUpperPlaneInfoFlag(void *arg0);
void charrootdyn_setVColFindFlag(char *p, void *gp, float f);
void charrootdyn_resetHColFindFlag(void *character);
void charrootdyn_resetVColFindFlag(char *p);
void charrootdyn_resetVColEdgeFindFlag(char *p);
void charrootdyn_resetChainFindStatus(void *character);
void charrootdyn_resetkeepcolhitstatus(void *arg0);
void charrootdyn_restoreposition(float *out, int id, float *quat, float *pos, float *vec, int flag);
float charrootdyn_getCharaFront_PlaneTopDifferenceXZAngle(Vec4 *q, void *x);
void charrootdyn_getRegularColFinderPosition(void *dst, char *a1, void *q, void *pos);
EE_LONG charrootdyn_getCollisionAttribute(void *geometry);
void charrootdyn_getOffsetGlobalPos(Vec4 *out, char *chara, float z, float x);
void charrootdyn_getForceLimitMode(char *pa0, char *pa1);
void charrootdyn_getNoLimitMode(void *arg0, void *arg1);
void charrootdyn_getForceNoLimitMode(int *p);
void charrootdyn_getLimitMode(Vec4 *m, char *c);
int charrootdyn_checkSlopeLimit(void *chr, float *vec, void *pos, int *cb);
int charrootdyn_getMotionRootInfo(void *a, void *b, char *c, void *d, float f);
int charrootdyn_getCyclicCollisionDetectZYOneWayCB(void *ctx, Vec4 *pos, Vec4 *quat, int n, int dir, void *db,
                                                   void *cb, void *arg, float r);
int charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(void *g, Vec4 *pos, Vec4 *quat, int n, char *db, float r,
                                                          float range);
int GetRootRotStatus(float *output, float *quaternion, float scale);
void EnableCharacterObjMotionRootRotDynamics(void *actor);
int charrootdyn_detectCharEdge(EdgeObj *obj, void *db, void *a2, void *a3, void *t0, void *t1, float r);
int charrootdyn_isParentToEdge(void *arg0);
void charrootdyn_getGPPlaneInfoByCollisionDBData(char *ch, void *db);
#ifdef TARGET_PC
int charrootdyn_updateCharacterClassParentGeometry(char *c, void *offset, void *local);
#else
int charrootdyn_updateCharacterClassParentGeometry(char *c);
#endif
void charrootdyn_getLocalOffsetFromParentGPwithGPCoordinate(Vec4 *out, void *geometry, Vec4 *offset);
void charrootdyn_setFallDownLandingOffset(Character *dyn, void *pos);
void charrootdyn_getEdgeEffectivityCheckRayPosition(void *out0, void *out1, void *out2, void *a, void *b,
                                                    void *position, void *normal, float factor);
void *getEdgeHangDebugFlag(void);
void *getAirResistEnableFlag(void);
void *getDisableExtendWallFlag(void);
void charrootdyn_exchangeEdgePointOtherSideSurface(void *actor);
int charrootdyn_checkParentGPPlaneDir(int arg, char *obj, float y);
int charrootdyn_memoryposition(float t, int unused, float *q, float *pos, float *v);
void charrootdyn_setChainFindStatus(void *parent, int group);
void motrootdyn_startfreefall(int arg0, int arg1);
void motrootdyn_startfreefall_from_pendulum(void *motion, char *chara);
#ifdef TARGET_PC
int freefallnostab(int a, int b, int c, int d, int e, float t, float dt, float inverseDt);
#else
int freefallnostab(int a, int b, int c, int d, int e);
#endif
void motrootdyn_startmotionfall(void *motion, char *c);
#ifdef TARGET_PC
int motionfall(int a, int b, int c, int d, int e, float t, float dt, float inverseDt);
#else
int motionfall(int a, int b, int c, int d, int e);
#endif
void charrootdyn_resetRootDynamicsWithLowerCollisionForXZ(void *o);
void charrootdyn_resetRootDynamicsWithLowerCollisionForXZFit(void *o);
void motrootdyn_startcharnodeparent(void *unused, char *obj_);
void norootdynamics_vel_xzstab(void *obj, void *a1, void *a2, void *a3, void *a4, float f0, float dt, float f2,
                               float f3);
void norootdynamics_vel(void *obj, void *a1, void *a2, void *a3, void *a4, float f0, float dt, float f2, float f3);
void directplay(int obj, float *vec, float t, float pad, float scale);

#endif
