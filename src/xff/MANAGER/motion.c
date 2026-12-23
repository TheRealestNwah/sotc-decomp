/* Motion resources and motion playback: DLD motion references, the key track samplers of
 * animation resources and object animations, node poses and the debug motion overlay. */

#include "port.h"
#include "manager/motion.h"
#include "vu0.h"
#include "kernel/sincos_pair.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct {
    float x, y, z;
} Vec3;

/* One packed vector key. */
typedef union {
    unsigned int w;
    unsigned short h;
    float f;
} PackedWord;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Float4;

typedef struct {
    short x, y, z;
} Short3;

/* A fixed axis and the angle of each frame about it. */
typedef struct {
    float axis[3];
    float *angles;
} AxisAngleTrack;

/* Packed quaternion keys: three 9-bit components, the index of the rebuilt one's scale and its sign. */
typedef struct { int w:9; int z:9; int y:9; int i:4; unsigned s:1; } P3;
typedef struct { int w:9; int z:9; int i:4; unsigned s:1; int x:9; } P4;
typedef struct { int w:9; int i:4; unsigned s:1; int y:9; int x:9; } P5;
typedef struct { int i:4; unsigned s:1; int z:9; int y:9; int x:9; } P6;
typedef struct { unsigned s:1; int z:10; int y:10; int x:11; } P14;

/* Boolean key ranges, by key width. */
typedef struct { unsigned char start, len; } Key8;
typedef struct { unsigned short start, len; } Key16;
typedef struct { unsigned int start, len; } Key32;

/* A float array the compiler may not assume unchanged by float stores. */
typedef union {
    float f[4];
    int i[4];
} AliasVec;

extern DldModule *DldSysUndefSymbol;
extern DldType _AnimObjDef;
extern DldType _BlendMotionDef;
extern Vec4 ZeroPoint;
extern Vec4 IdentityQuaternion;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 All1Vector;
extern Vec4 D_001365B0;
extern MotionBoolInfo D_001365C0;
extern void *B_00148A10[];

extern void iosJumpRecoverPoint(void *, ...);
extern void iosGetSinCosf(float *out, float angle);
extern void iosPushCurrentMatrix(void);
extern void iosPopCurrentMatrix(void);
extern void iosUnitCurrentMatrix(void);
extern void iosSetCurrentMatrix(void *);
extern void iosGetCurrentMatrix(float *);
extern void iosTransCurrentMatrix(float *);
extern void iosMulCurrentMatrixR(float *);
extern void iosApplyCurrentMatrix(void *, void *);
extern void iosScaleMatrixV(void *, void *, void *);
extern void iosUnitMatrix(Matrix *);
extern void iosCopyMatrix(Matrix *, Matrix *);
extern void PushQuaternion(void);
extern void PopQuaternion(void);
extern float *GetCurrentQuaternion(void);
extern void SetCurrentQuaternion(float *);
extern void MultiCurrentQuaternion(float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, short, Vec4 *);
extern void ExchangeLWQuaternion(void *, void *);
extern ActorPose *GetCharacterClass(int);
extern ActorPose *GetLayoutClass(int);
extern void GetCharacterClassOptionNodeGeo(Vec4 *, Vec4 *, Vec4 *, ActorPose *, int, int);
extern void GetCharacterClassNodeQuaternionPos(Vec4 **, Vec4 **, ActorPose *, int, int);
extern int GetCharacterClassMotionPhysicalNodeID(void *, int);
extern int GetSkeletonFocusNode(void *);
extern void *memset(void *, int, unsigned int);
extern void glColor4f(float, float, float, float);
extern void glLoadMatrixf(int);
extern void glEnable(int);
extern void glDisable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void *iosgluGetCameraContext(void);
extern float GetScreenRadius(void *, void *, float);
extern void iosgluDrawObject(void *);
extern void *iosgluCreateObject(void *);
extern void iosgluAddCylinderObject(void *, float, float, int, int, float);
extern void iosgluAddLineCylinderObject(void *, float, float, int, int, float);
extern void setv3f(float x, float y, float z, float w);

/* The Original's flag merges and lerps were compiled without these calls' results, so they are
 * called through void prototypes where the registers show it. */
typedef void (*SwitchKeyCall)(unsigned char *, int, void **, float, float);
typedef void (*RootIntCall)(Vec4 *, unsigned int *, int);

static void func_00031210(Vec4 *q, Vec4 *pos, Vec4 *opt, int id, int node, int e);
static int func_00031438(Vec4 *o, int type, void *data, int idx);
static void func_00031DB8(Vec4 *out, AnimResource *track, int frame);
static int func_00032188(Vec4 *out, AnimResource *t, float frame);
static int func_00032478(Vec4 *out, AnimResource *t, float frame);
static int func_00032780(float *out, AnimResource *m, float f);
static void func_00032940(Vec4 *out, AnimResource *trk, int idx, int i0, int i1, float t);
static void func_00032B78(float *out, int type, QuantTrack3 *t, int frame);
static void func_00032E98(VecU *q, VecU *v, VecU *s, MotionOption *opt, int frames, float frame);
static int func_000333C8(unsigned char *out, int type, void **data, float t, float end);
static void func_00033868(VecU *out, int type, void *data, int i0, int i1, float frac);
static void func_00033B88(FlagSample *out, KeyTrack *trk, int n, float t, float end);
static void func_00033DE0(KeySample *out, KeyTrack *trk, int n, float t);
static void func_00034010(KeySample *out, KeyTrack *trk, int n, float t);
static void func_00034248(KeySample *out, KeyTrack *trk, int n, float t);
static void func_00034530(KeySample *out, ByteKeyTrack *trk, int n, float t);
static void func_000346A8(KeySample *out, ByteKeyTrack *trk, int n, float t);
static int func_00034850(KeySample *out, NibbleKeyTrack *trk, int n, float t, float end);
static void func_00034B30(FlagSample *out, KeyTrack *trk, int n, float t, float t2);
static void func_00034E18(KeySample *out, KeyTrack *trk, int n, float t, float t2);
static void func_00035120(ColorSample *out, ColorKeyTrack *trk, int n, float t);
static void func_00035418(RotColorSample *out, ColorKeyTrack *trk, int n, float t);
static void func_00035710(ColorSample *out, PointColorKeyTrack *trk, int n, float t);
static void func_00035A20(FlagSample *out, KeyTrack *trk, int n, float t, float t2);
static void func_00035C78(IdSample *out, KeyTrack *trk, int id, int n, float t, float t2);
static void func_00035ED8(KeySample *out, KeyTrack *trk, int n, float t);
static float func_00037088(int primitive, int mode, float radius, float length);
static void func_00039858(Vec4 *output, BlendEntry *entry, float frame, Skeleton *tree);
static void func_00039FA8(void *out, NsKeys *trk, int i0, int i1, float frac);
static void func_0003A168(VecU *out, NsKeys *h, float t);
static void func_0003A4A8(VecU *out, VecU *cur, NsKeys *trk, float t, float r, int n);
static void func_0003CF68(Vec4 *out, AnimResource *src, int frame, int count);
static void func_0003D220(Vec4 *items, AnimResource *motion, Skeleton *tree, int idx, int i0, int i1, float f);
static void func_0003D6C8(int idx, Vec4 *pos, Skeleton *tree, Vec4 *quats);
static int func_0003DA98(int primitive, int mode, float radius, float length);
static int func_0003DB20(int primitive, int mode, float radius, float length);

/* The module holding the object a DLD reference names, at the offset in its low 18 bits. */
static inline DldModule *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(DldModule **)((char *)reference - offset) : 0;
}

/* The same, null for an unresolved reference. */
static inline DldModule *dldObject(unsigned int *reference)
{
    DldModule *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? module : 0;
}

/* The object itself: its index is in bits 18-29 of the reference. */
static inline void *dldEntry(unsigned int *reference)
{
    DldModule *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol
               ? module->data + ((*reference >> 18) & 0xFFF) * module->type->stride
               : 0;
}

static inline AnimDefinition *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    DldModule *module;

    if (offset)
        module = *(DldModule **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        DldType *type = module->type;
        char *data = module->data;
        return (AnimDefinition *)(data + index * type->stride);
    }
    return 0;
}

static inline int findOptionNode(AnimResource *motion, int id)
{
    int i;
    int n = motion->optionCount;
    unsigned char *p = motion->optionIds;
    for (i = 0; i < n; i++) {
        if (*p++ == id)
            return i;
    }
    return -1;
}

/* A boolean sample of its own, smaller than FlagSample. */
typedef struct {
    char x0[0x20];
    Bool3 b;
    char x23[0xD];
} __attribute__((aligned(16))) BoolSample;

/* Samples every node, wrapping the frame into the motion's loop. */
static inline void sampleMotion(Vec4 *out, AnimResource *m, int count, float frame)
{
    float orig = frame;
    if (m->frames == 1) {
        int i = (int)frame;
        frame -= (float)i;
    } else {
        int last = m->frames - 1;
        frame -= (float)(last * (int)(frame / (float)last));
    }
    if (frame == 0.0f && orig > 0.0f)
        frame = (float)(m->frames - 1);
    GetMotionFloatFrameNoCaribration(out, m, frame, count);
}

/* out = a * t + b * (1 - t), all four lanes. */
static inline void quatLerp(void *out, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
#endif
}

/* Splits a frame into the two keys around it and the fraction between them. */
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

/* The same; the identical arms on `end` reproduce the Original's unused c.lt.s. */
static inline void setFrameEnd(int *i0, int *i1, float *frac, float t, int n, float t2)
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
    {
        float f;
        if ((float)n < t2) {
            f = t - (float)*i0;
        } else {
            f = t - (float)*i0;
        }
        *frac = f;
    }
}

/* The pose of an actor's node: -1 its root, -2 its root without the fitting, -3 turned around. */
static void func_00031210(Vec4 *q, Vec4 *pos, Vec4 *opt, int id, int node, int e)
{
    Vec4 rot;
    Vec4 *qp;
    Vec4 *pp;
    ActorPose *cls = 0;
    ActorPose *cc = GetCharacterClass(id);

    if (cc != 0) {
        if (node > 0 && (node & 0x10000)) {
            GetCharacterClassOptionNodeGeo(q, pos, opt, cc, node & ~0x10000, e);
        } else {
            cls = cc;
            switch (node) {
            case -2:
                pos->q = cls->rootPos->q;
                q->q = cls->rootQuat->q;
                break;
            case -1:
                pos->q = (cls != 0 ? &cls->x460 : &ZeroPoint)->q;
                q->q = (cc != 0 ? cc->rootQuat : &IdentityQuaternion)->q;
                break;
            case -3:
                pos->q = cls->rootPos->q;
                q->q = cls->x470.q;
                SetQuaternionByAxisRotateVWithNoRegularize(&rot, -0x8000, &YUnitVector);
                vu0_quatMul(q, q, &rot);
                break;
            default:
                GetCharacterClassNodeQuaternionPos(&qp, &pp, cls, node, e);
                pos->q = pp->q;
                q->q = qp->q;
                break;
            }
        }
    } else {
        cls = GetLayoutClass(id);
        q->q = cls->rootQuat->q;
        pos->q = cls->rootPos->q;
    }
    if (opt != 0 && cls != 0) {
        opt->q = cls->x90.q;
    }
}

static inline void sqrtStart(float x)
{
#ifdef TARGET_PC
    {
        int g6[4] = {0};
        { float t_ = (x);
        __builtin_memcpy(g6, &t_, 4);
        }
        VF(1) = vu0_bits(g6, 16);
        vu0_sqrtq(VF(1).f[0]);
    }
#else
    __asm__ __volatile__("mfc1 $6, %0\n"
                         "qmtc2.ni $6, vf1\n"
                         "vsqrt Q, vf1x\n"
                         : : "f"(x) : "$6");
#endif
}

