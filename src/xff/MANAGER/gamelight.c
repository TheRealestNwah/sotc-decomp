/* Game lights: impact falloff, global light setup by type (func_0007C670) and AddGlLightMan. The Original file name is unknown. */
typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    char p0[0x2C];
    int enable;
    unsigned char mode;
    char p31[0xF];
} LightSlot;
typedef struct {
    LightSlot slots[3];
    char pC0[0x50];
    int flags;
    char *name;
    char p118[8];
    int p120;
    int p124;
    char p128[0x1C];
    int p144;
} GlobalLightWork;
typedef struct {
    int type;
    int name;
    int *res;
} GlobalLightDef;

extern float iosCalcFColorToBrightness(float *);
extern int IsFullFixFormat(int);
extern char *GetLightColMan();
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern int strcmp(const char *, const char *);

float GameLightCalcImpact(void *arg0, float fparg0)
{
    float var_f0;

    var_f0 = (*(float *)((char *)(arg0) + 0x40)) * (1.0f - (fparg0 / (*(float *)((char *)(arg0) + 0x28))));
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    return var_f0;
}

static inline int globalLightCalcLightNum(char *light, int type)
{
    int slot = 4;
    switch (type) {
    case 0x19:
        slot = 3;
        *(unsigned int *)(light + 0x110) |= 4;
        *(int *)(light + 0x124) = *(int *)(light + 0x120) + 1;
        break;
    case 0x1A:
        switch (*(int *)(light + 0x120)) {
        case 0: slot = 0; *(unsigned int *)(light + 0x110) |= 8; break;
        case 1: slot = 1; *(unsigned int *)(light + 0x110) |= 0x10; break;
        case 2: slot = 2; *(unsigned int *)(light + 0x110) |= 0x20; break;
        }
        if (slot != 4) {
            (*(int *)(light + 0x120))++;
            (*(int *)(light + 0x124))++;
        }
        break;
    }
    return slot;
}

static inline void CalcColorParamDistantLight(void *arg0)
{
    float temp_f0;
    float var_f1;

    temp_f0 = iosCalcFColorToBrightness((float *)((char *)arg0 + 0x10));
    var_f1 = temp_f0 * (*(float *)((char *)(arg0) + 0x24));
    (*(float *)((char *)(arg0) + 0x20)) = temp_f0;
    if (var_f1 < 0.0f) {
        var_f1 = -var_f1;
    }
    (*(float *)((char *)(arg0) + 0x28)) = var_f1;
}

