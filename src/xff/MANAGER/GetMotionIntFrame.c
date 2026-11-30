#ifdef NONMATCHING
/* 3 diffs, same length. The second loop is a static inline helper (its stack addresses are rebuilt each iteration like the Original), src is pinned to $s3, and the float frame is converted after the count test. Left: the Original sets i = 0 in the blez delay slot (ours blezl reloads $s0 there and sets i after mtc1/cvt), and has a nop where ours has that daddu. Moving i = 0 before the test reshuffles every s-register (31 diffs), and pinning i to $16 gives 38-41. The recover string is RO_0013E670 (.rodata+0x3480). */
typedef int s128 __attribute__((mode(TI)));
extern int DldSysUndefSymbol;
extern int _AnimObjDef;
extern unsigned char RO_0013E670[];
extern void iosJumpRecoverPoint(void *, ...);

typedef struct {
    const char *name;
    char pad[8];
    char *animation;
} AnimationDefinition;

static inline int *dldObj(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t : 0;
}

static inline AnimationDefinition *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;

    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return (AnimationDefinition *)(data + index * *(int *)(definition + 0xC));
    }
    return 0;
}

static inline char *animationData(AnimationDefinition *definition)
{
    if (definition->animation == 0)
        iosJumpRecoverPoint(RO_0013E670, definition->name);
    return definition->animation;
}

static inline void *getAnimObjResource(unsigned int *reference)
{
    return *(void **)(animationData(resourceData(reference)) + 0x20);
}

typedef struct {
    int unk0;
    int unk4;
    unsigned char *unk8;
    int unkC;
    int *unk10;
    int unk14;
} AnimSrc;

extern int func_00031438(s128 *out, int a, int b, int frame);
extern int GetObjectAnimationFloatFrame(void *out, void *motion, int index, float frame, float previousFrame);
extern void GetTRS_Onake_From_ObjectAnimation(void *anim, void *s, void *t, void *r, void *q);

static inline void trsLoop(s128 *out, AnimSrc *src, int frame, int count)
{
    struct { s128 s, t, r, q; } trs;
    char anim[0x60];
    int i;

    if (count > 0) {
        float ff = (float)frame;

        i = 0;
        do {
            GetObjectAnimationFloatFrame(anim, src, i, ff, ff);
            GetTRS_Onake_From_ObjectAnimation(anim, &trs.s, &trs.t, &trs.r, &trs.q);
            out[i] = trs.t;
        } while (++i < count);
    }
}

void GetMotionIntFrame(s128 *out, unsigned int *ref, int frame, int count)
{
    if ((int *)dldObj(ref)[2] == &_AnimObjDef) {
        register AnimSrc *src __asm__("$19") = (AnimSrc *)getAnimObjResource(ref);
        int i;

        if (src->unk8 != 0) {
            if (count != src->unk14 && src->unk14 < count) {
                count = src->unk14;
            }
            for (i = 0; i < count; i++) {
                func_00031438(out + i, src->unk8[i], src->unk10[i], frame);
            }
        } else {
            trsLoop(out, src, frame, count);
        }
    }
}
#endif
