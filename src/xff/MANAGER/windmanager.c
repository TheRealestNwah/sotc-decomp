#include "port.h"
#include "common.h"
#include "manager/windmanager.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* Particle parameter blending, then the wind manager: up to 80 emitters
 * (sphere, box or judge volume), each blowing with one wind definition, and
 * GetWindVector, which adds up the wind at a point by priority. */

#define WIND_EMITTER_MAX 80
#define WIND_EFFECT_DATA_MAX 50
#define WIND_PRIORITY_OVERRIDE -100000

typedef struct {
    char pad0[0x180];
    float display;
    char pad184[0x38];
} ParticleParameter;

typedef struct {
    char pad0[0xD0];
    int count;
    ParticleParameter *parameters;
} ParticleResource;

/* One emitter that reaches the queried point. */
typedef struct {
    int emitter;
    float rate;
    float distSq;
    int pad;
    WindVec diff;
} WindHit;

typedef struct {
    char pad0[0x90];
    WindVec size;
    char padA0[0x134 - 0xA0];
    WindVec *pos;
    int pad138;
    WindVec *rot;
} Layout;

/* Reads through these unions are the fields the Original reloads after stores of other types. */
typedef union {
    WindEffectData s;
} WindEffectDataU;

typedef union {
    WindEmitter s;
} WindEmitterU;

typedef union {
    Layout s;
} LayoutU;

extern WindVec ZeroVector;
extern WindVec ZeroPoint;
extern WindVec ZUnitVector;
extern float UnitMatrix[16];
extern int *DldSysUndefSymbol;
extern char InitialScriptAnimeWindGeometryPointer[];
extern char InitialScriptAnimeWindParam[];
extern char *g_asWindEffectDataName[WIND_EFFECT_DATA_MAX];
extern char D_00137638[];
extern s128 B_00149AA0;                          /* GetWindVector's result */
extern WindEmitter *B_00149AB0[WIND_EMITTER_MAX];
extern WindEffectData *B_00149BF0[WIND_EFFECT_DATA_MAX];
extern WindHit B_00149CC0[];

extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern void iosFree(void *);
extern void iosCopyMatrix(void *, void *);
extern void iosInverseMatrix(void *, void *);
extern void *malloc_from_fast_get_partition(int, const char *, int);
extern void CopyScriptAnimationWindGeometryPointer(void *, void *);
extern void CopyScriptAnimationWindParam(void *, void *);
extern void GetScriptAnimationWindParam(void *, void *);
extern void *GetGeometryPointerObject(void *);
extern Layout *GetLayoutClass(void *);
extern int ScriptAnimationObjOfJudgeVolumeObject(void *, void *);
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(void *, void *, void *);
extern float GetRateInOutCubeVolumeWithInverseMatrix(float *, void *, void *, void *);

static ParticleParameter *func_000CA9E0(ParticleResource *unused0, ParticleResource *resource,
                                        ParticleParameter *unused2, int index);
static void func_000CAA40(float *left, float *right, float blend);
static void func_000CAA98(WindEmitterBox *e, int force, float dt);
static int func_000CACE8(void *point);
static void func_000CB9E0(WindEmitter *e);
static void func_000CBA30(WindEmitter *e);
static void func_000CBA80(WindEmitter *e);
static void func_000CBAD0(WindEmitter *e, float dt);
static void func_000CBAE8(WindEmitter *e, float dt);
static void func_000CBB00(WindEmitter *e, float dt);
static void func_000CBB18(s128 *out, WindEmitter *e, float *diff, float rate, float distSq);
static float func_000CBC28(float *distSq, float *diff, float *point, WindEmitterSphere *e);
static float func_000CBD28(float *distSq, float *diff, float *point, WindEmitterBox *e);
static float func_000CBDE0(float *distSq, void *diff, void *point, WindEmitterJudgeVolume *e);
static void func_000CBEC0(WindEmitterSphere *e, int force, float dt);
static void func_000CC018(WindEmitterJudgeVolume *e, int force, float dt);

/* The matrix of quaternion q0 and position pos0. */
static inline void quatPosMatrix(void *m0, void *q0, void *pos0)
{
    register void *m REGPIN("$2") = m0;
    register void *q REGPIN("$3") = q0;
    register void *pos REGPIN("$4") = pos0;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos));
#endif
}

/* The same, with the result in any register. */
static inline float lengthSqReg(void *v)
{
    float r;

#ifdef TARGET_PC
    {
        vu0_load(7, (char *)(v));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(r)); r = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(v));
#endif
    return r;
}

static inline ParticleParameter *getParameter(ParticleResource *resource, int index)
{
    if (resource->count - 1 < index)
        return resource->parameters + resource->count - 1;
    return resource->parameters + index;
}

static inline void getBlendWeights(float *left, float *right, float blend)
{
    if (blend < 0.0f) {
        *left = blend + 1.0f;
        *right = 0.0f;
    } else if (blend < 1.0f) {
        *left = 1.0f - blend;
        *right = blend;
    } else {
        *left = 0.0f;
        *right = blend;
    }
}

/* Data and entry count of the resource that a Dld reference points at. */
static inline int resourceCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static inline void *resourceData(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != DldSysUndefSymbol ? (void *)t[4] : 0;
}

static inline int findFreeEmitter(void)
{
    int i;

    for (i = 0; i < WIND_EMITTER_MAX; i++) {
        if (B_00149AB0[i] == 0)
            return i;
    }
    return -1;
}

