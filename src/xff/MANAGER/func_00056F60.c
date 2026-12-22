#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef struct {
    unsigned int motion;
    float frame;
    float start;
} DemoOrient;

typedef void (*MotionCallback)(int);

extern void *DldSysUndefSymbol;
extern char IdentityQuaternion[];
extern char ZeroPoint[];
extern char rootPtn[];

extern char *GetCharacterClass(int);
extern int GetMotionFrame(float *, float *, void *, float, float);
extern int GetMotionResourceFrames(void *);
extern DemoOrient *GetDemoOrientNext(void *);
extern int CallMotShiftCallBackElemLeaveFunc(void *, char *, int);
extern int CallMotShiftCallBackElemEntryFunc(void *, char *, int);
extern void ReleaseCharacterClassMotSyncAnim(int);
extern void SetGeometryPointerNodePosState(void *, int, int, void *, void *);
extern int CreateScriptAnimationSequence(void *);
extern void SetScariptAnimationObjMotSyncSlotId(int, int);
extern void PlayScriptAnimationSequence(int, int, int, int);
extern void SetScriptAnimationObjChildEntryGroup(int, int);
extern void ExecMotionSyncAnimation(int, int, float, float);
extern void EntryScriptAnimationObjJudgeVolumeGroup(int, void *);
extern void isysAddGroupWithLinkParam(int, int, int, int);
extern char *ForceAcceptMotion(char *, char *, float);
extern void InitAnimationClass(void *, char *);
extern void ResetCharacterClassAnimeFrameTableInfo(char *);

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

            SetGeometryPointerNodePosState(s.node, chr, -1, IdentityQuaternion, ZeroPoint);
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

/* Plays a character's demo motions: runs the current one, moves on to the next when it is over, and
 * updates the blend ratios that depend on the frame. */
static int func_00056F60(int object, float dt)
{
    char *c = GetCharacterClass(object);
    char *anim = c + 0x1C0;
    DemoOrient *next;
    int frame;
    int whole;
    float exact;
    int advance;

    if (FIELD(anim, char *, 0) != 0 && FIELD(anim, int, 0x20) == 0) {
        char *motion = FIELD(anim, char *, 0);
        char *resource = motion + 0x50;
        float scale;
        float speed;
        int ended;

        if (FIELD(c, char, 0x362) != 0 && FIELD(c, float, 0x10CC) > FIELD(motion, float, 0x40))
            scale = FIELD(motion, float, 0x3C);
        else
            scale = 1.0f;
        speed = (float)FIELD(motion, int, 0x5C) * FIELD(c, float, 0x374) *
                FIELD(anim, float, 0x1C) * FIELD(c, float, 0x524) * scale *
                FIELD(anim, float, 0x28);
        FIELD(c, float, 0x6B0) = speed * 0.033333335f;
        FIELD(anim, float, 0xC) = FIELD(anim, float, 8);
        ended =
            GetMotionFrame(&FIELD(anim, float, 8), &FIELD(anim, float, 0x18), resource, speed, dt);
        FIELD(anim, int, 0x20) = ended;
        if (ended != 0) {
            float frames = GetMotionResourceFrames(FIELD(anim, char *, 0) + 0x50);

            FIELD(anim, float, 8) = frames;
            FIELD(anim, float, 0xC) = frames;
        }
    }
    next = FIELD(c, DemoOrient *, 0x1094);
    advance = 0;
    whole = (int)next->frame;
    exact = whole;
    if (whole >= 0)
        frame = (int)(exact * FIELD(anim, float, 0x28));
    else
        frame = (int)exact;
    if (FIELD(c, char, 0x10A0) != 0) {
        while (frame != -2 && next != 0)
            next = GetDemoOrientNext(c + 0x1080);
        next = GetDemoOrientNext(c + 0x1080);
        advance = 1;
    } else if (FIELD(anim, int, 0x20) != 0) {
        if (frame != -2) {
            next = GetDemoOrientNext(c + 0x1080);
            advance = 1;
        }
    } else if (frame > 0 && FIELD(anim, char *, 0) != 0 && (float)frame < FIELD(anim, float, 8)) {
        next = GetDemoOrientNext(c + 0x1080);
        advance = 1;
    }
    /* Keeps gcc from sharing one load of the motion between the paths below. */
    __asm__("" : : : "memory");
    if (advance) {
        char *old = FIELD(anim, char *, 0);

        if (old != 0) {
            callAll((MotionCallback *)(old + 0xA8), 1, object);
            CallMotShiftCallBackElemLeaveFunc(c + 0x2C8, old, object);
        }
        ReleaseCharacterClassMotSyncAnim(object);
        if (next != 0) {
            char *entry = dldEntry(&next->motion);

            FIELD(anim, int, 0x20) = 0;
            if (entry != 0) {
                callAll((MotionCallback *)(entry + 0x94), 4, object);
                CallMotShiftCallBackElemEntryFunc(c + 0x2C8, entry, object);
                FIELD(c, char, 0x52A) = 5;
                entrySyncAnimation((int)(c + 0xD92), object, entry, -1, 0.0f);
            }
            ForceAcceptMotion(c, entry, next->start);
            InitAnimationClass(anim, entry);
            ResetCharacterClassAnimeFrameTableInfo(c);
            FIELD(anim, float, 0xC) = 0.0f;
        } else {
            ForceAcceptMotion(c, 0, 0.0f);
            InitAnimationClass(anim, 0);
            ResetCharacterClassAnimeFrameTableInfo(c);
            FIELD(anim, int, 0xC) = 0;
        }
        FIELD(anim, int, 8) = 0;
    }
    {
        float now = FIELD(anim, float, 8);
        char *motion = FIELD(anim, char *, 0);
        float ratio;

        if ((motion != 0 && ((FIELD(motion, unsigned int, 0x68) >> 18) & 1)) ||
            FIELD(c, float, 0x720) == 0.0f || FIELD(c, char, 0x52B) == 0) {
            FIELD(c, float, 0x724) = 1.0f;
        } else if (FIELD(c, float, 0x720) <= now) {
            FIELD(c, float, 0x720) = 0.0f;
            FIELD(c, float, 0x724) = 1.0f;
        } else {
            FIELD(c, float, 0x724) = now / FIELD(c, float, 0x720);
        }
        if (FIELD(c, float, 0x740) == 0.0f)
            FIELD(c, float, 0x744) = 1.0f;
        else if (FIELD(c, float, 0x740) <= now)
            FIELD(c, float, 0x744) = 1.0f;
        else
            FIELD(c, float, 0x744) = now / FIELD(c, float, 0x740);
        ratio = FIELD(c, float, 0x73C);
        if (ratio < 1.0f) {
            if (FIELD(c, char, 0x538) != 0 && motion != 0)
                ratio += dt * ((float)FIELD(motion, int, 0x5C) / FIELD(c, float, 0x720));
            else
                ratio += dt * 3.0f;
            if (ratio >= 1.0f)
                FIELD(c, float, 0x73C) = 1.0f;
            else
                FIELD(c, float, 0x73C) = ratio;
        }
    }
    return 1;
}
