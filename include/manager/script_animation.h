#ifndef MANAGER_SCRIPT_ANIMATION_H
#define MANAGER_SCRIPT_ANIMATION_H

#include "port.h"
#include "common.h"
#include "manager/layoutobj.h"
#include "manager/motion.h"
#include "manager/windmanager.h"

/* MANAGER script animation objects, isys type 0xD (src/xff/MANAGER/script_animation.c). A field named xNN is at
 * offset 0xNN and its meaning is unknown. */

/* One node of an animation definition. param is a definition, with bit 31 (LWS orient) or 30 (script layout) set. */
typedef struct {
    int type;
    int param;
    signed char enabled;
    char x9;
    signed char flag; /* 0xA */
    char xB;
} ScriptAnimSubDef;

/* What a node has created: a child object, or a fog, light or effect handle. */
typedef struct {
    unsigned char *child;
    void *env;
} ScriptAnimSub;

typedef struct {
    int x0;
    int animation; /* reference to the object animation resource */
    char x8[0x5C];
    void (*onPlay)(unsigned char *); /* 0x64 */
    void (*onEnd)(unsigned char *);
} ScriptAnimRes;

typedef struct {
    int n;
    short playMode;
    short playMode2;
    int sequenceCount;
    float *sequences;
    float *start;
    ScriptAnimRes *res; /* 0x14 */
    ScriptAnimSubDef *subs;
} ScriptAnimHeader;

typedef struct {
    char x0[0xC];
    int frameTable; /* reference */
    int volume;     /* 0x10: reference */
    union {
        unsigned int word;
        struct {
            unsigned int max : 4; /* most objects of this definition alive at once, 0 for no limit */
            unsigned int count : 4;
        } use;
        struct {
            short x14;
            short x16;
        } half;
    } flags; /* 0x14 */
    char x18[0x48];
    int effect; /* 0x60: reference */
} ScriptAnimDef;

typedef struct {
    char x0[0x20];
    ObjectAnimation *animation;
} ScriptAnimHolder;

/* The animation class at 0x2E0 of the work, also what GetAnimationClass returns. */
typedef struct {
    char x0[8];
    float frame;
    float lastFrame;
    char x10[0x10];
    int ended; /* 0x20 */
    int x24;
    float ratio; /* 0x28 */
    float inverseRatio;
    char table[0x18]; /* 0x30 */
} ScriptAnimClock;

/* The work of a script animation object, at offset 0x20 of the object. */
typedef struct {
    char x0[0x70];
    LayoutObjClass layout; /* 0x70 */
    char x230[0xB0];
    ScriptAnimClock clock;    /* 0x2E0 */
    ScriptAnimHeader *header; /* 0x328 */
    ScriptAnimDef *def;
    ScriptAnimHolder *holder;
    ObjectAnimation *animation;
    ScriptAnimSub *subs; /* 0x338 */
    void *volume;        /* judge volumes */
    int playCount;       /* 0x340 */
    int x344;
    int *done; /* 0x348 */
    int clothCount;
    int motSyncSlot; /* 0x350 */
    unsigned char **cloths;
    void (*geometryOverride)(unsigned char *, int); /* 0x358 */
    int geometryOverrideArg;
    int childGroup;       /* 0x360 */
    signed char playMode; /* 0x364 */
    char x365;
    signed char sequence;
    signed char x367;
    signed char still; /* 0x368: no parent and fewer than three frames */
    signed char x369;
} ScriptAnimWork;

/* What SequenceKickWind and its variants are given. */
typedef struct {
    signed char *flag;
    float *x4;
    float *x8;
    float *xC;
    char geometry[0x40];
} ScriptWindGeometry;

/* The same as a block to copy. */
typedef struct {
    EE_LONG d[10];
} ScriptWindGeometryCopy;

/* What CreateScriptAnimationSequence takes. */
typedef struct {
    int *def;
    void *heap;
    void *parent; /* geometry pointer */
    void *pos;
    void *quat;
    void *link;
    void *obj;
    int x1C;
    int x20;
    int x24;
    int x28;
} ScriptAnimSeqParam;

