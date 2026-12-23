#ifndef MANAGER_MOTION_H
#define MANAGER_MOTION_H

/* MANAGER motion resources and motion playback (src/xff/MANAGER/motion.c). */

#include "manager/rootfitting.h"

/* A vector the key decoders write; the short view keeps their stores in the Original's order. */
typedef union {
    float f[4];
    short h[8];
    s128 q;
} VecU;

typedef struct {
    float m[4][4];
} Matrix;

/* The class of a DLD object, and the DLD module holding objects of one class. */
typedef struct DldType {
    char x0[0xC];
    int stride;
} DldType;

typedef struct DldModule {
    char x0[0x8];
    DldType *type;
    int xC;
    char *data;
} DldModule;

/* Quantized keys of three components: component = key * scale / max + base. */
typedef struct {
    float base0, scale0;
    float base1, scale1;
    float base2, scale2;
    void *keys;
} QuantTrack3;

/* The same for four components (quaternions with one component rebuilt from the other three). */
typedef struct {
    float base0, scale0;
    float base1, scale1;
    float base2, scale2;
    float base3, scale3;
    void *keys;
} QuantTrack4;

/* Rotation about a fixed axis, keys are 16-bit angles. */
typedef struct {
    float base, scale;
    float x8;
    float xC;
    float x10;
    short *keys;
} AxisTrack;

/* One node animated besides the skeleton. The scale slot also holds boolean key ranges. */
typedef struct MotionOption {
    unsigned char scaleType;
    unsigned char rotType;
    unsigned char posType;
    unsigned char x3;
    void *pos;
    void *rot;
    void *scale;
} MotionOption;

/* Collision sphere keys. */
typedef struct {
    union {
        unsigned int id;
        unsigned char b[4];
    } h;
    float *data;
    void *extra;
} SphereTrack;

/* An animation resource. */
typedef struct AnimResource {
    short version;
    unsigned short flags;
    short frames;
    unsigned short rootType; /* bits 0-3: key type of rootData */
    unsigned char *nodeTypes;
    void *rootData;
    void **nodeData;
    int nodeCount;
    int optionCount;
    MotionOption *options;
    int dirType;
    void *dirData;
    unsigned char *optionIds;
    SphereTrack sphere;
    int gazeType;
    void *gazeData;
    unsigned char *dissolve;
    unsigned char *morph;
} AnimResource;

/* A definition's animation holds its resource. */
typedef struct AnimHolder {
    char x0[0x20];
    AnimResource *resource;
} AnimHolder;

typedef struct AnimDefinition {
    const char *name;
    char x4[8];
    AnimHolder *animation;
} AnimDefinition;

/* One motion of a blended motion; an array of these ends with a null definition. */
typedef struct BlendEntry {
    unsigned int definition;
    unsigned int focus;
    unsigned int flags;
} BlendEntry;

/* What a BlendEntry's definition refers to. */
typedef struct BlendTrack {
    char x0[0x50];
    unsigned int animation;
    char x54[8];
    int frames;
} BlendTrack;

/* A skeleton node. */
typedef struct SkelNode {
    char x0[0x10];
    Vec4 pos;
    Vec4 rot;
    int child;
    int sibling;
    int parent;
    int x3C;
} SkelNode;

/* The skeleton entry of an option node. */
typedef struct OptionNode {
    char x0[0x30];
    int parent;
    char x34[0xC];
} OptionNode;

typedef struct Skeleton {
    int x0;
    int nodeCount;
    SkelNode *nodes;
    char xC[0x18];
    OptionNode *optionNodes;
} Skeleton;

/* A character or layout object's class data, as far as node poses need it. */
typedef struct ActorPose {
    char x0[0x90];
    Vec4 x90;
    char xA0[0x94];
    Vec4 *rootPos;
    int x138;
    Vec4 *rootQuat;
    char x140[0x320];
    Vec4 x460;
    Vec4 x470;
} ActorPose;