static inline int isValidEmitterId(unsigned int i)
{
    return i < WIND_EMITTER_MAX;
}

static inline void doitEmitter(WindEmitter *e, float dt)
{
    if (e->shape == WIND_EMITTER_SPHERE)
        func_000CBAD0(e, dt);
    else if (e->shape == WIND_EMITTER_BOX)
        func_000CBAE8(e, dt);
    else
        func_000CBB00(e, dt);
}

static inline void destroyEmitter(WindEmitter **p)
{
    WindEmitter *e = *p;

    if (e == 0)
        return;
    if (e->shape == WIND_EMITTER_SPHERE)
        func_000CB9E0(e);
    else if (e->shape == WIND_EMITTER_BOX)
        func_000CBA30(e);
    else
        func_000CBA80(e);
    iosFree(*p);
    *p = 0;
}

static inline int priorityOf(int emitter)
{
    return B_00149AB0[emitter]->data->priority;
}

/* Ages the emitter and ends it once its life is over. */
static inline int updateTime(WindEmitter *e, float dt)
{
    int active = e->active;

    if (active == 1) {
        float life = e->data->life;

        if (0.0f < life) {
            float t = e->time + dt;

            e->time = t;
            if (life < t) {
                e->active = 0;
                active = 0;
            }
        }
    }
    return active;
}

typedef union {
    int i;
    float f;
} BlendValue;

#define R(o) (((BlendValue *)((char *)out + (o)))->f)
#define I(o) (((BlendValue *)((char *)out + (o)))->i)
#define P(p, o) (((BlendValue *)((char *)(p) + (o)))->f)
#define PI(p, o) (((BlendValue *)((char *)(p) + (o)))->i)
#define POS(oo, o) { \
    if (P(a, o) > 0.0f && P(b, o) > 0.0f) \
        R(oo) = l * P(a, o) + r * P(b, o); \
    else \
        R(oo) = P(a, o); \
}

/* Blends every particle parameter of entry index between two particle
 * resources; the three size-like values only blend when both are positive. */