static inline float sqrtEnd(void)
{
    float r;
#ifdef TARGET_PC
    {
        int g7[4] = {0};
        __builtin_memcpy(g7, &vu0_q, 4);
        { int t_ = (int)(g7[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("vwaitq\n"
                         "cfc2.ni $7, $vi22\n"
                         "mtc1 $7, %0\n"
                         : "=f"(r) : : "$7");
#endif
    return r;
}

#define K9 0x1.0101p-8f
#define K7 0x1.249248p-3f
#define KS 0x1.0002p-15f

/* Decodes one quaternion key by track type; returns 1 for an unknown type (identity). */
static int func_00031438(Vec4 *o, int type, void *data, int idx)
{
    switch (type) {
    default:
        vu0_clear(o);
        return 1;
    case 1: {
        float *k = ((float (*)[4])data)[idx];
        float s = k[1] * k[1] + k[2] * k[2] + k[3] * k[3];
        float m;
        float w;
        if (1.0f < s)
            m = 1.0f;
        else
            m = s;
        w = vu0_sqrt(1.0f - m);
        o->f[3] = w;
        o->f[0] = k[1];
        o->f[1] = k[2];
        o->f[2] = k[3];
        if (((signed char *)k)[1] < 0)
            o->f[3] = -w;
        break;
    }
    case 10: {
        float *k = ((float (*)[3])data)[idx];
        float w;
        o->f[0] = k[0];
        o->f[1] = k[1];
        o->f[2] = k[2];
        w = vu0_sqrt(1.0f - vu0_lengthSq3(o));
        if (*(int *)k & 1)
            w = -w;
        o->f[3] = w;
        break;
    }
    case 11: {
        short *k = ((short (*)[3])data)[idx];
        float w;
        o->f[0] = (float)k[0];
        o->f[1] = (float)k[1];
        o->f[2] = (float)k[2];
        vu0_mulBy3(o, KS);
        w = vu0_sqrt(1.0f - vu0_lengthSq3(o));
        if ((unsigned short)k[0] & 1)
            w = -w;
        o->f[3] = w;
        break;
    }
    case 12: {
        QuantTrack3 *d = data;
        short *k = (short *)d->keys + idx * 3;
        float w;
        o->f[0] = (float)k[0] * d->scale0 * KS + d->base0;
        o->f[1] = (float)k[1] * d->scale1 * KS + d->base1;
        o->f[2] = (float)k[2] * d->scale2 * KS + d->base2;
        w = vu0_sqrt(1.0f - vu0_lengthSq3(o));
        if ((unsigned short)k[0] & 1)
            w = -w;
        o->f[3] = w;
        break;
    }
    case 3: {
        P3 *k = (P3 *)((QuantTrack4 *)data)->keys + idx;
        float a, b, c, t, base, r;
        a = (float)k->y * ((QuantTrack4 *)data)->scale0 * K9 + ((QuantTrack4 *)data)->base0;
        o->f[1] = a;
        b = (float)k->z * ((QuantTrack4 *)data)->scale1 * K9 + ((QuantTrack4 *)data)->base1;
        o->f[2] = b;
        c = (float)k->w * ((QuantTrack4 *)data)->scale2 * K9 + ((QuantTrack4 *)data)->base2;
        o->f[3] = c;
        t = 1.0f - (a * a + b * b + c * c);
        sqrtStart(t);
        base = (float)k->i * ((QuantTrack4 *)data)->scale3 * K7 + ((QuantTrack4 *)data)->base3;
        if (t < 0.0f) {
            o->f[0] = base + 0.0f;
        } else {
            r = sqrtEnd();
            if (k->s)
                r = -r;
            o->f[0] = r + base;
        }
        break;
    }
    case 4: {
        P4 *k = (P4 *)((QuantTrack4 *)data)->keys + idx;
        float a, b, c, t, base, r;
        a = (float)k->x * ((QuantTrack4 *)data)->scale0 * K9 + ((QuantTrack4 *)data)->base0;
        o->f[0] = a;
        b = (float)k->z * ((QuantTrack4 *)data)->scale1 * K9 + ((QuantTrack4 *)data)->base1;
        o->f[2] = b;
        c = (float)k->w * ((QuantTrack4 *)data)->scale2 * K9 + ((QuantTrack4 *)data)->base2;
        o->f[3] = c;
        t = 1.0f - (a * a + b * b + c * c);
        sqrtStart(t);
        base = (float)k->i * ((QuantTrack4 *)data)->scale3 * K7 + ((QuantTrack4 *)data)->base3;
        if (t < 0.0f) {
            o->f[1] = base + 0.0f;
        } else {
            r = sqrtEnd();
            if (k->s)
                r = -r;
            o->f[1] = r + base;
        }
        break;
    }
    case 5: {
        P5 *k = (P5 *)((QuantTrack4 *)data)->keys + idx;
        float a, b, c, t, base, r;
        a = (float)k->x * ((QuantTrack4 *)data)->scale0 * K9 + ((QuantTrack4 *)data)->base0;
        o->f[0] = a;
        b = (float)k->y * ((QuantTrack4 *)data)->scale1 * K9 + ((QuantTrack4 *)data)->base1;
        o->f[1] = b;
        c = (float)k->w * ((QuantTrack4 *)data)->scale2 * K9 + ((QuantTrack4 *)data)->base2;
        o->f[3] = c;
        t = 1.0f - (a * a + b * b + c * c);
        sqrtStart(t);
        base = (float)k->i * ((QuantTrack4 *)data)->scale3 * K7 + ((QuantTrack4 *)data)->base3;
        if (t < 0.0f) {
            o->f[2] = base + 0.0f;
        } else {
            r = sqrtEnd();
            if (k->s)
                r = -r;
            o->f[2] = r + base;
        }
        break;
    }
    case 6: {
        P6 *k = (P6 *)((QuantTrack4 *)data)->keys + idx;
        float a, b, c, t, base, r;
        a = (float)k->x * ((QuantTrack4 *)data)->scale0 * K9 + ((QuantTrack4 *)data)->base0;
        o->f[0] = a;
        b = (float)k->y * ((QuantTrack4 *)data)->scale1 * K9 + ((QuantTrack4 *)data)->base1;
        o->f[1] = b;
        c = (float)k->z * ((QuantTrack4 *)data)->scale2 * K9 + ((QuantTrack4 *)data)->base2;
        o->f[2] = c;
        t = 1.0f - (a * a + b * b + c * c);
        sqrtStart(t);
        base = (float)k->i * ((QuantTrack4 *)data)->scale3 * K7 + ((QuantTrack4 *)data)->base3;
        if (t < 0.0f) {
            o->f[3] = base + 0.0f;
        } else {
            r = sqrtEnd();
            if (k->s)
                r = -r;
            o->f[3] = r + base;
        }
        break;
    }
    case 14: {
        QuantTrack3 *d = data;
        P14 *k = (P14 *)d->keys + idx;
        float t;
        o->f[0] = (float)k->x * d->scale0 * 0x1.00401p-10f + d->base0;
        o->f[1] = (float)k->y * d->scale1 * 0x1.00804p-9f + d->base1;
        o->f[2] = (float)k->z * d->scale2 * 0x1.00804p-9f + d->base2;
        t = 1.0f - vu0_lengthSq3(o);
        if (t < 0.0f) {
            o->f[3] = 0.0f;
        } else {
            float w = vu0_sqrt(t);
            if (k->s)
                w = -w;
            o->f[3] = w;
        }
        break;
    }
    case 2: {
        float sc[SINCOS_PAIR];
        o->q = ((Vec4 *)data)->q;
        iosGetSinCosf(sc, ((AxisAngleTrack *)data)->angles[idx]);
        vu0_mulBy3(o, sc[1]);
        o->f[3] = sc[0];
        break;
    }
    case 13: {
        AxisTrack *d = data;
        float sc[SINCOS_PAIR];
        iosGetSinCosf(sc, ((float)d->keys[idx] * d->scale * KS + d->base) * 0.5f);
        o->f[0] = d->x8;
        o->f[1] = d->xC;
        o->f[2] = d->x10;
        vu0_mulBy3(o, sc[1]);
        o->f[3] = sc[0];
        break;
    }
    case 0:
        o->q = ((Vec4 *)data)->q;
        break;
    }
    return 0;
}

/* Root position key of a frame: constant, float or 16-bit keys by type. */
static void func_00031DB8(Vec4 *out, AnimResource *track, int frame)
{
    if (track->version >= 6) {
        int kind = track->rootType & 0xF;
        void *data = track->rootData;

        out->f[3] = 1.0f;
        if (kind != 0) {
            if (kind != 2) {
                Vec3 *v = (Vec3 *)data + frame;

                out->f[0] = v->x;
                out->f[1] = v->y;
                out->f[2] = v->z;
            } else {
                QuantTrack3 *p = data;
                Short3 *k = (Short3 *)p->keys + frame;

                out->f[0] = (float)k->x * p->scale0 * (1.0f / 32767.0f) + p->base0;
                out->f[1] = (float)k->y * p->scale1 * (1.0f / 32767.0f) + p->base1;
                out->f[2] = (float)k->z * p->scale2 * (1.0f / 32767.0f) + p->base2;
            }
        } else {
            Vec3 *v = data;

            out->f[0] = v->x;
            out->f[1] = v->y;
            out->f[2] = v->z;
        }
    } else {
        Vec3 *base = track->rootData;
        union {
            Float4 s;
            s128 q;
        } t;
        Float4 f;

        f.x = base[frame].x;
        f.y = base[frame].y;
        f.z = base[frame].z;
        f.w = 1.0f;
        t.s = f;
        out->q = t.q;
    }
}

/* Both blends are inlined copies of the GetBlendedMotion loop sharing one q; the second buffer stays at $sp. */
void GetMotionFloatFrameNoCaribration(Vec4 *out, AnimResource *motion, float frame, int n)
{
    int fi = (int)frame;
    int fi1 = fi + 1;
    float t = frame - (float)fi;
    Vec4 a[n];
    Vec4 b[n];
    Vec4 q;

    if (t == 0.0f) {
        func_0003CF68(out, motion, fi, n);
    } else if (t < 0.5f) {
        func_0003CF68(a, motion, fi, n);
        func_0003CF68(b, motion, fi1, n);
        {
            Vec4 *o = out; Vec4 *x = a; Vec4 *y = b; int m = n; float w = 1.0f - t;
            int i;
            union { float f; int i; } d;
            for (i = 0; i < m; i++) {
                Vec4 *po = (Vec4 *)((i << 4) + (int)o);
                Vec4 *pa = (Vec4 *)((i << 4) + (int)x);
                q.q = y[i].q;
                d.f = vu0_dot4(pa, &q);
                if (d.i < 0)
                    vu0_scale4(&q, &q, -1.0f);
                /* quatLerp written out with q as a memory operand, to address it straight off $fp */
#ifdef TARGET_PC
                {
                    int g8[4] = {0};
                    { float t_ = (w);
                    __builtin_memcpy(g8, &t_, 4);
                    }
                    VF(7) = vu0_bits(g8, 16);
                    vu0_load(5, (char *)(pa));
                    vu0_load(6, &(q));
                    vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
                    vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
                    vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
                    vu0_store((char *)(po), 9);
                }
#else
                __asm__ __volatile__("mfc1 $8, %3\n"
                                     "qmtc2.ni $8, vf7\n"
                                     "lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, %2\n"
                                     "vsubx.w vf8, vf0, vf7x\n"
                                     "vmulax.xyzw ACC, vf5, vf7x\n"
                                     "vmaddw.xyzw vf9, vf6, vf8w\n"
                                     "sqc2 vf9, 0x0(%0)\n"
                                     : : "r"(po), "r"(pa), "m"(q), "f"(w) : "$8", "memory");
#endif
            }
        }
    } else {
        func_0003CF68(a, motion, fi, n);
        func_0003CF68(b, motion, fi1, n);
        {
            Vec4 *o = out; Vec4 *x = b; Vec4 *y = a; int m = n;
            int i;
            union { float f; int i; } d;
            for (i = 0; i < m; i++) {
                Vec4 *po = (Vec4 *)((i << 4) + (int)o);
                Vec4 *pa = (Vec4 *)((i << 4) + (int)x);
                q.q = y[i].q;
                d.f = vu0_dot4(pa, &q);
                if (d.i < 0)
                    vu0_scale4(&q, &q, -1.0f);
                vu0_lerp4(po, pa, &q, t);
            }
        }
    }
}

static inline void quatNearest(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *c, float w)
{
    int d;

    c->q = b->q;
    *(float *)&d = vu0_dot4(a, c);
    if (d < 0)
        vu0_mulBy4(c, -1.0f);
    vu0_lerp4(out, a, c, w);
}

static inline int getDirKey(Vec4 *o, AnimResource *t, int k)
{
    if (t->version >= 4 && t->dirData != 0) {
        func_00031438(o, t->dirType, t->dirData, k);
        return 1;
    }
    return 0;
}

/* Samples the root direction track at a frame: wraps the frame, then returns the key
 * or a hemisphere-corrected lerp of the two nearest keys. */
static int func_00032188(Vec4 *out, AnimResource *t, float frame)
{
    Vec4 a, b, c;
    float orig = frame;
    int n = t->frames;
    int i, k, k1;
    float f, s;

    if (n == 1) {
        frame = frame - (float)(int)frame;
    } else {
        int m = n - 1;
        frame = frame - (float)(m * (int)(frame / (float)m));
    }
    if (frame == 0.0f && 0.0f < orig)
        frame = (float)(t->frames - 1);
    f = frame;
    k = (int)f;
    k1 = k + 1;
    s = f - (float)k;
    if (s == 0.0f)
        return getDirKey(out, t, k);
    if (s < 0.5f) {
        if (!getDirKey(&a, t, k))
            return 0;
        getDirKey(&b, t, k1);
        quatNearest(out, &a, &b, &c, 1.0f - s);
    } else {
        if (!getDirKey(&a, t, k))
            return 0;
        getDirKey(&b, t, k1);
        quatNearest(out, &b, &a, &c, s);
    }
    return 1;
}

static inline int getGazeKey(Vec4 *o, AnimResource *t, int k)
{
    if (t->version >= 9 && t->gazeData != 0) {
        func_00031438(o, t->gazeType, t->gazeData, k);
        return 1;
    }
    return 0;
}

/* The same for the gaze direction track of version 9 resources. */
static int func_00032478(Vec4 *out, AnimResource *t, float frame)
{
    Vec4 a, b, c;
    float orig;
    int n;
    int i, k, k1;
    float f, s;

    if (t->version < 9)
        return 0;
    orig = frame;
    n = t->frames;
    if (n == 1) {
        frame = frame - (float)(int)frame;
    } else {
        int m = n - 1;
        frame = frame - (float)(m * (int)(frame / (float)m));
    }
    if (frame == 0.0f && 0.0f < orig)
        frame = (float)(t->frames - 1);
    f = frame;
    k = (int)f;
    k1 = k + 1;
    s = f - (float)k;
    if (s == 0.0f)
        return getGazeKey(out, t, k);
    if (s < 0.5f) {
        if (!getGazeKey(&a, t, k))
            return 0;
        getGazeKey(&b, t, k1);
        quatNearest(out, &a, &b, &c, 1.0f - s);
    } else {
        if (!getGazeKey(&a, t, k))
            return 0;
        getGazeKey(&b, t, k1);
        quatNearest(out, &b, &a, &c, s);
    }
    return 1;
}

/* The collision sphere at a frame, lerped between keys. */
static int func_00032780(float *out, AnimResource *m, float f)
{
    float a[4];
    float b[4];
    int frame;
    int next;
    float o;
    unsigned short n;
    short c;
    float t;

    if (m->version < 8)
        return 0;
    o = f;
    c = m->frames;
    n = m->frames;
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
        vu0_lerp4(out, a, b, 1.0f - t);
    } else {
        if (!GetMotionColSphereInfoIntFrame(a, m, frame))
            return 0;
        GetMotionColSphereInfoIntFrame(b, m, next);
        vu0_lerp4((Vec4 *)out, b, a, t);
    }
    return 1;
}

static inline void quatScaleF(void *v, float s)
{
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        { float t_ = (s);
        __builtin_memcpy(g2, &t_, 4);
        }
        vu0_load(5, (char *)(v));
        VF(6) = vu0_bits(g2, 16);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(v), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$2", "memory");
#endif
}

static inline void qlerp(void *out, void *a, void *b, Vec4 *tmp, float t)
{
    union { float f; int i; } d;

    tmp[0].q = *(s128 *)b;
    d.f = vu0_dot4(a, tmp);
    if (d.i < 0)
        quatScaleF(tmp, -1.0f);
    vu0_lerp4(out, a, tmp, t);
}

/* One node's rotation between keys i0 and i1. */
static void func_00032940(Vec4 *out, AnimResource *trk, int idx, int i0, int i1, float t)
{
    Vec4 v[2];
    Vec4 tmp[1];

    if (t == 0.0f) {
        func_00031438(out, trk->nodeTypes[idx], trk->nodeData[idx], i0);
    } else if (t < 0.5f) {
        func_00031438(&v[0], trk->nodeTypes[idx], trk->nodeData[idx], i0);
        func_00031438(&v[1], trk->nodeTypes[idx], trk->nodeData[idx], i1);
        qlerp(out, &v[0], &v[1], tmp, 1.0f - t);
    } else {
        func_00031438(&v[0], trk->nodeTypes[idx], trk->nodeData[idx], i0);
        func_00031438(&v[1], trk->nodeTypes[idx], trk->nodeData[idx], i1);
        qlerp(out, &v[1], &v[0], tmp, t);
    }
}

/* Decodes one vector key by track type: 0 constant, 2 packed 11-11-10, 3 packed 5-6-5, else floats. */
static void func_00032B78(float *out, int type, QuantTrack3 *t, int frame)
{
    PackedWord *w;

    out[3] = 1.0f;
    switch (type) {
    case 3:
        w = (PackedWord *)((unsigned short *)t->keys + frame);
        out[0] = (int)(w->h >> 11) * t->scale0 * (1.0f / 31.0f) + t->base0;
        out[1] = (int)((w->h >> 5) & 0x3F) * t->scale1 * (1.0f / 31.0f) + t->base1;
        out[2] = (int)(w->h & 0x1F) * t->scale2 * (1.0f / 31.0f) + t->base2;
        break;
    case 2:
        w = (PackedWord *)t->keys + frame;
        out[0] = (int)(w->w >> 21) * t->scale0 * (1.0f / 2047.0f) + t->base0;
        out[1] = (int)((w->w >> 10) & 0x7FF) * t->scale1 * (1.0f / 2047.0f) + t->base1;
        out[2] = (int)(w->w & 0x3FF) * t->scale2 * (1.0f / 1023.0f) + t->base2;
        break;
    case 0:
        out[0] = t->base0;
        out[1] = t->scale0;
        out[2] = t->base1;
        break;
    default:
        out[0] = ((float *)t)[frame * 3 + 0];
        out[1] = ((float *)t)[frame * 3 + 1];
        out[2] = ((float *)t)[frame * 3 + 2];
        break;
    }
}

/* The collision sphere of one frame: position from the track by key type, radius half the extra
 * channel. The empty asm keeps the type 2 branch's delay slot filled from its target. */
int GetMotionColSphereInfoIntFrame(float *out, AnimResource *m, int frame)
{
    float *d;
    float tmp[4];
    SphereTrack *t;

    if (m->version >= 4 && m->sphere.data != 0) {
    t = &m->sphere;
    {
        unsigned char type = t->h.b[2];
        unsigned int id;
        d = t->data;
        id = t->h.id;
        out[3] = 1.0f;
        if (type != 0) {
            if (type != 2) {
            float *e;

            ASM_BARRIER("");
            e = d + frame * 3;
            out[0] = e[0];
            out[1] = e[1];
            out[2] = e[2];
            } else {
            short *s = (short *)((int *)d)[6] + frame * 3;
            out[0] = s[0] * d[1] * (1.0f / 32767.0f) + d[0];
            out[1] = s[1] * d[3] * (1.0f / 32767.0f) + d[2];
            out[2] = s[2] * d[5] * (1.0f / 32767.0f) + d[4];
            }
        } else {
            out[0] = d[0];
            out[1] = d[1];
            out[2] = d[2];
        }
    func_00032B78(tmp, (unsigned char)id, t->extra, frame);
    }
    out[3] = tmp[1] * 0.5f;
    return 1;
    }
    return 0;
}

#define FETCH_OPTION(o, i)                                                                      \
    do {                                                                                        \
        void *data = opt->pos;                                                                  \
        if (data) {                                                                             \
            int type = opt->posType;                                                            \
            float z;                                                                            \
            (o)->f[3] = 1.0f;                                                                   \
            if (type != 0) {                                                                    \
                if (type != 2) {                                                                \
                    float *fv = (float *)data + (i) * 3;                                        \
                    (o)->f[0] = fv[0];                                                          \
                    (o)->f[1] = fv[1];                                                          \
                    z = fv[2];                                                                  \
                } else {                                                                        \
                    QuantTrack3 *p = data;                                                      \
                    short *s = (short *)p->keys + (i) * 3;                                      \
                    (o)->f[0] = s[0] * p->scale0 * (1.0f / 32767.0f) + p->base0;                \
                    (o)->f[1] = s[1] * p->scale1 * (1.0f / 32767.0f) + p->base1;                \
                    z = s[2] * p->scale2 * (1.0f / 32767.0f) + p->base2;                        \
                }                                                                               \
            } else {                                                                            \
                float *c = data;                                                                \
                (o)->f[0] = c[0];                                                               \
                (o)->f[1] = c[1];                                                               \
                z = c[2];                                                                       \
            }                                                                                   \
            (o)->f[2] = z;                                                                      \
        }                                                                                       \
    } while (0)

static inline void QuatInter(VecU *o, VecU *a, VecU *b, float t)
{
    VecU tmp;
    union { float f; int i; } dot;
    tmp.q = b->q;
    dot.f = vu0_dot4(a, &tmp);
    if (dot.i < 0) {
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(&tmp));
            { __typeof__((-1.0f) + 0) t_ = (-1.0f); VF(6) = vu0_bits(&t_, sizeof(t_)); }
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(&tmp), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
            "qmtc2.ni %1, vf6\n"
            "vmulx.xyzw vf5, vf5, vf6x\n"
            "sqc2 vf5, 0x0(%0)\n"
            : : "r"(&tmp), "r"(-1.0f) : "memory");
#endif
    }
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(&tmp));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(o), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
        "qmtc2.ni $8, vf7\n"
        "lqc2 vf5, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "vsubx.w vf8, vf0, vf7x\n"
        "vmulax.xyzw ACC, vf5, vf7x\n"
        "vmaddw.xyzw vf9, vf6, vf8w\n"
        "sqc2 vf9, 0x0(%0)\n"
        : : "r"(o), "r"(a), "r"(&tmp), "f"(t) : "$8", "memory");
#endif
    vu0_normalize4(o);
}

static inline void getOptionPos(VecU *o, MotionOption *opt, int i)
{
    FETCH_OPTION(o, i);
}

static inline void getOptionKey(VecU *q, VecU *v, VecU *s, MotionOption *opt, int i)
{
    getOptionPos(v, opt, i);
    if (opt->rot)
        func_00031438((Vec4 *)q, opt->rotType, opt->rot, i);
    if (opt->scale)
        func_00032B78(s->f, opt->scaleType, opt->scale, i);
}

/* Samples an option node's rotation, position and scale at a float frame, wrapped into the key range.
 * i1 is pinned: gcc otherwise gives i1 $s3 and q $s4, the reverse of the Original. */