/* Per node tracks of a motion applied over another (NS). */
typedef struct NsKeys {
    int types; /* bits 8-15: rotation key type, 16-23: position key type */
    void *pos;
    void *rot;
} NsKeys;

typedef struct NsTrack {
    int x0;
    int x4;
    NsKeys *keys;
} NsTrack;

typedef struct NsMotion {
    int x0;
    short frames;
    short x6;
    int x8;
    int xC;
    NsTrack *tracks;
} NsMotion;

/* One node of an object animation: its kind, and a track whose layout depends on the kind. */
typedef struct ObjectAnimationNode {
    int kind;
    int x4;
    unsigned char *track;
} ObjectAnimationNode;

typedef struct ObjectAnimation {
    short version;
    short x2;
    short frames;
    short x6;
    int *parentIds;
    int xC;
    ObjectAnimationNode *nodes;
} ObjectAnimation;

/* A sampled object animation node; the fields' meaning depends on type. */
typedef struct ObjectFrame {
    int type;
    int x4[3];
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    float f40;
    float f44[3];
    float f50;
} ObjectFrame;

/* Key tracks of an object animation node; types packs one key type per track. */
typedef struct KeyTrack {
    int types;
    void *data0;
    void *data1;
    void *data2;
    void *data3;
} KeyTrack;

typedef struct ByteKeyTrack {
    char type2;
    char type1;
    char type0;
    char x3;
    void *data0;
    void *data1;
    void *data2;
} ByteKeyTrack;

typedef struct NibbleKeyTrack {
    int type2 : 4;
    int typeB : 4;
    int type1 : 4;
    int type0 : 4;
    void *data0;
    void *data1;
    void *dataB;
    void *data2;
} NibbleKeyTrack;

typedef struct ColorKeyTrack {
    int types;
    void *data0;
    void *data1;
    void *data2;
    unsigned int lo : 4;
    unsigned int hi : 4;
    unsigned char color[3];
} ColorKeyTrack;

typedef struct PointColorKeyTrack {
    int types;
    void *data0;
    void *data1;
    void *data2;
    float pos[3];
    unsigned int lo : 4;
    unsigned int hi : 4;
    unsigned char color[3];
} PointColorKeyTrack;

/* What the key track samplers write. */
typedef struct KeySample {
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    Vec4 v3;
    Vec4 v4;
} KeySample;

typedef struct FlagSample {
    Vec4 v0;
    Vec4 v1;
    unsigned char flags[4];
    char x24[0xC];
    int mode;
    char x34[0xC];
    float f40;
} FlagSample;

typedef struct IdSample {
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    int id;
    int x34;
    int x38;
} IdSample;

typedef struct ColorSample {
    Vec4 v0;
    Vec4 v1;
    float x20;
    float x24;
    float x28;
    float x2C;
    float x30;
    unsigned char hi;
    unsigned char lo;
    float pos[3];
} ColorSample;

typedef struct RotColorSample {
    Vec4 v0;
    float x10;
    int x14;
    float x18;
    float x1C;
    float x20;
    unsigned char hi;
    unsigned char lo;
} RotColorSample;

typedef struct {
    char a, b, c;
} Bool3;

typedef struct {
    signed char b0;
    signed char b1;
    signed char b2;
} MotionBoolInfo;

typedef struct MotionDynamic {
    char x0[0xCC];
    int func;
    int arg;
} MotionDynamic;

typedef int (*MotionNodeCallback)(void *, float, int, float);

void GetMotionFloatFrameNoCaribration(Vec4 *out, AnimResource *motion, float frame, int count);
int GetMotionColSphereInfoIntFrame(float *out, AnimResource *motion, int frame);
int GetObjectAnimationFloatFrame(ObjectFrame *out, ObjectAnimation *animation, int index, float frame,
                                 float end);
