/* When one motion change happens and which motion it leads to: 0 if it does not, 2 if its time has
 * passed. func_00053F80 (motion_change_predict.c) contains the same code twice, inlined. */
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
extern int GetMotionResourceFrames(void *);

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

int checkShift(MotionChange *change, MotionPrediction *out, char *c, char *anim)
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

                out->valid = 1;
                out->frame = at;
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
