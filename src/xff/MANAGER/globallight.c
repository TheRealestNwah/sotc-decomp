/* Global lights: the stage lights a character stands in, and their blend. */
#include "manager/globallight.h"

extern char *GetLightColMan(void);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern int getAmbientColorC(s128 *, s128 *);
extern float iosCalcFColorToBrightness(float *);
extern void GetInverseMatrixFromQuaternionPos(void *, s128 *, s128 *);
extern float GetRateInOutEllipticalSphereVolumeWithInverseMatrix(void *, LitObject *, s128 *,
                                                                 s128 *);
extern float GetRateInOutCubeVolumeWithInverseMatrix(void *, LitObject *, s128 *, s128 *);
extern void *memset(void *, int, unsigned int);

/* Object type of a global light, at offset 8 of its object. */
#define OBJ_GLOBAL_LIGHT 0x19

/* Offsets in the light collection manager's work. */
#define MAN_GROUP_FREE 0x514
#define MAN_GROUP_WAIT 0x518
#define MAN_GROUP_ACTIVE 0x51C
#define MAN_FLAGS 0x52C

static inline GlobalLightWork *lightClass(u8 *obj)
{
    switch (obj[8]) {
    case OBJ_GLOBAL_LIGHT:
        return (GlobalLightWork *)(obj + 0x20);
    default:
        return 0;
    }
}

static inline void vecScale(s128 *d, s128 *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s), "r"(k)
                         : "memory");
}

static inline void vecScale3(s128 *d, s128 *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s), "r"(k)
                         : "memory");
}

