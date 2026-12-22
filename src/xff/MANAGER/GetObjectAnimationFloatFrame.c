typedef int s128 __attribute__((mode(TI)));

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

/* One node's animation: its kind, and a track whose layout depends on the kind. */
typedef struct {
    int kind;
    int unk4;
    unsigned char *track;
} ObjectAnimationNode;

typedef struct {
    short version;
    short pad2;
    short frames;
    short pad6;
    int *ids;
    int unkC;
    ObjectAnimationNode *nodes;
} ObjectAnimation;

extern void func_00032E98(void *, void *, void *, void *, int, float);
extern void func_00033B88(char *, void *, int, float, float);
extern int func_00034850(char *, void *, int, float, float);
extern void func_000346A8(char *, void *, int, float);
extern void func_00034530(char *, void *, int, float);
extern void func_00033868(void *out, int type, void *data, int i0, int i1, float frac);
extern void func_00032B78(void *out, int type, void *data, int frame);
extern int func_00031438(void *out, int type, void *data, int frame);
extern void func_000333C8(unsigned char *out, int type, void **data, float t, float end);
extern void func_00035ED8(char *, void *, int, float);
extern void func_00034E18(char *, void *, int, float, float);
extern void func_00035A20(char *, void *, int, float, float);
extern void func_00034010(char *, void *, int, float);
extern void func_00034248(char *, void *, int, float);
extern void func_00035418(char *, void *, int, float);
extern void func_00035120(char *, void *, int, float);
extern void func_00035710(char *, void *, int, float);
extern void func_00035C78(char *, void *, int, int, float, float);
extern void func_00033DE0(char *, void *, int, float);
extern void func_00034B30(char *, void *, int, float, float);

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline void setFrame(int *i0, int *i1, float *frac, float t, int n)
{
    if ((float)n < t) {
        if (n == 1) {
            t -= (float)(int)t;
        } else {
            t -= (float)((n - 1) * (int)(t / (float)(n - 1)));
        }
    }
    *i0 = (int)t;
    *i1 = *i0 + 1;
    *frac = t - (float)*i0;
}

static inline void interpRot(void *out, int type, void **data, int i0, int i1, float frac)
{
    s128 v[2];

    if (frac == 0.0f) {
        if (*data != 0) {
            func_00031438(out, type, *data, i0);
        }
    } else {
        void *d = *data;
        if (d != 0) {
            func_00031438(&v[0], type, d, i0);
        }
        if (*data != 0) {
            func_00031438(&v[1], type, *data, i1);
        }
        lerp4(out, &v[1], &v[0], frac);
    }
}

static inline void interpBool(unsigned char *o, int type, void **data, int n, float t, float end)
{
    if (end <= t) {
        func_000333C8(o, type, data, t, end);
    } else {
        unsigned char b[4];

        func_000333C8(o, type, data, (float)(n - 1), end);
        func_000333C8(b, type, data, t, 0.0f);
        {
            int x = b[0];

            o[1] = o[1] | b[1];
            o[0] |= x;
            o[2] |= b[0];
        }
    }
}