void GetMotionMatrix(Matrix *out, Vec4 *qout, Skeleton *tree, Vec4 *quats, float *trans, Vec4 *scale);
void GetInitialInverseMatrix(Matrix *out, Skeleton *tree);
void DebugDispMotion(Skeleton *tree, char *mats, void *object, float *color, float scale);
void InitDebugMotion(void *partition);
unsigned int *getBlendBaseMotion(unsigned int *blend);
unsigned int *getBlendLastMotion(unsigned int *blend);
int GetMotionDirectResourceNodeQuaternionPosFloatFrame(Vec4 *q, Vec4 *pos, Skeleton *tree, AnimResource *motion,
                                                       int node, float frame);
AnimResource *GetAnimObjResource(unsigned int *reference);
char *DebugGetAnimObjName(unsigned int *reference);
float GetMotionOptionNodeNextSwitchFrameDirectResource(void *object, AnimResource *motion, int id, float frame,
                                                       int start);
float GetMotionOptionNodeNextSwitchFrame(void *object, unsigned int *reference, int id, float frame, int start);
void GetMotionOptionNodeBooleanInfoFloatFrame(Bool3 *out, unsigned int *reference, int node, float frame,
                                              float end);
int GetMotionNbOptionNodes(unsigned int *reference);
int GetMotionOptionNodePhysicalId(unsigned int *reference, int id);
int GetMotionVersion(unsigned int *reference);
int GetMotionResourceOriginalFrames(unsigned int *reference);
float GetMotionStretchRatio(unsigned int *reference);
void GetMotionIntFrame(Vec4 *out, unsigned int *reference, int frame, int count);
int GetMotionRootIntFrame(Vec4 *out, unsigned int *reference, int frame);
int GetMotionOptionNodeIntFrame(void *rot, float *pos, void *scale, unsigned int *reference, int node,
                                int frame);
void GetMotionRootFloatFrame(Vec4 *out, unsigned int *reference, float frame);
int GetMotionRootDirInfo(Vec4 *out, unsigned int *reference, float frame);
int GetMotionGazeDirInfo(Vec4 *out, unsigned int *reference, float frame);
int GetMotionColSphereInfo(float *out, unsigned int *reference, float frame);
void GetMotionFloatFrame(Vec4 *out, unsigned int *reference, Skeleton *tree, float frame);
void GetTRS_Onake_From_ObjectAnimation(ObjectFrame *t, Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *d);
void InterPOrObjectAnimation(ObjectFrame *obj, Vec4 *v1, Vec4 *v2, Vec4 *v3, Vec4 *v4, float t);
void SetTRS_Onake_From_ObjectAnimation(ObjectFrame *t, Vec4 *a, Vec4 *b, Vec4 *c, float *d);
int GetMotionFrameDirectResource(float *frame, float *total, AnimResource *resource, float step, float scale);
void GetMotionOptionNodeFloatFrameDirectResource(void *rot, void *pos, void *scale, AnimResource *motion, int node,
                                                 float frame);
int GetMotionOptionNodeParentId(Skeleton *tree, int node);
int GetMotionResourceFrames(unsigned int *reference);
void GetMotionNodeQuaternionPosToolCoord(Vec4 *q, Vec4 *pos, int id, int node, int toolCoordinates);
void GetMotionNodeQuaternionPos(Vec4 *q, Vec4 *pos, int id, int node, int toolCoordinates);
void GetMotionNodePos(Vec4 *pos, int id, int node, int toolCoordinates);
void GetMotionNodeGeoToolCoord(Vec4 *q, Vec4 *pos, Vec4 *scale, int id, int node, int toolCoordinates);
int GetMotionNodeIntFrameDirectResource(void *out, AnimResource *motion, int node, int frame);
void GetMotionFloatFrameWithLimitCaribration(Vec4 *out, unsigned int *reference, int *selector, float frame);
int GetMotionOptionNodeFloatFrame(void *rot, void *pos, void *scale, unsigned int *reference, int node,
                                  float frame);