static inline void vecAdd3(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline float vecDot4(s128 *a, s128 *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void vecLerp(s128 *d, s128 *a, s128 *b, float t)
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
                         : "r"(d), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline int isNegative(float f)
{
    union {
        float f;
        int i;
    } u;

    u.f = f;
    return u.i < 0;
}

static inline void addAmbient(GlobalLightWork *out, GlobalLightWork *in, float w)
{
    LightVec tmp;

    vecScale(&tmp.q, &in->ambient.q, w);
    vecAdd3(&out->ambient.q, &out->ambient.q, &tmp.q);
    out->ambientPower += out->ambientPower * w;
}

static inline float squareLengthXYZ(float *a)
{
    float result;

    __asm__ __volatile__("lqc2 vf7, 0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(result)
                         : "r"(a)
                         : "$2");
    return result;
}

static inline float distanceSquared(s128 *a, s128 *b)
{
    float result;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(result)
                         : "r"(a), "r"(b));
    return result;
}

static inline void vecSub3(s128 *out, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline float sqrtF(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void setAmbient(GlobalLightWork *w, GlobalLightAmbientParam *param)
{
    float brightness;
    float power;
    float scaled;

    w->ambient.q = param->color.q;
    w->ambientPower = param->power;
    brightness = iosCalcFColorToBrightness(w->ambient.f);
    power = w->ambientPower;
    w->ambientBrightness = brightness;
    if (power < 0.0f) {
        scaled = -power * brightness;
    } else {
        scaled = power * brightness;
    }
    w->ambientAbsBrightness = scaled;
}

static inline void calcDistantBrightness(DistantLight *l)
{
    float b;
    float v;

    b = iosCalcFColorToBrightness(l->color.f);
    v = b * l->power;
    l->brightness = b;
    if (v < 0.0f) {
        v = -v;
    }
    l->absBrightness = v;
}

/* Fits the squared cull distance around the light's outer range. */
static inline float calcOutSide(GlobalLightWork *w)
{
    LightVec v;
    LightVec d;
    float m;

    m = w->outRange.f[0];
    if (m < w->outRange.f[1]) {
        m = w->outRange.f[1];
    }
    if (m < w->outRange.f[2]) {
        m = w->outRange.f[2];
    }
    v.f[0] = m;
    v.f[1] = m;
    v.f[2] = m;
    m = squareLengthXYZ(v.f);
    vecSub3(&d.q, &w->outRange.q, &w->inRange.q);
    vecSub3(&v.q, &v.q, &d.q);
    w->priority = sqrtF(squareLengthXYZ(w->outRange.f));
    w->distanceLimit = m;
    return m;
}

void DeleteGlobalLight(GlobalLightWork *target)
{
    u8 *last = 0;
    char *man = GetLightColMan();
    void **node;

    for (node = isysGroupForFirst(man + MAN_GROUP_ACTIVE, 0); node != 0;
         node = isysGroupForNext(node, 0)) {
        GlobalLightWork *w;

        last = *node;
        w = lightClass(last);
        if (w && target == w) {
            int i;

            w->flags = 0;
            isysAddGroupWithLinkParam(last, man + MAN_GROUP_FREE, 0, 0);
            _isysDeleteGroup(last, man + MAN_GROUP_ACTIVE, 0);
            for (i = 2; i >= 0; i--) {
                *(volatile int *)&w->distant[i].unk2C = 0;
            }
            break;
        }
    }
    if (last != 0) {
        isysGroupForExit(last, 0);
    }
    *(int *)(man + MAN_FLAGS) |= 2;
}

/* Sorts the light's distant lights, brightest first. */
static void func_0007CDF8(GlobalLightWork *w)
{
    DistantLight key;
    int i;
    int j;

    for (i = 1; i < w->distantNum; i++) {
        key = w->distant[i];
        for (j = i - 1; j >= 0 && w->distant[j].absBrightness < key.absBrightness; j--) {
            w->distant[j + 1] = w->distant[j];
        }
        w->distant[j + 1] = key;
    }
}

/* Moves lights whose parameters are complete from the wait group to the active one. */
void GlobalLightConsistencyWorkGrp(void *arg)
{
    char *man;
    void **node;
    u8 *last = 0;
    int changed = 0;

    man = ((char *(*)(void *))GetLightColMan)(arg);
    for (node = isysGroupForFirst(man + MAN_GROUP_WAIT, 0); node != 0;
         node = isysGroupForNext(node, 0)) {
        GlobalLightWork *w;
        int moved;

        last = *node;
        w = (GlobalLightWork *)(last[8] == OBJ_GLOBAL_LIGHT ? last + 0x20 : 0);
        moved = 0;
        if ((w->flags & GLOBAL_LIGHT_READY) == GLOBAL_LIGHT_READY &&
            (w->flags & GLOBAL_LIGHT_KIND) != 0) {
            isysAddGroupWithLinkParam(last, man + MAN_GROUP_ACTIVE, 0, 0);
            _isysDeleteGroup(last, man + MAN_GROUP_WAIT, 0);
            moved = 1;
        }
        if (moved) {
            changed = 1;
            if (!(w->flags & GLOBAL_LIGHT_ENVELOPE)) {
                w->flags |= GLOBAL_LIGHT_UPDATED;
                if (w->distantNum >= 2) {
                    func_0007CDF8(w);
                }
            } else if (w->distantNum >= 2) {
                func_0007CDF8(w);
            }
        }
    }
    if (last != 0) {
        isysGroupForExit(last, 0);
    }
    if (changed) {
        *(int *)(man + MAN_FLAGS) |= 1;
    }
}

/* Blends the n selected lights in gl->selected into gl->out by weight, filling up with the ambient
 * light. */
static void func_0007D0D0(GlobalLightContext *gl, int n, s128 *pos)
{
    LightVec col;
    float sum[3];
    float total = 0.0f;
    float w;
    DistantLight *s;
    DistantLight *d;
    int i;
    int j;
    GlobalLightWork *l;
    GlobalLightWork *out = &gl->out;

    memset(sum, 0, sizeof(sum));
    out->flags |= GLOBAL_LIGHT_KIND;
    for (i = 0; i < 3; i++) {
        d = &out->distant[i];
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&d->dir.q) : "memory");
    }
    for (j = 0; j < n; j++) {
        l = gl->selected[j];
        w = l->rate * (1.0f - total);
        l->weight = w;
        if (l->flags & GLOBAL_LIGHT_AMBIENT) {
            addAmbient(out, l, w);
        } else {
            addAmbient(out, &gl->ambient, w);
        }
        total += w;
        out->flags |= l->flags & 0x1C0;
        for (i = 0; i < 3; i++) {
            s = &l->distant[i];
            sum[i] += s->absBrightness * w;
        }
        if (total >= 1.0f) {
            j++;
            break;
        }
    }
    n = j;
    if (total < 1.0f) {
        GlobalLightWork *g = &gl->ambient;

        w = 1.0f - total;
        gl->selected[j] = g;
        g->weight = w;
        addAmbient(out, g, w);
        total += w;
        for (i = 0; i < 3; i++) {
            s = &g->distant[i];
            sum[i] += s->absBrightness * w;
        }
        n = j + 1;
    }
    for (j = 0; j < n; j++) {
        l = gl->selected[j];
        w = l->weight;
        for (i = 0; i < 3; i++) {
            float r;

            s = &l->distant[i];
            d = &out->distant[i];
            r = s->absBrightness * w / sum[i];

            vecScale3(&col.q, &s->color.q, w);
            vecAdd3(&d->color.q, &d->color.q, &col.q);
            d->brightness += s->brightness * w;
            d->power += s->power * w;
            d->absBrightness += s->absBrightness * w;
            if (j != 0) {
                if (w != 0.0f) {
                    float t = (1.0f - r) / (total + r);
                    LightVec tmp;

                    tmp.q = s->dir.q;
                    if (isNegative(vecDot4(&d->dir.q, &tmp.q))) {
                        vecScale(&tmp.q, &tmp.q, -1.0f);
                    }
                    vecLerp(&d->dir.q, &d->dir.q, &tmp.q, t);
                }
            } else if (w != 0.0f) {
                d->dir.q = s->dir.q;
            }
        }
    }
}

/* The ambient light's distant light i and its saved copy, seen from i * 0x40 bytes into the
 * context. */
typedef struct {
    char pad0[0xF0];
    DistantLight light;
    char pad130[0x260];
    DistantLight saved;
} DistantLightPair;

#define NEXT_PAIR(p) ((DistantLightPair *)((char *)(p) + sizeof(DistantLight)))

int ExecGlobalLightMan(LitObject *obj, GlobalLightContext *gl)
{
    struct {
        s128 pos;
        LightVec ambient;
        s128 inner;
        s128 outer;
    } v;
    int n = 0;
    int i;

    if (obj->mode == 0) {
        DistantLightPair *p;

        v.pos = obj->pos;
        p = (DistantLightPair *)gl;
        for (i = 2; i >= 0; i--) {
            p->saved.color.q = p->light.color.q;
            p->saved.brightness = p->light.brightness;
            p->saved.power = p->light.power;
            p->saved.absBrightness = p->light.absBrightness;
            p = NEXT_PAIR(p);
        }
        if (getAmbientColorC(&v.ambient.q, &v.pos) != 0) {
            float s = v.ambient.f[3];

            s *= 1.0f / 128.0f;
            p = (DistantLightPair *)gl;
            for (i = 2; i >= 0; i--) {
                vecScale3(&p->light.color.q, &p->light.color.q, s);
                p->light.brightness *= s;
                p->light.absBrightness *= s;
                p = NEXT_PAIR(p);
            }
        }
        {
            GlobalLightWork *a;
            float br;

            gl->ambient.ambient.q = v.ambient.q;
            gl->ambient.ambientPower = 1.0f;
            a = &gl->ambient;
            br = iosCalcFColorToBrightness(gl->ambient.ambient.f);
            a->ambientBrightness = br;
            if (a->ambientPower < 0.0f) {
                a->ambientAbsBrightness = -a->ambientPower * br;
            } else {
                a->ambientAbsBrightness = a->ambientPower * br;
            }
        }
        i = 0;
        if (gl->count > 0) {
            GlobalLightWork **lp = &gl->list[0];

            do {
                GlobalLightWork *l = *lp;
                float d2;
                int hit;

                if (l->available == 0) {
                    goto next;
                }
                d2 = distanceSquared(&l->pos.q, &v.pos);
                l->distance = d2;
                if (!(d2 < l->distanceLimit)) {
                    goto next;
                }
                v.inner = l->inRange.q;
                hit = 0;
                v.outer = l->outRange.q;
                GetInverseMatrixFromQuaternionPos(gl->inverse, &l->rot.q, &l->pos.q);
                if (l->flags & GLOBAL_LIGHT_SPHERE) {
                    l->rate = GetRateInOutEllipticalSphereVolumeWithInverseMatrix(
                        gl->inverse, obj, &v.inner, &v.outer);
                    if (l->rate >= 0.0f) {
                        hit = 1;
                    }
                } else if (l->flags & GLOBAL_LIGHT_BOX) {
                    l->rate = GetRateInOutCubeVolumeWithInverseMatrix(gl->inverse, obj, &v.inner,
                                                                      &v.outer);
                    if (l->rate >= 0.0f) {
                        hit = 1;
                    }
                }
                l->rate *= l->strength;
                if (hit && n < 0x20) {
                    gl->selected[n++] = l;
                }
            next:
                i++;
                lp++;
            } while (i < gl->count);
        }
    }
    if (n == 0) {
        gl->out = gl->ambient;
    } else {
        int k;
        register int one asm(
            "$3"); /* the n == 1 test's constant, kept apart from k so it stays in $v1 */

        memset(&gl->out, 0, sizeof(gl->out));
        one = 1;
        k = 1;
        if (n != one) {
            for (; k < n; k++) {
                GlobalLightWork *l = gl->selected[k];
                int j = k - 1;

                while (j >= 0 && l->priority < gl->selected[j]->priority) {
                    gl->selected[j + 1] = gl->selected[j];
                    j--;
                }
                gl->selected[j + 1] = l;
            }
        }
        func_0007D0D0(gl, n, &v.pos);
    }
    if (obj->mode == 0) {
        DistantLightPair *p = (DistantLightPair *)gl;

        for (i = 2; i >= 0; i--) {
            p->light.color.q = p->saved.color.q;
            p->light.brightness = p->saved.brightness;
            p->light.power = p->saved.power;
            p->light.absBrightness = p->saved.absBrightness;
            p = NEXT_PAIR(p);
        }
    }
    return n;
}

GlobalLightWork *GetGlobalLightClass(u8 *obj)
{
    if (obj[8] != OBJ_GLOBAL_LIGHT) {
        return 0;
    }
    return (GlobalLightWork *)(obj + 0x20);
}

void SetGlobalLightAvailable(GlobalLightWork *w, int available)
{
    if (w != 0) {
        w->available = available;
    }
}

void deleteGlobalLightObj(void)
{
}

void ForceDelGlobalLighObj(u8 *obj)
{
    char *man = ((char *(*)(void *))GetLightColMan)(obj);
    GlobalLightWork *w = (GlobalLightWork *)(obj[8] == OBJ_GLOBAL_LIGHT ? obj + 0x20 : 0);
    int i;

    w->flags = 0;
    for (i = 2; i >= 0; i--) {
        w->distant[i].unk2C = 0;
    }
    isysAddGroupWithLinkParam(obj, man + MAN_GROUP_FREE, 0, 0);
    _isysDeleteGroup(obj, man + MAN_GROUP_ACTIVE, 0);
}

float GlobalLightCalcOutSideParam(GlobalLightWork *w)
{
    return calcOutSide(w);
}

void ForceGlobalLightFlagEnvelope(GlobalLightWork *w)
{
    w->flags = (w->flags | GLOBAL_LIGHT_ENVELOPE) & ~GLOBAL_LIGHT_UPDATED;
}

int IsEnvelopeGlobalLightType(GlobalLightWork *w)
{
    if (w->flags & GLOBAL_LIGHT_ENVELOPE) {
        return 1;
    }
    return 0;
}

void SetColorParamAmbientLight(GlobalLightWork *w, GlobalLightAmbientParam *param)
{
    setAmbient(w, param);
}

void UpdateGlobalLightInRange(GlobalLightWork *w, void *update)
{
    vecScale(&w->inRange.q, &LIGHT_UPDATE_PARAM(GlobalLightRangeParam, update)->size.q, 0.5f);
}

void UpdateGlobalLightOutRange(GlobalLightWork *w, void *update)
{
    GlobalLightRangeParam *p = LIGHT_UPDATE_PARAM(GlobalLightRangeParam, update);

    w->pos.q = p->pos.q;
    w->rot.q = p->rot.q;
    vecScale(&w->outRange.q, &p->size.q, 0.5f);
    calcOutSide(w);
    w->strength = p->strength;
}

void UpdateGlobalLightAmbient(GlobalLightWork *w, void *update)
{
    setAmbient(w, LIGHT_UPDATE_PARAM(GlobalLightAmbientParam, update));
}

void UpdateGlobalLightDistant(GlobalLightWork *w, void *update)
{
    GlobalLightDistantParam *p = LIGHT_UPDATE_PARAM(GlobalLightDistantParam, update);
    DistantLight *l = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (w->distant[i].id == p->id) {
            l = &w->distant[i];
            break;
        }
    }
    l->dir.q = p->dir.q;
    l->power = 1.0f;
    l->color.f[0] = p->color[0] * p->power;
    l->color.f[1] = p->color[1] * p->power;
    l->color.f[2] = p->color[2] * p->power;
    calcDistantBrightness(l);
    func_0007CDF8(w);
}