/* A node definition that starts a script animation ("LWS"), and one that makes a script layout object. */
typedef struct {
    int x0;
    int def; /* reference */
    int x8;
    float xC;
    int x10;
    unsigned int flags; /* 0x14: bit 0 init; 9 to 14 are read by kickLWS */
    int x18;
    int mode;
} ScriptLwsDef;

typedef struct {
    int x0;
    int group;
} ScriptLayoutSubDef;

/* The definition a script animation object is created from: a layout definition and the sequence's own part. */
typedef struct {
    LayoutDef layout;
    int x7C;
    int x80;
    int x84;
    int x88;
    int x8C;
    int x90;
    int x94;
    int x98;
    int x9C;
    int xA0;
    void *group; /* 0xA4 */
    int xA8;
    ScriptAnimDef *def;
    int play; /* 0xB0 */
    int playArg;
    int second;
    union {
        int word;
        unsigned char byte;
    } xBC;
} __attribute__((aligned(16))) ScriptAnimObjDef;

typedef struct {
    int x0;
    void *x4; /* group */
    int x8;
    void *group; /* 0xC */
    int x10;
    void *lwsGroup;
    int x18;
    int x1C;
    int x20;
    void (*initLws)(unsigned char *);
    int *groups; /* 0x28 */
} ScriptAnimationGlobalBaseInfo;

/* A judge volume as the debug draw sees it. */
typedef struct {
    LayoutVec pos;
    LayoutVec quat;
    LayoutVec x20;
    LayoutVec x30;
    LayoutVec scale; /* 0x40 */
    int type;        /* 0x50 */
    float values[3];
} ScriptJudgeVolume;

typedef struct {
    char x0[0x5C];
    int x5C;
} ScriptCharMotion;

typedef struct {
    ScriptCharMotion *motion;
    char x4[0x18];
    float x1C;
} ScriptCharPlayback;

/* The parts of a character object's class that are used here. */
typedef struct {
    char x0[0x1C0];
    ScriptCharPlayback playback; /* 0x1C0 */
    char x1E0[0x12C];
    char *animations; /* 0x30C */
    char x310[0x60];
    short surface; /* 0x370 */
    short collision;
    float x374;
    char x378[0x1AC];
    float x524;
    char x528[0x86E];
    char group[1]; /* 0xD96 */
    char xD97[0xA1];
    int *surfaces; /* 0xE38 */
} ScriptCharView;

typedef union {
    float values[4];
    EE_LONG words[2];
} ScriptDebugColor;

#ifdef __clang__ /* the syntax check's pointers are 8 bytes */
#define SCRIPT_ANIM_OFFSET(type, field, offset) typedef char type##_##field##_at[1]
#else
#define SCRIPT_ANIM_OFFSET(type, field, offset) \
    typedef char type##_##field##_at[(int)&((type *)0)->field == (offset) ? 1 : -1]
#endif

SCRIPT_ANIM_OFFSET(ScriptAnimWork, clock, 0x2E0);
SCRIPT_ANIM_OFFSET(ScriptAnimWork, header, 0x328);
SCRIPT_ANIM_OFFSET(ScriptAnimWork, subs, 0x338);
SCRIPT_ANIM_OFFSET(ScriptAnimWork, x369, 0x369);
SCRIPT_ANIM_OFFSET(ScriptAnimDef, effect, 0x60);
SCRIPT_ANIM_OFFSET(ScriptAnimRes, onPlay, 0x64);
SCRIPT_ANIM_OFFSET(ScriptAnimObjDef, group, 0xA4);
SCRIPT_ANIM_OFFSET(ScriptAnimObjDef, xBC, 0xBC);
SCRIPT_ANIM_OFFSET(ScriptCharView, animations, 0x30C);
SCRIPT_ANIM_OFFSET(ScriptCharView, x524, 0x524);
SCRIPT_ANIM_OFFSET(ScriptCharView, surfaces, 0xE38);

void SetScriptAnimationObjAccessSwitch(unsigned char *object, int enabled);
int StartAnimationSubObjInfinitePart(int childGroup, unsigned char *child, int arg, unsigned char *obj, int x4,
                                     int type, ObjectFrame *frame, int handle);