static void func_00032E98(VecU *q, VecU *v, VecU *s, MotionOption *opt, int frames, float frame)
{
    int i0;
    
    register int i1 REGPIN("$20");
    float frac;
    if ((float)frames < frame) {
        if (frames == 1) {
            frame -= (float)(int)frame;
        } else {
            frame -= (float)((frames - 1) * (int)(frame / (float)(frames - 1)));
        }
    }
    i0 = (int)frame;
    frac = frame - (float)i0;
    i1 = i0 + 1;
    if (frac == 0.0f) {
        getOptionKey(q, v, s, opt, i0);
    } else {
        VecU qa[2], va[2], sa[2];
        getOptionKey(&qa[0], &va[0], &sa[0], opt, i0);
        getOptionKey(&qa[1], &va[1], &sa[1], opt, i1);
        QuatInter(q, &qa[1], &qa[0], frac);
        vu0_lerp3(v, &va[1], &va[0], frac);
        vu0_lerp3(s, &sa[1], &sa[0], frac);
    }
}

#define SCAN(T)                                                     \
    {                                                               \
        T *k = p;                                                   \
        int ret;                                                    \
        out[0] = out[1] = out[2] = 0;                               \
        ret = -1;                                                   \
        for (; k->len; k++) {                                       \
            int e = k->start + k->len;                              \
            float fe;                                               \
            if ((float)k->start < t && end <= (float)k->start)      \
                out[0] = 1;                                         \
            fe = e;                                                 \
            if (fe < t && end <= fe)                                \
                out[2] = 1;                                         \
            if (end <= (float)k->start && fe <= t) {                \
                out[1] = 1;                                         \
                ret = e;                                            \
            }                                                       \
            if ((float)k->start <= end && end <= fe) {              \
                out[1] = 1;                                         \
                ret = end;                                          \
            }                                                       \
            if ((float)k->start <= t && t <= fe) {                  \
                out[1] = 1;                                         \
                ret = t;                                            \
            }                                                       \
            if (t < (float)k->start)                                \
                break;                                              \
        }                                                           \
        return ret;                                                 \
    }

/* Which boolean key ranges start, hold and end between `end` and `t`; returns the frame or -1. */
static int func_000333C8(unsigned char *out, int type, void **data, float t, float end)
{
    void *p = *data;
    if (!p)
        return -1;
    switch (type) {
    case 0:
        SCAN(Key8)
    case 1:
        SCAN(Key16)
    case 2:
        SCAN(Key32)
    }
    return -1;
}

#define FETCH_KEY(o, i)                                                     \
    do {                                                                    \
        (o)->f[3] = 1.0f;                                                   \
        if (type != 0) {                                                    \
            if (type != 2) {                                                \
                float *fv = (float *)data + (i) * 3;                        \
                (o)->f[0] = fv[0];                                          \
                (o)->f[1] = fv[1];                                          \
                (o)->f[2] = fv[2];                                          \
            } else {                                                        \
                QuantTrack3 *p = data;                                      \
                short *s = (short *)p->keys + (i) * 3;                      \
                (o)->f[0] = s[0] * p->scale0 * (1.0f / 32767.0f) + p->base0; \
                (o)->f[1] = s[1] * p->scale1 * (1.0f / 32767.0f) + p->base1; \
                (o)->f[2] = s[2] * p->scale2 * (1.0f / 32767.0f) + p->base2; \
            }                                                               \
        } else {                                                            \
            float *c = data;                                                \
            (o)->f[0] = c[0];                                               \
            (o)->f[1] = c[1];                                               \
            (o)->f[2] = c[2];                                               \
        }                                                                   \
    } while (0)

/* A position track between keys i0 and i1. */
static void func_00033868(VecU *out, int type, void *data, int i0, int i1, float frac)
{
    if (frac == 0.0f) {
        if (data)
            FETCH_KEY(out, i0);
    } else {
        VecU v[2];
        if (data)
            FETCH_KEY(&v[0], i0);
        if (data)
            FETCH_KEY(&v[1], i1);
        vu0_lerp3(out, &v[1], &v[0], frac);
    }
}

static inline void interpRot(Vec4 *out, int type, void **data, int i0, int i1, float frac)
{
    s128 v[2];

    if (frac == 0.0f) {
        if (*data != 0) {
            func_00031438(out, type, *data, i0);
        }
    } else {
        /* The copy keeps gcc from threading the null test past the second check. */
        void *d = *data;
        if (d != 0) {
            func_00031438((Vec4 *)&v[0], type, d, i0);
        }
        if (*data != 0) {
            func_00031438((Vec4 *)&v[1], type, *data, i1);
        }
        vu0_lerp4(out, &v[1], &v[0], frac);
    }
}

static inline void interpScale(Vec4 *out, int type, void *data, int i0, int i1, float frac)
{
    Vec4 v[2];

    if (frac == 0.0f) {
        if (data != 0) {
            func_00032B78(out->f, type, data, i0);
        }
    } else {
        if (data != 0) {
            func_00032B78(v[0].f, type, data, i0);
            func_00032B78(v[1].f, type, data, i1);
        }
        vu0_lerp3(out, &v[1], &v[0], frac);
    }
}

static inline void interpBool(unsigned char *o, int type, void **data, int n, float t, float end)
{
    if (end <= t) {
        ((SwitchKeyCall)func_000333C8)(o, type, data, t, end);
    } else {
        unsigned char b[4];

        ((SwitchKeyCall)func_000333C8)(o, type, data, (float)(n - 1), end);
        ((SwitchKeyCall)func_000333C8)(b, type, data, t, 0.0f);
        {
            int x = b[0];

            o[1] = o[1] | b[1];
            o[0] |= x;
            o[2] |= b[0];
        }
    }
}

/* The same with 16-byte flags. */
static inline void interpBool16(unsigned char *a, int type, void **data, int n, float t, float end)
{
    unsigned char b[16];

    if (end <= t) {
        ((SwitchKeyCall)func_000333C8)(a, type, data, t, end);
    } else {
        ((SwitchKeyCall)func_000333C8)(a, type, data, (float)(n - 1), end);
        ((SwitchKeyCall)func_000333C8)(b, type, data, t, 0.0f);
        { int x = b[0]; a[1] = a[1] | b[1]; a[0] |= x; a[2] |= b[0]; }
    }
}

/* Position, rotation and boolean flags. */
static void func_00033B88(FlagSample *out, KeyTrack *trk, int n, float t, float end)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    if ((float)n < end) {
        int z = i1;
        i1 = z;
    }
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xFF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (trk->types >> 8) & 0xFF, &trk->data1, i0, i1, frac);
    interpBool(out->flags, trk->types & 0xFF, &trk->data2, n, t, end);
}

/* Position, rotation and scale. */
static void func_00033DE0(KeySample *out, KeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (trk->types >> 8) & 0xF, &trk->data1, i0, i1, frac);
    interpScale(&out->v2, trk->types & 0xF, trk->data2, i0, i1, frac);
}

static void func_00034010(KeySample *out, KeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (trk->types >> 8) & 0xF, &trk->data1, i0, i1, frac);
    interpScale(&out->v2, trk->types & 0xF, trk->data2, i0, i1, frac);
    out->v3.f[0] = *(float *)&trk->data3;
}

static inline void getVec(AliasVec *dst, int type, AliasVec *data, int i)
{
    if (type != 0) {
        data += i;
        dst->f[0] = data->f[0];
        dst->f[1] = data->f[1];
        dst->f[2] = data->f[2];
        dst->f[3] = data->f[3];
    } else {
        dst->f[0] = data->f[0];
        dst->f[1] = data->f[1];
        dst->f[2] = data->f[2];
        dst->f[3] = data->f[3];
    }
}

static inline void interpVec(void *out, int type, AliasVec *data, int i0, int i1, float frac)
{
    Vec4 v[2];

    if (frac == 0.0f) {
        if (data != 0) {
            getVec((AliasVec *)out, type, data, i0);
        }
    } else {
        if (data != 0) {
            getVec((AliasVec *)&v[0], type, data, i0);
        }
        if (data != 0) {
            getVec((AliasVec *)&v[1], type, data, i1);
        }
        vu0_lerp3(out, &v[1], &v[0], frac);
    }
}

/* Position, unquantized rotation and scale. */
static void func_00034248(KeySample *out, KeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xF, trk->data0, i0, i1, frac);
    interpVec(&out->v1, (trk->types >> 8) & 0xF, trk->data1, i0, i1, frac);
    interpScale(&out->v2, trk->types & 0xF, trk->data2, i0, i1, frac);
}

/* Position and rotation. */
static void func_00034530(KeySample *out, ByteKeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, trk->type0, trk->data0, i0, i1, frac);
    interpRot(&out->v1, trk->type1, &trk->data1, i0, i1, frac);
}

/* Position, rotation and a second vector. */
static void func_000346A8(KeySample *out, ByteKeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, trk->type0, trk->data0, i0, i1, frac);
    interpRot(&out->v1, trk->type1, &trk->data1, i0, i1, frac);
    func_00033868((VecU *)&out->v2, trk->type2, trk->data2, i0, i1, frac);
}

static inline int getRot(void *out, int type, void **data, int frame)
{
    if (*data != 0) {
        return func_00031438(out, type, *data, frame);
    }
    return 0;
}

static inline int interpRotCounted(Vec4 *out, int type, void **data, int i0, int i1, float frac)
{
    Vec4 v[2];
    int r0;
    int r1;

    if (frac == 0.0f) {
        return getRot(out, type, data, i0);
    }
    r0 = getRot(&v[0], type, data, i0);
    r1 = getRot(&v[1], type, data, i1);
    vu0_lerp4(out, &v[1], &v[0], frac);
    return r0 | r1;
}

static inline int evalKeyFrame(unsigned char *a, int type, void **data, int n, float t, float end)
{
    unsigned char b[16];
    int k;
    float f;

    if (end <= t) {
        k = func_000333C8(a, type, data, t, end);
    } else {
        k = func_000333C8(a, type, data, (float)(n - 1), end);
        f = (float)func_000333C8(b, type, data, t, 0.0f);
        if (f < 0.0f) {
            k = (int)(float)k;
        } else {
            k = (int)f;
        }
        a[0] |= b[0];
        a[1] |= b[1];
        a[2] |= b[0]; 
    }
    return k;
}

/* As above, with a key track that picks the frame; returns whether a rotation key was read. */
static int func_00034850(KeySample *out, NibbleKeyTrack *trk, int n, float t, float end)
{
    unsigned char a[16];
    int k;
    int i0;
    int i1;
    float frac;

    k = evalKeyFrame(a, trk->typeB, &trk->dataB, n, t, end);
    if (k < 0) {
        setFrame(&i0, &i1, &frac, t, n);
    } else {
        i1 = k;
        i0 = k;
        frac = 0.0f;
    }
    func_00033868((VecU *)&out->v0, trk->type0, trk->data0, i0, i1, frac);
    func_00033868((VecU *)&out->v2, trk->type2, trk->data2, i0, i1, frac);
    return interpRotCounted(&out->v1, trk->type1, &trk->data1, i0, i1, frac);
}

/* interpBool16 with the caller's buffer. */
static inline void interpBoolInto(unsigned char *b, unsigned char *a, int type, void **data, int n, float t,
                                  float end)
{
    if (end <= t) {
        ((SwitchKeyCall)func_000333C8)(a, type, data, t, end);
    } else {
        ((SwitchKeyCall)func_000333C8)(a, type, data, (float)(n - 1), end);
        ((SwitchKeyCall)func_000333C8)(b, type, data, t, 0.0f);
        { int x = b[0]; a[1] = a[1] | b[1]; a[0] |= x; a[2] |= b[0]; }
    }
}

/* Rotation then flags, as one helper: with the two apart, -fno-strict-aliasing gives the flags
 * buffer the quaternions' freed stack slot. */
static inline void interpRotFlags(FlagSample *out, KeyTrack *trk, int i0, int i1, float frac, int n, float t,
                                  float end)
{
    s128 v[2];
    unsigned char b[16];
    Vec4 *o = &out->v1;

    ASM_BARRIER("" : "+r"(o));
    {
        int type = ((unsigned int)trk->types >> 8) & 0xF;
        void **data = &trk->data1;

        if (frac == 0.0f) {
            if (*data != 0) {
                func_00031438(o, type, *data, i0);
            }
        } else {
            void *d = *data;
            if (d != 0) {
                func_00031438((Vec4 *)&v[0], type, d, i0);
            }
            if (*data != 0) {
                func_00031438((Vec4 *)&v[1], type, *data, i1);
            }
            vu0_lerp4(o, &v[1], &v[0], frac);
        }
    }
    interpBoolInto(b, out->flags, ((unsigned int)trk->types >> 4) & 0xF, (void **)&trk->data2, n, t, end);
}

/* The empty asm reading frac from memory keeps the Original's store before the first call's
 * argument setup; the one on `o` keeps &out->v1 out of that call's delay slot. */
static void func_00034B30(FlagSample *out, KeyTrack *trk, int n, float t, float t2)
{
    int i0;
    int i1;
    float frac;
    int m;

    setFrameEnd(&i0, &i1, &frac, t, n, t2);
    if ((float)n < t2)
        m = 1;
    ASM_BARRIER("" : : "m"(frac));
    func_00033868((VecU *)&out->v0, ((unsigned int)trk->types >> 12) & 0xF, trk->data0, i0, i1, frac);
    interpRotFlags(out, trk, i0, i1, frac, n, t, t2);
    out->f40 = ((unsigned char *)trk->data3)[(int)t] * (1.0f / 255.0f) * 2.0f + -1.0f;
    switch (((unsigned char *)trk)[3] & 6) {
    case 2:
        m = 1;
        break;
    case 4:
        m = 2;
        break;
    case 6:
        m = 3;
        break;
    default:
        m = 0;
        break;
    }
    out->mode = m;
}

/* interpRot with data and type pinned to $s1 and $s0; the copy of *data keeps gcc from threading the
 * null test past the second check. */
static inline void interpRotPinned(Vec4 *out, int type_, void **data_, int i0, int i1, float frac)
{
    register void **data REGPIN("$17") = data_;
    register int type REGPIN("$16") = type_;
    Vec4 v[2];

    if (frac == 0.0f) {
        if (*data != 0) {
            func_00031438(out, type, *data, i0);
        }
    } else {
        /* The copy keeps gcc from threading the null test past the second check. */
        void *d = *data;
        if (d != 0) {
            func_00031438(&v[0], type, d, i0);
        }
        if (*data != 0) {
            func_00031438(&v[1], type, *data, i1);
        }
        vu0_lerp4(out, &v[1], &v[0], frac);
    }
}

/* Position, rotation, scale and flags. The empty asm sends frac back to memory and
 * interpRotPinned keeps data and type in $s1/$s0, as does nn in $s5. */
static void func_00034E18(KeySample *out, KeyTrack *trk, int n, float t, float t2)
{
    int i0;
    int i1;
    float frac;

    setFrameEnd(&i0, &i1, &frac, t, n, t2);
    ASM_BARRIER_VOLATILE("" ::: "memory");
    {
        register int nn REGPIN("$21") = n;
        func_00033868((VecU *)&out->v0, ((unsigned int)trk->types >> 12) & 0xF, trk->data0, i0, i1, frac);
        interpRotPinned(&out->v1, ((unsigned int)trk->types >> 8) & 0xF, &trk->data1, i0, i1, frac);
        interpScale(&out->v2, ((unsigned int)trk->types >> 4) & 0xF, trk->data2, i0, i1, frac);
        interpBool16((unsigned char *)&out->v3, trk->types & 0xF, &trk->data3, nn, t, t2);
    }
}

/* Position, rotation, two coordinates and a colour (packed in the third key, else the track's). */
static void func_00035120(ColorSample *out, ColorKeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;
    unsigned int c;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xFF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (trk->types >> 8) & 0xFF, &trk->data1, i0, i1, frac);
    {
    Vec4 sc_35120;
    interpScale(&sc_35120, trk->types & 0xFF, trk->data2, i0, i1, frac);
    out->x20 = sc_35120.f[0];
    out->x24 = sc_35120.f[1];
    if (0.0f <= sc_35120.f[2]) {
        c = sc_35120.f[2];
        out->x30 = (int)((c >> 16) & 0xFF);
        out->x2C = (int)((c >> 8) & 0xFF);
        out->x28 = (int)(c & 0xFF);
    } else {
        out->x30 = trk->color[0];
        out->x2C = trk->color[1];
        out->x28 = trk->color[2];
    }
    }
    out->hi = trk->hi;
    out->lo = trk->lo;
}

/* Rotation, two values and a colour. */
static void func_00035418(RotColorSample *out, ColorKeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;
    unsigned int c;
    Vec4 sc;

    setFrame(&i0, &i1, &frac, t, n);
    interpRot(&out->v0, (trk->types >> 8) & 0xFF, &trk->data1, i0, i1, frac);
    interpScale(&sc, trk->types & 0xFF, trk->data2, i0, i1, frac);
    sc.f[1] += 0.5f;
    out->x10 = sc.f[0];
    out->x14 = sc.f[1];
    if (0.0f <= sc.f[2]) {
        c = sc.f[2];
        out->x20 = (int)((c >> 16) & 0xFF);
        out->x1C = (int)((c >> 8) & 0xFF);
        out->x18 = (int)(c & 0xFF);
    } else {
        out->x20 = trk->color[0];
        out->x1C = trk->color[1];
        out->x18 = trk->color[2];
    }
    out->hi = trk->hi;
    out->lo = trk->lo;
}

