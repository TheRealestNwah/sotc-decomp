/* A character's motion changes and animation: applies requested and predicted motion changes, steps the
 * playing motion, turns the root and keeps the addition animations running. */
#include "port.h"
#include "manager/character_motion.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* A DLD data object: the table a reference's handle points into. */
typedef struct {
    char pad0[0xC];
    int size;
} DldType;

typedef struct {
    char pad0[8];
    DldType *type;
    int count;
    char *data;
} DldTable;

typedef struct {
    char x0[0x14];
    int frames;
} AnimObjResource;

typedef struct {
    unsigned int w[7];
} OrientEntry;

/* One entry of a class's motion table, by motion kind. */
typedef struct {
    unsigned int ref;
    unsigned char loop;
    unsigned char restart;
} MotionRef;

typedef struct {
    unsigned int kind;
    MotionRef e[2];
    char x14[0x4C - 0x14];
} MotionEntry;

/* One entry of a class's motion shift table. */
typedef struct {
    unsigned int kind;
    unsigned int target;
    unsigned int ref;
    float frame;
    float blend;
    void (*func)(void *);
    char x18[0x1C - 0x18];
} Shift;

/* The argument of CreateScriptAnimationSequence. */
typedef struct {
    void *data;
    void *pattern;
    void *node;
    int x0C;
    int x10;
    int x14;
    void *object;
    int x1C;
    int x20;
    int x24;
    int x28;
} SequenceParam;

typedef struct {
    char node[0x40];
    SequenceParam param;
} SyncSetup;

typedef struct {
    float speed;
    float rate;
    float maxSpeed;
    float angle;
    float angleRate;
    float maxAngle;
} JumpLimit;

typedef struct {
    float angle;
    float vx;
    float vy;
    float vz;
    unsigned int flags;
    float speed;
    float rate;
    unsigned char xz1;
    char x1D[3];
    float speed2;
    float rate2;
    unsigned char xz2;
    char x29[3];
    float maxSpeed;
} JumpVel;

extern char *DldSysUndefSymbol;
extern void *MotionKind_ALWAYS;
extern void *MotOriKind_ELSE;
extern int _ElseOriKind;
extern void *MotRootDyn_XZFIT;
extern void *MotRootDyn_DIRECTPLAY;
extern void *MotRootDyn_FREEFALL;
extern void *MotRootDyn_FREEFALL_FORCESTOP;
extern void *MotRootDyn_MODECHANGE;
extern void *JumpVelocityDef_IGNORE_MOTION_VELOCITY;
extern void *JumpVelocityDef_NOT_ADD_FLOOR_SPEED;
extern Vec4 ZeroVector;
extern Vec4 YUnitVector;
extern Vec4 YUnitVectorInv;
extern Vec4 IdentityQuaternion;
extern char ZeroPoint[];
extern char rootPtn[];
extern unsigned char D_00136AE4[];
extern unsigned char D_00136AE8[];
extern void (*D_00136AF0)(void *, int);
extern int D_00136AF4;

extern void InitAnimationClass(void *, Motion *);
extern void ResetAnimeFrameTableInfo(void *, void *, void *);
extern int GetAnimationClassCurrentInfo(CharAnim *, void *, float, float);
extern int GetMotionResourceFrames(void *);
extern int GetMotionResourceOriginalFrames(void *);
extern float GetMotionStretchRatio(void *);
extern int GetMotionFrame(float *, float *, void *, float, float);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern int CreateScriptAnimationSequence(void *);
extern void SetScariptAnimationObjMotSyncSlotId(int, int);
extern void PlayScriptAnimationSequence(int, int, int, int);
extern void SetScriptAnimationObjChildEntryGroup(int, void *);
extern void ExecMotionSyncAnimation(int, int, float, float);
extern void EntryScriptAnimationObjJudgeVolumeGroup(int, void *);
extern void isysAddGroupWithLinkParam(int, void *, int, int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(void *, int);
extern void isysGroupForExit(int, int);
extern void ForceAcceptMotionControlChange(CharacterClass *, void *);
extern void SetLayoutClassRootQuaternion(CharacterClass *, Vec4 *);
extern void SetQuaternionByAxisRotate(Vec4 *, short, float, float, float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, short, void *);
extern int GetRootRotStatus(void *, Vec4 *, float);
extern void EnableCharacterObjMotionRootRotDynamics(void *);
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void InitScriptControlButtonCallBack(ButtonCallback *);
extern DemoOrient *GetDemoOrientNext(void *);
extern void *GetScrLwsOriClass(void *);
extern void *memset(void *, int, unsigned int);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern void GetPlaneTopDir(void *, void *);
extern float GetTargetLocalDir(void *, void *, void *);
extern float GetTurnYLimitAngleFromGlobalDir(void *, void *, void *, float);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern void iosGetRotYVector(void *, void *, float);
extern void iosGetStabXZVector(Vec4 *, Vec4 *);
extern float iosGetATan2fExact(float, float);
extern void *getAnimObjResource(void *);
extern void GetMotionFloatFrameWithLimitCaribration(Vec4 *, void *, float, Skeleton *);
#ifdef TARGET_PC
#define GetMotionFloatFrameWithLimitCaribration(a0, a1, a2, a3) \
    ((void (*)(int, int, int, float))GetMotionFloatFrameWithLimitCaribration)(a0, a1, a3, a2)
#endif
extern void getMotionFloatFrameWithLimitCaribration(Vec4 *, void *, int, float);
extern void GetMotionFloatFrame(Vec4 *, void *, Skeleton *, float);
extern void getMotionFloatFrame(Vec4 *, void *, int, float);

static void func_00051A60(void *object, CharacterClass *cls, int slot, Motion *motion, float frames);
static int func_00053F80(MotionPrediction *out, CharacterClass *c, CharAnim *anim, Motion *motion, void *kind);
static int func_00054F18(MotionPrediction *out, CharacterClass *c, CharAnim *anim, Motion *motion);
static int func_00056C50(void *object, float dt);

/* request and PredictMotionChangeState leave the fifth argument (kind) in $8 by a register variable. */
typedef int (*PredictKindInRegister)(MotionPrediction *, CharacterClass *, CharAnim *, Motion *);
static int func_00056F60(void *object, float dt);

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(char **)((char *)reference - offset) : 0;
}

static inline DldTable *dldObject(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? (DldTable *)module : 0;
}

