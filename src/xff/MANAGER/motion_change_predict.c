/* Prediction of when a character's motion changes to the next one. */
#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

/* A change from one motion to another. */
typedef struct {
    unsigned int motion;
    unsigned int kind;
    unsigned int next;
    float frame; /* below 0: when the motion ends; from 100000: counted from the end */
    float blend;
    int unk14;
    int unk18;
} MotionChange;

typedef struct {
    int unk0;
    void *orient;
    int valid;
    float wait;
    float frame;
    void *next;
    void *kind;
    float blend;
    int unk20;
    int *unk24;
    int early;
} MotionPrediction;

extern char *DldSysUndefSymbol;
extern void *MotOriKind_ELSE;
extern int _ElseOriKind;
extern int GetMotionResourceFrames(void *);

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(char **)((char *)reference - offset) : 0;
}

static inline char *dldObject(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? module : 0;
}

static inline int dldCount(unsigned int *reference)
{
    /* Volatile: the Original reads the reference again for the data. */
    unsigned int offset = *(volatile unsigned int *)reference;
    char *module;

    offset &= 0x3FFFF;
    module = offset != 0 ? *(char **)((char *)reference - offset) : 0;
    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

static inline void *dldData(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? *(void **)(module + 0x10) : 0;
}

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

static inline void setTargetAt(MotionPrediction *out, MotionChange *change, unsigned int *next)
{
    out->next = dldEntry(next);
    out->kind = dldEntry(&change->kind);
    out->blend = change->blend;
    out->unk20 = change->unk14;
    out->unk24 = &change->unk18;
}

static inline float wrapFrame(float frame, int frames)
{
    return frame + (frame < 0.0f ? (float)frames : 0.0f);
}

static inline float notNegative(float x) { return x < 0.0f ? 0.0f : x; }

static inline void setTarget(MotionPrediction *out, MotionChange *change)
{
    setTargetAt(out, change, &change->next);
}

static inline float frameRate(char *c, char *anim, char *motion)
{
    return (float)FIELD(motion, int, 0x5C) * FIELD(c, float, 0x374) * FIELD(anim, float, 0x1C) *
           FIELD(c, float, 0x524);
}

static inline float inverse(float rate) { return rate != 0.0f ? 1.0f / rate : 0.0f; }

static inline float secondsPerFrame(char *c, char *anim, char *motion)
{
    return inverse(frameRate(c, anim, motion));
}

static inline int predictChange(MotionPrediction *out, char *c, char *anim, MotionChange *change)
{
    char *motion = FIELD(anim, char *, 0);
    char *resource = motion + 0x50;
    int frames;
    float frame;

    if (resource != 0) {
        frames = GetMotionResourceFrames(resource);
        frame = change->frame;
        if (frame < 100000.0f) {
            if (!(frame < 0.0f))
                frame *= FIELD(anim, float, 0x28);
            if (frame < 0.0f) {
                if (FIELD(anim, int, 0x20) != 0) {
                    float spf = secondsPerFrame(c, anim, motion);

                    out->valid = 1;
                    out->wait = FIELD(anim, float, 8) * spf;
                    out->frame = frames;
                    setTarget(out, change);
                    out->early = 0;
                    return 1;
                }
            } else if (frame <= FIELD(anim, float, 0x18)) {
                if (frame == 0.0f) {
                    float spf = secondsPerFrame(c, anim, motion);
                    float left = FIELD(anim, float, 8) - FIELD(anim, float, 0xC);

                    left = wrapFrame(left, frames);
                    left = notNegative(left);
                    out->valid = 1;
                    out->wait = left * spf;
                    out->frame = FIELD(anim, float, 0xC);
                    setTarget(out, change);
                    out->early = 1;
                    return 1;
                } else {
                    float left = FIELD(anim, float, 0x18) - FIELD(anim, float, 0xC);
                    float at =
                        frame < FIELD(anim, float, 0x18) - left ? FIELD(anim, float, 0xC) : frame;

                    out->valid = 1;
                    out->wait = 0.0f;
                    out->frame = at;
                    setTarget(out, change);
                    out->early = 1;
                    return 1;
                }
            }
        } else {
            float total;
            float left;
            float at;

            frame = (frame - 100000.0f) * FIELD(anim, float, 0x28);
            total = FIELD(anim, float, 0x18) - FIELD(c, float, 0x434);
            left = total - frame;
            at = FIELD(anim, float, 8) - left;
            at = wrapFrame(at, frames);
            if (!(frame <= total))
                return 2;
            {
                float spf = secondsPerFrame(c, anim, motion);

                out->frame = at;
                out->valid = 1;
                out->wait = left * spf;
                setTarget(out, change);
                out->early = 1;
                return 1;
            }
        }
    } else {
        out->valid = 1;
        out->wait = 0.0f;
        out->frame = 0.0f;
        setTarget(out, change);
        out->early = 1;
        return 1;
    }
    return 0;
}

/* Predicts when and at which frame a motion changes to one of the given kind. Looks in the class's
 * own table first, then in the motion's. Returns 0 when neither has such a change, 1 when only the
 * motion's table has it and it isn't due yet, and -1 otherwise. */
static int func_00053F80(MotionPrediction *out, char *c, char *anim, char *motion, void *kind)
{
    int result = 0;
    int found = 0;
    int count = dldCount(FIELD(c, unsigned int *, 0x10E8));
    MotionChange *table = dldData(FIELD(c, unsigned int *, 0x10E8));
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
    if (FIELD(motion, MotionChange *, 0xD4) != 0) {
        count = FIELD(motion, int, 0xD8);
        table = FIELD(motion, MotionChange *, 0xD4);
    } else {
        count = dldCount(FIELD(c, unsigned int *, 0x10F0));
        table = dldData(FIELD(c, unsigned int *, 0x10F0));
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
static int func_00054F18(MotionPrediction *out, char *c, char *anim, char *motion)
{
    MotionChange *change;
    int count;
    int i;
    void *otherwise;

    if (motion == 0)
        goto none;
    if (FIELD(motion, MotionChange *, 0xD4) != 0) {
        count = FIELD(motion, int, 0xD8);
        change = &FIELD(motion, MotionChange *, 0xD4)[count - 1];
        count = 1;
    } else {
        count = dldCount(FIELD(c, unsigned int *, 0x10F0));
        change = dldData(FIELD(c, unsigned int *, 0x10F0));
    }
    otherwise = MotOriKind_ELSE;
    for (i = 0; i < count; i++, change++) {
        int found;

        if (dldEntry(&change->motion) != motion)
            continue;
        found = 0;
        if (FIELD(dldObject(&change->kind), int *, 8) == &_ElseOriKind) {
            out->orient = dldEntry((unsigned int *)((char *)dldEntry(&change->kind) + 4));
            found = 1;
        } else if (dldEntry(&change->kind) == otherwise) {
            out->orient = FIELD(c, void *, 0x750);
            found = 1;
        }
        if (!found)
            continue;
        return predictChange(out, c, anim, change) ? 2 : 1;
    }
none:
    return 0;
}