/* As func_00035120, plus a fixed point. */
static void func_00035710(ColorSample *out, PointColorKeyTrack *trk, int n, float t)
{
    int i0;
    int i1;
    float frac;
    unsigned int c;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (trk->types >> 16) & 0xFF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (trk->types >> 8) & 0xFF, &trk->data1, i0, i1, frac);
    {
    Vec4 sc_35710;
    interpScale(&sc_35710, trk->types & 0xFF, trk->data2, i0, i1, frac);
    out->x20 = sc_35710.f[0];
    out->x24 = sc_35710.f[1];
    if (0.0f <= sc_35710.f[2]) {
        c = sc_35710.f[2];
        out->x30 = (int)((c >> 16) & 0xFF);
        out->x2C = (int)((c >> 8) & 0xFF);
        out->x28 = (int)(c & 0xFF);
    } else {
        out->x30 = trk->color[0];
        out->x2C = trk->color[1];
        out->x28 = trk->color[2];
    }
    }
    out->hi = trk->hi;
    out->lo = trk->lo;
    out->pos[0] = trk->pos[0];
    out->pos[1] = trk->pos[1];
    out->pos[2] = trk->pos[2];
}

/* setFrameEnd storing through a union, so the store may alias the track loads. */
static inline void setFrameAliased(int *i0, int *i1, float *frac, float t, int n, float t2)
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
    {
        float f;
        if ((float)n < t2) {
            f = t - (float)*i0;
        } else {
            f = t - (float)*i0;
        }
        ((union { float f; unsigned int u; } *)frac)->f = f;
    }
}

/* Position, rotation and flags. The empty asm reading frac from memory keeps the Original's
 * store before the call setup. */
static void func_00035A20(FlagSample *out, KeyTrack *trk, int n, float t, float t2)
{
    int i0;
    int i1;
    float frac;

    setFrameAliased(&i0, &i1, &frac, t, n, t2);
    ASM_BARRIER("" : : "m"(frac));
    func_00033868((VecU *)&out->v0, ((unsigned int)trk->types >> 16) & 0xFF, trk->data0, i0, i1, frac);
    interpRot(&out->v1, ((unsigned int)trk->types >> 8) & 0xFF, &trk->data1, i0, i1, frac);
    interpBool16(out->flags, (unsigned int)trk->types & 0xFF, &trk->data2, n, t, t2);
}

/* Position, rotation, scale and the node's id. */
static void func_00035C78(IdSample *out, KeyTrack *trk, int id, int n, float t, float t2)
{
    int i0;
    int i1;
    float frac;

    setFrameEnd(&i0, &i1, &frac, t, n, t2);
    ASM_BARRIER_VOLATILE("" ::: "memory");
    func_00033868((VecU *)&out->v0, ((unsigned int)trk->types >> 12) & 0xF, trk->data0, i0, i1, frac);
    interpRotPinned(&out->v1, ((unsigned int)trk->types >> 8) & 0xF, &trk->data1, i0, i1, frac);
    interpScale(&out->v2, ((unsigned int)trk->types >> 4) & 0xF, trk->data2, i0, i1, frac);
    out->id = id;
    out->x34 = 0;
    out->x38 = ((unsigned char *)trk)[3];
}

/* interpScale with an empty asm that lengthens the live ranges: out takes $s3, i1 $s2. */
static inline void interpVecHeld(Vec4 *out, int type, void *d, int i0, int i1, float frac)
{
    Vec4 v[2];

    if (frac == 0.0f) {
        ASM_BARRIER(""); 
        if (d != 0) {
            func_00032B78(out->f, type, d, i0);
        }
    } else {
        if (d != 0) {
            func_00032B78(v[0].f, type, d, i0);
            func_00032B78(v[1].f, type, d, i1);
        }
        vu0_lerp3(out, &v[1], v[0].f, frac);
    }
}

/* Position, rotation, two vectors and a count. */
static void func_00035ED8(KeySample *out, KeyTrack *trk, int n, float t)
{
    int i0, i1;
    float frac;
    KeyTrack *tr;

    setFrame(&i0, &i1, &frac, t, n);
    tr = trk;
    func_00033868((VecU *)&out->v0, ((unsigned int)tr->types >> 15) & 0x1F, tr->data0, i0, i1, frac);
    interpRot(&out->v1, ((unsigned int)tr->types >> 10) & 0x1F, &tr->data1, i0, i1, frac);
    interpVecHeld(&out->v2, ((unsigned int)trk->types >> 5) & 0x1F, trk->data2, i0, i1, frac);
    interpVecHeld(&out->v3, tr->types & 0x1F, trk->data3, i0, i1, frac);
    *(int *)&out->v4 = (unsigned int)tr->types >> 20;
}

/* Position, rotation and scale, then a tail that depends on the node kind. */
typedef struct {
    Vec4 pos;
    Vec4 rot;
    Vec4 scale;
    union {
        int i;
        float f;
    } x30;
    int x34;
    int blendMode;
} PoseSample;

static inline int blendModeOf(int flags)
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
static inline void evalVectors(KeySample *out, unsigned char *track, int n, float t)
{
    ByteKeyTrack *trk = (ByteKeyTrack *)track;
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (unsigned char)trk->type1, trk->data0, i0, i1, frac);
    interpScale(&out->v1, (unsigned char)trk->type2, trk->data1, i0, i1, frac);
}

/* Position and boolean flags. */
static inline void evalFlags(KeySample *out, unsigned char *track, int n, float t, float end)
{
    KeyTrack *trk = (KeyTrack *)track;
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    if ((float)n < end) {
        int z = i1;
        i1 = z;
    }
    func_00033868((VecU *)&out->v0, ((unsigned int)trk->types >> 4) & 0xFF, trk->data0, i0, i1, frac);
    interpBool((unsigned char *)&out->v1, track[0], &trk->data1, n, t, end);
    {
        int unused = 1; /* dead, but it keeps the order of the two arms above as in the Original */
    }
}

/* Position, rotation and an id. */
static inline void evalRotation(IdSample *out, unsigned char *track, int id, int n, float t)
{
    ByteKeyTrack *trk = (ByteKeyTrack *)track;
    int i0;
    int i1;
    float frac;

    setFrame(&i0, &i1, &frac, t, n);
    func_00033868((VecU *)&out->v0, (signed char)trk->type0, trk->data0, i0, i1, frac);
    interpRot(&out->v1, (signed char)trk->type1, &trk->data1, i0, i1, frac);
    *(int *)&out->v2 = id;
}

/* Samples one node of an object animation at a frame, by the node's kind. */
int GetObjectAnimationFloatFrame(ObjectFrame *out, ObjectAnimation *animation, int index, float t,
                                 float end)
{
    int result = 0;
    ObjectAnimationNode *node = &animation->nodes[index];

    int kind = node->kind;

    out->type = kind;
    switch (kind) {
    case 1: {
        unsigned char *track = node->track;
        PoseSample *value = (PoseSample *)&out->v10;
        int flags;

        func_00032E98((VecU *)&value->rot, (VecU *)&value->pos, (VecU *)&value->scale, (MotionOption *)track,
                      animation->frames, t);
        value->x30.i = 0;
        flags = (signed char)track[3];
        value->x34 = flags & 1;
        value->blendMode = blendModeOf(flags);
        break;
    }
    case 5: {
        unsigned char *track = node->track;
        PoseSample *value = (PoseSample *)&out->v10;
        int flags;

        func_00032E98((VecU *)&value->rot, (VecU *)&value->pos, (VecU *)&value->scale, (MotionOption *)track,
                      animation->frames, t);
        value->x30.f = ((unsigned char *)((KeyTrack *)track)->data3)[(int)t] * (1.0f / 255.0f);
        flags = (signed char)track[3];
        value->x34 = flags & 1;
        value->blendMode = blendModeOf(flags);
        break;
    }
    case 11: {
        unsigned char *track = node->track;
        PoseSample *value = (PoseSample *)&out->v10;

        func_00033B88((FlagSample *)value, (KeyTrack *)track, animation->frames, t, end);
        value->x30.i = blendModeOf((signed char)track[3]);
        break;
    }
    case 29:
        if (animation->version >= 11) {
            result = func_00034850((KeySample *)&out->v10, (NibbleKeyTrack *)node->track, animation->frames, t,
                                   end);
        } else {
            func_000346A8((KeySample *)&out->v10, (ByteKeyTrack *)node->track, animation->frames, t);
            result = -1;
        }
        break;
    case 30:
    case 31:
        func_00034530((KeySample *)&out->v10, (ByteKeyTrack *)node->track, animation->frames, t);
        break;
    case 3:
        evalVectors((KeySample *)&out->v10, node->track, animation->frames, t);
        break;
    case 43:
    case 44:
    case 47:
        func_00035ED8((KeySample *)&out->v10, (KeyTrack *)node->track, animation->frames, t);
        break;
    case 4:
        func_00034E18((KeySample *)&out->v10, (KeyTrack *)node->track, animation->frames, t, end);
        break;
    case 48: {
        float *track = (float *)node->track;
        KeySample *value = (KeySample *)&out->v10;

        func_00034E18(value, (KeyTrack *)track, animation->frames, t, end);
        value->v4.f[0] = track[5];
        value->v4.f[1] = track[6];
        value->v4.f[2] = track[7];
        value->v4.f[3] = 1.0f;
        break;
    }
    case 12:
        evalFlags((KeySample *)&out->v10, node->track, animation->frames, t, end);
        break;
    case 9:
    case 38:
        func_00035A20((FlagSample *)&out->v10, (KeyTrack *)node->track, animation->frames, t, end);
        break;
    case 24:
        func_00034010((KeySample *)&out->v10, (KeyTrack *)node->track, animation->frames, t);
        break;
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
        func_00034248((KeySample *)&out->v10, (KeyTrack *)node->track, animation->frames, t);
        break;
    case 26:
        func_00035418((RotColorSample *)&out->v10, (ColorKeyTrack *)node->track, animation->frames, t);
        break;
    case 6:
    case 27:
    case 28:
        func_00035120((ColorSample *)&out->v10, (ColorKeyTrack *)node->track, animation->frames, t);
        break;
    case 33:
    case 34:
    case 35:
        func_00035710((ColorSample *)&out->v10, (PointColorKeyTrack *)node->track, animation->frames, t);
        break;
    case 7:
        func_00033B88((FlagSample *)&out->v10, (KeyTrack *)node->track, animation->frames, t, end);
        break;
    case 36: {
        int id = -1;

        if (animation->parentIds != 0)
            id = animation->parentIds[index];

        func_00035C78((IdSample *)&out->v10, (KeyTrack *)node->track, id, animation->frames, t, end);
        break;
    }
    case 37: {
        int id = -1;

        if (animation->parentIds != 0)
            id = animation->parentIds[index];

        evalRotation((IdSample *)&out->v10, node->track, id, animation->frames, t);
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
        func_00033DE0((KeySample *)&out->v10, (KeyTrack *)node->track, animation->frames, t);
        break;
    case 2: {
        unsigned char *track = node->track;
        PoseSample *value = (PoseSample *)&out->v10;

        func_00033B88((FlagSample *)value, (KeyTrack *)track, animation->frames, t, end);
        value->x30.i = blendModeOf((signed char)track[3]);
        break;
    }
    case 45:
        func_00034B30((FlagSample *)&out->v10, (KeyTrack *)node->track, animation->frames, t, end);
        break;
    }
    return result;
}

static inline void func_0003D508(int idx, Matrix *out, Skeleton *tree, Vec4 *quats, Vec4 *scale)
{
    Vec4 matrix[5];
    SkelNode *node = &tree->nodes[idx];
    int sibling = node->sibling;
    int child;
    float *q = (float *)((idx << 4) + (int)quats);
    float *p;
    float *m;

    iosPushCurrentMatrix();
    child = node->child;
    p = node->pos.f;
    MultiCurrentQuaternion(q);
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(q));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store((char *)(q), 15);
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
    }
#else
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)\n"
        "vmul.xyzw vf15, vf14, vf14\n"
        "vaddy.x vf15, vf15, vf15y\n"
        "vaddz.x vf15, vf15, vf15z\n"
        "vaddw.x vf15, vf15, vf15w\n"
        "vrsqrt Q, vf0w, vf15x\n"
        "vwaitq\n"
        "vmulq.xyzw vf15, vf14, Q\n"
        "sqc2 vf15, 0x0(%0)\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
        "lqc2 vf11, 0x0(%0)\n"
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
        : : "r"(q));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(matrix), 14);
        vu0_store((char *)(matrix) + 0x10, 15);
        vu0_store((char *)(matrix) + 0x20, 16);
    }
#else
    __asm__ __volatile__(
        "sqc2 vf14, 0x0(%0)\n"
        "sqc2 vf15, 0x10(%0)\n"
        "sqc2 vf16, 0x20(%0)\n"
        : : "r"(matrix) : "memory");
#endif
    vu0_clear(matrix[3].f);
    m = matrix[4].f;
    vu0_mul3(m, p, scale);
    m[3] = 1.0f;
    iosTransCurrentMatrix(m);
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix(out[idx].m[0]);
    if (child != -1)
        func_0003D508(child, out, tree, quats, scale);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003D508(sibling, out, tree, quats, scale);
}

/* GetMotionMatrix's node walk that also stores each node's rotation. The empty asms give the
 * out-of-line copy the Original's saved registers and load schedule. */
static inline void func_0003D300(int idx, Matrix *out, Vec4 *qout, Skeleton *tree, Vec4 *quats, Vec4 *scale)
{
    Vec4 matrix[5];
    SkelNode *node = &tree->nodes[idx];
    int sibling = node->sibling;
    int child;
    float *q = (float *)((idx << 4) + (int)quats);
    float *p;
    float *cq;
    float *oq;
    float *m;

    
    if (!__builtin_constant_p(idx))
        ASM_BARRIER("" : "+r"(qout) : "r"(q));
    PushQuaternion();
    iosPushCurrentMatrix();
    child = node->child;
    p = node->pos.f;
    
    if (!__builtin_constant_p(idx))
        ASM_BARRIER_VOLATILE("" : "+r"(q) : "r"(child), "r"(p));
    MultiCurrentQuaternion(q);
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(q));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store((char *)(q), 15);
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
    }
#else
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)\n"
        "vmul.xyzw vf15, vf14, vf14\n"
        "vaddy.x vf15, vf15, vf15y\n"
        "vaddz.x vf15, vf15, vf15z\n"
        "vaddw.x vf15, vf15, vf15w\n"
        "vrsqrt Q, vf0w, vf15x\n"
        "vwaitq\n"
        "vmulq.xyzw vf15, vf14, Q\n"
        "sqc2 vf15, 0x0(%0)\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
        "lqc2 vf11, 0x0(%0)\n"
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
        : : "r"(q));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(matrix), 14);
        vu0_store((char *)(matrix) + 0x10, 15);
        vu0_store((char *)(matrix) + 0x20, 16);
    }
#else
    __asm__ __volatile__(
        "sqc2 vf14, 0x0(%0)\n"
        "sqc2 vf15, 0x10(%0)\n"
        "sqc2 vf16, 0x20(%0)\n"
        : : "r"(matrix));
#endif
    vu0_clear(matrix[3].f);
    m = matrix[4].f;
    vu0_mul3(m, p, scale);
    m[3] = 1.0f;
    iosTransCurrentMatrix(m);
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix(out[idx].m[0]);
    cq = GetCurrentQuaternion();
    oq = (float *)((idx << 4) + (int)qout);
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(cq));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store((char *)(oq), 15);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)\n"
        "vmul.xyzw vf15, vf14, vf14\n"
        "vaddy.x vf15, vf15, vf15y\n"
        "vaddz.x vf15, vf15, vf15z\n"
        "vaddw.x vf15, vf15, vf15w\n"
        "vrsqrt Q, vf0w, vf15x\n"
        "vwaitq\n"
        "vmulq.xyzw vf15, vf14, Q\n"
        "sqc2 vf15, 0x0(%1)\n"
        : : "r"(cq), "r"(oq) : "memory");
#endif
    if (child != -1)
        func_0003D300(child, out, qout, tree, quats, scale);
    iosPopCurrentMatrix();
    PopQuaternion();
    if (sibling != -1)
        func_0003D300(sibling, out, qout, tree, quats, scale);
}

void GetMotionMatrix(Matrix *out, Vec4 *qout, Skeleton *tree, Vec4 *quats, float *trans, Vec4 *scale)
{
    SetCurrentQuaternion(IdentityQuaternion.f);
    iosUnitCurrentMatrix();
    iosTransCurrentMatrix(trans);
    if (qout != 0)
        func_0003D300(0, out, qout, tree, quats, scale);
    else
        func_0003D508(0, out, tree, quats, scale);
}

static inline void func_0003D828(int idx, Matrix *out, Skeleton *tree)
{
    Matrix cur;
    Matrix tmp;
    Vec4 trans;
    SkelNode *node = &tree->nodes[idx];
    float *q = node->rot.f;
    float *p = node->pos.f;
    int child;
    int sibling;
    float *ones = All1Vector.f;

    sibling = node->sibling;
    iosPushCurrentMatrix();
    child = node->child;
    MultiCurrentQuaternion(q);
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(q));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store((char *)(q), 15);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(q), "r"(q));
#endif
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
        vu0_store((char *)(&tmp), 14);
        vu0_store((char *)(&tmp) + 0x10, 15);
        vu0_store((char *)(&tmp) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(q), "r"(&tmp));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(tmp.m[3]), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(tmp.m[3]), "r"(tmp.m[3]));
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(p));
        vu0_load(6, (char *)(ones));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(&trans), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(p), "r"(ones), "r"(&trans), "r"(ones) : "memory");
#endif
    trans.f[3] = 1.0f;
    iosTransCurrentMatrix(trans.f);
    iosMulCurrentMatrixR(tmp.m[0]);
    iosGetCurrentMatrix(cur.m[0]);
    vu0_invert(out[idx].m[0], cur.m[0]);
    if (child != -1)
        func_0003D828(child, out, tree);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003D828(sibling, out, tree);
}