static inline int dldCount(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

static inline void *dldData(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? ((DldTable *)module)->data : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    DldTable *table = offset != 0 ? *(DldTable **)((char *)reference - offset) : 0;

    return table != 0 && (char *)table != DldSysUndefSymbol
               ? table->data + ((encoded >> 18) & 0xFFF) * table->type->size
               : 0;
}

/* dldEntry reading the handle again for the index. */
static inline void *dldElement(unsigned int *reference)
{
    DldTable *table = (DldTable *)dldModule(reference);

    return table != 0 && (char *)table != DldSysUndefSymbol
               ? table->data + ((*reference >> 18) & 0xFFF) * table->type->size
               : 0;
}

/* Starts an addition animation of a motion in a slot. */
static void func_00051958(AdditionSlot *slot, Motion *motion)
{
    void *a;
    void *b;

    InitAnimationClass(&slot->anim, motion);
    a = dldEntry(&motion->x48);
    b = dldEntry(&motion->x4C);
    ResetAnimeFrameTableInfo(slot->anim.table, a, b);
    slot->state = 0;
}

/* Starts the addition animation and the script animations synchronized with it. */
static void func_00051A60(void *object, CharacterClass *cls, int idx, Motion *motion, float frames)
{
    char node[0x40];
    SequenceParam param;
    AdditionSlot *slot;
    MotionCallback *callback;
    unsigned int *reference;
    void *data;
    CharacterClass *c;
    int sequence;
    int i;
    int n;

    slot = &cls->additions[idx];
    func_00051958(slot, motion);
    callback = motion->enter;
    for (i = 4; i >= 0; i--) {
        if (*callback != 0)
            (*callback)(object);
        callback++;
    }
    CallMotShiftCallBackElemEntryFunc(&cls->callbacks, motion, object);
    CallMotShiftCallBackElemEntryFunc(&cls->callbacks, motion, object);
    reference = motion->sync;
    for (n = 1; n != -1; n--) {
        data = dldEntry(reference);
        if (data != 0) {
            c = GetCharacterClass(object);
            SetGeometryPointerNodePosState(node, object, -1, &IdentityQuaternion, ZeroPoint);
            param.data = data;
            param.pattern = rootPtn;
            param.node = node;
            param.x0C = 0;
            param.x10 = 0;
            param.x14 = 0;
            param.object = object;
            param.x1C = c->x57C;
            param.x20 = 0;
            param.x24 = 0;
            param.x28 = -1;
            sequence = CreateScriptAnimationSequence(&param);
            if (sequence != 0) {
                SetScariptAnimationObjMotSyncSlotId(sequence, idx);
                PlayScriptAnimationSequence(sequence, 0, -1, 2);
                SetScriptAnimationObjChildEntryGroup(sequence, slot);
                ExecMotionSyncAnimation(sequence, 0, frames, 1.0f / frames);
                EntryScriptAnimationObjJudgeVolumeGroup(sequence, c->judgeGroup);
                isysAddGroupWithLinkParam(sequence, slot, 0, 0);
            }
        }
        reference++;
    }
}

static inline void finishAddition(void *object, AdditionSlot *slot)
{
    CharacterClass *c = GetCharacterClass(object);
    Motion *motion = slot->anim.motion;
    int i;

    slot->state = -2;
    for (i = 0; i < 2; i++) {
        if (motion->leave[i] != 0)
            motion->leave[i](object);
    }
    CallMotShiftCallBackElemLeaveFunc(&c->callbacks, motion, object);
    CallMotShiftCallBackElemLeaveFunc(&c->callbacks, motion, object);
    ReleaseCharacterClassAddMotSyncAnim(slot);
}

/* Steps the addition animations. */
static void func_00051CA0(void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    int i;

    for (i = 0; i < c->additionCount; i++) {
        AdditionSlot *slot = &c->additions[i];

        if (slot->state == -1)
            finishAddition(object, slot);
        if (slot->state >= 0) {
            CharAnim *anim = &slot->anim;
            Motion *motion;
            void *resource;
            float frames;

            anim->prevFrame = anim->frame;
            motion = anim->motion;
            resource = motion->resource;
            frames = motion->x5C;
            if ((motion->x18 >> 1) & 1)
                frames *= c->x374 * c->x524;
            if (GetAnimationClassCurrentInfo(anim, resource, frames, dt)) {
                slot->state = -1;
                anim->frame = GetMotionResourceFrames(resource);
            }
            if (slot->blendLength != 0.0f) {
                float ratio = 1.0f;

                if (!(slot->blendLength < anim->frame))
                    ratio = anim->frame / slot->blendLength;
                slot->blendRatio = ratio;
            } else
                slot->blendRatio = 1.0f;
        }
    }
}

static inline MotionShift *motionShift(Motion *motion)
{
    if (motion != 0)
        return (MotionShift *)dldEntry(&motion->shift);
    return 0;
}

/* Puts a motion on the character at once, without a change. Returns its resource. */
void *ForceAcceptMotion(CharacterClass *c, Motion *motion, float frame)
{
    CharAnim *anim = &c->anim;
    char *resource;
    MotionShift *shift;

    anim->motion = motion;
    if (motion != 0) {
        int frames;
        float ratio;
        float f;

        resource = motion->resource;
        frames = GetMotionResourceFrames(resource);
        ratio = GetMotionStretchRatio(resource);
        f = frame * ratio;
        anim->stretch = ratio;
        anim->invStretch = 1.0f / ratio;
        if ((float)frames <= f)
            c->interpLength = (float)frames;
        else
            c->interpLength = f;
        if (c->x1140->x138 == 0.0f)
            c->x740 = f;
    } else {
        c->interpLength = 0.0f;
        anim->stretch = 1.0f;
        anim->invStretch = 1.0f;
        if (c->x1140->x138 == 0.0f)
            c->x740 = 0.0f;
        resource = motion->resource;
    }
    c->x73C = 0.0f;
    shift = motionShift(motion);
    if (shift != 0) {
        c->shiftable = 1;
        c->rateMax = shift->rateMax;
        c->rateMin = shift->rateMin;
        c->x5CC = shift->x10;
        c->x5D0 = shift->x14;
        c->x5D4 = shift->x18;
        c->savedRate = anim->rate;
        c->x5D8 = shift->x8;
        c->x5DC = shift->x4;
        c->x5E0 = 0;
        c->x5E1 = 0;
    } else {
        c->shiftable = 0;
    }
    anim->rate = 1.0f;
    return resource;
}

void ResetCharacterClassAnimeFrameTableInfo(CharacterClass *c)
{
    Motion *motion = c->anim.motion;

    if (motion != 0)
        ResetAnimeFrameTableInfo(c->anim.table, dldEntry(&motion->x48), dldEntry(&motion->x4C));
}

/* Applies a requested change of the motion's play speed. */
static void func_00052170(CharacterClass *c, float dt)
{
    int mode = c->playSpeed;
    CharAnim *anim;
    float min;
    float max;

    if (mode == 0)
        return;
    if (c->shiftable != 0) {
        anim = &c->anim;
        min = c->rateMin;
        max = c->rateMax;
        switch (mode) {
        case 1:
            anim->rate += (max - min) * dt / c->x5CC * c->x5E4;
            if (max < anim->rate)
                anim->rate = max;
            break;
        case -1:
            anim->rate -= (max - min) * dt / c->x5D0 * c->x5E4;
            if (anim->rate < min)
                anim->rate = min;
            break;
        case -2:
            anim->rate -= (max - min) * dt / c->x5D4 * c->x5E4;
            if (anim->rate < min)
                anim->rate = min;
            break;
        }
        if (c->x5D8 >= anim->rate)
            c->x5E0 = 1;
        if (c->x5DC <= anim->rate)
            c->x5E1 = 1;
    }
    c->playSpeed = 0;
}

/* add3 and normalize3 are one asm per operation: the instruction count decides which register
 * rotation gets in func_00052288. */
static inline void add3(void *out, void *a, void *b)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(a));
#endif
#ifdef TARGET_PC
    {
        vu0_load(6, (char *)(b));
    }
#else
    __asm__ __volatile__("lqc2 vf6, 0x0(%0)\n" : : "r"(b));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
    }
#else
    __asm__ __volatile__("vadd.xyz vf5, vf5, vf6\n");
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline void normalize3(void *out, void *in)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(in));
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(in));
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
    }
#else
    __asm__ __volatile__("vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n");
#endif
#ifdef TARGET_PC
    {
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
    }
#else
    __asm__ __volatile__("vrsqrt Q, vf0w, vf7w\n");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
    }
#else
    __asm__ __volatile__("vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n");
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

/* The direction a slope makes a character slide in. */
static inline int slideDir(Vec4 *dir, CharacterClass *c, void *surface, void *geometry)
{
    if (geometry != 0) {
        void *plane = GetGeometryPointerSurfacePlane(surface);
        Vec4 pull;

        dir->q = ZeroVector.q;
        dir->f[1] += -14.699999f;
        vu0_scale3(&pull, &c->env->x60, 1.0f);
        add3(dir, dir, &pull);
        GetPlaneFittingVector(dir, plane, dir);
        normalize3(dir, dir);
        vu0_scale3(dir, dir, -1.0f);
        return 1;
    }
    return 0;
}

/* Replaces dir by up when it is almost straight ahead or behind. */
static inline void avoidSide(Vec4 *dir, void *rotation, Vec4 *up)
{
    Vec4 local;
    float side = GetTargetLocalDir(&local, rotation, dir);

    if (side < 0.0f ? side < -0.95f : 0.95f < side)
        dir->q = up->q;
}

static inline float approach(float now, float target, float dt, float time)
{
    if (time <= 0.001f) {
        return target;
    } else {
        float ratio = dt / time;

        ratio = ratio <= 1.0f ? ratio : 1.0f;
        return target * ratio + now * (1.0f - ratio);
    }
}

/* out = in turned about the vertical axis. */
static inline void turnY(Vec4 *out, Vec4 *in, short angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(&turn, angle, &YUnitVector);
    vu0_quatMul(out, in, &turn);
}

static inline void turnRoot(CharacterClass *c, short angle)
{
    Vec4 result;
    int kind;

    turnY(&result, c->rootQuat, -angle);
    SetLayoutClassRootQuaternion(c, &result);
    kind = c->x438;
    if (kind == (int)MotRootDyn_XZFIT)
        iosGetRotYVector(&c->x6D0, &c->x6D0, angle * 3.14159265f / 32768.0f);
}

/* Turns a character toward the direction its motion asks for. */
static void func_00052288(CharacterClass *c, float dt)
{
    Motion *motion = c->anim.motion;

    if (motion != 0) {
        void *surface;
        void *geometry;
        Vec4 *dir;
        int turnSpeed;
        void *rotation;

        c->x43C = 0.0f;
        surface = c->ground;
        geometry = c->geometry;
        dir = &c->direction;
        turnSpeed = motion->turnSpeed;
        rotation = c->rootQuat;
        if (turnSpeed >= 0) {
            float scale;
            float speed;
            float now;

            if (c->x362 != 0 && c->x10CC > motion->x40)
                scale = motion->x3C;
            else
                scale = 1.0f;
            speed = (float)turnSpeed * scale;
            { /* the block frees the stack slots of the helpers' vectors */
                switch (c->directionMode) {
                case 5:
                    if (!slideDir(dir, c, surface, geometry))
                        break;
                    goto turn;
                case 3:
                    if (geometry == 0)
                        break;
                    GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                    avoidSide(dir, rotation, &YUnitVector);
                    goto turn;
                case 4:
                    if (geometry == 0)
                        break;
                    GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                    avoidSide(dir, rotation, &YUnitVectorInv);
                    vu0_scale3(dir, dir, -1.0f);
                case 1:
                turn:
                    {
                        Vec4 local;
                        float angle = -GetTurnYLimitAngleFromGlobalDir(&local, rotation, dir,
                                                                       speed * dt * 0.01745329252f);

                        c->turnRate = approach(c->turnRate, angle / dt * 57.29578f, dt, motion->turnTime);
                        break;
                    }
                default:
                    c->turnLevel = 0.0f;
                case 2:
                    c->turnRate = approach(c->turnRate, speed * c->turnLevel, dt, motion->turnTime);
                    break;
                }
            }
            now = c->turnRate;
            if (now < 0.0f ? now < -0.001f : 0.001f < now) {
                turnRoot(c, -(int)(now * dt * 32768.0f / 180.0f));
                c->x43C = c->turnRate * 0.01745329252f * c->xA20 * 0.01f * c->x3D4;
            }
        } else {
            c->turnRate = 0.0f;
            switch ((unsigned int)c->directionMode) {
            case 3:
                if (geometry == 0)
                    break;
                GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                avoidSide(dir, rotation, &YUnitVector);
                goto face;
            case 4:
                if (geometry == 0)
                    break;
                GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                vu0_scale3(dir, dir, -1.0f);
                avoidSide(dir, rotation, &YUnitVectorInv);
            case 1:
            face:
                turnRoot(c, GetTurnYAngleFromGlobalDir(rotation, dir) * 32768.0f / 180.0f);
                c->directionMode = 0;
                break;
            case 2:
                break;
            }
        }
    }
    {
        float time = c->x404;

        c->directionMode = 0;
        if (time < dt) {
            c->x728 = c->x43C;
        } else {
            float ratio = dt / time;

            c->x728 = c->x728 * (1.0f - ratio) + c->x43C * ratio;
        }
    }
}