static inline void CalcColorParamAmbientLight(void *arg0)
{
    float temp_f0;
    float temp_f1;
    float var_f0;

    temp_f0 = iosCalcFColorToBrightness((float *)((char *)arg0 + 0x100));
    temp_f1 = (*(float *)((char *)(arg0) + 0x12C));
    (*(float *)((char *)(arg0) + 0x140)) = temp_f0;
    if (temp_f1 < 0.0f) {
        var_f0 = -temp_f1 * temp_f0;
    } else {
        var_f0 = temp_f1 * temp_f0;
    }
    (*(float *)((char *)(arg0) + 0x130)) = var_f0;
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline float vecLengthSq(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(d) : "r"(v));
    return d;
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float fsqrt(float x)
{
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void setPointLight(char *w, int type, char *src)
{
    switch (type) {
    case 0x16:
        *(unsigned int *)(w + 0x110) |= 0x401;
        vecScale((float *)(w + 0xE0), (float *)(src + 0x30), 0.5f);
        break;
    case 0x17:
        *(unsigned int *)(w + 0x110) |= 0x402;
        vecScale((float *)(w + 0xE0), (float *)(src + 0x30), 0.5f);
        break;
    }
}

static inline void setSpotLight(char *w, char *src)
{
    char *s = src + 0x10;
    float *p = (float *)(w + 0xF0);
    Vec4 v;
    Vec4 t;
    register float m asm("$f1");
    float r;
    float len;

    *(unsigned int *)(w + 0x110) |= 0x200;
    *(s128 *)(w + 0xC0) = *(s128 *)s;
    *(s128 *)(w + 0xD0) = *(s128 *)(s + 0x10);
    vecScale(p, (float *)(src + 0x30), 0.5f);
    m = p[0];
    if (m < *(float *)(w + 0xF4))
        m = *(float *)(w + 0xF4);
    if (m < *(float *)(w + 0xF8))
        m = *(float *)(w + 0xF8);
    v[0] = m;
    v[1] = m;
    v[2] = m;
    r = vecLengthSq(v);
{ float *d = t; float *e; __asm__ __volatile__(""); e = (float*)(w+0xE0); vecSub(d, p, e); }
    vecSub(v, v, t);
    __asm__ __volatile__("");
    len = fsqrt(vecLengthSq(p));
    *(float *)(w + 0x134) = len;
    *(float *)(w + 0x118) = r;
    *(float *)(w + 0x13C) = *(float *)(s + 0x30);
}

static inline void setAmbientLight(char *w, int type, char *src)
{
    char *s = src + 0x10;

    globalLightCalcLightNum(w, type);
    *(s128 *)(w + 0x100) = *(s128 *)s;
    *(float *)(w + 0x12C) = *(float *)(s + 0x24);
    CalcColorParamAmbientLight(w);
}

/* Global light setup by type. In the spot-light case the vecSub temp is computed before w+0xE0, and an empty asm after vecSub(v, v, t) keeps the 0x134 store ahead of the 0x118 store. */
static int func_0007C670(GlobalLightWork *w, GlobalLightDef *def, char *src)
{
    char *s;
    char *light;
    int ret = 0;

    switch (def->type) {
    case 0x1A:
        s = src + 0x10;
        globalLightCalcLightNum((char *)w, def->type);
        light = (char *)w + *(int *)(s + 0x14) * 0x40;
        *(s128 *)light = *(s128 *)s;
        *(float *)(light + 0x24) = 1.0f;
        *(float *)(light + 0x10) = *(float *)(s + 0x18) * *(float *)(s + 0x10);
        *(float *)(light + 0x14) = *(float *)(s + 0x1C) * *(float *)(s + 0x10);
        *(float *)(light + 0x18) = *(float *)(s + 0x20) * *(float *)(s + 0x10);
        CalcColorParamDistantLight(light);
        if (*(signed char *)(s + 0x24) != 0)
            *(unsigned int *)(light + 0x2C) |= 0x1000;
        *(unsigned char *)(light + 0x30) = *(unsigned char *)(s + 0x14);
        if (IsFullFixFormat(*def->res) == 0)
            *(unsigned int *)(light + 0x2C) |= 0x20000;
        else
            *(unsigned int *)(light + 0x2C) |= 0x10000;
        ret = 1;
        goto end;
    case 0x19:
        setAmbientLight((char *)w, def->type, src);
        break;
    case 0x16:
    case 0x17:
        setPointLight((char *)w, def->type, src);
        break;
    case 0x18:
        setSpotLight((char *)w, src);
        break;
    default:
        goto end;
    }
    if (!IsFullFixFormat(*def->res))
        w->flags |= 0x20000;
    ret = 1;
end:
    return ret;
}

GlobalLightWork *AddGlLightMan(GlobalLightDef *def, int arg)
{
    char *man;
    GlobalLightWork *w = 0;
    int found;
    int pass;

    man = GetLightColMan(def);
    found = 0;
    for (pass = 0; pass < 2; pass++) {
        void **node;
        unsigned char *last;

        if (found) {
            continue;
        }
        last = 0;
        for (node = isysGroupForFirst(pass == 0 ? man + 0x518 : man + 0x514, 0); node != 0;
             node = isysGroupForNext(node, 0)) {
            char *lman;
            int match;
            int i;
            LightSlot *slot;

            last = *node;
            w = (GlobalLightWork *)(last[8] == 0x19 ? last + 0x20 : 0);
            match = 0;
            lman = GetLightColMan();
            if (pass == 1) {
                for (i = 0; i < 3; i++) {
                    slot = &w->slots[i];
                    slot->enable = 0;
                    slot->mode = 3;
                }
                w->flags = 0;
                w->name = (char *)def->name;
                w->p124 = 0;
                w->p120 = 0;
                w->p144 = 1;
                isysAddGroupWithLinkParam(last, lman + 0x518, 0, 0);
                _isysDeleteGroup(last, lman + 0x514, 0);
                w->flags |= 0x1000;
            }
            if (strcmp(w->name, (char *)def->name) == 0 && func_0007C670(w, def, (char *)arg) != 0) {
                match = 1;
            }
            if (match) {
                found = 1;
                break;
            }
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }
    *(int *)(man + 0x52C) |= 1;
    return found ? w : 0;
}