void get_particle_parameter_blend_doit(void *out, ParticleResource *first,
    ParticleResource *second, int index, float blend)
{
    ParticleParameter *a = first->parameters + index;
    if (second != 0) {
        ParticleParameter *b = func_000CA9E0(first, second, a, index);
        float l, r;
        func_000CAA40(&l, &r, blend);
        R(0x0) = l * P(first, 0x78) + r * P(second, 0x78);
        R(0x4) = l * P(first, 0xAC) + r * P(second, 0xAC);
        I(0x8) = l * (float)PI(a, 0x4) + r * (float)PI(b, 0x4);
        R(0xC) = l * P(a, 0x18) + r * P(b, 0x18);
        R(0x10) = l * P(a, 0x1C) + r * P(b, 0x1C);
        R(0x14) = l * P(a, 0x20) + r * P(b, 0x20);
        R(0x18) = l * P(a, 0x24) + r * P(b, 0x24);
        R(0x1C) = l * P(a, 0x28) + r * P(b, 0x28);
        R(0x20) = l * P(a, 0x2C) + r * P(b, 0x2C);
        R(0x24) = l * P(a, 0x30) + r * P(b, 0x30);
        R(0x28) = l * P(a, 0x34) + r * P(b, 0x34);
        R(0x2C) = l * P(a, 0x38) + r * P(b, 0x38);
        R(0x30) = l * P(a, 0x3C) + r * P(b, 0x3C);
        R(0x34) = l * P(a, 0x40) + r * P(b, 0x40);
        R(0x38) = l * P(a, 0x44) + r * P(b, 0x44);
        R(0x3C) = l * P(a, 0x48) + r * P(b, 0x48);
        POS(0x40, 0x190);
        R(0x44) = l * P(a, 0x194) + r * P(b, 0x194);
        R(0x48) = l * P(a, 0x198) + r * P(b, 0x198);
        R(0x4C) = l * P(a, 0x4C) + r * P(b, 0x4C);
        R(0x50) = l * P(a, 0x50) + r * P(b, 0x50);
        R(0x54) = l * P(a, 0x54) + r * P(b, 0x54);
        R(0x58) = l * P(a, 0x58) + r * P(b, 0x58);
        R(0x5C) = l * P(a, 0x5C) + r * P(b, 0x5C);
        R(0x60) = l * P(a, 0x60) + r * P(b, 0x60);
        R(0x64) = l * P(a, 0x64) + r * P(b, 0x64);
        R(0x68) = l * P(a, 0x68) + r * P(b, 0x68);
        POS(0x6C, 0x19C);
        R(0x70) = l * P(a, 0x1A0) + r * P(b, 0x1A0);
        R(0x74) = l * P(a, 0x1A4) + r * P(b, 0x1A4);
        R(0x78) = l * P(a, 0x6C) + r * P(b, 0x6C);
        R(0x7C) = l * P(a, 0x70) + r * P(b, 0x70);
        R(0x80) = l * P(a, 0x74) + r * P(b, 0x74);
        R(0x84) = l * P(a, 0x78) + r * P(b, 0x78);
        R(0x88) = l * P(a, 0x7C) + r * P(b, 0x7C);
        R(0x8C) = l * P(a, 0x80) + r * P(b, 0x80);
        R(0x90) = l * P(a, 0x84) + r * P(b, 0x84);
        R(0x94) = l * P(a, 0x88) + r * P(b, 0x88);
        R(0x98) = l * P(a, 0x8C) + r * P(b, 0x8C);
        R(0x9C) = l * P(a, 0x90) + r * P(b, 0x90);
        R(0xA0) = l * P(a, 0x94) + r * P(b, 0x94);
        R(0xA4) = l * P(a, 0x98) + r * P(b, 0x98);
        R(0xA8) = l * P(a, 0x9C) + r * P(b, 0x9C);
        R(0xAC) = l * P(a, 0xA0) + r * P(b, 0xA0);
        R(0xB0) = l * P(a, 0xA4) + r * P(b, 0xA4);
        R(0xB4) = l * P(a, 0xA8) + r * P(b, 0xA8);
        R(0xB8) = l * P(a, 0xAC) + r * P(b, 0xAC);
        R(0xBC) = l * P(a, 0xB0) + r * P(b, 0xB0);
        R(0xC0) = l * P(a, 0xBC) + r * P(b, 0xBC);
        R(0xC4) = l * P(a, 0xC0) + r * P(b, 0xC0);
        R(0xC8) = l * P(a, 0xC4) + r * P(b, 0xC4);
        R(0xCC) = l * P(a, 0xCC) + r * P(b, 0xCC);
        R(0xD0) = l * P(a, 0xD0) + r * P(b, 0xD0);
        R(0xD4) = l * P(a, 0xD4) + r * P(b, 0xD4);
        R(0xD8) = l * P(a, 0xD8) + r * P(b, 0xD8);
        R(0xDC) = l * P(a, 0xDC) + r * P(b, 0xDC);
        R(0xE0) = l * P(a, 0xE0) + r * P(b, 0xE0);
        R(0xE4) = l * P(a, 0xE4) + r * P(b, 0xE4);
        R(0xE8) = l * P(a, 0xE8) + r * P(b, 0xE8);
        POS(0xEC, 0x1A8);
        R(0xF0) = l * P(a, 0x1AC) + r * P(b, 0x1AC);
        R(0xF4) = l * P(a, 0x1B0) + r * P(b, 0x1B0);
        R(0xF8) = l * P(a, 0xEC) + r * P(b, 0xEC);
        R(0xFC) = l * P(a, 0xF0) + r * P(b, 0xF0);
        R(0x100) = l * P(a, 0xF4) + r * P(b, 0xF4);
        R(0x104) = l * P(a, 0xF8) + r * P(b, 0xF8);
        R(0x108) = l * P(a, 0xFC) + r * P(b, 0xFC);
        R(0x10C) = l * P(a, 0x100) + r * P(b, 0x100);
        R(0x110) = l * P(a, 0x114) + r * P(b, 0x114);
        R(0x114) = l * P(a, 0x118) + r * P(b, 0x118);
        R(0x118) = l * P(a, 0x120) + r * P(b, 0x120);
        R(0x11C) = l * P(a, 0x128) + r * P(b, 0x128);
        R(0x120) = l * P(a, 0x12C) + r * P(b, 0x12C);
        R(0x124) = l * P(a, 0x130) + r * P(b, 0x130);
        R(0x128) = l * P(a, 0x134) + r * P(b, 0x134);
        R(0x12C) = l * P(a, 0x138) + r * P(b, 0x138);
        R(0x130) = l * P(a, 0x144) + r * P(b, 0x144);
        R(0x134) = l * P(a, 0x148) + r * P(b, 0x148);
        R(0x138) = l * P(a, 0x14C) + r * P(b, 0x14C);
        R(0x13C) = l * P(a, 0x150) + r * P(b, 0x150);
        R(0x140) = l * P(a, 0x154) + r * P(b, 0x154);
        R(0x144) = l * P(a, 0x158) + r * P(b, 0x158);
        R(0x148) = l * P(a, 0x168) + r * P(b, 0x168);
        R(0x14C) = l * P(a, 0x178) + r * P(b, 0x178);
        R(0x150) = l * P(a, 0x17C) + r * P(b, 0x17C);
        R(0x154) = l * P(a, 0x184) + r * P(b, 0x184);
        R(0x158) = l * P(a, 0x188) + r * P(b, 0x188);
        R(0x15C) = l * P(a, 0x1B8) + r * P(b, 0x1B8);
    } else {
        R(0x0) = P(first, 0x78);
        R(0x4) = P(first, 0xAC);
        I(0x8) = PI(a, 0x4);
        R(0xC) = P(a, 0x18);
        R(0x10) = P(a, 0x1C);
        R(0x14) = P(a, 0x20);
        R(0x18) = P(a, 0x24);
        R(0x1C) = P(a, 0x28);
        R(0x20) = P(a, 0x2C);
        R(0x24) = P(a, 0x30);
        R(0x28) = P(a, 0x34);
        R(0x2C) = P(a, 0x38);
        R(0x30) = P(a, 0x3C);
        R(0x34) = P(a, 0x40);
        R(0x38) = P(a, 0x44);
        R(0x3C) = P(a, 0x48);
        R(0x40) = P(a, 0x190);
        R(0x44) = P(a, 0x194);
        R(0x48) = P(a, 0x198);
        R(0x4C) = P(a, 0x4C);
        R(0x50) = P(a, 0x50);
        R(0x54) = P(a, 0x54);
        R(0x58) = P(a, 0x58);
        R(0x5C) = P(a, 0x5C);
        R(0x60) = P(a, 0x60);
        R(0x64) = P(a, 0x64);
        R(0x68) = P(a, 0x68);
        R(0x6C) = P(a, 0x19C);
        R(0x70) = P(a, 0x1A0);
        R(0x74) = P(a, 0x1A4);
        R(0x78) = P(a, 0x6C);
        R(0x7C) = P(a, 0x70);
        R(0x80) = P(a, 0x74);
        R(0x84) = P(a, 0x78);
        R(0x88) = P(a, 0x7C);
        R(0x8C) = P(a, 0x80);
        R(0x90) = P(a, 0x84);
        R(0x94) = P(a, 0x88);
        R(0x98) = P(a, 0x8C);
        R(0x9C) = P(a, 0x90);
        R(0xA0) = P(a, 0x94);
        R(0xA4) = P(a, 0x98);
        R(0xA8) = P(a, 0x9C);
        R(0xAC) = P(a, 0xA0);
        R(0xB0) = P(a, 0xA4);
        R(0xB4) = P(a, 0xA8);
        R(0xB8) = P(a, 0xAC);
        R(0xBC) = P(a, 0xB0);
        R(0xC0) = P(a, 0xBC);
        R(0xC4) = P(a, 0xC0);
        R(0xC8) = P(a, 0xC4);
        R(0xCC) = P(a, 0xCC);
        R(0xD0) = P(a, 0xD0);
        R(0xD4) = P(a, 0xD4);
        R(0xD8) = P(a, 0xD8);
        R(0xDC) = P(a, 0xDC);
        R(0xE0) = P(a, 0xE0);
        R(0xE4) = P(a, 0xE4);
        R(0xE8) = P(a, 0xE8);
        R(0xEC) = P(a, 0x1A8);
        R(0xF0) = P(a, 0x1AC);
        R(0xF4) = P(a, 0x1B0);
        R(0xF8) = P(a, 0xEC);
        R(0xFC) = P(a, 0xF0);
        R(0x100) = P(a, 0xF4);
        R(0x104) = P(a, 0xF8);
        R(0x108) = P(a, 0xFC);
        R(0x10C) = P(a, 0x100);
        R(0x110) = P(a, 0x114);
        R(0x114) = P(a, 0x118);
        R(0x118) = P(a, 0x120);
        R(0x11C) = P(a, 0x128);
        R(0x120) = P(a, 0x12C);
        R(0x124) = P(a, 0x130);
        R(0x128) = P(a, 0x134);
        R(0x12C) = P(a, 0x138);
        R(0x130) = P(a, 0x144);
        R(0x134) = P(a, 0x148);
        R(0x138) = P(a, 0x14C);
        R(0x13C) = P(a, 0x150);
        R(0x140) = P(a, 0x154);
        R(0x144) = P(a, 0x158);
        R(0x148) = P(a, 0x168);
        R(0x14C) = P(a, 0x178);
        R(0x150) = P(a, 0x17C);
        R(0x154) = P(a, 0x184);
        R(0x158) = P(a, 0x188);
        R(0x15C) = P(a, 0x1B8);
    }
}