/* The entry of a class's motion table for a kind of motion, or for any kind. */
static void *func_00052A80(unsigned int *handle, void *key, int idx)
{
    MotionEntry *tab = dldData(handle);
    int n;
    int i;
    void *kind;

    if (tab == 0) {
        return 0;
    }
    n = dldCount(handle);
    if (key != 0) {
        i = n - 1;
        if (n != 0) {
            do {
                kind = dldElement(&tab->kind);
                if (kind == MotionKind_ALWAYS || kind == key) {
                    return &tab->e[idx];
                }
                tab++;
            } while (i-- != 0);
            return 0;
        }
    } else {
        tab = &tab[n - 1];
        if (dldElement(&tab->kind) == MotionKind_ALWAYS) {
            return &tab->e[idx];
        }
    }
    return 0;
}

static inline void wrapInto(float *p, float lim, int frames)
{
    float v = *p;

    *p = v - frames * (int)(v / lim);
}

/* Takes over the source character's animation with this class's own motion for it. */
static MotionRef *func_00052C88(CharAnim *out, CharacterClass *c, float dt)
{
    CharacterClass *source = GetCharacterClass(c->source);
    CharAnim *src = &source->anim;
    int idx = -1;
    MotionRef *ref;
    int frames;
    float lim;

    if (c->orient != 0) {
        idx = c->orient->index;
    }
    if (idx >= 0) {
        ref = func_00052A80(c->x10F8, src->motion, idx);
    } else {
        ref = 0;
    }
    out->prevMotion = out->motion;
    if (ref == 0) {
        out->motion = 0;
    } else {
        out->motion = dldElement(&ref->ref);
    }
    if (c->xD91 == 1 && source->x1070 == 0) {
        out->prevMotion = out->motion;
    }
    c->xD91 = source->x1070;
    out->frame = src->frame;
    out->prevFrame = src->prevFrame;
    out->ended = src->ended;
    out->total = src->total;
    if (out->motion != 0) {
        frames = GetMotionResourceOriginalFrames(out->motion->resource);
        if (ref->loop != 0) {
            frames = frames - 1;
            lim = (float)frames;
            if (lim < out->frame) {
                wrapInto(&out->frame, lim, frames);
            }
            if (lim < out->prevFrame) {
                wrapInto(&out->prevFrame, lim, frames);
            }
        } else {
            float max = (float)frames;

            if (max < out->frame) {
                out->frame = max;
            }
            if (max < out->prevFrame) {
                out->prevFrame = max;
            }
            if (max < out->total) {
                out->total = max;
            }
        }
    }
    return ref;
}

static inline int findSlot(AdditionSlot *p, int n, void *motion)
{
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->state != -2 && p->anim.motion == motion)
            return i;
    }
    return -1;
}

static inline int findFree(AdditionSlot *p, int n)
{
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->state == -2)
            return i;
    }
    return -1;
}

/* Starts or restarts the addition motion of an ALWAYS shift. */
static void func_00052EA8(void *object, CharacterClass *cls, Shift *shift, float frames)
{
    Motion *motion;
    AdditionSlot *slots;
    AdditionSlot *slot;
    int n;
    int i;
    int ok;
    float t;
    float blend;
    float ratio;
    float length;

    motion = dldElement(&shift->ref);
    slots = cls->additions;
    n = cls->additionCount;
    i = findSlot(slots, n, motion);
    blend = 0.0f;
    ratio = 1.0f;
    ok = 0;
    if (i < 0) {
        i = findFree(slots, *(int *)&n);
        if (i >= 0)
            ok = 1;
    } else {
        CharAnim *anim = (CharAnim *)((char *)(i * 128 + (int)slots) + 4);

        t = shift->frame;
        length = anim->frame;
        if (!(t < 0.0f))
            t *= anim->stretch;
        if (t >= 0.0f && t < length) {
            blend = shift->blend;
            ok = 1;
            ratio = 0.0f;
        }
    }
    if (ok) {
        slot = &slots[i];
        func_00051A60(object, cls, i, motion, frames);
        slot->blendLength = blend;
        slot->blendRatio = ratio;
    }
}

/* Motion-shift step for one entry of the class motion table: once the shift fires, leaves the old motion
 * and starts the new one, or restarts it, runs the shift's function and sets the blend frames. One pointer
 * `p` walks the two leave callbacks and is then reused for the callback list, which puts that in $s0 like
 * the Original. The empty asm after the prologue loads schedules the vidx/vcls spills like the Original, a
 * block-local float for the blend frames gives the Original's float registers, and an empty asm after the
 * motion reference lookup closes the last diffs. */
static EE_LONG func_00053058(void *object, int idx, Shift *info_, Motion *res, float frames)
{
    register Shift *info REGPIN("$23") = info_;
    volatile int vidx;
    CharacterClass *volatile vcls;
    volatile int ret;
    CharacterClass *cls;
    AdditionSlot *tab;
    AdditionSlot *slot;
    unsigned int *reference;
    unsigned int encoded;
    unsigned int offset;
    DldTable *table;
    Motion *cur;
    void (*func)(void *);
    register CharacterClass *chr REGPIN("$22");
    Motion *motion;
    int i;
    int n;
    float limit;
    float when;
    int changed;
    int stopped;
    char *resource;
    char *p;

    vidx = idx;
    cls = GetCharacterClass(object);
    vcls = cls;
    reference = &info->ref;
    i = vidx;
    ASM_BARRIER_VOLATILE("");
    tab = cls->additions;
    encoded = *reference;
    offset = encoded & 0x3FFFF;
    limit = tab[i].anim.frame;
    if (offset != 0)
        table = *(DldTable **)((char *)reference - offset);
    else
        table = 0;
    ASM_BARRIER_VOLATILE("");
    cur = 0;
    if (table != 0 && (char *)table != DldSysUndefSymbol)
        cur = (Motion *)(table->data + ((encoded >> 18) & 0xFFF) * table->type->size);
    slot = &tab[i];
    changed = res != cur;
    stopped = slot->state == -1;
    /* Read ahead of the volatile store, as in the Original. */
    when = info->frame;
    ret = 0;
    if (when < 0.0f) {
        if (stopped)
            ret = 1;
    } else if (when * slot->anim.stretch < limit) {
        ret = 1;
    }
    if (ret != 0) {
        func = info->func;
        if (changed) {
            chr = GetCharacterClass(object);
            motion = slot->anim.motion;
            slot->state = -2;
            p = (char *)motion->leave;
            for (n = 1; n >= 0; n--) {
                if (*(MotionCallback *)p != 0)
                    (*(MotionCallback *)p)(object);
                p += 4;
            }
            p = (char *)&chr->callbacks;
            CallMotShiftCallBackElemLeaveFunc((MotionCallbackList *)p, motion, object);
            CallMotShiftCallBackElemLeaveFunc((MotionCallbackList *)p, motion, object);
            ReleaseCharacterClassAddMotSyncAnim(slot);
            func_00051A60(object, vcls, vidx, cur, frames);
        } else {
            func_00051958(&tab[i], tab[i].anim.motion);
        }
        if (func != 0)
            func(object);
        if (info->blend == 0.0f) {
            slot->blendLength = 0.0f;
            slot->blendRatio = 1.0f;
        } else {
            resource = cur != 0 ? cur->resource : 0;
            if (resource != 0)
                GetMotionResourceOriginalFrames(resource);
            {
                float length = info->blend * slot->anim.stretch;

                slot->blendRatio = 0.0f;
                slot->blendLength = length;
            }
        }
    }
    return ret;
}

static inline int findPlaying(CharacterClass *cls, void *motion)
{
    AdditionSlot *p = cls->additions;
    int i;

    for (i = 0; i < cls->additionCount; i++, p++) {
        if (p->state != -2 && p->anim.motion == motion)
            return i;
    }
    return -1;
}

/* Runs the class's motion shifts for one motion. The decoded target is compared with the volatile target
 * read into a $v1 pin, and the found test reads found into a $v1 pin. Writing the first table decode out
 * with found = 0 inside it puts the result in a0 and the store in the branch delay slot. */
static void func_000532C8(void *object, void *target, float frames)
{
    void *volatile vtarget;
    volatile int found;
    CharacterClass *cls;
    unsigned int *h;
    DldTable *t;
    int n;
    Shift *tab;
    Shift *s;
    int i;
    void *always;

    vtarget = target;
    cls = GetCharacterClass(object);
    h = cls->x10EC;
    always = MotionKind_ALWAYS;
    {
        unsigned int off = *h & 0x3FFFF;

        found = 0;
        t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    }
    n = (t != 0 && (char *)t != DldSysUndefSymbol) ? t->count : 0;
    t = (DldTable *)dldModule(h);
    tab = (t != 0 && (char *)t != DldSysUndefSymbol) ? (Shift *)t->data : 0;
    s = tab;
    for (i = 0; i < n; i++, s++) {
        void *kind = dldEntry(&s->kind);

        if (kind != always &&
            ({ void *e = dldEntry(&s->target); register void *vt REGPIN("$3") = vtarget; e == vt; })) {
            int j = findPlaying(cls, kind);

            if (j >= 0) {
                found = 1;
                if (func_00053058(object, j, s, kind, frames) != 0)
                    return;
            }
        }
    }
    if (({ register int fv REGPIN("$3") = found; fv; }) == 0) {
        s = tab;
        if (n > 0) {
            i = n;
            do {
                if (dldEntry(&s->kind) == always &&
                    ({ void *e = dldEntry(&s->target); register void *vt REGPIN("$3") = vtarget; e == vt; }))
                    func_00052EA8(object, cls, s, frames);
                i--;
                s++;
            } while (i != 0);
        }
    }
}

