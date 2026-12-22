#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef union {
    s128 q;
    V4 v;
} Vec4;

typedef void (*MotionCallback)(int);

/* What func_00054F18 predicts. */
typedef struct {
    int unk0;
    int orient;
    int valid;
    float wait;
    float frame;
    char *next;
    int kind;
    float blend;
    void (*unk20)(int, int);
    int unk24;
    int early;
} MotionPrediction;

typedef struct {
    int button;
    void (*press)(int);
    int pressArgument;
    void (*release)(int);
    int releaseArgument;
    void (*cancel)(int);
    int cancelArgument;
} ButtonCallback;

typedef struct {
    char *motion;
    char *previousMotion;
    float frame;
    float unkC;
    float previousFrame;
    float unk14;
    float total;
    float rate;
    int unk20;
    int unk24;
    float unk28;
} Animation;

extern char *DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 YUnitVector;
extern char ZeroPoint[];
extern char rootPtn[];
extern void *MotRootDyn_DIRECTPLAY;
extern void *MotRootDyn_FREEFALL;
extern void *MotRootDyn_FREEFALL_FORCESTOP;
extern void *MotRootDyn_MODECHANGE;
extern void (*D_00136AF0)(int, int);
extern int D_00136AF4;

extern char *GetCharacterClass(int);
extern void InitScriptControlButtonCallBack(ButtonCallback *);
extern int CallMotShiftCallBackElemLeaveFunc(void *, char *, int);
extern int CallMotShiftCallBackElemEntryFunc(void *, char *, int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(void *, int);
extern void isysGroupForExit(int, int);
extern void ReleaseCharacterClassMotSyncAnim(int);
extern void ReleaseCharacterClassMotSyncAnimForceDeleteGroupWithMotChange(int);
extern void ForceAcceptMotionControlChange(char *, int);
extern char *ForceAcceptMotion(char *, char *, float);
extern void ChangeCharacterObjCollisionEnableFlag(int, int);
extern void SetCharacterObjDemoCutFinishFlag(int, int);
extern void SetLayoutClassRootQuaternion(char *, void *);
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern int GetMotionResourceFrames(void *);
extern void character_motchange_adjustrootrot(char *, void *, char *, void *, float);
extern int func_00053620(int, void *, void *, float);
extern void func_00053D10(int, void *);
extern void SetGeometryPointerNodePosState(void *, int, int, void *, void *);
extern int CreateScriptAnimationSequence(void *);
extern void SetScariptAnimationObjMotSyncSlotId(int, int);
extern void PlayScriptAnimationSequence(int, int, int, int);
extern void SetScriptAnimationObjChildEntryGroup(int, int);
extern void ExecMotionSyncAnimation(int, int, float, float);
extern void EntryScriptAnimationObjJudgeVolumeGroup(int, void *);
extern void isysAddGroupWithLinkParam(int, int, int, int);

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline void callAll(MotionCallback *callback, int count, int object)
{
    do {
        if (*callback != 0)
            (*callback)(object);
        callback++;
        count--;
    } while (count >= 0);
}

typedef struct {
    char node[0x40];
    char *data;
    char *ptn;
    void *nodePtr;
    int a;
    int b;
    int c;
    int chr;
    int cls;
    int d;
    int e;
    int f;
} SyncSetup;

static inline void entrySyncAnimation(int group, int chr, char *data, int slot, float speed)
{
    unsigned int *ref = (unsigned int *)(data + 0x54);
    int n = 1;

    do {
        unsigned int encoded = *ref;
        unsigned int offset = encoded & 0x3FFFF;
        char *module;
        char *def;
        char *entry;

        if (offset)
            module = *(char **)((char *)ref - offset);
        else
            module = 0;
        if (module && module != DldSysUndefSymbol) {
            def = *(char **)(module + 8);
            entry = *(char **)(module + 0x10) + ((encoded >> 18) & 0xFFF) * *(int *)(def + 0xC);
        } else {
            entry = 0;
        }
        if (entry) {
            SyncSetup s;
            char *cls = GetCharacterClass(chr);
            int obj;

            SetGeometryPointerNodePosState(s.node, chr, -1, &IdentityQuaternion, ZeroPoint);
            s.data = entry;
            s.ptn = rootPtn;
            s.nodePtr = s.node;
            s.a = 0;
            s.b = 0;
            s.c = 0;
            s.chr = chr;
            s.cls = *(int *)(cls + 0x57C);
            s.d = 0;
            s.e = 0;
            s.f = -1;
            obj = CreateScriptAnimationSequence(&s.data);
            if (obj) {
                SetScariptAnimationObjMotSyncSlotId(obj, slot);
                PlayScriptAnimationSequence(obj, 0, -1, 2);
                SetScriptAnimationObjChildEntryGroup(obj, group);
                ExecMotionSyncAnimation(obj, 0, speed, 1.0f / speed);
                EntryScriptAnimationObjJudgeVolumeGroup(obj, cls + 0x2A0);
                isysAddGroupWithLinkParam(obj, group, 0, 0);
            }
        }
        n--;
        ref++;
    } while (n != -1);
}

static inline void zero(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

/* Changes a character's motion as predicted. Returns 1 unless there is no new motion or it only
 * changes the mode. */
static int func_00055E70(MotionPrediction *change, int object, float dt)
{
    char *c = GetCharacterClass(object);
    char *next = change->next;
    Animation *anim = (Animation *)(c + 0x1C0);
    void *resource = next + 0x50;
    ButtonCallback *pending = (ButtonCallback *)(c + 0xC98);
    char *current = anim->motion;
    ButtonCallback *active = (ButtonCallback *)(c + 0xCC4);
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
        if (change->kind == change->unk0) {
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
        currentDynamics = (unsigned int *)(current + 8);
        callAll((MotionCallback *)(current + 0xA8), 1, object);
        CallMotShiftCallBackElemLeaveFunc(c + 0x2C8, current, object);
    } else {
        currentDynamics = (unsigned int *)(current + 8);
    }
    anim->frame = change->frame;
    rest = dt - change->wait;
    if (rest > 0.016666667f) {
        float inverse = 1.0f / rest;

        if (!same) {
            int *link = isysGroupForFirst(c + 0xD92, 0);
            int child = 0;

            while (link != 0) {
                child = *link;
                ExecMotionSyncAnimation(child, 0, rest, inverse);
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
    anim->unk14 = anim->unkC;
    anim->previousMotion = current;
    anim->previousFrame = change->frame;
    if (change->kind != 0)
        ForceAcceptMotionControlChange(c, change->orient);
    dynamics = (unsigned int *)(next + 8);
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
            quatMul(FIELD(c, void *, 0x13C), FIELD(c, void *, 0x13C), &turn);
            normalize4(FIELD(c, void *, 0x13C), FIELD(c, void *, 0x13C));
            SetLayoutClassRootQuaternion(c, FIELD(c, void *, 0x13C));
        } else if (falls && FIELD(c, char, 0x536) != 0) {
            Vec4 upright;

            charrootdyn_getCompleteFittingYQFromYDir(&upright, &YUnitVector,
                                                     FIELD(c, void *, 0x13C));
            normalize4(&upright, &upright);
            DivQuaternion(&turn, &upright, FIELD(c, void *, 0x13C));
            SetLayoutClassRootQuaternion(c, &upright);
        } else {
            zero(&turn);
        }
    }
    D_00136AF0 = 0;
    D_00136AF4 = 0;
    FIELD(c, char, 0xA29) = 0;
    if (change->unk20 != 0)
        change->unk20(object, change->unk24);
    {
        float frame = change->wait * (float)FIELD(next, int, 0x5C) * FIELD(c, float, 0x374) *
                      anim->rate * FIELD(c, float, 0x524) * anim->unk28;

        anim->frame = frame;
        if (!same || change->early != 0)
            anim->total = frame;
    }
    if (resource != 0) {
        float frames = GetMotionResourceFrames(resource);

        if (frames < anim->frame)
            anim->frame = frames;
    } else {
        *(int *)&anim->frame = 0;
        *(int *)&anim->unkC = 0;
        *(int *)&anim->total = 0;
    }
    *(int *)&anim->unkC = 0;
    character_motchange_adjustrootrot(c, resource, current, &turn, change->frame);
    if (!same) {
        void *kind = dldEntry(dynamics);

        if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
            void *reference = current + 0x24;

            if (func_00053620(object, next + 0x28, current + 0x1C, 1.0f) != 0)
                func_00053D10(object, reference);
            if (D_00136AF0 != 0)
                D_00136AF0(object, D_00136AF4);
        }
    }
    FIELD(c, char, 0x52D) = (FIELD(next, unsigned int, 0x68) >> 13) & 1;
    if (!same) {
        callAll((MotionCallback *)(next + 0x94), 4, object);
        CallMotShiftCallBackElemEntryFunc(c + 0x2C8, next, object);
    }
    if (!same)
        entrySyncAnimation((int)(c + 0xD92), object, next, -1, dt);
    if (dldEntry(dynamics) != MotRootDyn_MODECHANGE && resource != 0)
        return 1;
    return 0;
}