/* Whether the distant light of the given id belongs to an envelope light. */
int IsEnvelopeDistantLightType(GlobalLightWork *w, GlobalLightDef *def)
{
    DistantLight *light = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (w->distant[i].id == def->id) {
            light = &w->distant[i];
            break;
        }
    }
    if (light->unk2C & GLOBAL_LIGHT_ENVELOPE)
        return 1;
    return 0;
}

/* Counts a light of the given frame type; returns its slot, 3 for the ambient one, 4 for none. */
int globalLightCalcLightNum(GlobalLightWork *w, int type)
{
    int slot = 4;

    switch (type) {
    case 0x19:
        slot = 3;
        w->flags |= GLOBAL_LIGHT_AMBIENT;
        w->unk124 = w->distantNum + 1;
        break;
    case 0x1A:
        switch (w->distantNum) {
        case 0:
            slot = 0;
            w->flags |= 8;
            break;
        case 1:
            slot = 1;
            w->flags |= 0x10;
            break;
        case 2:
            slot = 2;
            w->flags |= 0x20;
            break;
        }
        if (slot != 4) {
            w->distantNum++;
            w->unk124++;
        }
        break;
    }
    return slot;
}

void CalcColorParamDistantLight(DistantLight *light)
{
    float brightness = iosCalcFColorToBrightness(light->color.f);
    float impact = brightness * light->power;

    light->brightness = brightness;
    if (impact < 0.0f)
        impact = -impact;
    light->absBrightness = impact;
}

