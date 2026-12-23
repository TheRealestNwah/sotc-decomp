extern int SetLayoutObjAccessSwitchThisObjOnly(void *, int);
extern void SetFogColAvailableFlag(void *, int);

static inline char *GetObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return (char *)obj + 0x20;
    }
    return 0;
}

static void func_00088258(unsigned char *obj)
{
    char *anim = GetObjWork(obj, 0xD);
    char *a2;
    int *list;
    int i;
    char *info;

    anim[0x364] = 1;
    anim[0x366] = -1;
    if (SetLayoutObjAccessSwitchThisObjOnly(obj, 0) == 0)
        return;
    a2 = GetObjWork(obj, 0xD);
    list = *(int **)(a2 + 0x328);
    for (i = 0; i < **(int **)(a2 + 0x328); i++) {
        if (((void **)(*(char **)(a2 + 0x338) + i * 8))[0] != 0) {
            SetLayoutObjAccessSwitchThisObjOnly(((void **)(*(char **)(a2 + 0x338) + i * 8))[0], 0);
        } else {
            info = *(char **)(list + 6) + i * 0xC;
            if (*(int *)info == 0x11) {
                if (((void **)(*(char **)(a2 + 0x338) + i * 8))[1] != 0)
                    SetFogColAvailableFlag(((void **)(*(char **)(a2 + 0x338) + i * 8))[1], 0);
            }
        }
    }
}

/* A reference into another resource module: an encoded offset to the module and an index. */
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;

typedef struct { short version; short x2; short frameCount; } ObjectAnimation;
typedef struct { int type; int param; signed char enabled; } SubDef;
typedef struct { int id; void *sub; } SubObj;
typedef struct { char pad0[0x64]; void (*onPlay)(unsigned char *); } AnimCallbacks;
typedef struct { char pad0[0xC]; int frameTable; } AnimDef;

typedef struct {
    int n;
    int x4;
    int sequenceCount;
    float *sequences;
    float *start;
    AnimCallbacks *callbacks;
    SubDef *subs;
} AnimHeader;

typedef struct {
    char pad0[8];
    float frame;
    float lastFrame;
    char pad10[0x20];
    char table[0x18]; /* 0x30 */
} AnimClass;

typedef struct {
    char pad0[0x2E0];
    AnimClass anim;
    AnimHeader *header; /* 0x328 */
    AnimDef *def;
    void *holder;
    ObjectAnimation *animation;
    SubObj *subs; /* 0x338 */
    char pad33C[0x24];
    int x360;
    char playMode; /* 0x364 */
    char x365;
    char sequence;
    char x367;
    char still; /* 0x368: no parent and fewer than three frames */
    char x369;
} ScriptAnimClass;

extern int DldSysUndefSymbol;
extern char *GetLayoutClass(unsigned char *);
extern void ResetAnimeFrameTableInfo(void *, void *, int);
extern int GetObjectAnimationFloatFrame(void *, ObjectAnimation *, int, float, float);
extern void *StartAnimationSubObjInfinitePart(int, int, int, unsigned char *, int, int, void *, int);
extern void SetGlobalLightAvailable(void *, int);
extern void SetGameLightAvailable(void *, int);
extern void func_00087E40(unsigned char *);
extern void func_00088678(unsigned char *, int);
extern void func_00088858(ScriptAnimClass *, float);
extern void func_00090EC0(unsigned char *, int, ScriptAnimClass *, float, float);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

static inline float sequenceStart(AnimHeader *hdr, int seq)
{
    if (seq >= hdr->sequenceCount)
        return -1.0f;
    return hdr->sequences[seq];
}

/* Starts every enabled sub-object animation at frame 0 and switches the lights on. */
static inline void startSubObjs(unsigned char *obj, int arg)
{
    char frame[0x60];
    ScriptAnimClass *cls = (ScriptAnimClass *)GetObjWork(obj, 0xD);
    ObjectAnimation *animation = cls->animation;
    AnimHeader *hdr = cls->header;
    SubObj *sub = cls->subs;
    SubDef *def = hdr->subs;
    int n = hdr->n;
    int i = 0;

    while (n-- != 0) {
        if (def->enabled != 0) {
            int id = sub->id;
            int param = def->param;

            GetObjectAnimationFloatFrame(frame, animation, i, 0.0f, 0.0f);
            sub->sub = StartAnimationSubObjInfinitePart(cls->x360, id, arg, obj, 0, def->type, frame, param);
        }
        switch (def->type) {
        case 0x18:
            if (sub->sub != 0)
                SetGlobalLightAvailable(sub->sub, 1);
            break;
        case 0x1B:
        case 0x1C:
        case 0x21:
        case 0x22:
        case 0x23:
            if (sub->sub != 0)
                SetGameLightAvailable(sub->sub, 1);
            break;
        }
        i++;
        def++;
        sub++;
    }
}

/* Starts sequence seq (-1: the whole animation) of a script animation object. Mode 1 stops it instead, mode 7
 * starts at the sequence's end (for playing backwards) and mode 3 also runs the definition's play callback.
 * func_00088258 has to be defined in this file: it decides a delay slot here. */
int PlayScriptAnimationSequence(unsigned char *obj, int arg, int seq, int mode)
{
    ScriptAnimClass *cls;
    AnimHeader *hdr;
    ObjectAnimation *animation;

    func_00087E40(obj);
    cls = (ScriptAnimClass *)GetObjWork(obj, 0xD);
    hdr = cls->header;
    animation = cls->animation;
    cls->still = *(int *)(GetLayoutClass(obj) + 0x124) == 0 && animation->frameCount < 3;
    cls->x369 = 0;
    if (mode != 1) {
        AnimClass *anim;

        func_00088678(obj, 1);
        cls->playMode = mode;
        cls->sequence = seq;
        anim = &cls->anim;
        if (mode == 7) {
            if (seq < 0)
                anim->frame = animation->frameCount - 1;
            else
                anim->frame = sequenceStart(hdr, seq + 1);
            anim->lastFrame = anim->frame;
        } else if (seq < 0) {
            anim->lastFrame = anim->frame = 0.0f;
        } else {
            if (seq >= hdr->sequenceCount)
                return -2;
            anim->lastFrame = anim->frame = hdr->sequences[cls->sequence];
        }
        ResetAnimeFrameTableInfo(anim->table, dldElement(&cls->def->frameTable), 0);
        startSubObjs(obj, arg);
        if (cls->x365 != 0) {
            func_00088858(cls, 1.0f);
            func_00090EC0(obj, arg, cls, 0.0f, 1.0f);
        }
        if (mode == 3 && hdr->callbacks->onPlay != 0)
            hdr->callbacks->onPlay(obj);
        return 0;
    }
    func_00088258(obj);
    return -1;
}