int GetObjectAnimationParentNodeId(ObjectAnimation *animation, int node);
void GetMotionRootInfo(float *pos, float *delta, unsigned int *motion, float frame, float prevFrame, float scale);
void GetMotionRootShiftInfo(float *pos, float *delta, unsigned int *m0, unsigned int *m1, float frame0,
                            float prev0, float frame1, float prev1, float scale, float *quat);
int GetMotionFrame(float *frame, float *total, unsigned int *reference, float step, float scale);
int GetMotionFrameWithOutsideLimit(float *frame, float *total, int limit, float step, float scale);
void GetMotionBasePos(Vec4 *pos, float *base, Skeleton *tree, Vec4 *quats);
void GetMotionNodeBasePos(Vec4 *out, Skeleton *tree, Vec4 *quats, int node);
void GetMotionNodeBaseQuaternion(float *out, Skeleton *tree, Vec4 *quats, int node);
void GetMotionNodeParentBaseQuaternion(float *out, Skeleton *tree, Vec4 *quats, int node);
unsigned int GetMotionNodeExistNodeAnimationData(void *id, int node);
AnimResource *getAnimObjResource(unsigned int *reference);
void getMotionFloatFrameWithLimitCaribration(Vec4 *out, AnimResource *motion, int count, float frame);
void getMotionFloatFrame(Vec4 *out, AnimResource *motion, int count, float frame);
void GetMotionNS_RootInfo(VecU *work, float *out, NsMotion *m, int node, float t0, float t1, float scale);
void GetMotionNS_RootShiftInfo(VecU *work, VecU *out, NsMotion *m0, NsMotion *m1, int node, float t0, float r0,
                               float t1, float r1, float scale);
void GetMotionNS_RootDirInfo(void *out, NsMotion *motion, int node, float frame);
void DebugDumpMotion(void);
int IsFullFixFormat(int format);
void getPosPQSAnimIntFrame(float *out, MotionOption *option, int frame);
void getQuatPQSAnimIntFrame(void *out, MotionOption *option, int frame);
void InitMotionBoolInfo(MotionBoolInfo *info);
void SetMotionDynamicCallFunc(MotionDynamic *dynamic, int func, int arg);
int GetMotionResourceRotAngle(int type);
void MultiGlobalQuaternionToRootSkeleton(Vec4 *quats, Vec4 *rotation, Skeleton *tree);
float GetDissolveAnimation(unsigned int *reference, int frame);
void GetMotionMatrixOfTargetFromRoot(Matrix *mtx, Vec4 *qout, Skeleton *tree, Vec4 *rot, Vec4 *root,
                                     Vec4 *scale, int node);
void GetMotionMatrixOfTargetFromParent(Matrix *mtx, Vec4 *qout, Skeleton *tree, Vec4 *rot, Vec4 *root,
                                       Vec4 *scale, int node);
void GetMotionMatrixOfChildsFromTarget(Matrix *mtx, Vec4 *qout, Skeleton *tree, Vec4 *rot, void *unused,
                                       Vec4 *scale, int node);
float GetMorphAnimation(unsigned int *reference, float frame);
void resourceRot(Vec4 *quats, float *v1, float *v2, int mode, Skeleton *tree);
int GetMotionRootDirInfoIntFrame(void *out, AnimResource *motion, int frame);
int GetMotionGazeDirInfoIntFrame(void *out, AnimResource *motion, int frame);
void GetBlendedMotion(Vec4 *out, Vec4 *a, Vec4 *b, int count, float t);
void GetBlendedMotionRoot(Vec4 *out, Vec4 *a, Vec4 *b, float t);
void CopyMultiQuaternionFromMotionRotElem(Vec4 *dst, Vec4 *src, int count);
void InitAnimationData(void);
unsigned int *getBlendFirstMotion(unsigned int *blend);
void GetMotionOptionNodeBooleanInfoFloatFrameDirectResource(Bool3 *out, AnimResource *motion, int node,
                                                            float frame, float end);

#endif /* MANAGER_MOTION_H */