static inline void lerp3(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline void interpScale(void *out, int type, void *data, int i0, int i1, float frac)
{
    s128 v[2];

    if (frac == 0.0f) {
        if (data != 0) {
            func_00032B78(out, type, data, i0);
        }
    } else {
        if (data != 0) {
            func_00032B78(&v[0], type, data, i0);
            func_00032B78(&v[1], type, data, i1);
        }
        lerp3(out, &v[1], &v[0], frac);
    }
}

static inline int blendMode(int flags)
{
    int mode;

    switch (flags & 6) {
    case 2:
        mode = 1;
        break;
    case 4:
        mode = 2;
        break;
    case 6:
        mode = 3;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}

/* Position and a second vector. */
static inline void evalVectors(char *out, unsigned char *track, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868(out, track[1], FIELD(track, void *, 4), i0, i1, frac);
    interpScale(out + 0x10, track[0], FIELD(track, void *, 8), i0, i1, frac);
}

/* Position and boolean flags. */
static inline void evalFlags(char *out, unsigned char *track, int n, float t, float end)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    if ((float)n < end) {
        int z = i1;
        i1 = z;
    }
    func_00033868(out, (FIELD(track, unsigned int, 0) >> 4) & 0xFF, FIELD(track, void *, 4), i0, i1,
                  frac);
    interpBool((unsigned char *)out + 0x10, track[0], &FIELD(track, void *, 8), n, t, end);
    {
        int unused = 1; /* dead, but it keeps the order of the two arms above as in the Original */
    }
}

/* Position, rotation and an id. */
static inline void evalRotation(char *out, unsigned char *track, int id, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868(out, (signed char)track[2], FIELD(track, void *, 4), i0, i1, frac);
    interpRot(out + 0x10, (signed char)track[1], &FIELD(track, void *, 8), i0, i1, frac);
    FIELD(out, int, 0x20) = id;
}

/* Samples one node of an object animation at a frame, by the node's kind. */
int GetObjectAnimationFloatFrame(char *out, ObjectAnimation *animation, int index, float t,
                                 float end)
{
    int result = 0;
    ObjectAnimationNode *node = &animation->nodes[index];

    int kind = node->kind;

    FIELD(out, int, 0) = kind;
    switch (kind) {
    case 1: {
        unsigned char *track = node->track;
        char *value = out + 0x10;
        int flags;

        func_00032E98(out + 0x20, value, out + 0x30, track, animation->frames, t);
        FIELD(value, int, 0x30) = 0;
        flags = (signed char)track[3];
        FIELD(value, int, 0x34) = flags & 1;
        FIELD(value, int, 0x38) = blendMode(flags);
        break;
    }
    case 5: {
        unsigned char *track = node->track;
        char *value = out + 0x10;
        int flags;

        func_00032E98(out + 0x20, value, out + 0x30, track, animation->frames, t);
        FIELD(value, float, 0x30) = FIELD(track, unsigned char *, 0x10)[(int)t] * (1.0f / 255.0f);
        flags = (signed char)track[3];
        FIELD(value, int, 0x34) = flags & 1;
        FIELD(value, int, 0x38) = blendMode(flags);
        break;
    }
    case 11: {
        unsigned char *track = node->track;
        char *value = out + 0x10;

        func_00033B88(value, track, animation->frames, t, end);
        FIELD(value, int, 0x30) = blendMode((signed char)track[3]);
        break;
    }
    case 29:
        if (animation->version >= 11) {
            result = func_00034850(out + 0x10, node->track, animation->frames, t, end);
        } else {
            func_000346A8(out + 0x10, node->track, animation->frames, t);
            result = -1;
        }
        break;
    case 30:
    case 31:
        func_00034530(out + 0x10, node->track, animation->frames, t);
        break;
    case 3:
        evalVectors(out + 0x10, node->track, animation->frames, t);
        break;
    case 43:
    case 44:
    case 47:
        func_00035ED8(out + 0x10, node->track, animation->frames, t);
        break;
    case 4:
        func_00034E18(out + 0x10, node->track, animation->frames, t, end);
        break;
    case 48: {
        unsigned char *track = node->track;
        char *value = out + 0x10;

        func_00034E18(value, track, animation->frames, t, end);
        FIELD(value, float, 0x40) = FIELD(track, float, 0x14);
        FIELD(value, float, 0x44) = FIELD(track, float, 0x18);
        FIELD(value, float, 0x48) = FIELD(track, float, 0x1C);
        FIELD(value, float, 0x4C) = 1.0f;
        break;
    }
    case 12:
        evalFlags(out + 0x10, node->track, animation->frames, t, end);
        break;
    case 9:
    case 38:
        func_00035A20(out + 0x10, node->track, animation->frames, t, end);
        break;
    case 24:
        func_00034010(out + 0x10, node->track, animation->frames, t);
        break;
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
        func_00034248(out + 0x10, node->track, animation->frames, t);
        break;
    case 26:
        func_00035418(out + 0x10, node->track, animation->frames, t);
        break;
    case 6:
    case 27:
    case 28:
        func_00035120(out + 0x10, node->track, animation->frames, t);
        break;
    case 33:
    case 34:
    case 35:
        func_00035710(out + 0x10, node->track, animation->frames, t);
        break;
    case 7:
        func_00033B88(out + 0x10, node->track, animation->frames, t, end);
        break;
    case 36: {
        int id = -1;

        if (animation->ids != 0)
            id = animation->ids[index];

        func_00035C78(out + 0x10, node->track, id, animation->frames, t, end);
        break;
    }
    case 37: {
        int id = -1;

        if (animation->ids != 0)
            id = animation->ids[index];

        evalRotation(out + 0x10, node->track, id, animation->frames, t);
        break;
    }
    case 10:
    case 13:
    case 14:
    case 17:
    case 22:
    case 23:
    case 32:
    case 39:
    case 40:
    case 41:
    case 42:
    case 46:
        func_00033DE0(out + 0x10, node->track, animation->frames, t);
        break;
    case 2: {
        unsigned char *track = node->track;
        char *value = out + 0x10;

        func_00033B88(value, track, animation->frames, t, end);
        FIELD(value, int, 0x30) = blendMode((signed char)track[3]);
        break;
    }
    case 45:
        func_00034B30(out + 0x10, node->track, animation->frames, t, end);
        break;
    }
    return result;
}