static inline void scaleXZ(Vec4 *out, Vec4 *a, float factor)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(5, (char *)(a));
        { float t_ = (factor);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(6) = vu0_bits(g8, 16);
        vu0_mul(&VF(5), 5, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0(%0)\n"
                         : : "r"(out), "r"(a), "f"(factor) : "$8", "memory");
#endif
}

static inline void quatApply(Vec4 *out, Vec4 *q, Vec4 *v)
{
    ASM_BARRIER("" : "+r"(out));
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         : : "r"(out), "r"(q), "r"(v) : "memory");
#endif
}

static inline void rotateY(Vec4 *out, Vec4 *q, short angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(&turn, -angle, &YUnitVector);
    vu0_quatMul(out, q, &turn);
}

/* Sets the velocity of a motion change from its jump velocity definition. */
static int func_00053620(void *object, unsigned int *reference, unsigned int *velocityReference, float scale)
{
    Vec4 vel;
    Vec4 src;
    Vec4 jump;
    Vec4 rot;
    JumpVel *def = dldElement(reference);
    CharacterClass *cc = GetCharacterClass(object);
    float *vsrc = dldElement(velocityReference);
    Vec4 *in;
    Vec4 *dst;
    int have;
    int ignore;
    int ret;

    ret = 1;
    have = 1;
    ignore = 0;
    if (def == JumpVelocityDef_IGNORE_MOTION_VELOCITY || def == JumpVelocityDef_NOT_ADD_FLOOR_SPEED) {
        ignore = 1;
    }
    in = 0;
    if (vsrc != 0 && !ignore) {
        in = &src;
        src.f[0] = vsrc[0];
        src.f[1] = vsrc[1];
        src.f[2] = vsrc[2];
        src.f[3] = 0.0f;
    } else {
        have = 0;
    }
    if (def != 0 && have) {
        float vx, vy, vz, g;

        vx = def->vx;
        vy = def->vy;
        vz = def->vz;
        memset(&jump, 0, 0x10);
        if (def->flags & 1) {
            g = scale * -14.6999998f;
        } else {
            g = -14.6999998f;
        }
        if (vy < 0.0f) {
            if (vz < 0.0f) {
                jump.f[1] = vz;
                jump.f[2] = vx;
            } else {
                float v = vu0_sqrt(g * -2.0f * vz);

                jump.f[1] = v;
                jump.f[2] = vx / ((v * -2.0f) / g);
            }
        } else {
            if (vz < 0.0f) {
                jump.f[1] = g * -0.5f * vy;
            } else {
                jump.f[1] = 0.0f;
            }
            jump.f[2] = vx / vy;
        }
        {
            rotateY(&rot, cc->rootQuat, (short)(int)(def->angle * 32768.0f / 180.0f));
            quatApply(&vel, &rot, &jump);
        }
        if ((def->flags >> 1) & 1) {
            ret = 0;
        }
    } else if (in != 0) {
        {
            register Vec4 *o REGPIN("$3") = &vel;

            ASM_BARRIER_VOLATILE("" : "+r"(o));
            quatApply(o, cc->rootQuat, in);
        }
    } else {
        vel.q = cc->velocity.q;
    }
    dst = &cc->velocity;
    if (cc->xA28 == 0 && cc->geometry != 0 && cc->env->x8E != 0) {
        Vec4 *floor = &cc->env->x10;

        if (def != 0) {
            if (!((def->flags >> 2) & 1)) {
                floor = &ZeroVector;
            }
            if (!ignore) {
                float spd = def->speed;
                float spd2 = spd * spd;
                float len2 = vu0_lengthSq3(floor);
                float m;

                if (0.0f <= spd) {
                    float rate = def->rate;
                    float inv = 1.0f / rate;

                    if (spd2 * (inv * inv) < len2) {
                        if (def->xz1) {
                            scaleXZ(&vel, &vel, rate);
                        } else {
                            vu0_scale3(&vel, &vel, rate);
                        }
                    } else {
                        float r2 = 1.0f;
                        float s2 = def->speed2;

                        if (0.0f <= s2) {
                            r2 = def->rate2;
                            if (s2 * s2 < len2) {
                                float t = (vu0_sqrt(len2) - s2) / (spd - s2);
                                float u = 1.0f - t;

                                if (def->xz2) {
                                    scaleXZ(&vel, &vel, r2 * u + rate * t);
                                } else {
                                    vu0_scale3(&vel, &vel, r2 * u + rate * t);
                                }
                            }
                        }
                        if (spd2 < len2) {
                            float t = (vu0_sqrt(len2) - spd) / (spd * inv - spd);
                            float u = 1.0f - t;

                            if (def->xz1) {
                                scaleXZ(&vel, &vel, r2 * u + def->rate * t);
                            } else {
                                vu0_scale3(&vel, &vel, r2 * u + def->rate * t);
                            }
                        }
                    }
                }
                m = def->maxSpeed;
                len2 = vu0_lengthSq3(&vel);
                if (0.0f <= m && m * m < len2) {
                    vu0_normalize3(&vel, &vel);
                    vu0_scale4(&vel, &vel, m);
                }
            }
        }
        vu0_add3(dst, floor, &vel);
    } else {
        dst->q = vel.q;
    }
    return ret;
}

/* Sets up the root rotation dynamics of a motion change. */
static void func_00053D10(void *object, unsigned int *reference)
{
    Vec4 buf[4];
    float *def = dldEntry(reference);
    CharacterClass *cls;
    short angle;

    if (def != 0) {
        cls = GetCharacterClass(object);
        angle = (short)(int)(def[3] * 32768.0f / 180.0f);
        SetQuaternionByAxisRotate(&buf[1], (short)(int)((float)angle * 0.033333333f), def[0], def[1], def[2]);
        vu0_quatMul(&buf[0], cls->rootQuat, &buf[1]);
        vu0_quatConj(&buf[2], cls->rootQuat);
        vu0_quatMul(&buf[0], &buf[0], &buf[2]);
        if (cls->x529 != 0) {
            CharEnv *env = cls->env;

            angle = (short)(int)(env->x50 * 32768.0f / 3.14159274f);
            SetQuaternionByAxisRotateVWithNoRegularize(&buf[3], (short)(int)((float)angle * 0.033333333f),
                                                       &env->x40);
            vu0_quatMul(&buf[0], &buf[3], &buf[0]);
        }
        cls->xA26 = GetRootRotStatus(&cls->rootRot, buf, 30.0f);
        EnableCharacterObjMotionRootRotDynamics(object);
    }
}

static inline float wrapFrame(float frame, int frames)
{
    return frame + (frame < 0.0f ? (float)frames : 0.0f);
}

static inline float notNegative(float x) { return x < 0.0f ? 0.0f : x; }

static inline void setTargetAt(MotionPrediction *out, MotionChange *change, unsigned int *next)
{
    out->next = dldEntry(next);
    out->kind = dldEntry(&change->kind);
    out->blend = change->blend;
    out->callback = (void (*)(void *, int))change->x14;
    out->callbackArg = &change->x18;
}

static inline void setTarget(MotionPrediction *out, MotionChange *change)
{
    setTargetAt(out, change, &change->next);
}

static inline float frameRate(CharacterClass *c, CharAnim *anim, Motion *motion)
{
    return (float)motion->x5C * c->x374 * anim->rate * c->x524;
}

static inline float inverse(float rate) { return rate != 0.0f ? 1.0f / rate : 0.0f; }

static inline float secondsPerFrame(CharacterClass *c, CharAnim *anim, Motion *motion)
{
    return inverse(frameRate(c, anim, motion));
}

/* The body of checkShift: when a motion change happens and which motion it leads to, 0 if it does not,
 * 2 if its time has passed. A macro, because func_00053F80 and func_00054F18 contain it inlined and
 * checkShift compiles differently as a call to the inline. */
#define PREDICT_CHANGE_BODY \
    Motion *motion = anim->motion; \
    char *resource = motion->resource; \
    int frames; \
    float frame; \
    if (resource != 0) { \
        frames = GetMotionResourceFrames(resource); \
        frame = change->frame; \
        if (frame < 100000.0f) { \
            if (!(frame < 0.0f)) \
                frame *= anim->stretch; \
            if (frame < 0.0f) { \
                if (anim->ended != 0) { \
                    float spf = secondsPerFrame(c, anim, motion); \
                    out->valid = 1; \
                    out->wait = anim->frame * spf; \
                    out->frame = frames; \
                    setTarget(out, change); \
                    out->early = 0; \
                    return 1; \
                } \
            } else if (frame <= anim->total) { \
                if (frame == 0.0f) { \
                    float spf = secondsPerFrame(c, anim, motion); \
                    float left = anim->frame - anim->prevFrame; \
                    left = wrapFrame(left, frames); \
                    left = notNegative(left); \
                    out->valid = 1; \
                    out->wait = left * spf; \
                    out->frame = anim->prevFrame; \
                    setTarget(out, change); \
                    out->early = 1; \
                    return 1; \
                } else { \
                    float left = anim->total - anim->prevFrame; \
                    float at = frame < anim->total - left ? anim->prevFrame : frame; \
                    out->valid = 1; \
                    out->wait = 0.0f; \
                    out->frame = at; \
                    setTarget(out, change); \
                    out->early = 1; \
                    return 1; \
                } \
            } \
        } else { \
            float total; \
            float left; \
            float at; \
            frame = (frame - 100000.0f) * anim->stretch; \
            total = anim->total - c->requestFrame; \
            left = total - frame; \
            at = anim->frame - left; \
            at = wrapFrame(at, frames); \
            if (!(frame <= total)) \
                return 2; \
            { \
                float spf = secondsPerFrame(c, anim, motion); \
                out->valid = 1; \
                out->frame = at; \
                out->wait = left * spf; \
                setTarget(out, change); \
                out->early = 1; \
                return 1; \
            } \
        } \
    } else { \
        out->valid = 1; \
        out->wait = 0.0f; \
        out->frame = 0.0f; \
        setTarget(out, change); \
        out->early = 1; \
        return 1; \
    } \
    return 0;