/* func_0003D828 inlined for node 0; its out-of-line copy is emitted later. */
void GetInitialInverseMatrix(Matrix *out, Skeleton *tree)
{
    SetCurrentQuaternion(IdentityQuaternion.f);
    iosUnitCurrentMatrix();
    func_0003D828(0, out, tree);
}

/* Sets the colour and matrix of one debug primitive; returns its radius on screen. */
static float func_00037088(int primitive, int mode, float radius, float length)
{
    float scale[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    memset(scale, 0, sizeof(scale));
    scale[2] = length;
    scale[0] = radius;
    scale[1] = radius;
    if (primitive == 2) {
        glColor4f(1.0f, 1.0f, 1.0f, 0.1f);
    } else if (mode != 0) {
        glColor4f(0.0f, 0.2f, 0.5f, 1.0f);
    } else {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
    iosGetCurrentMatrix(matrix);
    iosScaleMatrixV(matrix, matrix, scale);
    glLoadMatrixf((int)matrix);
    return GetScreenRadius(iosgluGetCameraContext(), matrix + 12, radius);
}

/* Walks the node tree, drawing each node with the callback and counting the ones drawn. It is inlined
 * twice into DebugDispMotion; separate ifs for the root and callback cases give the standalone copy
 * the Original's register order. */
static inline void func_0003DB80(int idx, Skeleton *model, char *mats, MotionNodeCallback cb, float a, void *ctx,
                                 int *count, float b)
{
    int off = idx * 0x40;
    SkelNode *node = (SkelNode *)((char *)model->nodes + off);
    int sibling = node->sibling;
    int child;

    iosPushCurrentMatrix();
    child = node->child;
    if (node->parent == -1)
        (*count)++;
    else if (PS2_CALL(cb, ctx, a, 0, node->pos.f[2] * b) != 0)
        (*count)++;
    iosSetCurrentMatrix(mats + off);
    if (child != -1)
        func_0003DB80(child, model, mats, cb, a, ctx, count, b);
    else
        PS2_CALL(cb, ctx, a, 1, node->pos.f[2] * b);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003DB80(sibling, model, mats, cb, a, ctx, count, b);
}

/* Draws the motion tree, then again with func_0003DB20 if not every node was drawn. */
void DebugDispMotion(Skeleton *o, char *mat, void *p2, float *f, float scale)
{
    int count = 0;

    iosUnitCurrentMatrix();
    glEnable(3);
    glEnable(7);
    glEnable(8);
    glBegin(1);
    glBlendFunc(5, 6);
    {
        MotionNodeCallback cb = (MotionNodeCallback)func_0003DA98;
        float fs = f[2];
        func_0003DB80(0, o, mat, cb, scale, p2, &count, fs);
    }
    glEnd();
    if (count != o->nodeCount) {
        float fs = f[2];
        func_0003DB80(0, o, mat, (MotionNodeCallback)func_0003DB20, scale, p2, &count, fs);
    }
    glDisable(8);
}

void InitDebugMotion(void *partition)
{
    B_00148A10[0] = iosgluCreateObject(partition);
    iosgluAddCylinderObject(B_00148A10[0], 0.01f, 0.01f, 3, 1, 1.0f);
    B_00148A10[1] = iosgluCreateObject(partition);
    iosgluAddCylinderObject(B_00148A10[1], 0.01f, 0.01f, 4, 1, 1.0f);
    B_00148A10[2] = iosgluCreateObject(partition);
    iosgluAddLineCylinderObject(B_00148A10[2], 0.01f, 0.01f, 4, 1, 1.0f);
}

/* "No motion resource address: %s", in Japanese (EUC-JP). */
#define NO_RESOURCE_MESSAGE                                                                   \
    "\xA5\xE2\xA1\xBC\xA5\xB7\xA5\xE7\xA5\xF3\xA4\xCE\xA5\xA2\xA5\xC9\xA5\xEC\xA5\xB9\xA4\xAC" \
    "NULL\xA4\xC7\xA4\xB9: %s\n"

static inline AnimHolder *animationData(AnimDefinition *definition)
{
    if (definition->animation == 0)
        iosJumpRecoverPoint(NO_RESOURCE_MESSAGE, definition->name);
    return definition->animation;
}

static inline AnimResource *animResource(unsigned int *reference)
{
    return animationData(resourceData(reference))->resource;
}

/* The motion flagged as the base of a blended motion, else its first. */
unsigned int *getBlendBaseMotion(unsigned int *blend)
{
    BlendEntry *first = dldEntry(blend);
    BlendEntry *entry = first;
    BlendTrack *motion;

    while ((motion = dldEntry(&entry->definition)) != 0) {
        if (entry->flags & 1)
            return &motion->animation;
        entry++;
    }
    return &((BlendTrack *)dldEntry(&first->definition))->animation;
}

unsigned int *getBlendLastMotion(unsigned int *blend)
{
    BlendEntry *entry = dldEntry(blend);

    for (;;) {
        if (dldEntry(&entry[1].definition) != 0)
            entry++;
        else
            break;
    }
    return &((BlendTrack *)dldEntry(&entry->definition))->animation;
}

#ifdef TARGET_PC
#define quatMulInto(a, b) do { \
    vu0_load(11, (char *)(a)); \
    vu0_load(12, (char *)(b)); \
    vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12)); \
    vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1)); \
    vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2)); \
    vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0)); \
    vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3)); \
    vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3)); \
    vu0_opmula(VF(12), VF(11)); \
    vu0_opmsub(&VF(16), VF(11), VF(12)); \
    vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15)); \
    vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16)); \
    vu0_store((char *)(b), 13); \
} while (0)
#else
#define quatMulInto(a, b) __asm__ __volatile__( \
    "lqc2 vf11, 0x0(%0)\n" \
    "lqc2 vf12, 0x0(%1)\n" \
    "vmul.xyzw vf13, vf11, vf12\n" \
    "vaddy.x vf13, vf13, vf13y\n" \
    "vaddz.x vf13, vf13, vf13z\n" \
    "vsubx.w vf13, vf13, vf13x\n" \
    "vmulw.xyz vf14, vf12, vf11w\n" \
    "vmulw.xyz vf15, vf11, vf12w\n" \
    "vopmula.xyz ACC, vf12, vf11\n" \
    "vopmsub.xyz vf16, vf11, vf12\n" \
    "vadd.xyz vf13, vf14, vf15\n" \
    "vadd.xyz vf13, vf13, vf16\n" \
    "sqc2 vf13, 0x0(%1)\n" \
    : : "r"(a), "r"(b) : "memory")
#endif

#define QROT "vaddw.xyz vf12, vf0, vf0w\n" \
             "lqc2 vf11, 0x0(%1)\n" \
             "vmr32.w vf14, vf0\n" \
             "vmr32.w vf15, vf0\n" \
             "vmr32.w vf16, vf0\n" \
             "vopmula.xyz ACC, vf11, vf12\n" \
             "vmadd.xyz vf11, vf0, vf0\n" \
             "vmadd.xyz vf10, vf11, vf12\n" \
             "vmul.xyz vf13, vf11, vf10\n" \
             "vopmula.xyz ACC, vf11, vf10\n" \
             "vmaddw.xyz vf15, vf10, vf11w\n" \
             "vmsubw.xyz vf16, vf10, vf11w\n" \
             "vopmula.xyz ACC, vf13, vf12\n" \
             "vmadd.xyz vf17, vf13, vf12\n" \
             "vopmula.xyz ACC, vf15, vf12\n" \
             "vmadd.xyz vf15, vf0, vf0\n" \
             "vsub.xyz vf14, vf12, vf17\n" \
             "vmove.yz vf17, vf14\n" \
             "vmove.y vf14, vf16\n" \
             "vmove.y vf16, vf15\n" \
             "vmove.y vf15, vf17\n" \
             "vmove.z vf14, vf15\n" \
             "vmove.z vf15, vf16\n" \
             "vmove.z vf16, vf17\n" \
             "vmulax.xyzw ACC, vf14, vf8x\n" \
             "vmadday.xyzw ACC, vf15, vf8y\n" \
             "vmaddaz.xyzw ACC, vf16, vf8z\n"

#ifdef TARGET_PC
#define quatRot(v, q) do { \
    vu0_load(8, (char *)(v)); \
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3)); \
    vu0_load(11, (char *)(q)); \
    vu0_mr32(&VF(14), VU0_W, VF(0)); \
    vu0_mr32(&VF(15), VU0_W, VF(0)); \
    vu0_mr32(&VF(16), VU0_W, VF(0)); \
    vu0_opmula(VF(11), VF(12)); \
    vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0)); \
    vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12)); \
    vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10)); \
    vu0_opmula(VF(11), VF(10)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_opmula(VF(13), VF(12)); \
    vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12)); \
    vu0_opmula(VF(15), VF(12)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0)); \
    vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17)); \
    vu0_move(&VF(17), 6, VF(14)); \
    vu0_move(&VF(14), VU0_Y, VF(16)); \
    vu0_move(&VF(16), VU0_Y, VF(15)); \
    vu0_move(&VF(15), VU0_Y, VF(17)); \
    vu0_move(&VF(14), VU0_Z, VF(15)); \
    vu0_move(&VF(15), VU0_Z, VF(16)); \
    vu0_move(&VF(16), VU0_Z, VF(17)); \
    vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0)); \
    vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1)); \
    vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2)); \
    vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3)); \
    vu0_store((char *)(v), 10); \
} while (0)
#else
#define quatRot(v, q) __asm__ __volatile__( \
    "lqc2 vf8, 0x0(%0)\n" \
    QROT \
    "vmaddw.xyzw vf10, vf0, vf8w\n" \
    "sqc2 vf10, 0x0(%0)\n" \
    : : "r"(v), "r"(q) : "memory")
#endif

#ifdef TARGET_PC
#define quatRotAdd(v, q, t) do { \
    vu0_load(8, (char *)(v)); \
    vu0_load(18, (char *)(t)); \
    vu0_move(&VF(18), VU0_W, VF(0)); \
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3)); \
    vu0_load(11, (char *)(q)); \
    vu0_mr32(&VF(14), VU0_W, VF(0)); \
    vu0_mr32(&VF(15), VU0_W, VF(0)); \
    vu0_mr32(&VF(16), VU0_W, VF(0)); \
    vu0_opmula(VF(11), VF(12)); \
    vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0)); \
    vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12)); \
    vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10)); \
    vu0_opmula(VF(11), VF(10)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_opmula(VF(13), VF(12)); \
    vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12)); \
    vu0_opmula(VF(15), VF(12)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0)); \
    vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17)); \
    vu0_move(&VF(17), 6, VF(14)); \
    vu0_move(&VF(14), VU0_Y, VF(16)); \
    vu0_move(&VF(16), VU0_Y, VF(15)); \
    vu0_move(&VF(15), VU0_Y, VF(17)); \
    vu0_move(&VF(14), VU0_Z, VF(15)); \
    vu0_move(&VF(15), VU0_Z, VF(16)); \
    vu0_move(&VF(16), VU0_Z, VF(17)); \
    vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0)); \
    vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1)); \
    vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2)); \
    vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3)); \
    vu0_store((char *)(v), 10); \
} while (0)
#else
#define quatRotAdd(v, q, t) __asm__ __volatile__( \
    "lqc2 vf8, 0x0(%0)\n" \
    "lqc2 vf18, 0x0(%2)\n" \
    "vmove.w vf18, vf0\n" \
    QROT \
    "vmaddw.xyzw vf10, vf18, vf8w\n" \
    "sqc2 vf10, 0x0(%0)\n" \
    : : "r"(v), "r"(q), "r"(t))
#endif

#ifdef TARGET_PC
#define vecAddXYZ(d, a) do { \
    vu0_load(5, (char *)(d)); \
    vu0_load(6, (char *)(a)); \
    vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6)); \
    vu0_store((char *)(d), 5); \
} while (0)
#else
#define vecAddXYZ(d, a) __asm__ __volatile__( \
    "lqc2 vf5, 0x0(%0)\n" \
    "lqc2 vf6, 0x0(%1)\n" \
    "vadd.xyz vf5, vf5, vf6\n" \
    "sqc2 vf5, 0x0(%0)\n" \
    : : "r"(d), "r"(a) : "memory")
#endif

/* An option node's pose with its parent chain applied. The pins on pp and t and the empty asm give
 * the Original's registers. */
int GetMotionDirectResourceNodeQuaternionPosFloatFrame(Vec4 *q, Vec4 *pos, Skeleton *cls, AnimResource *m,
                                                       int node, float frame)
{
    Vec4 buf;
    Vec4 qa;
    int parent;
    int i;
    int j;
    int k;
    Vec4 *pq;
    Vec4 pa;
    register Vec4 *pp REGPIN("$5");

    if (node > 0 && (node & 0x10000)) {
        node &= ~0x10000;
        parent = ((OptionNode *)((char *)cls->optionNodes + (node << 6)))->parent;
        i = findOptionNode(m, node);
        if (i >= 0) {
            func_00032E98((VecU *)q, (VecU *)pos, (VecU *)&buf, &m->options[i], m->frames, frame);
            if (parent >= 0) {
                Vec4 arr[m->nodeCount];
                sampleMotion(arr, m, m->nodeCount, frame);
                pq = &qa;
                j = parent;
                vu0_clear(pq);
                for (; j != -1; j = cls->nodes[j].parent)
                    quatMulInto((Vec4 *)((j << 4) + (int)arr), pq);
                k = parent;
                pa.q = ZeroPoint.q;
                pp = &pa;
                for (; k != -1; k = cls->nodes[k].parent) {
                    quatRot(pp, (Vec4 *)((k << 4) + (int)arr));
                    ASM_BARRIER_VOLATILE("");
                    vecAddXYZ(pp, &((SkelNode *)((k << 6) + (int)cls->nodes))->pos);
                }
                { register Vec4 *t REGPIN("$2") = &qa; quatRotAdd(pos, t, pp); }
                quatMulInto(&qa, q);
                return 1;
            }
        }
    }
    return 0;
}

AnimResource *GetAnimObjResource(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef)
        return animResource(h);
    if (dldObject(h)->type == &_BlendMotionDef)
        return animResource(getBlendLastMotion(h));
    return 0;
}

char *DebugGetAnimObjName(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef)
        return *(char **)dldEntry(h);
    if (dldObject(h)->type == &_BlendMotionDef)
        return *(char **)dldEntry(getBlendLastMotion(h));
    return 0;
}

/* The next start or end of an option node's boolean key ranges after `frame`, else the first's. */
float GetMotionOptionNodeNextSwitchFrameDirectResource(void *a, AnimResource *r, int id, float frame, int start)
{
    float result = -1.0f;
    int i = findOptionNode(r, id);
    MotionOption *e;
    void **p;

    if (i >= 0) {
    e = &r->options[i];
    p = &e->scale;
    if (p != 0)
    switch (e->scaleType) {
    case 0: {
        Key8 *k = *p, *q;
        int found = 0;
        for (q = k; q->len != 0; q++) {
            float v = start ? q->start : q->start + q->len;
            if (frame < v) {
                result = v;
                found = 1;
                break;
            }
        }
        if (!found)
            result = start ? k->start : k->start + k->len;
        break;
    }
    case 1: {
        Key16 *k = *p, *q;
        int found = 0;
        for (q = k; q->len != 0; q++) {
            float v = start ? q->start : q->start + q->len;
            if (frame < v) {
                result = v;
                found = 1;
                break;
            }
        }
        if (!found)
            result = start ? k->start : k->start + k->len;
        break;
    }
    case 2: {
        Key32 *k = *p, *q;
        int found = 0;
        for (q = k; q->len != 0; q++) {
            if (start) {
                if (frame < (float)q->start) {
                    result = q->start;
                    found = 1;
                    break;
                }
            } else {
                float v = (int)(q->start + q->len);
                if (frame < v) {
                    result = v;
                    found = 1;
                    break;
                }
            }
        }
        if (!found)
            result = start ? k->start : k->start + k->len;
        break;
    }
    }
    }
    return result;
}

float GetMotionOptionNodeNextSwitchFrame(void *a, unsigned int *h, int c, float f, int d)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return GetMotionOptionNodeNextSwitchFrameDirectResource(a, animResource(h), c, f, d);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionOptionNodeNextSwitchFrame(a, getBlendBaseMotion(h), c, f, d);
    }
    return 0.0f;
}

void GetMotionOptionNodeBooleanInfoFloatFrame(Bool3 *out, unsigned int *h, int node, float f0, float f1)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        BoolSample t;
        AnimResource *res = animResource(h);
        func_00033B88((FlagSample *)&t, (KeyTrack *)&res->options[node], res->frames, f0, f1);
        *out = t.b;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        GetMotionOptionNodeBooleanInfoFloatFrame(out, getBlendLastMotion(h), node, f0, f1);
    }
}

int GetMotionNbOptionNodes(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return animResource(h)->optionCount;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionNbOptionNodes(getBlendLastMotion(h));
    }
    return -1;
}

int GetMotionOptionNodePhysicalId(unsigned int *h, int id)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return findOptionNode(animResource(h), id);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionOptionNodePhysicalId(getBlendLastMotion(h), id);
    }
    return -1;
}

int GetMotionVersion(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return animResource(h)->version;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionVersion(getBlendLastMotion(h));
    }
    return -1;
}

int GetMotionResourceOriginalFrames(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return animResource(h)->frames;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionResourceOriginalFrames(getBlendBaseMotion(h));
    }
    return 0;
}

/* animationData that keeps the reloaded pointer, as GetMotionStretchRatio needs. */
static inline AnimHolder *animationDataReload(AnimDefinition *definition)
{
    AnimHolder *animation = definition->animation;

    if (animation == 0) {
        iosJumpRecoverPoint(NO_RESOURCE_MESSAGE, definition->name);
        animation = definition->animation;
    }
    ASM_BARRIER("" : : : "$4");
    return animation;
}