#undef R
#undef I
#undef P
#undef PI
#undef POS

void get_particle_parameter_blend_disp(float *out, ParticleResource *first,
                                       ParticleResource *second, int index, float blend)
{
    ParticleParameter *left = first->parameters + index;

    if (second != 0) {
        ParticleParameter *right = getParameter(second, index);
        float leftWeight, rightWeight;

        getBlendWeights(&leftWeight, &rightWeight, blend);
        *out = leftWeight * left->display + rightWeight * right->display;
    } else {
        *out = left->display;
    }
}

static ParticleParameter *func_000CA9E0(ParticleResource *unused0, ParticleResource *resource,
                                        ParticleParameter *unused2, int index)
{
    return getParameter(resource, index);
}

static void func_000CAA40(float *left, float *right, float blend)
{
    getBlendWeights(left, right, blend);
}

/* Updates a box emitter: its life, parameters, direction and power, and when attached
 * to geometry its inverse matrix and scaled sizes. The register pins and empty
 * asms keep the Original's registers. */
static void func_000CAA98(WindEmitterBox *e, int force, float dt)
{
    register WindEffectData *data REGPIN("$3");
    Layout *layout;
    int active;
    register int one REGPIN("$5");
    WindParam *p;

    if (e->base.active == 1 && 0.0f < e->base.data->life) {
        float life = e->base.data->life;

        if (life < (e->base.time += dt))
            e->base.active = 0;
    }
    active = e->base.active;
    if (active != 1)
        return;
    p = &e->base.param;
    if (e->base.hasGeometry == 1) {
        register void *g REGPIN("$5") = e->base.geometry;

        ASM_BARRIER_VOLATILE("" : : "r"(g));
        GetScriptAnimationWindParam(p, g);
        data = e->base.data;
    } else {
        ASM_BARRIER_VOLATILE("");
        data = e->base.data;
    }
    if (data->followPos == active || force == active)
        e->base.pos.q = p->pos.q;
    vu0_axisZ(&e->base.dir, &p->rot);
    {
        register float power REGPIN("$f0") = data->power;

        e->base.power = p->power * power;
    }
    data = e->base.data;
    ASM_BARRIER("");
    one = 1;
    if (data->type == WIND_AMBIENT)
        vu0_scale3(&e->base.wind, &e->base.dir, e->base.power);
    ASM_BARRIER_VOLATILE("");
    if (e->base.hasGeometry == one) {
        layout = GetLayoutClass(GetGeometryPointerObject(e->base.geometry2));
        quatPosMatrix(e->inverse, &e->base.param.rot, &e->base.pos);
        iosInverseMatrix(e->inverse, e->inverse);
        {
            register void *nearSize REGPIN("$4") = &e->nearSize;

#ifdef TARGET_PC
            {
                vu0_load(5, (char *)(&layout->size));
                { __typeof__((e->base.param.radius) + 0) t_ = (e->base.param.radius); VF(6) = vu0_bits(&t_, sizeof(t_)); }
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                vu0_store((char *)(nearSize), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "qmtc2.ni %2, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(nearSize), "r"(&layout->size), "r"(e->base.param.radius) : "memory");
#endif
        }
        {
            register void *farSize REGPIN("$3") = &e->farSize;
            register float range REGPIN("$f0") = e->base.param.range;
            register void *nearSize REGPIN("$4") = &e->nearSize;

#ifdef TARGET_PC
            {
                vu0_load(5, (char *)(nearSize));
                { __typeof__((range) + 0) t_ = (range); VF(6) = vu0_bits(&t_, sizeof(t_)); }
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                vu0_store((char *)(farSize), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "qmtc2.ni %2, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(farSize), "r"(nearSize), "r"(range) : "memory");
#endif
            {
                float l = lengthSqReg(farSize);

                ASM_BARRIER("" : : "f"(range));
                e->rangeSq = l;
            }
        }
    }
}

/* Collects the emitters that reach point, highest priority first, and returns their count. */
static int func_000CACE8(void *point)
{
    int count = 0;
    int i;

    for (i = 0; i < WIND_EMITTER_MAX; i++) {
        WindEmitter *e = B_00149AB0[i];
        struct {
            s128 diff;
            float distSq;
        } hit;
        float rate;

        if (e == 0)
            continue;
        if (e->active != 1)
            continue;
        {
            int shape = e->shape;
            float *distSq = &hit.distSq;
            void *diff = &hit.diff;

            if (shape == WIND_EMITTER_SPHERE)
                rate = func_000CBC28(distSq, diff, point, (WindEmitterSphere *)e);
            else if (shape == WIND_EMITTER_BOX)
                rate = func_000CBD28(distSq, diff, point, (WindEmitterBox *)e);
            else
                rate = func_000CBDE0(distSq, diff, point, (WindEmitterJudgeVolume *)e);
        }
        if (0.0f < rate) {
            int priority = e->data->priority;
            int pos;
            int j;

            if (priority == WIND_PRIORITY_OVERRIDE) {
                B_00149CC0[0].emitter = i;
                B_00149CC0[0].rate = rate;
                B_00149CC0[0].distSq = hit.distSq;
                count = 1;
                B_00149CC0[0].diff.q = hit.diff;
                break;
            }
            pos = -1;
            for (j = 0; j < count; j++) {
                if (priorityOf(B_00149CC0[j].emitter) < priority) {
                    pos = j;
                    break;
                }
            }
            if (pos != -1) {
                for (j = count - 1; j >= pos; j--)
                    (&B_00149CC0[1])[j] = B_00149CC0[j];
                count++;
            } else {
                pos = count;
                count++;
            }
            {
                WindHit *h = &B_00149CC0[pos];

                h->rate = rate;
                h->diff.q = hit.diff;
                h->distSq = hit.distSq;
                h->emitter = i;
            }
        }
    }
    return count;
}

WindEmitterSphere *dynamic_cast_to_wind_emitter_sphere(WindEmitter *e)
{
    if (e == 0 || e->shape != WIND_EMITTER_SPHERE)
        return 0;
    return (WindEmitterSphere *)e;
}

WindEmitterBox *dynamic_cast_to_wind_emitter_box(WindEmitter *e)
{
    if (e != 0 && e->shape == WIND_EMITTER_BOX)
        return (WindEmitterBox *)e;
    return 0;
}

WindEmitterJudgeVolume *dynamic_cast_to_wind_emitter_judge_volume(WindEmitter *e)
{
    if (e != 0 && e->shape == WIND_EMITTER_JUDGE_VOLUME)
        return (WindEmitterJudgeVolume *)e;
    return 0;
}

void init_wind_manager(void)
{
    int i;
    char **names;

    memset(B_00149AB0, 0, sizeof(B_00149AB0));
    memset(B_00149BF0, 0, sizeof(B_00149BF0));
    names = g_asWindEffectDataName;
    for (i = WIND_EFFECT_DATA_MAX - 1; i >= 0; i--)
        names[i] = D_00137638;
}

void doit_wind_manager(float dt)
{
    int i;

    for (i = 0; i < WIND_EMITTER_MAX; i++) {
        if (B_00149AB0[i] == 0)
            continue;
        doitEmitter(B_00149AB0[i], dt);
        if (B_00149AB0[i]->active == 0)
            destroyEmitter(&B_00149AB0[i]);
    }
}

WindEffectData *get_wind_effect_data(unsigned int *resource, const char *name)
{
    if (resource != 0) {
        int count = resourceCount(resource);
        WindEffectData *data = resourceData(resource);
        int i;

        for (i = 0; i < count; i++) {
            if (strcmp(data[i].name, name) == 0)
                return &data[i];
        }
    }
    return 0;
}

int is_eternal_wind(WindEffectData *data)
{
    return data->life < 0.0f;
}

int boot_wind_emitter(WindEffectData *data, void *geometry, void (*callback)(void *), void *arg)
{
    WindEmitterSphere *e;
    /* func_000CBEC0's dt: the Original passes none, so time is what is left in $f12. */
    register float t REGPIN("$f12");
    int slot;

    if (data != 0) {
        slot = findFreeEmitter();
        if (slot >= 0) {
            e = malloc_from_fast_get_partition(sizeof(WindEmitterSphere), "\xB5\xE5\xC9\xF7", 1);
            e->base.shape = WIND_EMITTER_SPHERE;
            e->base.data = data;
            if (geometry != 0) {
                e->base.hasGeometry = 1;
                CopyScriptAnimationWindGeometryPointer(e->base.geometry, geometry);
            } else {
                e->base.hasGeometry = 0;
                CopyScriptAnimationWindGeometryPointer(e->base.geometry,
                                                       InitialScriptAnimeWindGeometryPointer);
            }
            CopyScriptAnimationWindParam(&e->base.param, InitialScriptAnimeWindParam);
            e->base.active = 1;
            e->base.time = 0.0f;
            e->base.pos.q = ZeroPoint.q;
            e->base.dir.q = ZUnitVector.q;
            t = e->base.time;
            e->base.power = t;
            e->base.wind.q = ZUnitVector.q;
            e->base.hasCallback = 1;
            e->base.callback = callback;
            e->base.callbackArg = arg;
            e->rangeSq = t;
            e->radiusSq = t;
            func_000CBEC0(e, 1, t);
            B_00149AB0[slot] = &e->base;
            return slot;
        }
    }
    return -1;
}

int boot_wind_emitter_by_box(WindEffectData *data, void *geometry, void (*callback)(void *),
                             void *arg)
{
    WindEmitterBox *e;
    int slot;

    if (data != 0) {
        slot = findFreeEmitter();
        if (slot >= 0) {
            e = malloc_from_fast_get_partition(sizeof(WindEmitterBox), "\xC8\xA2\xC9\xF7", 1);
            e->base.shape = WIND_EMITTER_BOX;
            e->base.data = data;
            if (geometry != 0) {
                e->base.hasGeometry = 1;
                CopyScriptAnimationWindGeometryPointer(e->base.geometry, geometry);
            } else {
                e->base.hasGeometry = 0;
                CopyScriptAnimationWindGeometryPointer(e->base.geometry,
                                                       InitialScriptAnimeWindGeometryPointer);
            }
            CopyScriptAnimationWindParam(&e->base.param, InitialScriptAnimeWindParam);
            e->base.active = 1;
            e->base.time = 0.0f;
            e->base.pos.q = ZeroPoint.q;
            e->base.dir.q = ZUnitVector.q;
            e->base.power = 0.0f;
            e->base.wind.q = ZUnitVector.q;
            e->base.hasCallback = 1;
            e->base.callback = callback;
            e->base.callbackArg = arg;
            iosCopyMatrix(e->inverse, UnitMatrix);
            e->nearSize.q = ZeroVector.q;
            e->farSize.q = ZeroVector.q;
            e->rangeSq = 0.0f;
            func_000CAA98(e, 1, e->rangeSq);
            B_00149AB0[slot] = &e->base;
            return slot;
        }
    }
    return -1;
}

int boot_wind_emitter_by_judge_volume(WindEffectData *data, void *volume,
                                      void (*callback)(void *), void *arg)
{
    WindEmitterJudgeVolume *e;
    int slot;

    if (data != 0) {
        slot = findFreeEmitter();
        if (slot >= 0) {
            e = malloc_from_fast_get_partition(sizeof(WindEmitterJudgeVolume),
                                               "\xA5\xDC\xA5\xEA\xA5\xE5\xA1\xBC\xA5\xE0\xC9\xF7", 1);
            e->base.shape = WIND_EMITTER_JUDGE_VOLUME;
            e->base.data = data;
            e->base.hasGeometry = 0;
            CopyScriptAnimationWindGeometryPointer(e->base.geometry,
                                                   InitialScriptAnimeWindGeometryPointer);
            CopyScriptAnimationWindParam(&e->base.param, InitialScriptAnimeWindParam);
            e->base.active = 1;
            e->base.time = 0.0f;
            e->base.pos.q = ZeroPoint.q;
            e->base.dir.q = ZUnitVector.q;
            {
                /* Passed on as func_000CC018's dt. */
                register float t REGPIN("$f12");

                t = e->base.time;
                e->base.power = t;
                e->base.wind.q = ZUnitVector.q;
                e->base.hasCallback = 1;
                e->base.callback = callback;
                e->base.callbackArg = arg;
                e->volume = volume;
                func_000CC018(e, 1, t);
            }
            B_00149AB0[slot] = &e->base;
            return slot;
        }
    }
    return -1;
}

int stop_wind_emitter_geometry_pointer_reference(unsigned int i)
{
    WindEmitter *e = isValidEmitterId(i) == 1 ? B_00149AB0[i] : 0;

    if (e != 0) {
        e->hasGeometry = 0;
        if (e->shape == WIND_EMITTER_JUDGE_VOLUME)
            ((WindEmitterJudgeVolume *)e)->volume = 0;
        return 1;
    }
    return 0;
}

int stop_wind_emitter_callback(unsigned int i)
{
    WindEmitter *e = isValidEmitterId(i) == 1 ? B_00149AB0[i] : 0;

    if (e != 0) {
        e->hasCallback = 0;
        return 1;
    }
    return 0;
}

int end_wind_emitter(unsigned int i)
{
    WindEmitter *e = isValidEmitterId(i) == 1 ? B_00149AB0[i] : 0;

    if (e != 0) {
        e->active = 0;
        return 1;
    }
    return 0;
}

/* The wind at pos: each priority level fills the share that the levels above it left over. */
float *GetWindVector(float *length, void *pos)
{
    s128 wind;
    int n = func_000CACE8(pos);
    int i;
    int prev = -1;
    int priority;
    float rest = 1.0f;
    float rate = 0.0f;
    WindHit *hit;
    WindEmitter *e;

    B_00149AA0 = ZeroVector.q;
    for (i = 0; i < n; i++) {
        hit = &B_00149CC0[i];
        e = B_00149AB0[hit->emitter];
        priority = e->data->priority;
        if (priority != prev) {
            rest -= rate;
            if (rest < 0.001f)
                break;
            rate = hit->rate;
        } else if (hit->rate < rate) {
            rate = hit->rate;
        }
        func_000CBB18(&wind, e, hit->diff.f, hit->rate, hit->distSq);
        vu0_scale3(&wind, &wind, rest);
        vu0_add3(&B_00149AA0, &B_00149AA0, &wind);
        prev = priority;
    }
    if (length != 0)
        *length = vu0_length3(&B_00149AA0);
    return (float *)&B_00149AA0;
}

void constructor_wind_effect_data(WindEffectData *data)
{
    data->priority = 0;
    data->type = WIND_AMBIENT;
    data->followPos = 0;
    data->life = 0.0f;
    data->power = 0.0f;
    data->name = D_00137638;
}

int is_ambient_directional_wind_emitter(WindEmitter *e)
{
    return e->data->type == WIND_AMBIENT;
}

WindEmitter *get_wind_emitter_direct(int i)
{
    return B_00149AB0[i];
}

WindEffectData *get_wind_effect_data_direct(int i)
{
    return B_00149BF0[i];
}

/* The destructors of the three emitter shapes: they run the end callback. */
static void func_000CB9E0(WindEmitter *e)
{
    if (e->hasCallback == 1) {
        if (e->callback != 0)
            e->callback(e->callbackArg);
    }
    e->callback = 0;
    e->callbackArg = 0;
}

static void func_000CBA30(WindEmitter *e)
{
    if (e->hasCallback == 1) {
        if (e->callback != 0)
            e->callback(e->callbackArg);
    }
    e->callback = 0;
    e->callbackArg = 0;
}

static void func_000CBA80(WindEmitter *e)
{
    if (e->hasCallback == 1) {
        if (e->callback != 0)
            e->callback(e->callbackArg);
    }
    e->callback = 0;
    e->callbackArg = 0;
}

static void func_000CBAD0(WindEmitter *e, float dt)
{
    func_000CBEC0((WindEmitterSphere *)e, 0, dt);
}

static void func_000CBAE8(WindEmitter *e, float dt)
{
    func_000CAA98((WindEmitterBox *)e, 0, dt);
}

static void func_000CBB00(WindEmitter *e, float dt)
{
    func_000CC018((WindEmitterJudgeVolume *)e, 0, dt);
}

/* The wind that emitter e blows at a point diff away from it. */
static void func_000CBB18(s128 *out, WindEmitter *e, float *diff, float rate, float distSq)
{
    int type = e->data->type;
    /* The Original keeps the 1 for the type test in a3, loaded early. */
    register int directional REGPIN("$7") = WIND_DIRECTIONAL;

    if (type == WIND_AMBIENT) {
        *out = e->wind.q;
    } else if (type == WIND_NONE) {
        *out = ZeroVector.q;
    } else {
        rate *= e->power;
        if (type == directional) {
            vu0_scale3(out, &e->dir, rate);
        } else if (type == WIND_RADIAL) {
            vu0_scale3(out, diff, rate / vu0_sqrt(distSq));
        } else {
            struct {
                float x, y, z, w;
            } __attribute__((aligned(8))) flat = {diff[0], 0.0f, diff[2], 0.0f};
            float l = vu0_length3(&flat);

            vu0_scale3(out, &flat, rate / l);
        }
    }
}

/* How strongly (0 to 1) a sphere emitter reaches point. */
static float func_000CBC28(float *distSq, float *diff, float *point, WindEmitterSphere *e)
{
    float r = 1.0f;

    if (e->base.data->type != WIND_AMBIENT) {
        vu0_sub3(diff, point, &e->base.pos);
        *distSq = vu0_lengthSq3(diff);
        r = -1.0f;
    }
    if (r < 0.0f) {
        float lo = e->radiusSq;
        float hi = e->rangeSq;
        float d = *distSq;

        if (lo <= hi) {
            if (hi <= d)
                r = 0.0f;
            else if (d <= lo)
                r = 1.0f;
            else
                r = (hi - d) / (hi - lo);
        } else {
            if (lo <= d)
                r = 0.0f;
            else if (d <= hi)
                r = 0.0f;
            else
                r = 1.0f - (lo - d) / (lo - hi);
        }
    }
    return r;
}

/* The same for a box emitter. */
static float func_000CBD28(float *distSq, float *diff, float *point, WindEmitterBox *e)
{
    float r = 1.0f;

    if (e->base.data->type != WIND_AMBIENT) {
        float d;

#ifdef TARGET_PC
        {
            int g2[4] = {0};
            vu0_load(5, (char *)(point));
            vu0_load(6, (char *)(&e->base.pos));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(diff), 5);
            vu0_load(7, (char *)(diff));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
            __builtin_memcpy(g2, &VF(7), 16);
            { int t_ = (int)(g2[0]);
            { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
            }
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%3)\n"
                             "lqc2 vf7, 0x0(%3)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(point), "r"(&e->base.pos), "r"(diff) : "$2", "memory");
#endif
        *distSq = d;
        do {
        } while (0);
        r = -1.0f;
    }
    if (r < 0.0f) {
        r = 0.0f;
        if (!(e->rangeSq <= *distSq)) {
            r = GetRateInOutCubeVolumeWithInverseMatrix(e->inverse, point, &e->nearSize, &e->farSize);
            if (r < 0.0f)
                r = 0.0f;
        }
    }
    return r;
}

/* The same for a judge volume emitter: 1 inside the volume, 0 outside. The pins and
 * empty asms keep the Original's saved registers. */
static float func_000CBDE0(float *distSq, void *diff_, void *point_, WindEmitterJudgeVolume *e)
{
    register void *point REGPIN("$18") = point_;
    register void *diff REGPIN("$16") = diff_;
    int type;
    int one;
    float d;

    if (e->volume == 0)
        goto outside;
    ASM_BARRIER_VOLATILE("");
    if (e->base.data->type == WIND_AMBIENT)
        return 1.0f;
    one = 1;
    ASM_BARRIER_VOLATILE("");
    ASM_BARRIER_VOLATILE("" : "+r"(one));
    if (ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(0, e->volume, point) != one)
        goto outside;
    type = e->base.data->type;
    if (type != WIND_NONE && type != one) {
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(point));
            vu0_load(6, (char *)(&e->base.pos));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(diff), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(diff), "r"(point), "r"(&e->base.pos) : "memory");
#endif
#ifdef TARGET_PC
        {
            int g2[4] = {0};
            vu0_load(7, (char *)(diff));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
            __builtin_memcpy(g2, &VF(7), 16);
            { int t_ = (int)(g2[0]);
            { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
            }
        }
#else
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(diff) : "$2");
#endif
        *distSq = d;
    }
    return 1.0f;
outside:
    return 0.0f;
}

/* Updates a sphere emitter. */
static void func_000CBEC0(WindEmitterSphere *e, int force, float dt)
{
    WindParam *p;
    int active = updateTime(&e->base, dt);
    WindEffectData *data;

    if (active != 1)
        return;
    p = &e->base.param;
    if (e->base.hasGeometry == active)
        GetScriptAnimationWindParam(p, e->base.geometry);
    data = e->base.data;
    if (data->followPos == active || force == active)
        e->base.pos.q = p->pos.q;
    vu0_axisZ(&e->base.dir, &p->rot);
    e->base.power = p->power * data->power;
    if (((WindEffectDataU *)e->base.data)->s.type == WIND_AMBIENT)
        vu0_scale3(&e->base.wind, &e->base.dir, e->base.power);
    e->radiusSq = p->radius * p->radius;
    e->rangeSq = p->range * p->range;
}

/* Updates a judge volume emitter from its volume object. */
static void func_000CC018(WindEmitterJudgeVolume *e, int force, float dt)
{
    WindEffectData *data;
    WindParam *p;
    Layout *layout;
    char info[0x60];

    updateTime(&e->base, dt);
    if (((WindEmitterU *)e)->s.active == 1 && e->volume != 0) {
        p = &e->base.param;
        layout = GetLayoutClass(e->volume);
        if (ScriptAnimationObjOfJudgeVolumeObject(info, e->volume) == 1)
            p->power = *(float *)(info + 0x5C);
        p->radius = p->range = 0.0f;
        p->pos.q = ((LayoutU *)layout)->s.pos->q;
        p->rot.q = layout->rot->q;
        p->size.q = layout->size.q;
        data = e->base.data;
        if (data->followPos == 1 || force == 1)
            e->base.pos.q = p->pos.q;
        vu0_axisZ(&e->base.dir, &p->rot);
        e->base.power = p->power * data->power;
        if (((WindEffectDataU *)e->base.data)->s.type == WIND_AMBIENT)
            vu0_scale3(&e->base.wind, &e->base.dir, e->base.power);
    }
}

void add_wind_segment(void)
{
}

/* Ends every emitter that uses one of the set's definitions. */
void free_wind_segment(WindSegmentSet *set)
{
    int i;
    int j;
    int count;
    WindEffectData *segments;

    if (set == 0)
        return;
    count = set->count;
    segments = set->segments;
    for (i = 0; i < count; i++) {
        for (j = 0; j < WIND_EMITTER_MAX; j++) {
            WindEmitter *e = B_00149AB0[j];

            if (e != 0 && e->data == &segments[i]) {
                if (e->shape == WIND_EMITTER_SPHERE)
                    func_000CB9E0(e);
                else if (e->shape == WIND_EMITTER_BOX)
                    func_000CBA30(e);
                else
                    func_000CBA80(e);
                iosFree(B_00149AB0[j]);
                B_00149AB0[j] = 0;
            }
        }
    }
}