static inline int predictChange(MotionPrediction *out, CharacterClass *c, CharAnim *anim, MotionChange *change)
{
    PREDICT_CHANGE_BODY
}

/* dldCount with a volatile first read: the Original reads the reference again for the data. */
static inline int dldCountAgain(unsigned int *reference)
{
    unsigned int offset = *(volatile unsigned int *)reference;
    char *module;

    offset &= 0x3FFFF;
    module = offset != 0 ? *(char **)((char *)reference - offset) : 0;
    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

/* Predicts when and at which frame a motion changes to one of the given kind. Looks in the class's
 * own table first, then in the motion's. Returns 0 when neither has such a change, 1 when only the
 * motion's table has it and it isn't due yet, and -1 otherwise. */
static int func_00053F80(MotionPrediction *out, CharacterClass *c, CharAnim *anim, Motion *motion, void *kind)
{
    int result = 0;
    int found = 0;
    int count = dldCountAgain(c->x10E8);
    MotionChange *table = dldData(c->x10E8);
    int i;

    for (i = 0; i < count; i++) {
        if (dldEntry(&table[i].kind) == kind) {
            int state;

            result = 1;
            state = predictChange(out, c, anim, &table[i]);
            found = 1;
            if (state == 0)
                return -1;
            break;
        }
    }
    if (motion->changes != 0) {
        count = motion->changeCount;
        table = motion->changes;
    } else {
        count = dldCountAgain(c->x10F0);
        table = dldData(c->x10F0);
    }
    for (i = 0; i < count; i++) {
        if (dldEntry(&table[i].motion) == motion) {
            void *entry = dldEntry(&table[i].kind);

            if (entry < MotOriKind_ELSE && entry == kind) {
                if (found) {
                    if (predictChange(out, c, anim, &table[i]) == 1)
                        return -1;
                    out->valid = 0;
                } else {
                    switch (predictChange(out, c, anim, &table[i])) {
                    case 1:
                        return -1;
                    case 2:
                        return -1;
                    }
                    result = 1;
                }
            }
        }
    }
    return found ? -1 : result;
}

/* Predicts when and at which frame a motion's change to the given orientation happens. Returns 0
 * when the motion has no such change, 1 when it can't happen any more and 2 otherwise. */
static int func_00054F18(MotionPrediction *out, CharacterClass *c, CharAnim *anim, Motion *motion)
{
    MotionChange *change;
    int count;
    int i;
    void *otherwise;

    if (motion == 0)
        goto none;
    if (motion->changes != 0) {
        count = motion->changeCount;
        change = &motion->changes[count - 1];
        count = 1;
    } else {
        count = dldCountAgain(c->x10F0);
        change = dldData(c->x10F0);
    }
    otherwise = MotOriKind_ELSE;
    for (i = 0; i < count; i++, change++) {
        int found;

        if (dldEntry(&change->motion) != motion)
            continue;
        found = 0;
        if ((int *)dldObject(&change->kind)->type == &_ElseOriKind) {
            out->orient = dldEntry((unsigned int *)((char *)dldEntry(&change->kind) + 4));
            found = 1;
        } else if (dldEntry(&change->kind) == otherwise) {
            out->orient = c->orient;
            found = 1;
        }
        if (!found)
            continue;
        return predictChange(out, c, anim, change) ? 2 : 1;
    }
none:
    return 0;
}

/* Caps the velocity and ground slope of a jump by the definition's limits. */
static void func_00055610(void *object, unsigned int *reference)
{
    JumpLimit *lim = dldElement(reference);
    CharacterClass *cc;
    Vec4 *v;
    int n;
    float f;
    float len2;
    float angle;
    CharEnv *env;

    if (lim == 0) {
        return;
    }
    cc = GetCharacterClass(object);
    n = (int)lim->speed;
    v = &cc->velocity;
    if (n >= 0) {
        float lim2 = (float)(n * n);
        float rate;

        len2 = vu0_lengthSq3(v);
        rate = lim->rate;
        if (lim2 < len2) {
            float inv = 1.0f / rate;
            float scale;

            if (lim2 * (inv * inv) < len2) {
                scale = rate;
            } else {
                float len = vu0_sqrt(len2);
                float fn = (float)n;
                float t = (len - fn) / (fn * inv - fn);

                scale = (1.0f - t) + rate * t;
            }
            vu0_scale3(v, v, scale);
        }
    }
    f = lim->maxSpeed;
    len2 = vu0_lengthSq3(v);
    if (0.0f <= f && f * f < len2) {
        vu0_normalize3(v, v);
        vu0_scale4(v, v, f);
    }
    angle = lim->angle * 0.017453293f;
    if (cc->x529) {
        if (0.0f <= angle && angle < cc->env->x50) {
            float rate = lim->angleRate;
            float a = angle * (1.0f / rate);
            float scale;

            env = cc->env;
            if (a < env->x50) {
                scale = rate;
            } else {
                float t = (env->x50 - angle) / (a - angle);

                scale = (1.0f - t) + rate * t;
            }
            ASM_BARRIER_VOLATILE("" ::: "memory");
            env->x50 *= scale;
            ASM_BARRIER_VOLATILE("" ::: "memory");
        }
    }
    {
        float cur;

        f = lim->maxAngle;
        env = cc->env;
        cur = env->x50;
        if (0.0f <= f && f < cur) {
            env->x50 = f;
        }
    }
}

static inline void rotateVector(void *out, void *q, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(q), "r"(v) : "memory");
#endif
}

static inline void quatToRows(void *m, void *quaternion)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quaternion));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quaternion));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
    }
#else
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(m), "r"(quaternion));
#endif
}

/* Rotates a direction and keeps its fourth component. */
static inline void turnKeepW(Vec4 *m, Vec4 *v)
{
    float w = v->f[3];

    vu0_apply(v, m, v);
    v->f[3] = w;
}

static inline void frontOf(Vec4 *out, Vec4 *frames, CharacterClass *c)
{
    Vec4 q;

    GetCharacterClassBaseQ(&q, frames, c);
    vu0_axisZ(out, &q);
}

/* The empty asm keeps out in its own register, as in the Original. */
static inline void rotateInto(Vec4 *out, Vec4 *q, Vec4 *v)
{
    Vec4 *o = out;

    ASM_BARRIER("" : "+r"(o));
    rotateVector(o, q, v);
}

/* Turns the character's root so that a motion change keeps facing the same way. The definition's
 * angle is in degrees; -1000 means no turn, 1000 means work it out from both motions.
 * The bare inner blocks matter: they free their stack slots for the code after them. */
void character_motchange_adjustrootrot(CharacterClass *c, Motion *next, Motion *def, Vec4 *base,
                                       float frame)
{
    char *motion = def->resource;
    CharAnim *anim = &c->anim;
    Vec4 *inverseQ = &c->x5A0;
    int angle = def->angle;
    Vec4 rot;

    if (angle != -1000) {
        if (angle == 1000 && next != 0) {
            {
                Vec4 from;
                Vec4 to;
                Vec4 a;
                Skeleton *skeleton = c->skeleton;
                int bones = skeleton != 0 ? skeleton->nodeCount : ((AnimObjResource *)getAnimObjResource(motion))->frames;
                Vec4 frames[bones];

                if (c->interpRatio < 1.0f || motion == 0) {
                    GetCharacterClassMotionFrontDirection(&from, c);
                    vu0_quatConj(&a, c->rootQuat);
                    ASM_BARRIER_VOLATILE("");
                    rotateInto(&from, &a, &from);
                } else {
                    if (skeleton != 0) {
                        GetMotionFloatFrameWithLimitCaribration(frames, motion, frame, skeleton);
                        GetScalableTurnQuaternionArray(&a, frames, motion, skeleton, frame, c->x574);
                    } else {
                        AnimObjResource *r = getAnimObjResource(motion);

                        getMotionFloatFrameWithLimitCaribration(frames, r, r->frames, frame);
                    }
                    frontOf(&from, frames, c);
                }
                iosGetStabXZVector(&from, &from);
                if (skeleton != 0) {
                    Vec4 turn;

                    GetMotionFloatFrame(frames, next, skeleton, anim->prevFrame);
                    GetScalableTurnQuaternionArray(&turn, frames, next, skeleton, anim->prevFrame, c->x574);
                } else {
                    AnimObjResource *r = getAnimObjResource(next);

                    getMotionFloatFrame(frames, r, r->frames, anim->prevFrame);
                }
                {
                    frontOf(&to, frames, c);
                }
                iosGetStabXZVector(&to, &to);
                {
                    float a = -iosGetATan2fExact(from.f[0], from.f[2]);
                    float b = -iosGetATan2fExact(to.f[0], to.f[2]);
                    short s = (short)((b - a) * 32768.0f / 3.1415926f);

                    rotateY(&rot, &IdentityQuaternion, s);
                }
            }
        } else {
            short s = (short)(angle * 32768 / 180);

            rotateY(&rot, &IdentityQuaternion, s);
        }
        {
            Vec4 root;

            vu0_quatMul(&root, c->rootQuat, &rot);
            SetLayoutClassRootQuaternion(c, &root);
        }
    } else {
        vu0_clear(&rot);
    }
    {
        Vec4 m[4];
        Vec4 q;

        vu0_quatMul(&q, base, &rot);
        vu0_quatConj(inverseQ, &q);
        quatToRows(m, inverseQ);
        vu0_clear(&m[3]);
        turnKeepW(m, &c->xE10);
        vu0_apply(&c->x700, m, &c->x700);
        vu0_apply(&c->x6D0, m, &c->x6D0);
    }
}

