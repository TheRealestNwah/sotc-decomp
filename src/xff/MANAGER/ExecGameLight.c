#include "common.h"
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    Vec4 pos;
    Vec4 rot;
    float unk20;
    float power;
    float range;
    int flags;
    int id;
    float distanceLimit;
    u8 unk38;
    u8 enabled;
    u8 pad3A[2];
    int color;
    float brightness;
    float cosOuter;
    float cosInner;
    float nearLimit;
} GameLight;

typedef struct {
    Vec4 pos;
    Vec4 dir;
    Vec4 color;
    int flags;
    int id;
    float impact;
    float range;
} WorkLight;

typedef struct {
    Vec4 pos;
    float distance;
    float impact;
    int isSide;
    float cosine;
    float fade;
} LightHit;

typedef struct {
    char pad0[0x20];
    LightHit hit;
    char pad50[0x450 - 0x50];
    WorkLight side;
    char pad490[0x520 - 0x490];
    int count;
    char pad524[0x7C4 - 0x524];
    GameLight *list[1];
} GameLightContext;

typedef struct {
    Vec4 pos;
    float unk10;
    float radius;
} LitObject;

extern void iosIColToFvec(void *, int);
extern WorkLight *GetImpactWorstWorkLightClass(void *);
extern int func_0007B8D0(WorkLight *out, GameLight *l, LightHit *hit);

static inline float distSq(s128 *a, s128 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

static inline void quatToDir(s128 *dir, s128 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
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
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(dir), "r"(q)
                         : "memory");
}

static inline void vecSub4(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalize(s128 *d, s128 *a)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

static inline float dot3(s128 *a, s128 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

static inline void scale3(s128 *d, s128 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float calcImpact(GameLight *l, float distance)
{
    float r;

    r = l->brightness * (1.0f - distance / l->range);
    if (r < 0.0f) {
        r = -r;
    }
    return r;
}

/* Sets a work light from a point light, like func_0007B8D0 does for a spot light. */
#define SET_POINT(out, l, hit) \
    if (out != 0) { \
        s128 *v; \
        Vec4 dir; \
\
        out->flags = 0; \
        if (l->flags & 0x12) { \
            out->flags = 8; \
        } else if (hit->isSide != 0) { \
            out->flags = 4; \
            out->pos.q = l->pos.q; \
            out->range = l->range; \
        } else { \
            out->flags = 8; \
        } \
        if (l->flags & 0x100) { \
            out->flags |= 0x100; \
        } \
        if (l->flags & 0x1C) { \
            quatToDir(&dir.q, &l->rot.q); \
        } \
        vecSub4(&p->q, &hit->pos.q, &l->pos.q); \
        toLight.i[3] = 0; \
        normalize(&p->q, &p->q); \
        if (l->flags & 4) { \
            out->dir.q = dir.q; \
        } else { \
            out->dir.q = toLight.q; \
        } \
        out->id = l->id; \
        v = &out->color.q; \
        iosIColToFvec(v, l->color); \
        scale3(v, v, l->power * (1.0f - hit->distance / l->range)); \
        out->impact = hit->impact; \
    }

/* Lights the object with the game lights in range: the side slot, or the work light with the least
 * impact. */
void ExecGameLight(LitObject *obj, int isSide, GameLightContext *work)
{
    LightHit *hit = &work->hit;
    Vec4 toObj;
    Vec4 dir;
    int i;

    hit->isSide = isSide;
    for (i = 0; i < work->count; i++) {
        GameLight *l = work->list[i];

        if (l->enabled == 0) {
            continue;
        }
        hit->distance = distSq(&l->pos.q, &obj->pos.q) - obj->radius;
        if (hit->distance < 0.0f) {
            hit->distance = 0.0f;
        }
        if (hit->distance < l->distanceLimit) {
            hit->pos.q = obj->pos.q;
            if (l->flags & 0x1C) {
                if (hit->distance >= l->nearLimit) {
                    quatToDir(&dir.q, &l->rot.q);
                    vecSub4(&toObj.q, &obj->pos.q, &l->pos.q);
                    toObj.f[3] = 0.0f;
                    normalize(&toObj.q, &toObj.q);
                    hit->cosine = dot3(&dir.q, &toObj.q);
                    if (hit->cosine >= l->cosOuter) {
                        WorkLight *out;

                        if (hit->cosine < l->cosInner) {
                            hit->fade =
                                1.0f - (hit->cosine - l->cosInner) / (l->cosOuter - l->cosInner);
                        } else {
                            hit->fade = 1.0f;
                        }
                        hit->distance = fsqrt(hit->distance);
                        hit->impact = calcImpact(l, hit->distance) * hit->fade;
                        if (hit->isSide != 0) {
                            out = &work->side;
                            if (!(out->flags & 4) || out->impact < hit->impact) {
                                func_0007B8D0(out, l, hit);
                            }
                        } else {
                            out = GetImpactWorstWorkLightClass(work);
                            if (out->impact < hit->impact) {
                                func_0007B8D0(out, l, hit);
                            }
                        }
                    }
                }
            } else {
                Vec4 toLight;
                Vec4 *p = &toLight;

                hit->distance = fsqrt(hit->distance);
                hit->impact = calcImpact(l, hit->distance);
                if (hit->isSide != 0) {
                    WorkLight *out = &work->side;

                    if (!(out->flags & 4) || out->impact < hit->impact) {
                        SET_POINT(out, l, hit)
                    }
                } else {
                    WorkLight *out = GetImpactWorstWorkLightClass(work);

                    if (out->impact < hit->impact) {
                        SET_POINT(out, l, hit)
                    }
                }
            }
        }
    }
}
