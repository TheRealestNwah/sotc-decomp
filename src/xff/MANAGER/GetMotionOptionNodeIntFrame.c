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


extern void func_00031438(void *, int, void *, int);
extern void func_00032B78(void *, int, void *, int);

int GetMotionOptionNodeIntFrame(void *a0, float *out, void *a2, unsigned int *ref, int node, int frame)
{
    if ((int *)dldObj(ref)[2] == &_AnimObjDef) {
        unsigned char *e = (unsigned char *)(node * 16 + *(int *)((char *)getAnimObjResource(ref) + 0x1C));
        float *p = *(float **)(e + 4);

        if (p != 0) {
            unsigned char t = e[2];
            out[3] = 1.0f;
            if (t != 0) {
                if (t != 2) {
                float *q = p + frame * 3;

                out[0] = q[0];
                out[1] = q[1];
                out[2] = q[2];
                } else {
                short *h = *(short **)((char *)p + 0x18) + frame * 3;

                out[0] = (float)h[0] * p[1] * (1.0f / 32767.0f) + p[0];
                __asm__ __volatile__("" ::: "memory");
                out[1] = (float)h[1] * p[3] * (1.0f / 32767.0f) + p[2];
                __asm__ __volatile__("" ::: "memory");
                out[2] = (float)h[2] * p[5] * (1.0f / 32767.0f) + p[4];
                }
            } else {
                out[0] = p[0];
                out[1] = p[1];
                out[2] = p[2];
            }
        }
        if (*(void **)(e + 8) != 0)
            func_00031438(a0, *(unsigned char *)(e + 1), *(void **)(e + 8), frame);
        if (*(void **)(e + 0xC) != 0)
            func_00032B78(a2, *(unsigned char *)(e + 0), *(void **)(e + 0xC), frame);
    }
}