static inline void callAll(MotionCallback *callback, int count, void *object)
{
    do {
        if (*callback != 0)
            (*callback)(object);
        callback++;
        count--;
    } while (count >= 0);
}

/* Starts the script animations synchronized with a motion. */
static inline void entrySyncAnimation(void *group, void *object, Motion *motion, int slot, float speed)
{
    unsigned int *reference = motion->sync;
    int n = 1;

    do {
        char *entry = dldEntry(reference);

        if (entry) {
            SyncSetup s;
            CharacterClass *c = GetCharacterClass(object);
            int sequence;

            SetGeometryPointerNodePosState(s.node, object, -1, &IdentityQuaternion, ZeroPoint);
            s.param.data = entry;
            s.param.pattern = rootPtn;
            s.param.node = s.node;
            s.param.x0C = 0;
            s.param.x10 = 0;
            s.param.x14 = 0;
            s.param.object = object;
            s.param.x1C = c->x57C;
            s.param.x20 = 0;
            s.param.x24 = 0;
            s.param.x28 = -1;
            sequence = CreateScriptAnimationSequence(&s.param);
            if (sequence) {
                SetScariptAnimationObjMotSyncSlotId(sequence, slot);
                PlayScriptAnimationSequence(sequence, 0, -1, 2);
                SetScriptAnimationObjChildEntryGroup(sequence, group);
                ExecMotionSyncAnimation(sequence, 0, speed, 1.0f / speed);
                EntryScriptAnimationObjJudgeVolumeGroup(sequence, c->judgeGroup);
                isysAddGroupWithLinkParam(sequence, group, 0, 0);
            }
        }
        n--;
        reference++;
    } while (n != -1);
}

/* Changes a character's motion as predicted. Returns 1 unless there is no new motion or it only
 * changes the mode. */
static int func_00055E70(MotionPrediction *change, void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    Motion *next = change->next;
    CharAnim *anim = &c->anim;
    char *resource = next->resource;
    ButtonCallback *pending = &c->pendingButton;
    Motion *current = anim->motion;
    ButtonCallback *active = &c->activeButton;
    int same = next == current;
    float blend = change->blend;
    unsigned int *dynamics;
    void *newDynamics;
    void *oldDynamics;
    float rest;
    Vec4 turn;
    unsigned int *currentDynamics;

    if (active->button >= 0) {
        if (active->release != 0)
            active->release(active->releaseArgument);
        InitScriptControlButtonCallBack(active);
    }
    if (pending->button >= 0) {
        if (change->kind == change->request) {
            *active = *pending;
            if (active->press != 0)
                active->press(active->pressArgument);
        } else {
            if (pending->cancel != 0)
                pending->cancel(pending->cancelArgument);
            active->button = -1;
        }
    } else {
        active->button = -1;
    }
    if (!same) {
        currentDynamics = &current->rootDyn;
        callAll(current->leave, 1, object);
        CallMotShiftCallBackElemLeaveFunc(&c->callbacks, current, object);
    } else {
        currentDynamics = &current->rootDyn;
    }
    anim->frame = change->frame;
    rest = dt - change->wait;
    if (rest > 0.016666667f) {
        float inverseRest = 1.0f / rest;

        if (!same) {
            int *link = isysGroupForFirst(&c->syncGroup, 0);
            int child = 0;

            while (link != 0) {
                child = *link;
                ExecMotionSyncAnimation(child, 0, rest, inverseRest);
                link = isysGroupForNext(link, 0);
            }
            if (child != 0)
                isysGroupForExit(child, 0);
        }
    }
    if (!same)
        ReleaseCharacterClassMotSyncAnim(object);
    else
        ReleaseCharacterClassMotSyncAnimForceDeleteGroupWithMotChange(object);
    anim->x14 = anim->prevFrame;
    anim->prevMotion = current;
    anim->x10 = change->frame;
    if (change->kind != 0)
        ForceAcceptMotionControlChange(c, change->orient);
    dynamics = &next->rootDyn;
    ForceAcceptMotion(c, next, blend);
    newDynamics = dldEntry(dynamics);
    oldDynamics = dldEntry(currentDynamics);
    if (oldDynamics != newDynamics) {
        if (newDynamics == MotRootDyn_DIRECTPLAY) {
            ChangeCharacterObjCollisionEnableFlag(object, 0);
            SetCharacterObjDemoCutFinishFlag(object, 1);
        } else {
            ChangeCharacterObjCollisionEnableFlag(object, 1);
        }
        if (oldDynamics == MotRootDyn_DIRECTPLAY)
            SetCharacterObjDemoCutFinishFlag(object, 1);
    }
    {
        int fell = 0;
        int falls = 0;

        if (newDynamics == MotRootDyn_FREEFALL || newDynamics == MotRootDyn_FREEFALL_FORCESTOP)
            falls = 1;
        if (oldDynamics == MotRootDyn_FREEFALL || oldDynamics == MotRootDyn_FREEFALL_FORCESTOP)
            fell = 1;
        if (fell) {
            turn.q = IdentityQuaternion.q;
            vu0_quatMul(c->rootQuat, c->rootQuat, &turn);
            vu0_normalize4(c->rootQuat);
            SetLayoutClassRootQuaternion(c, c->rootQuat);
        } else if (falls && c->x536 != 0) {
            Vec4 upright;

            charrootdyn_getCompleteFittingYQFromYDir(&upright, &YUnitVector, c->rootQuat);
            vu0_normalize4(&upright);
            DivQuaternion(&turn, &upright, c->rootQuat);
            SetLayoutClassRootQuaternion(c, &upright);
        } else {
            vu0_clear(&turn);
        }
    }
    D_00136AF0 = 0;
    D_00136AF4 = 0;
    c->xA29 = 0;
    if (change->callback != 0)
        change->callback(object, (int)change->callbackArg);
    {
        float frame = change->wait * (float)next->x5C * c->x374 * anim->rate * c->x524 * anim->stretch;

        anim->frame = frame;
        if (!same || change->early != 0)
            anim->total = frame;
    }
    if (resource != 0) {
        float frames = GetMotionResourceFrames(resource);

        if (frames < anim->frame)
            anim->frame = frames;
    } else {
        anim->frame = 0.0f;
        anim->prevFrame = 0.0f;
        anim->total = 0.0f;
    }
    anim->prevFrame = 0.0f;
    character_motchange_adjustrootrot(c, (Motion *)resource, current, &turn, change->frame);
    if (!same) {
        void *kind = dldEntry(dynamics);

        if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
            void *reference = &current->x24;

            if (func_00053620(object, &next->x28, &current->x1C, 1.0f) != 0)
                func_00053D10(object, reference);
            if (D_00136AF0 != 0)
                D_00136AF0(object, D_00136AF4);
        }
    }
    c->x52D = (next->flags >> 13) & 1;
    if (!same) {
        callAll(next->enter, 4, object);
        CallMotShiftCallBackElemEntryFunc(&c->callbacks, next, object);
    }
    if (!same)
        entrySyncAnimation(&c->syncGroup, object, next, -1, dt);
    if (dldEntry(dynamics) != MotRootDyn_MODECHANGE && resource != 0)
        return 1;
    return 0;
}

/* Steps the playing motion's frame. */
static inline void calcFrame(CharacterClass *c, CharAnim *w, float dt)
{
    CharAnim *ws = &c->anim;

    if (ws->motion != 0) {
        float s, r;
        Motion *m = ws->motion;
        void *resource = m->resource;

        if (c->x362 && c->x10CC > m->x40)
            s = m->x3C;
        else
            s = 1.0f;
        r = (float)m->x5C * c->x374 * ws->rate * c->x524 * s * ws->stretch;
        c->x6B0 = r * (1.0f / 30.0f);
        w->prevFrame = ws->frame;
        w->ended = GetMotionFrame(&w->frame, &w->total, resource, r, dt);
    } else {
        w->ended = 1;
    }
}

/* Predicts the change the pending request, or else the motion itself, leads to. */
static inline void request(MotionPrediction *req, CharacterClass *c, CharAnim *w)
{
    MotionRequest list[1];
    MotionRequest *p;
    Motion *cur;
    int n, hit;
    register int i REGPIN("$20");

    n = c->requestCount != 0;
    {
        register void *a REGPIN("$4") = c->request[0].kind;
        register void *b REGPIN("$3") = c->request[0].orient;
        void *f = n ? a : 0;

        ASM_BARRIER("" : "+r"(a) : "r"(f));
        req->request = f;
        list[0].orient = b;
        list[0].kind = a;
    }
    req->valid = 0;
    cur = w->motion;
    hit = 0;
    if (n != 0) {
        int z = 0;
        int go = z < n;

        i = 0;
        if (go) {
            p = list;
            do {
                int r;

                {
                    register void *a REGPIN("$8") = p->kind;
                    void *b = p->orient;

                    req->request = a;
                    req->orient = b;
                }
                p++;
#ifdef TARGET_PC
                r = ((int (*)(MotionPrediction *, CharacterClass *, CharAnim *, Motion *, void *))func_00053F80)(req, c, w, cur,
            req->request);
#else
                r = ((PredictKindInRegister)func_00053F80)(req, c, w, cur);
#endif
                if (r < 0)
                    return;
                if (r)
                    hit = 1;
                i++;
            } while (i < n);
        }
    }
    if (!hit)
        func_00054F18(req, c, w, cur);
}