int PlayScriptAnimationSequence(unsigned char *obj, int arg, int seq, int mode);
unsigned char *CreateScriptAnimationObj(void *heap, int extra, ScriptAnimObjDef *def);
void *CreateScriptAnimationSequence(ScriptAnimSeqParam *param);
void *kickLWS(ScriptLwsDef *def, int unused, unsigned char *obj, int arg, void *group, void *gp);
void updateLayoutGeo(LayoutObjClass *layout, unsigned char *target, int node, LayoutVec *geo, float dt);
void updateCamVibGeo(unsigned char *obj, unsigned char *target, int node, LayoutVec *geo, int handle, int flag);
void updateLightGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *light);
int updateDamageGeo(unsigned char *self, unsigned char *obj, int node, ObjectFrame *frame, int power, int type);
void updateObjectGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int unused4,
                     int unused5, float dt, int flag);
void updateSEGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                 LayoutVec *geo, int handle, int flag);
void updateParticleGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                       LayoutVec *geo, unsigned char *follow, void *effect, int id, int flag,
                       int (*kickfn)(int, unsigned char *, unsigned char *, int, void *),
                       int (*toggle)(void *, int, int));
void updateLWSTriggerGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                         LayoutVec *geo, int def, int arg);
void updateVolumeShapePQSGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                             int flag, void (*cb)(unsigned char *, LayoutObjClass *));
void update_camera_region_geometry(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame,
                                   int type);
void updateGameLightGeo(LayoutObjClass *layout, ObjectFrame *frame, void *light);
void updateClipGameLightGeo(LayoutObjClass *layout, ObjectFrame *frame, void *light);
void UpdateOutRangeLightGeo(LayoutObjClass *layout, ObjectFrame *frame, void *light);
int ExecObjectAnimation(unsigned char *obj, int arg, float rate, float dt);
int ExecMotionSyncAnimation(unsigned char *obj, int arg, float t, float dt);
void SetScriptAnimationGlobalBaseInfo(ScriptAnimationGlobalBaseInfo *source);
void *GetScriptAnimationGlobalBaseInfo(void);
int GetScriptAnimationWindParam(WindParam *out, ScriptWindGeometry *source);
void CopyScriptAnimationWindParam(EE_LONG *dst, EE_LONG *src);
void CopyScriptAnimationWindGeometryPointer(ScriptWindGeometryCopy *dst, ScriptWindGeometryCopy *src);
void *getLWSDebugMode(void);
void *getLWSDebugMode2(void);
void *getExternalLWSFlag(void);
char *GetScriptAnimationClass(unsigned char *obj);
void *SetScriptAnimationSinglePlay(ScriptAnimSeqParam *param);
int SetScriptAnimationObjGeometryOverrideCallBackFunc(unsigned char *obj, void (*func)(unsigned char *, int),
                                                      int arg);
void SetScriptAnimationObjChildEntryGroup(unsigned char *obj, int group);
void SetScariptAnimationObjMotSyncSlotId(unsigned char *obj, int slot);
int kickEffect(int id, unsigned char *b, unsigned char *c, int d, void *gp);
int kickParticle(int id, unsigned char *b, unsigned char *c, int d, void *gp);
int particleOnOff(void *effect, int id, int on);
void *GetScriptAnimationObjChildObjWithName(unsigned char *object, const char *name);
int IsNonISysObjTypeRes(int type);
void SubCallDeleteFuncNonISysObjTypeRes(void *handle, int type);
int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(void *info, unsigned char *object, void *pos);
int ScriptAnimationObjOfJudgeVolumeObject(void *info, unsigned char *object);
void GetScriptAnimationSubObjectWithTypeFiltering(unsigned char *object, int type,
                                                  void (*callback)(void *, void *), void *context);
void DebugDispVolumeShapeColor(ScriptJudgeVolume *shape, float *color);
void DebugDispVolumeShape(ScriptJudgeVolume *shape);
void DebugDispVolumeAll(unsigned char *actor, unsigned int *attribute);
void DebugDispVolumeAllColor(unsigned char *actor, unsigned int *attribute, float *color);
void DeleteAllActiveScriptAnimationObj(void);
float GetScriptAnimationObjResourcePlayTime(unsigned char *obj);
float GetMotionResourceTime(ObjectAnimation *animation, float fps);
void ReparentChildObjects(unsigned char *obj);

#endif /* MANAGER_SCRIPT_ANIMATION_H */