void CalcColorParamAmbientLight(GlobalLightWork *w)
{
    float brightness = iosCalcFColorToBrightness(w->ambient.f);
    float power = w->ambientPower;
    float impact;

    w->ambientBrightness = brightness;
    if (power < 0.0f)
        impact = -power * brightness;
    else
        impact = power * brightness;
    w->ambientAbsBrightness = impact;
}

static inline void rotationToDirection(float *out, float *q)
{
    __asm__ __volatile__(
        "lqc2 vf4, 0(%1)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubx.z vf6, vf0, vf5x\n"
        "vsuby.z vf6, vf6, vf5y\n"
        "vaddw.y vf6, vf7, vf7w\n"
        "vsuby.x vf6, vf8, vf8y\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.z vf6, vf6, vf0w\n"
        "sqc2 vf6, 0(%0)\n"
        : : "r"(out), "r"(q) : "memory");
}

static inline void scaleColor(float *out, float *a, float s)
{
    __asm__ __volatile__(
        "lqc2 vf5, 0(%1)\n" "qmtc2.ni %2, vf6\n"
        "vmulx.xyz vf5, vf5, vf6x\n" "sqc2 vf5, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(s) : "memory");
}

/* Adds the blended global lights to the object's work lights. */
void SetWorkFromGlobalLight(GlobalLightContext *gl)
{
    int i;
    DistantLight *light;
    WorkLight *work;
    float impact;

    for (light = gl->out.distant, i = 0; i < 3; i++, light++) {
        work = GetNextWorkLightClass(gl);
        if (work != 0) {
            work->flags = 2;
            if (light->unk2C & 0x1000)
                work->flags = 0x102;
            rotationToDirection(work->dir.f, light->dir.f);
            work->id = 0;
            scaleColor(work->color.f, light->color.f, light->power);
            impact = light->absBrightness;
            if (impact < 0.0f)
                impact = -impact;
            work->impact = impact;
        }
    }
}
