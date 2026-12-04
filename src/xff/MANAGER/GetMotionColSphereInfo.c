extern int DldSysUndefSymbol;
extern int _AnimObjDef;
extern int _BlendMotionDef;
extern unsigned char RO_0013E670[];
extern void iosJumpRecoverPoint(void *, ...);
extern unsigned int *getBlendBaseMotion(unsigned int *);
extern int GetMotionColSphereInfoIntFrame(float *, short *, int);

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

static inline void lerp4(float *out, float *a, float *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static int func_00032780(float *out, short *m, float f)
{
    float a[4];
    float b[4];
    int frame;
    int next;
    float o;
    unsigned short n;
    short c;
    float t;

    if (m[0] < 8)
        return 0;
    o = f;
    c = m[2];
    n = m[2];
    if (c == 1)
        f -= (int)f;
    else
        f -= (c - 1) * (int)(f / (c - 1));
    if (f == 0.0f && o > 0.0f)
        f = (short)n - 1;
    frame = (int)f;
    t = f - frame;
    next = frame + 1;
    if (t == 0.0f)
        return GetMotionColSphereInfoIntFrame(out, m, frame);
    if (t < 0.5f) {
        if (!GetMotionColSphereInfoIntFrame(a, m, frame))
            return 0;
        GetMotionColSphereInfoIntFrame(b, m, next);
        lerp4(out, a, b, 1.0f - t);
    } else {
        if (!GetMotionColSphereInfoIntFrame(a, m, frame))
            return 0;
        GetMotionColSphereInfoIntFrame(b, m, next);
        lerp4(out, b, a, t);
    }
    return 1;
}

int GetMotionColSphereInfo(void *a, unsigned int *h, float f)
{
    if ((int *)dldObj(h)[2] == &_AnimObjDef) {
        return func_00032780(a, getAnimObjResource(h), f);
    } else if ((int *)dldObj(h)[2] == &_BlendMotionDef) {
        return GetMotionColSphereInfo(a, getBlendBaseMotion(h), f);
    }
    return 0;
}