/* Advances the motion frame on a copy of the animation, then takes the pending motion request. */
static void func_00056780(MotionPrediction *req, void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    CharAnim *ws = &c->anim;
    CharAnim w = *ws;

    if (c->requestCount) {
        if (c->request[0].kind != c->lastRequest) {
            c->lastRequest = c->request[0].kind;
            c->requestFrame = w.total;
        }
    } else {
        c->lastRequest = 0;
    }
    calcFrame(c, &w, dt);
    request(req, c, &w);
    *ws = w;
    c->requestCount = 0;
}

/* Steps a character's motion: changes it when due and updates the blend ratios. */
static int func_00056A78(void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    MotionPrediction req;
    Motion *m;
    CharAnim *anim;
    float t;
    float blend;

    func_00056780(&req, object, dt);
    c->x360 = 0;
    if (req.valid != 0) {
        c->x360 = 1;
        if (func_00055E70(&req, object, dt) == 0)
            return 0;
    }
    anim = &c->anim;
    m = anim->motion;
    t = anim->frame;
    if ((m != 0 && ((m->flags >> 18) & 1)) || c->interpLength == 0.0f || c->x52B == 0)
        c->interpRatio = 1.0f;
    else if (c->interpLength <= t) {
        c->interpLength = 0.0f;
        c->interpRatio = 1.0f;
    } else
        c->interpRatio = t / c->interpLength;
    if (c->x740 == 0.0f)
        c->x744 = 1.0f;
    else if (c->x740 <= t)
        c->x744 = 1.0f;
    else
        c->x744 = t / c->x740;
    blend = c->x73C;
    if (blend < 1.0f) {
        if (c->x538 != 0 && m != 0)
            blend += dt * ((float)m->x5C / c->interpLength);
        else
            blend += dt * 3.0f;
        if (1.0f <= blend)
            c->x73C = 1.0f;
        else
            c->x73C = blend;
    }
    return 1;
}

/* Steps the character in its own mode (0, 2) or as a copy of its source character (1). The copy loop
 * increments i before its byte-offset loads, with the pointers declared da, sa, db, sb, which gives the
 * Original's base registers. The 0x43C clear is a float store and i = 0 follows it, so the 0x724 load
 * stays after both. */
static int func_00056C50(void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    int r = 0;
    int mode = c->animMode;

    switch (mode) {
    case 1: {
        CharacterClass *src;
        int i;

        r = func_00052C88(&c->anim, c, dt) != 0;
        src = GetCharacterClass(c->source);
        c->x728 = 0.0f;
        c->x43C = 0.0f;
        i = 0;
        c->interpRatio = src->interpRatio;
        c->interpLength = src->interpLength;
        c->x360 = src->x360;
        c->x744 = src->x744;
        c->x740 = src->x740;
        c->requestCount = src->requestCount;
        {
            int *da = (int *)&c->request[0].kind;
            int *sa = (int *)&src->request[0].kind;
            int *db = (int *)&c->request[0].orient;
            int *sb = (int *)&src->request[0].orient;

            do {
                int o = i * 8;

                i++;
                *(int *)((char *)da + o) = *(int *)((char *)sa + o);
                *(int *)((char *)db + o) = *(int *)((char *)sb + o);
                ASM_BARRIER("" : "+r"(i));
            } while (i <= 0);
        }
        break;
    }
    case 0:
    case 2:
        func_00052170(c, dt);
        r = func_00056A78(object, dt) != 0;
        func_00052288(c, dt);
        if (mode == 2) {
            CharAnim *d = &c->syncAnim;
            unsigned char *p = (unsigned char *)func_00052C88(d, c, dt);
            int flag;
            float len;

            r = p != 0;
            flag = 0;
            if (p != 0)
                flag = p[5];
            {
                int changed = d->prevMotion != d->motion;

                c->xD80 = c->x360;
                if (changed || flag != 0) {
                    c->syncLength = d->stretch * 10.0f;
                    c->syncRatio = 0.0f;
                }
            }
            len = c->syncLength;
            if (len <= 0.0f)
                c->syncRatio = 1.0f;
            else {
                float t = c->syncRatio + dt * 30.0f / len;

                c->syncRatio = t;
                if (1.0f < t) {
                    c->syncRatio = 1.0f;
                    c->syncLength = -1.0f;
                }
            }
        }
        break;
    }
    if (c->xD80 != 0) {
        CharAnim *d = &c->syncAnim;

        if (c->animMode == 2) {
            Motion *motion = d->motion;

            if (motion != 0)
                ResetAnimeFrameTableInfo(d->table, dldEntry(&motion->x48), dldEntry(&motion->x4C));
        }
    }
    return r;
}

/* Plays a character's demo motions: runs the current one, moves on to the next when it is over, and
 * updates the blend ratios that depend on the frame. */
static int func_00056F60(void *object, float dt)
{
    CharacterClass *c = GetCharacterClass(object);
    CharAnim *anim = &c->anim;
    DemoOrient *next;
    int frame;
    int whole;
    float exact;
    int advance;

    if (anim->motion != 0 && anim->ended == 0) {
        Motion *motion = anim->motion;
        char *resource = motion->resource;
        float scale;
        float speed;
        int ended;

        if (c->x362 != 0 && c->x10CC > motion->x40)
            scale = motion->x3C;
        else
            scale = 1.0f;
        speed = (float)motion->x5C * c->x374 * anim->rate * c->x524 * scale * anim->stretch;
        c->x6B0 = speed * 0.033333335f;
        anim->prevFrame = anim->frame;
        ended = GetMotionFrame(&anim->frame, &anim->total, resource, speed, dt);
        anim->ended = ended;
        if (ended != 0) {
            float frames = GetMotionResourceFrames(anim->motion->resource);

            anim->frame = frames;
            anim->prevFrame = frames;
        }
    }
    next = c->demoStep;
    advance = 0;
    whole = (int)next->frame;
    exact = whole;
    if (whole >= 0)
        frame = (int)(exact * anim->stretch);
    else
        frame = (int)exact;
    if (c->demoCutFinish != 0) {
        while (frame != -2 && next != 0)
            next = GetDemoOrientNext(c->demoOrient);
        next = GetDemoOrientNext(c->demoOrient);
        advance = 1;
    } else if (anim->ended != 0) {
        if (frame != -2) {
            next = GetDemoOrientNext(c->demoOrient);
            advance = 1;
        }
    } else if (frame > 0 && anim->motion != 0 && (float)frame < anim->frame) {
        next = GetDemoOrientNext(c->demoOrient);
        advance = 1;
    }
    /* Keeps gcc from sharing one load of the motion between the paths below. */
    ASM_BARRIER("" : : : "memory");
    if (advance) {
        Motion *old = anim->motion;

        if (old != 0) {
            callAll(old->leave, 1, object);
            CallMotShiftCallBackElemLeaveFunc(&c->callbacks, old, object);
        }
        ReleaseCharacterClassMotSyncAnim(object);
        if (next != 0) {
            Motion *entry = dldEntry(&next->motion);

            anim->ended = 0;
            if (entry != 0) {
                callAll(entry->enter, 4, object);
                CallMotShiftCallBackElemEntryFunc(&c->callbacks, entry, object);
                c->x52A = 5;
                entrySyncAnimation(&c->syncGroup, object, entry, -1, 0.0f);
            }
            ForceAcceptMotion(c, entry, next->start);
            InitAnimationClass(anim, entry);
            ResetCharacterClassAnimeFrameTableInfo(c);
            anim->prevFrame = 0.0f;
        } else {
            ForceAcceptMotion(c, 0, 0.0f);
            InitAnimationClass(anim, 0);
            ResetCharacterClassAnimeFrameTableInfo(c);
            *(int *)&anim->prevFrame = 0;
        }
        anim->frame = 0.0f;
    }
    {
        float now = anim->frame;
        Motion *motion = anim->motion;
        float ratio;

        if ((motion != 0 && ((motion->flags >> 18) & 1)) || c->interpLength == 0.0f || c->x52B == 0) {
            c->interpRatio = 1.0f;
        } else if (c->interpLength <= now) {
            c->interpLength = 0.0f;
            c->interpRatio = 1.0f;
        } else {
            c->interpRatio = now / c->interpLength;
        }
        if (c->x740 == 0.0f)
            c->x744 = 1.0f;
        else if (c->x740 <= now)
            c->x744 = 1.0f;
        else
            c->x744 = now / c->x740;
        ratio = c->x73C;
        if (ratio < 1.0f) {
            if (c->x538 != 0 && motion != 0)
                ratio += dt * ((float)motion->x5C / c->interpLength);
            else
                ratio += dt * 3.0f;
            if (ratio >= 1.0f)
                c->x73C = 1.0f;
            else
                c->x73C = ratio;
        }
    }
    return 1;
}

/* Points each motion's run of orientation entries at the motion. */
void OptimizeMotionOrient(unsigned int *h)
{
    int n = dldCount(h);
    OrientEntry *base, *p, *first, *last;
    Motion *cur, *k;
    void *always;

    if (n == 0)
        return;
    first = (OrientEntry *)dldData(h);
    p = first;
    always = MotionKind_ALWAYS;
    cur = dldElement(p->w);
    base = p;
    p++;
    for (n -= 2; n != -1; n--, p++) {
        k = dldElement(p->w);
        if (k != cur && cur != always) {
            cur->changes = (MotionChange *)base->w;
            last = p - 1;
            cur->changeCount = (last - base) + 1;
            base = p;
            cur = k;
        }
    }
    if (cur != always) {
        cur->changes = (MotionChange *)base->w;
        last = p - 1;
        cur->changeCount = (last - base) + 1;
    }
}