static inline char *resourceData2(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    DldModule *module;

    if (offset)
        module = *(DldModule **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        return module->data + ((*reference >> 18) & 0xFFF) * module->type->stride;
    }
    return 0;
}

static inline unsigned int *blendBaseMotion(unsigned int *reference)
{
    return (unsigned int *)(resourceData2((unsigned int *)resourceData(reference)) + 0x50);
}

/* The playback stretch: bits 20-31 of the resource's second word as 4.12 fixed point, 0 meaning 1.
 * The pins, clobber and empty asms reproduce the Original's reload and unsigned conversion. */
float GetMotionStretchRatio(unsigned int *h)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        register AnimResource *motion REGPIN("$3") = animationDataReload(resourceData(h))->resource;
        float r = 1.0f;
        register unsigned int word REGPIN("$4") = *(unsigned int *)&motion->frames;
        unsigned int s = word >> 20;
        ASM_BARRIER("" : "+r"(s));
        if (s != 0) {
            r = (float)s * (1.0f / 4096.0f);
        }
        return r;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionStretchRatio(blendBaseMotion(h));
    }
    return 0.0f;
}

static inline void trsLoop(Vec4 *out, ObjectAnimation *src, int frame, int count)
{
    struct { Vec4 s, t, r, q; } trs;
    ObjectFrame anim;
    int i;

    if (count > 0) {
        float ff = (float)frame;

        i = 0;
        do {
            GetObjectAnimationFloatFrame(&anim, src, i, ff, ff);
            GetTRS_Onake_From_ObjectAnimation(&anim, &trs.s, &trs.t, &trs.r, &trs.q);
            out[i].q = trs.t.q;
        } while (++i < count);
    }
}

/* Every node's rotation at an integer frame. src is pinned to $s3, and the empty asm after the
 * trsLoop call keeps i = 0 in its blez delay slot. */
void GetMotionIntFrame(Vec4 *out, unsigned int *ref, int frame, int count)
{
    if (dldObject(ref)->type == &_AnimObjDef) {
        register AnimResource *src REGPIN("$19") = animResource(ref);
        int i;

        if (src->nodeTypes != 0) {
            if (count != src->nodeCount && src->nodeCount < count) {
                count = src->nodeCount;
            }
            for (i = 0; i < count; i++) {
                func_00031438(out + i, src->nodeTypes[i], src->nodeData[i], frame);
            }
        } else {
            trsLoop(out, (ObjectAnimation *)src, frame, count);
            ASM_BARRIER_VOLATILE("");
        }
    }
}

int GetMotionRootIntFrame(Vec4 *a, unsigned int *h, int frame)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        /* int-typed call of the void function: the Original tail-calls it */
#ifdef TARGET_PC
        return (((void (*)(Vec4 *, AnimResource *, int))func_00031DB8)(a, animResource(h), frame), 0);
#else
        return ((int (*)(Vec4 *, AnimResource *, int))func_00031DB8)(a, animResource(h), frame);
#endif
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        GetMotionRootIntFrame(a, getBlendBaseMotion(h), frame);
    }
}

int GetMotionOptionNodeIntFrame(void *a0, float *out, void *a2, unsigned int *ref, int node, int frame)
{
    if (dldObject(ref)->type == &_AnimObjDef) {
        MotionOption *e = (MotionOption *)(node * 16 + (int)animResource(ref)->options);
        float *p = e->pos;

        if (p != 0) {
            unsigned char t = e->posType;
            out[3] = 1.0f;
            if (t != 0) {
                if (t != 2) {
                float *q = p + frame * 3;

                out[0] = q[0];
                out[1] = q[1];
                out[2] = q[2];
                } else {
                short *h = (short *)((QuantTrack3 *)p)->keys + frame * 3;

                out[0] = (float)h[0] * p[1] * (1.0f / 32767.0f) + p[0];
                ASM_BARRIER_VOLATILE("" ::: "memory");
                out[1] = (float)h[1] * p[3] * (1.0f / 32767.0f) + p[2];
                ASM_BARRIER_VOLATILE("" ::: "memory");
                out[2] = (float)h[2] * p[5] * (1.0f / 32767.0f) + p[4];
                }
            } else {
                out[0] = p[0];
                out[1] = p[1];
                out[2] = p[2];
            }
        }
        if (e->rot != 0)
            func_00031438(a0, e->rotType, e->rot, frame);
        if (e->scale != 0)
            func_00032B78(a2, e->scaleType, e->scale, frame);
    }
}

/* The root position at a float frame. The empty asm on p makes the lerp rebuild &v1. */
void GetMotionRootFloatFrame(Vec4 *out, unsigned int *h, float frame)
{
    AnimHolder **animp;
    if (dldObject(h)->type == &_AnimObjDef) {
        AnimDefinition *def = resourceData(h);
        int i, next;
        AnimResource *res;
        Vec4 v0, v1;
        if (def->animation == 0)
            iosJumpRecoverPoint(NO_RESOURCE_MESSAGE, def->name);
        i = (int)frame;
        res = (*(animp = &def->animation))->resource;
        next = i + 1;
        frame -= (float)i;
        if (frame == 0.0f) {
            func_00031DB8(out, res, i);
        } else {
            func_00031DB8(&v0, res, i);
            { Vec4 *p = &v1; func_00031DB8(p, res, next); ASM_BARRIER("" : "+r"(p)); }
            vu0_lerp3(out, &v1, &v0, frame);
        }
        out->f[3] = 1.0f;
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        GetMotionRootFloatFrame(out, getBlendBaseMotion(h), frame);
    }
}

int GetMotionRootDirInfo(Vec4 *a, unsigned int *h, float f)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return func_00032188(a, animResource(h), f);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionRootDirInfo(a, getBlendBaseMotion(h), f);
    }
    return 0;
}

int GetMotionGazeDirInfo(Vec4 *a, unsigned int *h, float f)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return func_00032478(a, animResource(h), f);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionGazeDirInfo(a, getBlendBaseMotion(h), f);
    }
    return 0;
}

int GetMotionColSphereInfo(float *a, unsigned int *h, float f)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        return func_00032780(a, animResource(h), f);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionColSphereInfo(a, getBlendBaseMotion(h), f);
    }
    return 0;
}

static inline float wrapLoopFrame(AnimResource *motion, float frame)
{
    if (motion->frames == 1) {
        frame -= (float)(int)frame;
    } else {
        int last = motion->frames - 1;

        frame -= (float)(last * (int)(frame / (float)last));
    }
    return frame;
}

static inline AnimResource *blendResource(unsigned int *reference)
{
    AnimDefinition *definition = dldEntry(reference);

    if (definition->animation == 0)
        iosJumpRecoverPoint(NO_RESOURCE_MESSAGE, definition->name);
    return definition->animation->resource;
}

static inline float motionScale(AnimResource *motion)
{
    unsigned int bits = *(unsigned int *)&motion->frames;

    bits >>= 20;
    return bits != 0 ? (float)bits * 0.000244140625f : 1.0f;
}

static inline void blendMotion(Vec4 *output, AnimResource *motion, int focus, Skeleton *tree, Vec4 *twist,
                               float frame)
{
    float t = wrapLoopFrame(motion, frame);
    int frame0 = (int)t;
    int frame1 = frame0 + 1;
    float u = t - (float)frame0;
    int branch;
    int left;
    int right;

    func_00032940(&output[focus], motion, focus, frame0, frame1, u);
    if (twist != 0 && tree->nodes[focus].parent < 0)
        vu0_quatMul(&output[focus], twist, &output[focus]);
    branch = tree->nodes[focus].child;
    left = tree->nodes[branch].sibling;
    right = tree->nodes[branch].child;
    if (left != -1)
        func_0003D220(output, motion, tree, left, frame0, frame1, u);
    if (right != -1)
        func_0003D220(output, motion, tree, right, frame0, frame1, u);
    func_00032940(&output[branch], motion, branch, frame0, frame1, u);
}

/* Blends a list of motions onto a skeleton: the first drives every node, each later one the
 * branch below its focus node. */
static void func_00039858(Vec4 *output, BlendEntry *entry, float frame, Skeleton *tree)
{
    Vec4 twist;
    float rate = 1.0f;
    int i = 0;

    while (1) {
        BlendTrack *track = dldEntry(&entry->definition);
        AnimResource *motion;
        int focus;

        if (track == 0)
            break;
        motion = blendResource(&track->animation);
        focus = GetSkeletonFocusNode(&entry->focus);
        if (i == 0) {
            sampleMotion(output, motion, tree->nodeCount, frame);
            rate = track->frames != 0 ? 1.0f / (float)track->frames : 0.0f;
            rate /= motionScale(motion);
            if (func_00032478(&twist, motion, frame) == 0) {
                vu0_clear(&twist);
            }
        } else {
            float scale = motionScale(motion);

            blendMotion(output, motion, focus, tree, (entry->flags >> 1) & 1 ? &twist : 0,
                        frame * (float)track->frames * rate * scale);
        }
        i++;
        entry++;
    }
}

/* Every node's rotation at a frame of an animation or blended motion. */
void GetMotionFloatFrame(Vec4 *output, unsigned int *reference, Skeleton *tree, float frame)
{
    if (dldObject(reference)->type == &_AnimObjDef) {
        sampleMotion(output, blendResource(reference), tree->nodeCount, frame);
    } else if (dldObject(reference)->type == &_BlendMotionDef) {
        
        do {
            func_00039858(output, dldEntry(reference), frame, tree);
        } while (0);
    }
}

/* An NS rotation track between keys i0 and i1. */
static void func_00039FA8(void *out, NsKeys *trk, int i0, int i1, float frac)
{
    Vec4 v[2];
    Vec4 tmp[1];
    union { float f; int i; } d[2];

    if (frac == 0.0f) {
        getRot(out, (trk->types >> 8) & 0xFF, &trk->rot, i0);
    } else if (frac < 0.5f) {
        getRot(&v[0], (trk->types >> 8) & 0xFF, &trk->rot, i0);
        getRot(&v[1], (trk->types >> 8) & 0xFF, &trk->rot, i1);
        tmp[0].q = v[0].q;
        d[0].f = vu0_dot4(&v[1], tmp);
        if (d[0].i < 0)
            vu0_mulBy4(tmp, -1.0f);
        vu0_lerp4(out, &v[1], tmp, frac);
    } else {
        getRot(&v[0], (trk->types >> 8) & 0xFF, &trk->rot, i0);
        getRot(&v[1], (trk->types >> 8) & 0xFF, &trk->rot, i1);
        tmp[0].q = v[0].q;
        d[1].f = vu0_dot4(&v[1], tmp);
        if (d[1].i < 0)
            vu0_mulBy4(tmp, -1.0f);
        vu0_lerp4(out, &v[1], tmp, frac);
    }
}

#define FETCH_NS(o, i)                                                                  \
    do {                                                                                \
        int type = (h->types >> 16) & 0xFF;                                             \
        void *data = h->pos;                                                            \
        if (data) {                                                                     \
            (o)->f[3] = 1.0f;                                                           \
            FETCH_XYZ(o, i);                                                            \
        }                                                                               \
    } while (0)
#define FETCH_XYZ(o, i)                                                                 \
    if (type != 0) {                                                                    \
        if (type != 2) {                                                                \
            float *fv = (float *)data + (i) * 3;                                        \
            (o)->f[0] = fv[0];                                                          \
            (o)->f[1] = fv[1];                                                          \
            (o)->f[2] = fv[2];                                                          \
        } else {                                                                        \
            QuantTrack3 *p = data;                                                      \
            short *s = (short *)p->keys + (i) * 3;                                      \
            (o)->f[0] = s[0] * p->scale0 * (1.0f / 32767.0f) + p->base0;                \
            (o)->f[1] = s[1] * p->scale1 * (1.0f / 32767.0f) + p->base1;                \
            (o)->f[2] = s[2] * p->scale2 * (1.0f / 32767.0f) + p->base2;                \
        }                                                                               \
    } else {                                                                            \
        float *c = data;                                                                \
        (o)->f[0] = c[0];                                                               \
        (o)->f[1] = c[1];                                                               \
        (o)->f[2] = c[2];                                                               \
    }

/* An NS position track at a float frame. */
static void func_0003A168(VecU *out, NsKeys *h, float t)
{
    int i0 = (int)t;
    float frac = t - (float)i0;
    int i1 = i0 + 1;
    if (frac == 0.0f) { FETCH_NS(out, i0); }
    else { VecU v[2]; FETCH_NS(&v[0], i0); FETCH_NS(&v[1], i1);
        vu0_lerp3(out, &v[1], &v[0], frac); }
    out->f[3] = 1.0f;
}

/* Raw position for type 0, quantized for 2, else float triples. */
static inline void getPos(VecU *o, int fmt, QuantTrack3 *p, int i)
{
    if (p != 0) {
        o->f[3] = 1.0f;
        switch (fmt) {
        default: {
            float *f = (float *)p + i * 3;
            o->f[0] = f[0];
            o->f[1] = f[1];
            o->f[2] = f[2];
            break;
        }
        case 2: {
            short *q = (short *)p->keys + i * 3;
            o->f[0] = q[0] * p->scale0 * (1.0f / 32767.0f) + p->base0;
            o->f[1] = q[1] * p->scale1 * (1.0f / 32767.0f) + p->base1;
            o->f[2] = q[2] * p->scale2 * (1.0f / 32767.0f) + p->base2;
            break;
        }
        case 0: {
            o->f[0] = ((float *)p)[0];
            o->f[1] = ((float *)p)[1];
            o->f[2] = ((float *)p)[2];
            break;
        }
        }
    }
}

/* The root's offset over a span: the current position minus the sampled one, corrected by the
 * track's first and last keys when the span wrapped. */
static void func_0003A4A8(VecU *out, VecU *cur, NsKeys *trk, float t, float r, int n)
{
    VecU base;
    VecU first;
    VecU last;
    VecU d;
    VecU e;

    func_0003A168(&base, trk, r);
    if (r <= t) {
        vu0_sub3(out, cur, &base);
        return;
    }
    getPos(&first, (trk->types >> 16) & 0xFF, trk->pos, 0);
    getPos(&last, (trk->types >> 16) & 0xFF, trk->pos, n - 1);
    vu0_sub4(&d, &last, &base);
    vu0_sub4(&e, cur, &first);
    vu0_add4(out, &d, &e);
}

void GetTRS_Onake_From_ObjectAnimation(ObjectFrame *t, Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *d)
{
    switch (t->type) {
    case 1:
    case 5:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->f40;
        break;
    case 2:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 45:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->f50;
        break;
    case 11:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 3:
        a->q = t->v10.q;
        vu0_clear(b);
        c->q = t->v20.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 10:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 4:
    case 48:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 7:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 12:
        a->q = t->v10.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(b), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(b) : "memory");
#endif
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 6:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    case 9:
    case 38:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = All1Vector.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 14:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 15:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 16:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 18:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 19:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 20:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 21:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 17:
    case 32:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 22:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 23:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 24:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 25:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->q = t->v30.q;
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        break;
    case 26:
        b->q = t->v10.q;
        c->f[1] = t->v20.f[0];
        c->f[3] = t->v20.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v20.f[3];
        d->f[1] = t->v30.f[0];
        break;
    case 27:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    case 28:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    case 33:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    case 34:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    case 35:
        a->q = t->v10.q;
        b->q = t->v20.q;
        c->f[0] = t->v30.f[1];
        c->f[1] = t->v30.f[0];
        c->f[3] = t->v30.f[2];
#ifdef TARGET_PC
        {
            __builtin_memset((char *)(d), 0, 16);
        }
#else
        __asm__ __volatile__("sq $0, 0(%0)" : : "r"(d) : "memory");
#endif
        d->f[0] = t->v30.f[3];
        d->f[1] = t->f40;
        break;
    }
}

/* A vector the dot product can be read from as an int. */
typedef union {
    s128 q;
    float f[4];
    int i[4];
} DotVec;

/* Blends a sampled node towards v1..v4. The declaration order and pins give the Original's stack
 * slots and saved registers; listing v1 twice in the first blend fixes its register. */
void InterPOrObjectAnimation(ObjectFrame *obj, Vec4 *v1_, Vec4 *v2, Vec4 *v3, Vec4 *v4, float t)
{
    register Vec4 *v1 REGPIN("$16") = v1_;
    Vec4 ba, bb, bc, bd, be;
    DotVec bf;
    float dot;
    register Vec4 *pbb REGPIN("$17") = &bb;
    register Vec4 *pbc REGPIN("$20") = &bc;
    register Vec4 *pbd REGPIN("$21") = &bd;

    GetTRS_Onake_From_ObjectAnimation(obj, &ba, &bb, &bc, &bd);
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(v1));
        vu0_load(6, (char *)(&ba));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(&ba), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v1), "r"(&ba), "r"(&ba), "r"(v1) : "$8", "memory");
#endif
    be.q = bb.q;
    dot = vu0_dot4(v2, &be);
    bf.f[0] = dot;
    if (bf.i[0] < 0) {
#ifdef TARGET_PC
        {
            int g2[4] = {0};
            { float t_ = (-1.0f);
            __builtin_memcpy(g2, &t_, 4);
            }
            vu0_load(5, (char *)(&be));
            VF(6) = vu0_bits(g2, 16);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(&be), 5);
        }
#else
        __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n" "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&be), "f"(-1.0f) : "$2", "memory");
#endif
    }
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(v2));
        vu0_load(6, (char *)(&be));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(pbb), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v2), "r"(&be), "r"(pbb) : "$8", "memory");
