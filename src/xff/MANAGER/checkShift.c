/* Parked: 35 words differ, all from one delay slot (built with -fno-strict-aliasing).
 * In the last block, the null test of the second dldEntry takes its slot from the target
 * (daddu v0,zero) in the Original and from the fall-through (lui v0) here, which leaves an extra
 * three-word zero block and shifts the rest. The first block's copy of the same helper matches.
 * Tried: empty asm on the fall-through (stops the three copies from merging), other forms of
 * dldEntry, one exit, all 24 store orders of the tail, one permuter run. */
#ifdef NONMATCHING
/* One motion shift: when it fires and which motion it leads to. */
typedef struct {
    int id;
    unsigned int from;
    unsigned int to;
    float time;
    float blend;
    int flags;
    int params[1];
} ShiftDef;

typedef struct {
    int pad0[2];
    int active;
    float wait;
    float frame;
    int to;
    int from;
    float blend;
    int flags;
    int *params;
    int inside;
} ShiftInfo;

typedef struct {
    char *res;
    int pad4;
    float frame;
    float prev;
    int pad10[2];
    float now;
    float speed;
    int loops;
    int pad24;
    float scale;
} MotionState;

extern int DldSysUndefSymbol;
extern int GetMotionResourceFrames(void *);

static inline int dldEntry(unsigned int *h)
{
    unsigned int enc = *h;
    unsigned int off = enc & 0x3FFFF;
    int *o = off ? *(int **)((char *)h - off) : 0;

    if (o != 0 && o != (int *)DldSysUndefSymbol) {
        return o[4] + ((enc >> 18) & 0xFFF) * *(int *)(o[2] + 0xC);
    }
    return 0;
}

/* Seconds per motion frame, 0 when the motion stands still. */
static inline float secondsPerFrame(char *res, MotionState *m, char *c)
{
    float length = (float)*(int *)(res + 0x5C);
    float speed = *(float *)(c + 0x374);
    float scale = m->speed;
    float global = *(float *)(c + 0x524);
    float rate = length * speed * scale * global;

    return rate == 0.0f ? 0.0f : 1.0f / rate;
}

static inline void setTarget(ShiftInfo *out, ShiftDef *def)
{
    out->to = dldEntry(&def->to);
    out->from = dldEntry(&def->from);
    out->blend = def->blend;
    out->flags = def->flags;
    out->params = def->params;
    out->inside = 1;
}

static inline void setTarget0(ShiftInfo *out, ShiftDef *def, int inside)
{
    out->to = dldEntry(&def->to);
    out->from = dldEntry(&def->from);
    out->blend = def->blend;
    out->flags = def->flags;
    out->params = def->params;
    out->inside = inside;
}

static inline float wrapFrame(float d, int frames)
{
    return d < 0.0f ? d + (float)frames : d + 0.0f;
}

static inline float clampZero(float d) { return d < 0.0f ? 0.0f : d; }

int checkShift(ShiftDef *def, ShiftInfo *out, char *c, MotionState *m)
{
    char *res = m->res;
    void *motion = res + 0x50;

    if (motion != 0) {
        int frames = GetMotionResourceFrames(motion);
        float t = def->time;

        if (t < 100000.0f) {
            if (!(t < 0.0f)) {
                t *= m->scale;
            }
            if (t < 0.0f) {
                if (m->loops != 0) {
                    {
                        float inv = secondsPerFrame(res, m, c);

                        out->active = 1;
                        out->wait = m->frame * inv;
                        out->frame = (float)frames;
                        setTarget0(out, def, 0);
                    }
                    return 1;
                }
                return 0;
            }
            if (!(t <= m->now)) {
                return 0;
            }
            if (t == 0.0f) {
                float inv = secondsPerFrame(res, m, c);
                float d = m->frame - m->prev;

                d += d < 0.0f ? (float)frames : 0.0f;
                d = d < 0.0f ? 0.0f : d;
                out->active = 1;
                out->wait = d * inv;
                out->frame = m->prev;
                setTarget(out, def);
                return 1;
            } else {
                out->frame = t < m->now - (m->now - m->prev) ? m->prev : t;
                out->active = 1;
                out->wait = 0.0f;
                setTarget(out, def);
                return 1;
            }
        } else {
            float end;
            float at;
            float d;

            t = (t - 100000.0f) * m->scale;
            end = m->now - *(float *)(c + 0x434);
            at = end - t;
            d = m->frame - at;
            d += d < 0.0f ? (float)frames : 0.0f;
            if (!(t <= end)) {
                return 2;
            }
            out->wait = at * secondsPerFrame(res, m, c);
            out->active = 1;
            out->frame = d;
            setTarget(out, def);
            return 1;
        }
    } else {
        out->active = 1;
        out->wait = 0.0f;
        out->frame = 0.0f;
    }
    setTarget(out, def);
    return 1;
}
#endif