/* The addition slot playing a motion, or -1. */
int SearchSubAnimation(CharacterClass *c, Motion *motion)
{
    int i;
    AdditionSlot *s = c->additions;

    for (i = 0; i < c->additionCount; i++, s++) {
        if (s->state != -2 && s->anim.motion == motion)
            return i;
    }
    return -1;
}

void RequestCharacterClassSlip(CharacterClass *c)
{
    if (c->slip == 0) {
        c->slip = 1;
    }
}

void RequestCharacterClassNoClimbableSlip(CharacterClass *c)
{
    c->slip = 2;
}

/* The do/while (0) scope (likely an original macro shared with RequestCharacterClassMotionChangeWithParam)
 * is needed for the counter address to be computed before the first store. */
void RequestCharacterClassMotionChange(CharacterClass *c, void *kind, void *orient)
{
    signed char *count = &c->requestCount;

    do {
        c->request[0].kind = kind;
        c->request[0].orient = orient;
        if (*count <= 0) {
            (*count)++;
        }
    } while (0);
    c->requestHasParam = 0;
    c->requestParam = 0.0f;
}

void RequestCharacterClassAdditionMotionChange(CharacterClass *c, void *kind)
{
    int n = c->additionRequestCount;

    if (n < c->additionCount) {
        c->additionRequests[n] = kind;
        c->additionRequestCount += 1;
    }
}

void RequestCharacterClassMotionChangeWithParam(CharacterClass *c, void *kind, void *orient, float param)
{
    signed char *count = &c->requestCount;

    do {
        c->request[0].kind = kind;
        c->request[0].orient = orient;
        if (*count <= 0) {
            (*count)++;
        }
    } while (0);
    c->requestHasParam = 1;
    c->requestParam = param;
}

void RequestCharacterClassMotionDirection(CharacterClass *c, Vec4 *direction)
{
    c->directionMode = 1;
    c->direction.q = direction->q;
}

void RequestCharacterClassMotionDirectionByGPTop(CharacterClass *c)
{
    c->directionMode = 3;
}

void RequestCharacterClassMotionDirectionByGPTail(CharacterClass *c)
{
    c->directionMode = 4;
}

void RequestCharacterClassMotionDirectionByGPAirBalanceDir(CharacterClass *c)
{
    c->directionMode = 5;
}

void RequestCharacterClassMotionTurnLevel(CharacterClass *c, float level)
{
    c->turnLevel = level;
    c->directionMode = 2;
}

void RequestCharacterClassRootOffset(CharacterClass *c, Vec4 *offset)
{
    c->rootOffset.q = offset->q;
}

void RequestCharacterClassMotionPlaySpeedUp(CharacterClass *c)
{
    c->playSpeed = 1;
}

void RequestCharacterClassMotionPlaySpeedDown(CharacterClass *c)
{
    c->playSpeed = -1;
}

void RequestCharacterClassMotionPlaySpeedDown2(CharacterClass *c)
{
    c->playSpeed = -2;
}

void RequestCharacterClassWindForceMove(CharacterClass *c)
{
    c->windForceMove = 1;
}

void ResetCharacterClassMotionShiftInfo(CharacterClass *c, Motion *motion, float frame)
{
    ForceAcceptMotion(c, motion, frame);
    InitAnimationClass(&c->anim, motion);
    ResetCharacterClassAnimeFrameTableInfo(c);
}

int DebugCallCharacterObjMotionLeaveFunc(void *object)
{
    int remaining = 1;
    CharacterClass *c = GetCharacterClass(object);
    Motion *motion = c->anim.motion;
    MotionCallback *callback = motion->leave;

    do {
        MotionCallback leave = *callback++;

        if (leave)
            leave(object);
    } while (--remaining >= 0);
    return CallMotShiftCallBackElemLeaveFunc(&c->callbacks, motion, object);
}

void SetCharacterObjDemoCutFinishFlag(void *object, int flag)
{
    GetCharacterClass(object)->demoCutFinish = flag;
}

void CancelCharacterClassMotionChange(CharacterClass *c)
{
    c->requestCount = 0;
    c->requestHasParam = 0;
    c->requestParam = 0.0f;
}

float getTurnLimitInterp(float from, float to, float time, float elapsed)
{
    return approach(from, to, elapsed, time);
}

float getRatioFromInterp(float duration, float time)
{
    float ratio;

    if (duration <= 0.001f) {
        return 1.0f;
    }
    ratio = time / duration;
    if (ratio <= 1.0f) {
        return ratio;
    }
    return 1.0f;
}

/* Predicts what changing the object's motion to a kind would do. The pins, the asm that keeps one and s
 * live and the volatile reread of pr.state reproduce the Original's store order, and the argument locals
 * interleave the call's arguments with the stores. */
void PredictMotionChangeState(MotionPrediction *res, void *object, void *kind)
{
    CharacterClass *cls = GetCharacterClass(object);
    struct {
        CharAnim anim;
        void *state;
        int flag;
    } pr;
    int r;
    Motion *key;
    register int one REGPIN("$2") = 1;
    register void *s REGPIN("$8");

    ASM_BARRIER_VOLATILE("" : "+r"(one));
    pr.anim = cls->anim;
    {
        MotionPrediction *a0;
        CharacterClass *a1;
        CharAnim *a2;
        Motion *a3;

        a0 = res;
        pr.state = kind;
        a1 = cls;
        key = pr.anim.motion;
        a2 = &pr.anim;
        s = *(void *volatile *)&pr.state;
        pr.anim.ended = one;
        a3 = key;
        res->valid = 0;
        res->request = s;
        res->orient = 0;
        ASM_BARRIER("" : : "r"(one), "r"(s));
        pr.flag = 0;
#ifdef TARGET_PC
        r = ((int (*)(MotionPrediction *, CharacterClass *, CharAnim *, Motion *, void *))func_00053F80)(a0, a1, a2, a3,
            res->request);
#else
        r = ((PredictKindInRegister)func_00053F80)(a0, a1, a2, a3);
#endif
    }
    if (r < 0)
        return;
    if (r != 0)
        return;
    func_00054F18(res, cls, &pr.anim, key);
}

void FinishCharacterObjAllAdditionMotion(void *object)
{
    CharacterClass *c = GetCharacterClass(object);
    int i;

    for (i = 0; i < c->additionCount; i++) {
        AdditionSlot *slot = &c->additions[i];

        if (slot->state == 0)
            finishAddition(object, slot);
    }
}

void *getMotionInterpMode(void)
{
    return D_00136AE4;
}

void *getJumpSpeedLimitEnableFlag(void)
{
    return D_00136AE8;
}

int callEntryFunc(CharacterClass *c, void *object, Motion *motion)
{
    MotionCallback *f = motion->enter;
    int i;

    for (i = 0; i < 5; i++, f++) {
        if (*f != 0)
            (*f)(object);
    }
    return CallMotShiftCallBackElemEntryFunc(&c->callbacks, motion, object);
}

void entrySyncAnim(void *group, void *object, Motion *motion, int slot, float speed)
{
    entrySyncAnimation(group, object, motion, slot, speed);
}

void SetMotionMinimumSpeed(void *object)
{
    CharacterClass *c = GetCharacterClass(object);
    CharAnim *anim = &c->anim;
    float v = c->rateMin + 0.01f;

    if (c->shiftable != 0)
        anim->rate = v;
}

void SetMotionMaximumSpeed(void *object)
{
    CharacterClass *c = GetCharacterClass(object);
    CharAnim *anim = &c->anim;
    float v = c->rateMax - 0.01f;

    if (c->shiftable != 0)
        anim->rate = v;
}

void ContinueMotionCurrentSpeed(void *object)
{
    CharacterClass *c = GetCharacterClass(object);
    CharAnim *anim = &c->anim;
    float v = c->savedRate;

    if (c->shiftable != 0) {
        anim->rate = v;
    }
}

int checkShift(MotionChange *change, MotionPrediction *out, CharacterClass *c, CharAnim *anim)
{
    PREDICT_CHANGE_BODY
}

void SetCharacterObjMotionJumpSpeedLimit(void *object, int limit)
{
    D_00136AF0 = (void (*)(void *, int))func_00055610;
    D_00136AF4 = limit;
}

/* Steps a character's main animation. */
int GetMainAnimation(void *object, float dt)
{
    CharacterClass *cls;

    if (dt == 0.0f)
        return 0;
    cls = GetCharacterClass(object);
    if (cls->anim.x24 == 0) {
        int result = 0;

        switch (cls->x1070) {
        case 0:
            result = func_00056C50(object, dt);
            break;
        case 1:
            result = func_00056F60(object, dt);
            break;
        }
        if (!result)
            return 0;
        if (cls->x360)
            ResetCharacterClassAnimeFrameTableInfo(cls);
    }
    if (GetScrLwsOriClass(object))
        GetCharacterClass(object);
    return 1;
}

/* Steps a character's addition animations and applies their requests. */
int GetSubAnimation(void *object, float dt)
{
    CharacterClass *c;
    void **request;
    int n;

    if (dt == 0.0f) {
        return 0;
    }
    func_00051CA0(object, dt);
    c = GetCharacterClass(object);
    n = c->additionRequestCount;
    request = c->additionRequests;
    while (n--) {
        func_000532C8(object, *request, dt);
        request++;
    }
    c->additionRequestCount = 0;
    return 1;
}
