/* The discharge special effect: a ring of electric arcs around a point. */
#include "common.h"
#include "vu0.h"

typedef union {
    u128 q;
    float f[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) F4;

typedef struct {
    Vec4 a;
    Vec4 b;
    Vec4 dir;
    float mtx[16];
} DischargeArc;

typedef struct {
    float scale;
    float ratio;
    int n;
    DischargeArc *arcs;
    int lws;
    int unk14[3];
    DischargeArc arc[1];
} DischargeWork;

typedef struct {
    Vec4 color;
    float unk10;
    float maxSize;
    float minSize;
    float height;
    float len;
    float tipScale;
} DischargeData;

typedef struct {
    Vec4 pos;
    Vec4 color;
    Vec4 uv;
} PtclVtx;

typedef struct {
    char unk0[0x190];
    float delta;
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;
extern int DldSysUndefSymbol;
extern int ScriptAnimationObjDef_EEL_THUNDER_CIRCLE;
extern char ZeroPoint[];
extern char IdentityQuaternion[];

extern DischargeWork *getSpecialEffectObjWork(void *);
extern char *getEditWorkInitData(int);
extern void isysRequestDeleteObj(void *);
extern float iosGetSinf(float);
extern float iosGetCosf(float);
extern void iosGetSinCosf(void *, float);
extern float iosGetRandom(void);
extern void iosUnitMatrix(float *);
extern void iosRotMatrixY(float *, float);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void SCRSetLWSGeometry(int, int, void *, void *);
extern int GetLayoutClass(int);
extern void SetLayoutClassScaleElem(int, void *, int);
extern char *GetScriptAnimationClass(int);
extern char *iosgluGetCameraContext(void);
extern int clipByMinMaxCube(Vec4 *, Vec4 *, char *);
extern int *getFogUnderWater(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void texTransRequest(int, int, int);
extern void transMicroCode(int);
extern void ptclmanBegin(void);
extern void ptclmanEnd(void);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildEnvPacket(void *, int, void *, int, int, float);
extern void ptclmanBuildVtxPacket(void *, int);
extern PtclVtx *ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);

void dischargeInit(char *obj)
{
    DischargeWork *w = getSpecialEffectObjWork(obj);
    char *d = getEditWorkInitData(*(int *)(*(char **)(obj + 0x1C) + 8));
    DischargeArc *e;
    int i;

    w->arcs = w->arc;
    w->n = ((union { float f; int i; } *)(d + 0x10))->f;
    for (i = 0, e = w->arcs; i < w->n; i++, e++) {
        float ang = (float)i / (float)w->n * 6.28318524f;

        e->dir.f[0] = -iosGetSinf(ang);
        e->dir.f[1] = 0.0f;
        e->dir.f[2] = iosGetCosf(ang);
        e->dir.f[3] = 1.0f;
        e->a.f[0] = 1.0f;
        e->a.f[1] = 0.0f;
        e->a.f[2] = 0.0f;
        e->a.f[3] = 0.0f;
        e->b.f[0] = 1.0f;
        e->b.f[1] = 0.0f;
        e->b.f[2] = 0.0f;
        e->b.f[3] = 0.0f;
        iosUnitMatrix(e->mtx);
        iosRotMatrixY(e->mtx, -ang);
    }
    w->lws = _SCRSetupLWS(ScriptAnimationObjDef_EEL_THUNDER_CIRCLE, 0, ZeroPoint, IdentityQuaternion, 0);
    _SCRStartLWS(w->lws, -1, 1, 0);
}

static inline char *dldResolve(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
}

/* out = in * s + add */
static inline void scaleAdd(Vec4 *out, Vec4 *in, float s, Vec4 *add)
{
    vu0_scale3(out, in, s);
    vu0_add3(out, out, add);
}

void dischargeMain(char *obj)
{
    Vec4 color;
    Vec4 pos;
    F4 scl;
    Vec4 max;
    Vec4 min;
    Vec4 *at = (Vec4 *)(obj + 0x20);
    DischargeWork *w = getSpecialEffectObjWork(obj);
    DischargeData *d = (DischargeData *)getEditWorkInitData(*(int *)(*(char **)(obj + 0x1C) + 8));
    DischargeArc *arc = w->arcs;
    int n;
    int i;

    n = w->n;
    SCRSetLWSGeometry(w->lws, 0, at, IdentityQuaternion);
    max.f[0] = w->ratio * w->scale;
    max.f[1] = 1.0f;
    {
        register float s __asm__("$f0") = w->scale; /* the pin keeps the second scale load in $f0 */

        max.f[2] = w->ratio * s;
    }
    max.f[3] = 1.0f;
    scl = *(F4 *)&max;
    __asm__ __volatile__("" : : : "memory"); /* keeps the scale copy ahead of the call's argument setup */
    SetLayoutClassScaleElem(GetLayoutClass(w->lws), &scl, 0);
    if (w->ratio == 0.0f) {
        if (*(signed char *)(GetScriptAnimationClass(w->lws) + 0x364) != 1)
            _SCRStartLWS(w->lws, -1, 1, 0);
        return;
    }
    if (*(signed char *)(GetScriptAnimationClass(w->lws) + 0x364) != 5)
        _SCRStartLWS(w->lws, -1, 5, 0);
    pos.q = at->q;
    pos.f[1] += w->ratio * d->height;
    {
        max.q = pos.q;
        min.q = pos.q;
        min.f[0] -= w->scale;
        min.f[2] -= w->scale;
        max.f[0] += w->scale;
        max.f[2] += w->scale;
        if (clipByMinMaxCube(&min, &max, iosgluGetCameraContext() + 0x5A0) != 0)
            return;
    }
    color.q = d->color.q;
    if (*getFogUnderWater() != 0)
        iosDlPushLayer(0xB);
    else
        iosDlPushLayer(0x16);
    texTransRequest(*(int *)(dldResolve((unsigned int *)(*(char **)(obj + 0x1C) + 0x18)) + 0xC), 0, 0);
    transMicroCode(7);
    {
    F4 env = { 1.0f, 1.0f, 0.0f, 0.0f };
    ptclmanBegin();
    ptclmanBuildMatPacket(1, env.x, env.y);
    ptclmanEnd();
    if (n > 0) {
        i = n;
        do {
            PtclVtx *v = ptclDisplayListGet(2);
            PtclVtx *p = v;

            if (gcGlobalVar.delta != 0.0f) {
                iosGetSinCosf(&arc->a, iosGetRandom() * 6.28318548f);
                iosGetSinCosf(&arc->b, iosGetRandom() * 6.28318548f);
            }
            if (v != 0) {
                scaleAdd(&p->pos, &arc->dir, w->ratio * w->scale, &pos);
                p->pos.f[3] = (d->maxSize - d->minSize) * w->ratio + d->minSize;
                p->color.q = color.q;
                p->uv.q = arc->a.q;
                p++;
                scaleAdd(&p->pos, &arc->dir, w->ratio * w->scale * d->len, &pos);
                p->pos.f[3] = (d->maxSize - d->minSize) * w->ratio + d->minSize;
                p->pos.f[3] *= d->tipScale;
                p->color.q = color.q;
                p->uv.q = arc->b.q;
                ptclDisplayListPut(2);
                ptclmanBegin();
                ptclmanBuildEnvPacket(&env, 2, arc->mtx, 0, 0, 1.0f);
                ptclmanBuildVtxPacket(v, 2);
                ptclmanEnd();
            }
            arc++;
        } while (--i != 0);
    }
    }
    iosDlPopLayer();
}

void setDischargeParam(void *effect, Vec4 *pos, float scale, float ratio)
{
    DischargeWork *w = getSpecialEffectObjWork(effect);

    w->scale = scale;
    w->ratio = ratio;
    ((Vec4 *)((char *)effect + 0x20))->q = pos->q;
}

int getDischargeSize(char *o)
{
    char *d = getEditWorkInitData(*(int *)(o + 8));
    float min = 32.0f;

    return *(float *)(d + 0x10) * 112.0f + min;
}

void dischargeTerm(void *obj)
{
    DischargeWork *w = getSpecialEffectObjWork(obj);

    isysRequestDeleteObj((void *)w->lws);
}