#endif
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(v3));
        vu0_load(6, (char *)(pbc));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(pbc), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v3), "r"(pbc), "r"(pbc) : "$8", "memory");
#endif
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(v4));
        vu0_load(6, (char *)(pbd));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(pbd), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v4), "r"(pbd), "r"(pbd) : "$8", "memory");
#endif
    switch (obj->type - 1) {
    case 0: case 4:
        obj->v10.q = ba.q;
        obj->v20.q = bb.q;
        obj->v30.q = bc.q;
        obj->f40 = bd.f[0];
        break;
    case 44:
        obj->v10.q = ba.q;
        obj->v20.q = bb.q;
        obj->f50 = bd.f[0];
        break;
    case 2:
        obj->v10.q = ba.q;
        obj->v20.q = bc.q;
        break;
    case 11:
        obj->v10.q = ba.q;
        break;
    case 1: case 6: case 8: case 10: case 37:
        obj->v10.q = ba.q;
        obj->v20.q = bb.q;
        break;
    case 3: case 9: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 31: case 47:
        obj->v10.q = ba.q;
        obj->v20.q = bb.q;
        obj->v30.q = bc.q;
        break;
    case 25:
        obj->v10.q = bb.q;
        obj->v20.f[0] = bc.f[1];
        obj->v20.f[2] = bc.f[3];
        obj->v20.f[3] = bd.f[0];
        obj->v30.f[0] = bd.f[1];
        break;
    case 5: case 26: case 27: case 32: case 33: case 34:
        obj->v10.q = ba.q;
        obj->v20.q = bb.q;
        obj->v30.f[1] = bc.f[0];
        obj->v30.f[0] = bc.f[1];
        obj->v30.f[2] = bc.f[3];
        obj->v30.f[3] = bd.f[0];
        obj->f40 = bd.f[1];
        break;
    default:
        break;
    }
}

void SetTRS_Onake_From_ObjectAnimation(ObjectFrame *t, Vec4 *a, Vec4 *b, Vec4 *c, float *d)
{
    switch (t->type) {
    case 1:
    case 5:
        t->v10.q = a->q;
        t->v10.q = b->q;
        t->v30.q = c->q;
        t->f40 = d[0];
        break;
    case 45:
        t->v10.q = a->q;
        t->v20.q = b->q;
        t->f50 = d[0];
        break;
    case 3:
        t->v10.q = a->q;
        t->v20.q = c->q;
        break;
    case 12:
        t->v10.q = a->q;
        break;
    case 2:
    case 7:
    case 9:
    case 11:
    case 38:
        t->v10.q = a->q;
        t->v20.q = b->q;
        break;
    case 4:
    case 10:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 32:
    case 48:
        t->v10.q = a->q;
        t->v20.q = b->q;
        t->v30.q = c->q;
        break;
    case 26:
        t->v10.q = b->q;
        t->v20.f[0] = c->f[1];
        t->v20.f[2] = c->f[3];
        t->v20.f[3] = d[0];
        t->v30.f[0] = d[1];
        break;
    case 6:
    case 27:
    case 28:
    case 33:
    case 34:
    case 35:
        t->v10.q = a->q;
        t->v20.q = b->q;
        t->v30.f[1] = c->f[0];
        t->v30.f[0] = c->f[1];
        t->v30.f[2] = c->f[3];
        t->v30.f[3] = d[0];
        t->f40 = d[1];
        break;
    }
}

static inline void wrapFrame(float *frame, int limit)
{
    float end = (float)limit;
    if (limit == 0)
        *frame = 0.0f;
    else if (limit < 0)
        *frame = 0.0f;
    else {
        float current = *frame;
        if (end < current) {
            float next;
            do {
                next = current - end;
                current = next;
            } while (end < next);
            *frame = next;
        }
    }
}

static inline int reachedEnd(float end, float current)
{
    int reached = 1;
    if (!(end <= current))
        reached = 0;
    return reached;
}

int GetMotionFrameDirectResource(float *frame, float *total,
                                AnimResource *resource,
                                float step, float scale)
{
    float delta = scale * step;
    int limit = resource->frames - 1;
    int result = 0;
    *frame += delta;
    *total += delta;
    if (reachedEnd((float)limit, *frame)) {
        wrapFrame(frame, limit);
        result = 1;
    }
    return result;
}

void GetMotionOptionNodeFloatFrameDirectResource(void *a, void *b, void *c, AnimResource *motion, int node,
                                                 float frame)
{
    func_00032E98(a, b, c, &motion->options[node], motion->frames, frame);
}

int GetMotionOptionNodeParentId(Skeleton *tree, int node)
{
    return ((OptionNode *)((int)tree->optionNodes + (node << 6)))->parent;
}

int GetMotionResourceFrames(unsigned int *reference)
{
    return GetMotionResourceOriginalFrames(reference) - 1;
}

void GetMotionNodeQuaternionPosToolCoord(Vec4 *q, Vec4 *pos, int id, int node, int toolCoordinates)
{
    func_00031210(q, pos, 0, id, node, toolCoordinates);
}

void GetMotionNodeQuaternionPos(Vec4 *q, Vec4 *pos, int id, int node, int toolCoordinates)
{
    func_00031210(q, pos, 0, id, node, toolCoordinates);
    ExchangeLWQuaternion(q, q);
}

void GetMotionNodePos(Vec4 *pos, int id, int node, int toolCoordinates)
{
    Vec4 quaternion;

    func_00031210(&quaternion, pos, 0, id, node, toolCoordinates);
}

void GetMotionNodeGeoToolCoord(Vec4 *q, Vec4 *pos, Vec4 *scale, int id, int node, int toolCoordinates)
{
    func_00031210(q, pos, scale, id, node, toolCoordinates);
}

int GetMotionNodeIntFrameDirectResource(void *out, AnimResource *motion, int node, int frame)
{
    return func_00031438(out, motion->nodeTypes[node], motion->nodeData[node], frame);
}

/* selector[1] is read before the limit test, and the empty asm keeps the call from being a tail call. */
static inline void limitCaribration(Vec4 *output, AnimResource *motion, int *selector, float frame)
{
    short limit = motion->frames;
    int sel = selector[1];
    if ((float)limit <= frame) {
        func_0003CF68(output, motion, limit, sel);
    } else {
        GetMotionFloatFrameNoCaribration(output, motion, frame, sel);
        ASM_BARRIER_VOLATILE("");
    }
}

void GetMotionFloatFrameWithLimitCaribration(Vec4 *output, unsigned int *h, int *selector, float frame)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        limitCaribration(output, animResource(h), selector, frame);
    }
}

int GetMotionOptionNodeFloatFrame(void *a, void *b, void *c, unsigned int *h, int node, float frame)
{
    if (dldObject(h)->type == &_AnimObjDef) {
        AnimResource *m = getAnimObjResource(h);
        func_00032E98(a, b, c, &m->options[node], m->frames, frame);
    } else if (dldObject(h)->type == &_BlendMotionDef) {
        return GetMotionOptionNodeFloatFrame(a, b, c, getBlendLastMotion(h), node, frame);
    }
}

int GetObjectAnimationParentNodeId(ObjectAnimation *animation, int node)
{
    int *ids = animation->parentIds;

    if (ids == 0) {
        return -1;
    }
    return ids[node];
}

static inline void vecScale(float *v, float s)
{
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        { float t_ = (s);
        __builtin_memcpy(g2, &t_, 4);
        }
        vu0_load(5, (char *)(v));
        VF(6) = vu0_bits(g2, 16);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(v), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$2", "memory");
#endif
}

/* The root's motion from prevFrame to frame, scaled. */
void GetMotionRootInfo(float *pos, float *delta, unsigned int *motion, float frame, float prevFrame, float scale)
{
    s128 prev;
    s128 first;
    s128 last;
    s128 tail;
    s128 head;

    GetMotionRootFloatFrame((Vec4 *)pos, motion, frame);
    GetMotionRootFloatFrame((Vec4 *)&prev, motion, prevFrame);
    if (prevFrame <= frame) {
        vu0_sub3(delta, pos, &prev);
    } else {
        ((RootIntCall)GetMotionRootIntFrame)((Vec4 *)&first, motion, 0);
        ((RootIntCall)GetMotionRootIntFrame)((Vec4 *)&last, motion, GetMotionResourceFrames(motion));
        vu0_sub4(&tail, &last, &prev);
        vu0_sub4(&head, pos, &first);
        vu0_add4(delta, &tail, &head);
    }
    vecScale(delta, scale);
    delta[3] = 0.0f;
}

static inline void rootDelta(float *delta, float *pos, unsigned int *motion, float frame, float prevFrame)
{
    s128 prev;
    s128 first;
    s128 last;
    s128 tail;
    s128 head;

    GetMotionRootFloatFrame((Vec4 *)&prev, motion, prevFrame);
    if (prevFrame <= frame) {
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(pos));
            vu0_load(6, (char *)(&prev));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(delta), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(delta), "r"(pos), "r"(&prev) : "memory");
#endif
    } else {
        ((RootIntCall)GetMotionRootIntFrame)((Vec4 *)&first, motion, 0);
        ((RootIntCall)GetMotionRootIntFrame)((Vec4 *)&last, motion, GetMotionResourceFrames(motion));
        vu0_sub4(&tail, &last, &prev);
        vu0_sub4(&head, pos, &first);
        vu0_add4(delta, &tail, &head);
    }
}

static inline void quatRows(s128 *out, float *quat, s128 *r1, s128 *r2)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%3)\n"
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
                         "sqc2 vf14, 0x0(%2)\n"
                         "sqc2 vf15, 0x10(%2)\n"
                         "sqc2 vf16, 0x20(%2)\n"
                         : "=m"(*r1), "=m"(*r2) : "r"(out), "r"(quat));
#endif
}

static inline void setQuat(float *quat)
{
#ifdef TARGET_PC
    /* One matrix: the rows are written and read through the first, and only
     * the PS2 build's locals are sure to be adjacent. */
    s128 m[4];
#define m0 m[0]
#define m1 m[1]
#define m2 m[2]
#define m3 m[3]
#else
    s128 m0, m1, m2, m3;
#endif

    quatRows(&m0, quat, &m1, &m2);
#ifdef TARGET_PC
    {
        vu0_store((char *)(&m3), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m3));
#endif
    iosSetCurrentMatrix(&m0);
#ifdef TARGET_PC
#undef m0
#undef m1
#undef m2
#undef m3
#endif
}

/* m0's root motion plus m1's rotated by quat, scaled; pos gets m0's root position. The pins on mm
 * and pp are unused but steer m0 to $s1 and pos to $s2. */
void GetMotionRootShiftInfo(float *pos, float *delta, unsigned int *m0, unsigned int *m1, float frame0,
                            float prev0, float frame1,
                            float prev1, float scale, float *quat)
{
    float pos2[4] __attribute__((aligned(16)));
    float delta2[4] __attribute__((aligned(16)));
    
    register unsigned int *mm REGPIN("$17") = m0;
    register float *pp REGPIN("$18") = pos;

    GetMotionRootFloatFrame((Vec4 *)pos, m0, frame0);
    rootDelta(delta, pos, m0, frame0, prev0);
    GetMotionRootFloatFrame((Vec4 *)pos2, m1, frame1);
    rootDelta(delta2, pos2, m1, frame1, prev1);
    setQuat(quat);
    iosApplyCurrentMatrix(pos2, pos2);
    iosApplyCurrentMatrix(delta2, delta2);
    delta2[3] = 0.0f;
    pos2[3] = 1.0f;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(delta));
        vu0_load(6, (char *)(delta2));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(delta), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(delta), "r"(delta2) : "memory");
#endif
    vecScale(delta, scale);
    delta[3] = 0.0f;
}

int GetMotionFrame(float *frame, float *total, unsigned int *reference,
                   float step, float scale)
{
    int limit = GetMotionResourceFrames(reference);
    float delta = scale * step;
    int result = 0;
    *frame += delta;
    *total += delta;
    if (reachedEnd((float)limit, *frame)) {
        wrapFrame(frame, limit);
        result = 1;
    }
    return result;
}

int GetMotionFrameWithOutsideLimit(float *frame, float *total, int limit,
                                   float step, float scale)
{
    float delta = scale * step;
    int result = 0;
    *frame += delta;
    *total += delta;
    if (reachedEnd((float)limit, *frame)) {
        wrapFrame(frame, limit);
        result = 1;
    }
    return result;
}

static inline void quatToRows(float *out, float *q)
{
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
        "lqc2 vf11, 0x0(%0)\n"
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
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        ".set reorder\n"
        : : "r"(q), "r"(out));
#endif
}

/* func_0003D6C8 inlined for the root; the pin and empty asm keep idx in $s1. */
static inline void nodeStep(int idx, Vec4 *pos, Skeleton *tree, Vec4 *quats)
{
    Vec4 matrix[4];
    register int ix REGPIN("$17") = idx;
    Vec4 *dst = pos;
    SkelNode *node = &tree->nodes[idx];
    int left = node->sibling;
    int right;
    float *out;

    ASM_BARRIER("" : "+r"(ix));
    iosPushCurrentMatrix();
    right = node->child;
    iosTransCurrentMatrix(node->pos.f);
    quatToRows(matrix[0].f, quats[idx].f);
    out = matrix[3].f;
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(out) : "memory");
#endif
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix(matrix[0].f);
    dst[ix].q = matrix[3].q;
    if (right != -1)
        func_0003D6C8(right, pos, tree, quats);
    iosPopCurrentMatrix();
    if (left != -1)
        func_0003D6C8(left, pos, tree, quats);
}

void GetMotionBasePos(Vec4 *pos, float *base, Skeleton *tree, Vec4 *quats)
{
    iosUnitCurrentMatrix();
    iosTransCurrentMatrix(base);
    nodeStep(0, pos, tree, quats);
}

static inline void RotVec(s128 *v, s128 *q)
{
#ifdef TARGET_PC
        {
            vu0_load(8, (char *)(v));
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
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
            vu0_store((char *)(v), 10);
        }
#else
        __asm__ __volatile__(".set noreorder\n"
            "lqc2 vf8, 0x0(%0)\n"
            "vaddw.xyz vf12, vf0, vf0w\n"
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
            "vmulax.xyzw ACC, vf14, vf8x\n"
            "vmadday.xyzw ACC, vf15, vf8y\n"
            "vmaddaz.xyzw ACC, vf16, vf8z\n"
            "vmaddw.xyzw vf10, vf0, vf8w\n"
            "sqc2 vf10, 0x0(%0)\n"
            ".set reorder\n"
            : : "r"(v), "r"(q) : "memory");
#endif
}

static inline void AddVec(s128 *v, float *t)
{
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(v));
            vu0_load(6, (char *)(t));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(v), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
            "lqc2 vf6, 0x0(%1)\n"
            "vadd.xyz vf5, vf5, vf6\n"
            "sqc2 vf5, 0x0(%0)\n"
            : : "r"(v), "r"(t) : "memory");
#endif
}

void GetMotionNodeBasePos(Vec4 *out, Skeleton *m, Vec4 *quats, int node)
{
    out->q = ZeroPoint.q;
    while (node != -1) {
        
        do {
            if (m) {
                RotVec(&out->q, &quats[node].q);
            } else {
                RotVec(&out->q, &quats[node].q);
            }
        } while (0);
        AddVec(&out->q, m->nodes[node].pos.f);
        node = m->nodes[node].parent;
    }
}

/* The product of the rotations from the node up to the root. */
void GetMotionNodeBaseQuaternion(float *out, Skeleton *tree, Vec4 *quats, int node)
{
    vu0_clear(out);
    while (node != -1) {
        vu0_quatMul(out, (void *)((node << 4) + (int)quats), out);
        node = tree->nodes[node].parent;
    }
}

/* The same from the node's parent. */
void GetMotionNodeParentBaseQuaternion(float *out, Skeleton *tree, Vec4 *quats, int node)
{
    SkelNode *nodes = tree->nodes;

    node = nodes[node].parent;
    vu0_clear(out);
    while (node != -1) {
        vu0_quatMul(out, out, (void *)((node << 4) + (int)quats));
        node = nodes[node].parent;
    }
}

unsigned int GetMotionNodeExistNodeAnimationData(void *id, int node)
{
    if ((node > 0) && (node & 0x10000)) {
        return (unsigned int)~GetCharacterClassMotionPhysicalNodeID(GetCharacterClass((int)id),
                                                                    node & 0xFFFEFFFF) >> 0x1F;
    }
    return 1U;
}

AnimResource *getAnimObjResource(unsigned int *reference)
{
    return animResource(reference);
}

void getMotionFloatFrameWithLimitCaribration(Vec4 *output, AnimResource *motion, int selector, float frame)
{
    short limit = motion->frames;
    if ((float)limit <= frame) {
        func_0003CF68(output, motion, limit, selector);
        return;
    }
    GetMotionFloatFrameNoCaribration(output, motion, frame, selector);
}

void getMotionFloatFrame(Vec4 *output, AnimResource *motion, int selector, float frame)
{
    float original = frame;
    if (motion->frames == 1) {
        int integer = (int)frame;
        frame -= (float)integer;
    } else {
        int last = motion->frames - 1;
        frame -= (float)(last * (int)(frame / (float)last));
    }
    if (frame == 0.0f && original > 0.0f)
        frame = (float)(motion->frames - 1);
    GetMotionFloatFrameNoCaribration(output, motion, frame, selector);
}

/* The root position and offset of an NS motion's node over a span, scaled. */
void GetMotionNS_RootInfo(VecU *a, float *out, NsMotion *m, int idx, float t0, float t1, float scale)
{
    NsTrack *node = &m->tracks[idx];
    int n = m->frames;

    
    do {
        NsKeys *d = node->keys;

        /* The sampled time is t0, still in $f12: passing it would raise its register priority over scale's. */
#ifdef TARGET_PC
        ((void (*)(VecU *, NsKeys *, float))func_0003A168)(a, d, t0);
#else
        ((void (*)(VecU *, NsKeys *))func_0003A168)(a, d);
#endif
        func_0003A4A8((VecU *)out, a, d, t0, t1, n);
        vu0_mulBy3(out, scale);
        out[3] = 0.0f;
    } while (0);
}

