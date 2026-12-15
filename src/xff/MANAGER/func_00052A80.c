extern int DldSysUndefSymbol;
extern int MotionKind_ALWAYS;

static inline char *resourceObj(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    return off != 0 ? *(char **)((char *)h - off) : 0;
}

static inline char *resourceElement(unsigned int *h)
{
    char *t = resourceObj(h);
    if (t != 0 && t != (char *)DldSysUndefSymbol) {
        return *(char **)(t + 0x10) + (((unsigned int)*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC);
    }
    return 0;
}

typedef struct {
    unsigned int h;
    int e[2][2];
    char pad[0x4C - 0x14];
} MotionEntry;

static inline MotionEntry *tableOf(unsigned int *h)
{
    char *t = resourceObj(h);
    return t != 0 && t != (char *)DldSysUndefSymbol ? *(MotionEntry **)(t + 0x10) : 0;
}

static inline int countOf(unsigned int *h)
{
    char *t = resourceObj(h);
    return t != 0 && t != (char *)DldSysUndefSymbol ? *(int *)(t + 0xC) : 0;
}

static void *func_00052A80(unsigned int *h, char *key, int idx)
{
    MotionEntry *tab = tableOf(h);
    int n;
    int i;
    char *v;

    if (tab == 0) {
        return 0;
    }
    n = countOf(h);
    if (key != 0) {
        i = n - 1;
        if (n != 0) {
            do {
                v = resourceElement(&tab->h);
                if (v == (char *)MotionKind_ALWAYS || v == key) {
                    return (char *)tab + idx * 8 + 4;
                }
                tab++;
            } while (i-- != 0);
            return 0;
        }
    } else {
        tab = &tab[n - 1];
        if (resourceElement(&tab->h) == (char *)MotionKind_ALWAYS) {
            return (char *)tab + idx * 8 + 4;
        }
    }
    return 0;
}

/* ~60 word diffs with -fno-strict-aliasing (~67 without), same size (134 words). Static (alabel): picks the character class motion entry for the object (func_00052A80 lookup, DLD element of the result), shifts cur->prev, copies the class motion params (f8/fC/0x20/f18) and clamps or wraps f8/fC (and clamps f18) against the motion resource frame count (wrap when the entry byte +4 is set). Structure is right; remaining are scheduling (Original hoists the o->cur load between the param copies, reads the compare operand before computing the float limit) and a2-vs-v1 for the index. */
extern char *GetCharacterClass(int);
extern int GetMotionResourceOriginalFrames(void *);

typedef struct {
    int cur;
    int prev;
    float f8;
    float fC;
    char pad10[8];
    float f18;
} MotionOut;

static inline void wrapFrame(float *p, float lim, int frames)
{
    float v = *p;
    *p = v - frames * (int)(v / lim);
}

/* func_00052C88 needs func_00052A80 in the same file (a likely branch) and -fno-strict-aliasing. */
static unsigned int *func_00052C88(int *out, char *obj)
{
    char *cls = GetCharacterClass(*(int *)(obj + 0xD00));
    char *src = cls + 0x1C0;
    int idx = -1;
    unsigned int *res;
    char *elem;
    int frames;
    float lim;
    MotionOut *o = (MotionOut *)out;

    if (*(int *)(obj + 0x750) != 0) {
        idx = *(int *)(*(int *)(obj + 0x750) + 0xC);
    }
    if (idx >= 0) {
        res = func_00052A80(*(unsigned int **)(obj + 0x10F8), *(char **)src, idx);
    } else {
        res = 0;
    }
    o->prev = o->cur;
    if (res == 0) {
        o->cur = 0;
    } else {
        o->cur = (int)resourceElement(res);
    }
    if (*(unsigned char *)(obj + 0xD91) == 1 && *(int *)(cls + 0x1070) == 0) {
        o->prev = o->cur;
    }
    *(unsigned char *)(obj + 0xD91) = *(unsigned char *)(cls + 0x1070);
    o->f8 = *(float *)(src + 8);
    o->fC = *(float *)(src + 0xC);
    *(int *)((char *)o + 0x20) = *(int *)(src + 0x20);
    o->f18 = *(float *)(src + 0x18);
    if (o->cur != 0) {
        frames = GetMotionResourceOriginalFrames((char *)o->cur + 0x50);
        if (*((unsigned char *)res + 4) != 0) {
            frames = frames - 1;
            lim = (float)frames;
            if (lim < o->f8) {
                wrapFrame(&o->f8, lim, frames);
            }
            if (lim < o->fC) {
                wrapFrame(&o->fC, lim, frames);
            }
        } else {
            float max = (float)frames;
            if (max < o->f8) {
                o->f8 = max;
            }
            if (max < o->fC) {
                o->fC = max;
            }
            if (max < o->f18) {
                o->f18 = max;
            }
        }
    }
    return res;
}