static inline void rootShift(VecU *dst, VecU *w, NsKeys *d, int n, float t, float r)
{
    func_0003A168(w, d, t);
    func_0003A4A8(dst, w, d, t, r, n);
}

/* m0's NS root offset plus m1's, scaled. out is pinned to $s0. */
void GetMotionNS_RootShiftInfo(VecU *work, VecU *out0, NsMotion *m0, NsMotion *m1, int node,
                               float t0, float r0, float t1, float r1, float scale)
{
    register VecU *out REGPIN("$16") = out0;
    VecU buf;
    VecU tmp;
    VecU *o2, *o3;
    NsTrack *a = &m0->tracks[node];
    NsTrack *b = &m1->tracks[node];
    NsKeys *d0 = a->keys;
    NsKeys *d1 = b->keys;
    int n0 = m0->frames;
    int n1 = m1->frames;

    rootShift(out, work, d0, n0, t0, r0);
    rootShift(&tmp, &buf, d1, n1, t1, r1);
    o2 = out;
    vu0_add3(o2, o2, &tmp);
    o3 = o2;
    vu0_scale3(o3, out, scale);
    o3->f[3] = 0.0f;
}

void GetMotionNS_RootDirInfo(void *output, NsMotion *motion, int selector, float frame)
{
    NsTrack *track = &motion->tracks[selector];
    int whole;
    if (motion->frames == 1) {
        int integer = (int)frame;
        frame -= (float)integer;
    } else {
        int last = motion->frames - 1;
        frame -= (float)(last * (int)(frame / (float)last));
    }
    whole = (int)frame;
    func_00039FA8(output, track->keys, whole, whole + 1, frame - (float)whole);
}

void DebugDumpMotion(void)
{
}

int IsFullFixFormat(int arg0)
{
    return (arg0 & 0xFFFFFF) == 0;
}

void getPosPQSAnimIntFrame(float *out, MotionOption *b, int frame)
{
    float *d = b->pos;
    int type = b->posType;

    if (d != 0) {
        out[3] = 1.0f;
        switch (type) {
        default: {
            float *p = d + frame * 3;

            out[0] = p[0];
            out[1] = p[1];
            out[2] = p[2];
            break;
        }
        case 2: {
            QuantTrack3 *q = (QuantTrack3 *)d;
            short *s = (short *)q->keys + frame * 3;

            out[0] = s[0] * q->scale0 * (1.0f / 32767.0f) + q->base0;
            out[1] = s[1] * q->scale1 * (1.0f / 32767.0f) + q->base1;
            out[2] = s[2] * q->scale2 * (1.0f / 32767.0f) + q->base2;
            break;
        }
        case 0:
            out[0] = d[0];
            out[1] = d[1];
            out[2] = d[2];
            break;
        }
    }
}

void getQuatPQSAnimIntFrame(void *out, MotionOption *option, int frame)
{
    void *keys = option->rot;
    int type = option->rotType;

    if (keys != 0)
        func_00031438(out, type, keys, frame);
}

void InitMotionBoolInfo(MotionBoolInfo *info)
{
    *info = D_001365C0;
}

void SetMotionDynamicCallFunc(MotionDynamic *dynamic, int func, int arg)
{
    dynamic->func = func;
    dynamic->arg = arg;
}

int GetMotionResourceRotAngle(int type)
{
    int angle = 0;

    switch (type) {
    case 0:
        break;
    case 1:
    case 3:
        angle = 0x4000;
        break;
    case 2:
        angle = -0x4000;
        break;
    }
    return angle;
}

/* Turns the quaternions of the root nodes by rotation. */
void MultiGlobalQuaternionToRootSkeleton(Vec4 *quats, Vec4 *rotation, Skeleton *tree)
{
    int count = tree->nodeCount;
    int i = 0;
    if (count > 0) {
        Vec4 *current = quats;
        do {
            if (((SkelNode *)(i * 64 + (int)tree->nodes))->parent == -1) {
                vu0_quatMul(current, rotation, current);
            }
            ++i;
            ++current;
        } while (i < count);
    }
}

float GetDissolveAnimation(unsigned int *object, int frame)
{
    AnimResource *resource = GetAnimObjResource(object);
    float result = 0.0f;
    if (resource->version >= 10) {
        unsigned char *samples = resource->dissolve;
        if (samples) {
            int frames = resource->frames;
            if (frames != 1)
                frame -= (frames - 1) * (frame / (frames - 1));
            else frame = 0;
            result = samples[frame] * 0.0039215683937072754f;
        }
    }
    return result;
}

/* The VU0 helpers of the three GetMotionMatrixOf functions. */
static inline void vecMulXYZ(Vec4 *dst, Vec4 *a, Vec4 *b)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(dst), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
#endif
}

static inline void quatPosMatrix(Matrix *dst, Vec4 *q, Vec4 *t)
{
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
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(q), "r"(dst));
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
#endif
}

static inline void quatPosScaleMatrix(Matrix *dst, Vec4 *q, Vec4 *pos, Vec4 *scale)
{
    Vec4 t;

    vecMulXYZ(&t, pos, scale);
    t.f[3] = 1.0f;
    quatPosMatrix(dst, q, &t);
}

static inline void unitQuat(Vec4 *v)
{
#ifdef TARGET_PC
    {
        vu0_store((char *)(v), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v));
#endif
}

/* Pins and empty asms give the Original's registers and schedule (ix stays live past iosCopyMatrix). */
void GetMotionMatrixOfTargetFromRoot(Matrix *mtx, Vec4 *qout, Skeleton *mot, Vec4 *rot, Vec4 *root, Vec4 *scale,
                                     int idx)
{
    Matrix acc;
    Vec4 q;
    Vec4 v;
    Matrix m;
    SkelNode *nodes;
    SkelNode *node;
    Vec4 *g;
    int c;
    register int ix REGPIN("$18") = idx;
    register Vec4 *sc REGPIN("$17") = scale;

    if (ix > 0) {
        register int t REGPIN("$2") = ix & 0x10000;
        if (t != 0)
            return;
    }
    unitQuat(&v);
    unitQuat(&q);
    iosUnitMatrix(&acc);
    nodes = mot->nodes;
    ASM_BARRIER_VOLATILE("");
    c = ix;
    if (ix != -1) {
        do {
            Vec4 *r = &rot[c];
            node = &nodes[c];
            quatPosScaleMatrix(&m, r, &node->pos, sc);
            vu0_mulMatrix(&acc, &m, &acc);
            vu0_quatMul(&q, r, &q);
            c = node->parent;
        } while (c != -1);
    }
    g = &D_001365B0;
    g->q = root->q;
    vu0_mulMatrix(&acc, (Matrix *)(g - 3), &acc);
    vu0_normalize4(&q);
    iosCopyMatrix(&mtx[ix], &acc);
    ASM_BARRIER_VOLATILE("" : "+r"(ix));
    qout[ix].q = q.q;
    ASM_BARRIER_VOLATILE("" : : "r"(ix));
}

/* Writing the parent matrix as p * 64 + mtx and the no-op pq++/pq-- pair keep the Original's
 * address computations. */
void GetMotionMatrixOfTargetFromParent(Matrix *mtx, Vec4 *qout, Skeleton *mot, Vec4 *rot, Vec4 *root,
                                       Vec4 *scale, int idx)
{
    Matrix m;
    SkelNode *node;
    Matrix *pm;
    Vec4 *pq;
    Vec4 *q;
    Matrix *gm;
    register Vec4 *g REGPIN("$4");
    int p;
    Matrix *pp;

    node = &mot->nodes[idx];
    pq = &qout[idx];
    pm = &mtx[idx];
    q = &rot[idx];
    if (idx > 0 && (idx & 0x10000)) {
        return;
    }
    pq++; 
    pq--;
    quatPosScaleMatrix(&m, q, &node->pos, scale);
    ASM_BARRIER_VOLATILE("");
    p = node->parent;
    g = &D_001365B0;
    gm = (Matrix *)(g - 3);
    pp = (Matrix *)(p * 64 + (int)mtx);
    if (p < 0) {
        g->q = root->q;
        vu0_mulMatrix(pm, gm, &m);
        pq->q = q->q;
    } else {
        vu0_mulMatrix(pm, pp, &m);
        vu0_quatMul(pq, &qout[p], q);
    }
    vu0_normalize4(pq);
}

void GetMotionMatrixOfChildsFromTarget(Matrix *mtx, Vec4 *qout, Skeleton *mot, Vec4 *rot, void *unused,
                                       Vec4 *scale, int idx)
{
    Matrix m;
    SkelNode *nodes;
    SkelNode *node;
    Matrix *pm;
    Vec4 *pq;
    int c;

    nodes = mot->nodes;
    pm = &mtx[idx];
    pq = &qout[idx];
    node = &nodes[idx];
    if (idx > 0 && (idx & 0x10000)) {
        return;
    }
    c = node->child;
    while (c != -1) {
        Vec4 *q = &rot[c];
        SkelNode *cn = &nodes[c];
        quatPosScaleMatrix(&m, q, &cn->pos, scale);
        vu0_mulMatrix(&mtx[c], pm, &m);
        vu0_quatMul(&qout[c], pq, q);
        c = cn->sibling;
    }
}

static inline float sampleToFloat(unsigned char *samples, int i)
{
    return samples[i] * 0.0039215683937072754f;
}

float GetMorphAnimation(unsigned int *object, float frame)
{
    AnimResource *resource = GetAnimObjResource(object);
    float result = 0.0f;
    if (resource->version >= 12 && (resource->flags & 2)) {
        int frames = resource->frames;
        int i;
        unsigned char *samples;
        float t;
        if (frames == 1)
            frame -= (int)frame;
        else
            frame -= (frames - 1) * (int)(frame / (frames - 1));
        i = (int)frame;
        samples = resource->morph;
        t = frame - i;
        {
            float a = sampleToFloat(samples, i) * (1.0f - t);
            float b = sampleToFloat(samples, i + 1) * t;
            result = b + a;
        }
    }
    return result;
}

static inline void quatTurn(Vec4 *d, Vec4 *a, short ang, Vec4 *axis)
{
    Vec4 b;

    SetQuaternionByAxisRotateVWithNoRegularize(&b, ang, axis);
    vu0_quatMul(d, a, &b);
}

/* Turns a root position and offset, and the root nodes' quaternions, by the resource's angle. */
void resourceRot(Vec4 *root, float *v1, float *v2, int mode, Skeleton *extra)
{
    Vec4 q[1];
    Vec4 m[4];
    int ang;

    if (mode != 0) {
        ang = 0;
        switch (mode) {
        case 0:
            break;
        case 1:
        case 3:
            ang = 0x4000;
            break;
        case 2:
            ang = -0x4000;
            break;
        }
        vu0_clear(q);
        quatTurn(q, q, (short)-ang, &XUnitVector);
        if (mode == 3)
            quatTurn(q, q, -0x8000, &YUnitVector);
        vu0_quatToRotation(m, q);
        vu0_clear(&m[3]);
        if (v1 != 0) {
#ifdef TARGET_PC
        {
            vu0_load(8, (char *)(v1));
            vu0_load(14, (char *)(m));
            vu0_load(15, (char *)(m) + 0x10);
            vu0_load(16, (char *)(m) + 0x20);
            vu0_load(17, (char *)(m) + 0x30);
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store((char *)(v1), 10);
        }
#else
        __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                             : : "r"(v1), "r"(m) : "memory");
#endif
        }
        if (v2 != 0) {
#ifdef TARGET_PC
        {
            vu0_load(8, (char *)(v2));
            vu0_load(14, (char *)(m));
            vu0_load(15, (char *)(m) + 0x10);
            vu0_load(16, (char *)(m) + 0x20);
            vu0_load(17, (char *)(m) + 0x30);
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store((char *)(v2), 10);
        }
#else
        __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                             : : "r"(v2), "r"(m) : "memory");
#endif
        }
        if (root != 0)
            MultiGlobalQuaternionToRootSkeleton(root, q, extra);
    }
}

/* Every node's rotation at an integer frame, from the key tracks or an object animation. */
static void func_0003CF68(Vec4 *out, AnimResource *src, int frame, int count) {
    int i;
    if (src->nodeTypes != 0) {
        if (count != src->nodeCount && src->nodeCount < count) {
            count = src->nodeCount;
        }
        for (i = 0; i < count; i++) {
            func_00031438(out + i, src->nodeTypes[i], src->nodeData[i], frame);
        }
    } else {
        struct { Vec4 s, t, r, q; } trs;
        ObjectFrame anim;
        for (i = 0; i < count; i++) {
            GetObjectAnimationFloatFrame(&anim, (ObjectAnimation *)src, i, (float)frame, (float)frame);
            GetTRS_Onake_From_ObjectAnimation(&anim, &trs.s, &trs.t, &trs.r, &trs.q);
            out[i].q = trs.t.q;
        }
    }
}

int GetMotionRootDirInfoIntFrame(void *out, AnimResource *motion, int frame)
{
    void *data;

    if (motion->version >= 4) {
        data = motion->dirData;
        if (data != 0) {
            func_00031438(out, motion->dirType, data, frame);
            return 1;
        }
    }
    return 0;
}

int GetMotionGazeDirInfoIntFrame(void *out, AnimResource *motion, int frame)
{
    void *data;

    if (motion->version >= 9) {
        data = motion->gazeData;
        if (data != 0) {
            func_00031438(out, motion->gazeType, data, frame);
            return 1;
        }
    }
    return 0;
}

/* Hemisphere-corrected lerp of two rotation arrays; the $sp pin addresses q straight off $sp. */
void GetBlendedMotion(Vec4 *out, Vec4 *a, Vec4 *b, int n, float t)
{
    int i;
    Vec4 q;
    union {
        float f;
        int i;
    } d;

    for (i = 0; i < n; i++) {
        Vec4 *po = (Vec4 *)((i << 4) + (int)out);
        Vec4 *pa = (Vec4 *)((i << 4) + (int)a);

        q.q = b[i].q;
        d.f = vu0_dot4(pa, &q);
        if (d.i < 0) {
            vu0_scale4(&q, &q, -1.0f);
        }
        { register Vec4 *qp REGPIN("$29") = &q; 
          ASM_BARRIER("" : "+r"(qp));
          vu0_lerp4(po, pa, qp, t); }
    }
}

void GetBlendedMotionRoot(Vec4 *a0, Vec4 *a1, Vec4 *a2, float f0)
{
    vu0_lerp3(a0, a1, a2, f0);
}

/* The nodes below idx, then idx itself. */
static void func_0003D220(Vec4 *items, AnimResource *a1, Skeleton *tree, int idx, int a4, int a5, float f)
{
    int right = tree->nodes[idx].child;

    if (tree->nodes[idx].sibling != -1)
        func_0003D220(items, a1, tree, tree->nodes[idx].sibling, a4, a5, f);
    if (right != -1)
        func_0003D220(items, a1, tree, right, a4, a5, f);
    func_00032940(&items[idx], a1, idx, a4, a5, f);
}

/* The node positions of the posed skeleton. */
static void func_0003D6C8(int idx, Vec4 *pos, Skeleton *tree, Vec4 *quats)
{
    Vec4 matrix[4];
    SkelNode *node = &tree->nodes[idx];
    int left = node->sibling;
    int right;
    float *out;

    iosPushCurrentMatrix();
    right = node->child;
    iosTransCurrentMatrix(node->pos.f);
    out = matrix[0].f;
    quatToRows(out, quats[idx].f);
    out += 12;
    vu0_clear(out);
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix(matrix[0].f);
    pos[idx].q = matrix[3].q;
    if (right != -1)
        func_0003D6C8(right, pos, tree, quats);
    iosPopCurrentMatrix();
    if (left != -1)
        func_0003D6C8(left, pos, tree, quats);
}

static inline void norm(Vec4 *d, Vec4 *s)
{
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(s));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store((char *)(d), 15);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf00w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0(%0)\n"
        : : "r"(d), "r"(s) : "memory");
#endif
}

/* Normalizes count quaternions. */
void CopyMultiQuaternionFromMotionRotElem(Vec4 *dst, Vec4 *src, int n)
{
    int i;
    for (i = 0; i < n; i++)
        norm(&dst[i], &src[i]);
}

static int func_0003DA98(int primitive, int mode, float radius, float length)
{
    int r = 0;
    float v = func_00037088(primitive, mode, radius, length);

    if (!(1.0f < v)) {
        r = 1;
        setv3f(0.0f, 0.0f, 0.0f, v);
        setv3f(0.0f, 0.0f, 1.0f, v);
    }
    return r;
}

static int func_0003DB20(int primitive, int mode, float radius, float length)
{
    int drawn = 0;
    if (func_00037088(primitive, mode, radius, length) > 1.0f) {
        iosgluDrawObject(B_00148A10[primitive]);
        drawn = 1;
    }
    return drawn;
}

void InitAnimationData(void)
{
}

unsigned int *getBlendFirstMotion(unsigned int *blend)
{
    BlendEntry *first = dldEntry(blend);

    return &((BlendTrack *)dldEntry(&first->definition))->animation;
}

void GetMotionOptionNodeBooleanInfoFloatFrameDirectResource(Bool3 *out, AnimResource *motion, int node,
                                                            float frame, float end)
{
    BoolSample t;

    func_00033B88((FlagSample *)&t, (KeyTrack *)&motion->options[node], motion->frames, frame, end);
    *out = t.b;
}
