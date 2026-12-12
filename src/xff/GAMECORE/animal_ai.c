#include "gamecore/animal_ai.h"

typedef struct {
    char pad0[0x190];
    float delta;
    char pad194[0x230 - 0x194];
    char collision[0x2B0 - 0x230];
    char objects[1];
} AIGlobalView;

extern AIGlobalView gcGlobalVar;
extern AIVector XUnitVector;
extern AIVector YUnitVector;
extern AIVector YUnitVectorInv;
extern AIVector ZUnitVector;
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern float iosGetRandom(void);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, float, void *);
extern int isysGetThisSubThread(void);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, int);
extern void SetQuaternionByAxisRotateVWithNoRegularizeRadian(void *, void *, float);
extern float iosGetACosfExact(float);
extern void iosAbsVector(void *, void *);
extern int SCRGetFirstObj(void *);
extern int nico_playerGetSightOn(int);
extern int nico_playerIsActingSightOn(int);
extern void get_snipe_position_nico_sight_on(void *, int);
extern void get_radiate_direction_nico_sight_on(void *, int);
extern int get_predict_hit_position_nico_sight_on(void *, int);
extern void *iosgluGetCameraContext(void);
extern float GetScreenRadius(void *, void *, float);
extern s128 ZeroVector;
extern int chkNearStickArrow(int, int, float *, float);
extern int GetMotionResourceFrames(void *);
extern int GetGeometryPointerObject(void *);
extern int *GetDamageClass(void *);
extern int GetDamagerClassDamageSheetType(int *);
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void *get_main_cameraman_camera_obj(void);
extern void *get_transform_matrix_set(void *obj);
extern float *get_WVC_matrix(void *set);

/* Random ground point around a layout position: picks a random angle and radius in [min, max], rotates the XZ offset by the quaternion from YUnitVector to dir, then casts a ray of +/-len along dir through ClipCollisionDirectCallBack and copies the 64-byte hit to out. */

static inline AIVector *quatRotate(AIVector *vec0, AIVector *quat)
{
    register AIVector *vec __asm__("$2") = vec0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat) : "memory");
}

static inline void vadd(AIVector *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vscale(AIVector *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

AILayoutHit *AI_GetGeometryPointerOfLayout(AILayoutHit *out, AIVector *pos, AIVector *dir, float min, float max, float len)
{
    struct {
        AIVector a;
        AIVector b;
        AIVector t2;
        AIVector t1;
        AILayoutHit hit;
        AIVector pad;
        AIVector q;
        AIVector v;
    } L __attribute__((aligned(16)));
    float ang;
    float r;
    short s;
    AIVector *a;

    isysGetThisSubThread();
    max -= min;
    GetDifferencialQuaternionWithNoRegularize(&L.q, dir, &YUnitVector, &XUnitVector);
    ang = iosGetRandom() * 2.0f * 3.1415925026f;
    r = min + max * iosGetRandom();
    s = (int)(ang * 32768.0f / 3.1415925026f);
    L.v.f[0] = iosGetTableSin(s) * r;
    L.v.f[1] = 0.0f;
    L.v.f[2] = iosGetTableCos(s) * r;
    L.v.f[3] = 0.0f;
    quatRotate(&L.v, &L.q);
    vadd(&L.a, pos, &L.v);
    L.b.q = L.a.q;
    vscale(&L.t1, dir, len);
    a = &L.a;
    vscale(&L.t2, dir, -len);
    vadd(a, a, &L.t2);
    vadd(&L.b, &L.b, &L.t1);
    if (ClipCollisionDirectCallBack(&L.hit, a, &L.b, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0) == 0)
        return 0;
    *out = L.hit;
    return out;
}

/* Checks that two vectors are nonzero and not (anti)parallel: both are normalized and their dot product must stay within 0.999 of +-1. The final returns go through shared labels, which gives the Original's branch-likely forms. */

static inline int isNonZero(float *v)
{
    if (v[0] < 0.0f) {
        if (!(-0.0001f < v[0]))
            goto nonzero;
    } else if (!(v[0] < 0.0001f)) {
        goto nonzero;
    }
    if (v[1] < 0.0f) {
        if (!(-0.0001f < v[1]))
            goto nonzero;
    } else if (!(v[1] < 0.0001f)) {
        goto nonzero;
    }
    if (v[2] < 0.0f) {
        if (!(-0.0001f < v[2]))
            goto nonzero;
    } else if (!(v[2] < 0.0001f)) {
        goto nonzero;
    }
    return 0;
nonzero:
    return 1;
}

static inline void vecNormalize(void *d, void *s)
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
                         : : "r"(d), "r"(s) : "memory");
}

static inline float vecDot(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

int AI_CheckNoAngleVec(float *a, float *b)
{
    AIVector na, nb;

    if (!isNonZero(a) || !isNonZero(b))
        return 0;
    vecNormalize(&na, a);
    vecNormalize(&nb, b);
    if (vecDot(&na, &nb) < 0.0f) {
        if (vecDot(&na, &nb) < -0.9989999532699585f)
            goto zero;
        goto one;
    }
    if (!(vecDot(&na, &nb) > 0.9989999532699585f))
        goto one;
zero:
    return 0;
one:
    return 1;
}

#define ROTATE_VECTOR(out, vec, quat) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "vaddw.xyz vf12, vf0, vf0w\n" \
                         "lqc2 vf11, 0x0(%2)\n" \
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
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf0, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(out), "r"(vec), "r"(quat) : "memory")

static inline void rotateToTemp(AIVector *dest, float *quat, AIVector *vec)
{
    register AIVector *out asm("$2") = dest;
    ROTATE_VECTOR(out, vec, quat);
}

static inline void nodeSubtract(void *o, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b));
}

static inline void nodeNormalize(void *o, void *a)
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
                         : : "r"(o), "r"(a) : "memory");
}

static inline void vecCross(void *o, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b) : "memory");
}

static inline float lengthSquared(void *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void quatMul(void *a, void *o)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%1)\n"
                         : : "r"(a), "r"(o) : "memory");
}

int AI_GetQuaternionNodeDirTarget(AIVector *out0, AIVector *pos, AIVector *offset, AIVector *direction, AIVector *target)
{
    register AIVector *outq asm("$19") = out0;
    AIVector projected;
    AIVector delta;
    AIVector axis;
    AIVector q1;
    AIVector q2;
    AIVector q3;
    AIVector targetUnit;
    AIVector offsetUnit;
    AIVector rotatedUnit;
    AIVector residualUnit;
    AIVector forwardAxis;
    AIVector unitDirection;
    AIVector unitDelta;
    AIVector reference;
    AIVector absolute;

    nodeSubtract(&delta, target, pos);
    if (AI_CheckNoAngleVec(offset->f, direction->f) != 0) {
        register int result asm("$2");
        float angleBetween, remainingSq, distance;
        register float offsetSq asm("$f12");
        register float distanceSq asm("$f3");
        register float offsetLength asm("$f0");
        {
            register AIVector *first asm("$4") = &q1;
            register AIVector *forward asm("$5") = &ZUnitVector;

            GetDifferencialQuaternionWithNoRegularize(first, forward, direction, &YUnitVector);
        }
        rotateToTemp(&projected, q1.f, offset);
        projected.f[2] = 0;
        nodeNormalize(&targetUnit, &delta);
        nodeNormalize(&offsetUnit, &projected);
        vecCross(&axis, &targetUnit, &offsetUnit);
        nodeNormalize(&axis, &axis);
        angleBetween = iosGetACosfExact(vecDot(&offsetUnit, &targetUnit));
        offsetSq = lengthSquared(&projected);
        distanceSq = lengthSquared(&delta);
        /* The length difference fills the failure branch delay slot. */
        result = 0;
        __asm__("" : "+f"(offsetSq), "+f"(distanceSq), "+r"(result));
        remainingSq = distanceSq - offsetSq;
        if (distanceSq < offsetSq)
            return result;
        offsetLength = fsqrt(offsetSq);
        distance = fsqrt(distanceSq);
        {
            float angle = angleBetween - iosGetACosfExact((remainingSq - offsetSq - distanceSq) / (offsetLength * -2.0f * distance));
            AIVector *second = &q2;
            SetQuaternionByAxisRotateVWithNoRegularizeRadian(second, &axis, angle);
            /* The next rotation forms a fresh address for q2. */
            __asm__("" : "+r"(second) : : "memory");
            rotateToTemp(&projected, second->f, &projected);
        }
        {
            register AIVector *vec asm("$3") = &ZUnitVector;
            register AIVector *out asm("$4") = &forwardAxis;
            register float *quat asm("$2") = q2.f;
            ROTATE_VECTOR(out, vec, quat);
        }
        {
            AIVector *rotated = &rotatedUnit;
            AIVector *residual;

            rotatedUnit.q = projected.q;
            nodeNormalize(rotated, rotated);
            residual = &residualUnit;
            nodeSubtract(residual, &delta, &projected);
            nodeNormalize(residual, residual);
            GetDifferencialQuaternionWithNoRegularize(&q3, residual, &forwardAxis, rotated);
        }
        {
            AIVector *dest = outq;
            dest->q = q1.q;
            quatMul(&q2, dest);
            quatMul(&q3, dest);
        }
        return 1;
    } else {
        int i;
        iosAbsVector(&absolute, &delta);
        nodeNormalize(&unitDirection, direction);
        nodeNormalize(&unitDelta, &delta);
        /* Pick a perpendicular reference axis from the dominant component. */
        if (absolute.f[0] > absolute.f[1] && absolute.f[2] < absolute.f[0])
            i = 0;
        else if (!(absolute.f[2] < absolute.f[1]))
            i = 2;
        else
            i = 1;
        switch (i) {
        case 0:
            reference.q = YUnitVector.q;
            break;
        case 1:
            reference.q = ZUnitVector.q;
            break;
        case 2:
            reference.q = XUnitVector.q;
            break;
        }
        GetDifferencialQuaternionWithNoRegularize(outq, &unitDelta, &unitDirection, &reference);
        return 1;
    }
}

int AI_CheckSightOn(void *obj, float rad)
{
    char sp[0x60] __attribute__((aligned(16)));
    int o = SCRGetFirstObj(gcGlobalVar.objects);
    int sight = nico_playerGetSightOn(o);
    char *lc;
    register char *dir __asm__("$18");
    register char *v40 __asm__("$17");
    register char *p0 __asm__("$4");
    register char *p10 __asm__("$5");
    register char *p50 __asm__("$3");
    float dd;
    float a;
    float b;
    float c;
    float len;
    register float dot __asm__("$f0");
    register float dot2 __asm__("$f1");

    if (o == 0)
        return 0;
    {
        int t = nico_playerIsActingSightOn(o) == 0;
        if (t)
            return 0;
    }
    lc = GetLayoutClass(obj);
    get_snipe_position_nico_sight_on(sp, sight);
    dir = sp + 0x20;
    get_radiate_direction_nico_sight_on(dir, sight);
    p10 = sp + 0x10;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p10), "r"(sp), "r"(dir) : "memory");
    p0 = sp;
    __asm__("addiu %0, $sp, 0x40" : "=r"(v40));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v40), "r"(*(char **)(lc + 0x134)), "r"(p0) : "memory");
    p50 = sp + 0x50;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p50), "r"(p10), "r"(p0) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(v40), "r"(p50) : "$2");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(a) : "r"(v40) : "$2");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(b) : "r"(p50) : "$2");
    dd = a - dot * dot / b;
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : "=f"(len) : "r"(sp + 0x30), "r"(*(char **)(lc + 0x134)), "r"(sp) : "$2", "memory");
    if (!(dd <= rad * rad))
        return 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot2) : "r"(dir), "r"(sp + 0x30) : "$2");
    if (!(0.0f < dot2))
        goto zero;
    if (get_predict_hit_position_nico_sight_on(v40, sight) != 0) {
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(c) : "r"(v40), "r"(sp) : "$2");
        if (c - len < -rad)
            return 0;
    }
    return 1;
zero:
    /* Keep this exit distinct so the final distance branch uses a normal delay slot. */
    __asm__ volatile("");
    return 0;
}

void AI_InitAnimalOptimize(char *pa0)
{
    *(int *)(pa0 + 0x0) = 1;
    *(float *)(pa0 + 0x4) = 3e+01f;
    *(int *)(pa0 + 0x8) = 0;
}

static inline int isFloatVisible(AIFrameSample *s, char *l)
{
    int buf[4];

    s->inView = AI_CheckViewInCameraClipVolume((AIVector *)buf, *(void **)(l + 0x134));
    if (s->inView != 0) {
        s->radius = GetScreenRadius(iosgluGetCameraContext(), *(void **)(l + 0x134), 1.0f);
        if (s->radius < s->minRadius)
            return 0;
        return 1;
    }
    return 0;
}

int AI_OptFloatFrameSample(void *obj, AIFrameSample *s)
{
    char *c = GetCharacterClass(obj);
    char *l = GetLayoutClass(obj);

    if (isFloatVisible(s, l) == 0) {
        c[0x52B] = 0;
        c[0x53A] = 1;
        return 0;
    }
    c[0x53A] = 0;
    c[0x52B] = 1;
    return 1;
}

void AI_InitAnimalLayout(AnimalLayout *layout)
{
    layout->pos = ZeroVector;
    layout->radius = 0.0f;
    layout->height = 0.0f;
}

void AI_SetAnimalLayout(AnimalLayout *layout, s128 *pos, float radius, float height)
{
    layout->pos = *pos;
    layout->radius = radius;
    layout->height = height;
}

int AI_CheckInAnimalLayout(AnimalLayout *layout, float *pos)
{
    float d[4] __attribute__((aligned(16)));
    float len;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(pos), "r"(layout) : "memory");
    {
        float h = layout->height;

        if (d[1] < 0.0f ? h < -d[1] : h < d[1])
            return 0;
    }
    d[1] = 0.0f;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(d) : "$2");
    if (layout->radius < len)
        return 0;
    return 1;
}

void AI_InitAnimalWork(char *pa0, int xa1)
{
    *(int *)(pa0 + 0x0) = xa1;
    *(int *)(pa0 + 0x10) = 0;
    *(int *)(pa0 + 0x4) = -1;
    *(int *)(pa0 + 0xC) = 0;
    *(int *)(pa0 + 0x8) = -1;
}

void AI_SetAnimalWorkParam(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x10)) = arg1;
}

void AI_InitGexCommonWork(char *p)
{
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0xC) = 0;
}

void AI_InitSurpriseArrow(char *p)
{
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
}

void AI_SetSurprisedArea(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 4)) = fparg0;
}

int AI_CheckNearArrow(int a, int b, float *c)
{
    return chkNearStickArrow(a, b, c, c[1]);
}

static inline float distXYZ(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float distXZ(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void subXYZ(float *out, const float *a, const float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}
static inline void normalizeXYZ(float *output, const float *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}
static inline float dotXYZ(const float *a, const float *b)
{
    float dot;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}
static inline void quatRotateVector(AIVector *out, float *quat, AIVector *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

void AI_GetSmallAnimalAIParam(float *p, AIVector *pos, float *trg, float *quat, float *dirA, float *dirB)
{
    ((AIVector *)p)->q = pos->q;
    p[0x40 / 4] = distXYZ(p, trg);
    p[0x44 / 4] = distXZ(p, trg);
    p[0x48 / 4] = trg[1] - p[1];
    subXYZ(p + 0x20 / 4, p, trg);
    ((AIVector *)(p + 0x30 / 4))->q = ((AIVector *)(p + 0x20 / 4))->q;
    p[0x34 / 4] = 0.0f;
    normalizeXYZ(p + 0x20 / 4, p + 0x20 / 4);
    normalizeXYZ(p + 0x30 / 4, p + 0x30 / 4);
    p[0x4C / 4] = dotXYZ(dirA, p + 0x20 / 4);
    p[0x50 / 4] = dotXYZ(dirB, p + 0x30 / 4);
    quatRotateVector((AIVector *)(p + 0x10 / 4), quat, (AIVector *)(p + 0x20 / 4));
}

void AI_GetYRotQuaternion(float *quaternion, float *src)
{
    AIVector dir;
    float cosine;

    quatRotateVector(&dir, src, &ZUnitVector);
    dir.f[1] = 0.0f;
    normalizeXYZ(dir.f, dir.f);
    cosine = dotXYZ(dir.f, ZUnitVector.f);
    if (dir.f[0] <= 0.0f)
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVector);
    else
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVectorInv);
}

int AI_UpdateVelocity(float *vel, float target, float accel)
{
    float v = *vel;
    int moving = 1;

    if (v < target) {
        v += accel * gcGlobalVar.delta;
        if (target < v) {
            v = target;
            moving = 0;
        }
    } else {
        v -= accel * gcGlobalVar.delta;
        if (v < target) {
            v = target;
            moving = 0;
        }
    }
    *vel = v;
    return moving;
}

#define MIN_TIME 0.033366699f
#define MAX(a, b) ((a) < (b) ? (b) : (a))

float AI_UpdateVelocity2(float from, float to, float vel, float t)
{
    float g = gcGlobalVar.delta;
    float e = from - to;
    float d = to - from;
    float v;
    float acc;
    float t1;
    float t2;

    if (t < g)
        t = g;
    t1 = MAX(t, MIN_TIME);
    v = (e - (from - vel / t1) * 3.0f) * 2.0f / t1;
    t2 = MAX(t, MIN_TIME);
    acc = (d - v * t2) * 2.0f / (t2 * t2);
    return from + acc * 0.5f * g * g + v * g;
}

void AI_GetRandomVelocity(float *arg0, float *arg1, float *arg2, float fparg0, float fparg1, float fparg2, float fparg3)
{
    if (*arg1 <= *arg2) {
        *arg0 = (fparg0 + ((fparg1 - fparg0) * iosGetRandom())) * fparg2;
        *arg1 = fparg3;
        *arg2 = 0.0f;
    }
}

float AI_GetRandomRange(float fparg0, float fparg1)
{
    return fparg0 + ((fparg1 - fparg0) * iosGetRandom());
}

void AI_GetMotionBasicVelocity(float *out, float *motion, float time)
{
    float delta = gcGlobalVar.delta;
    float scale;
    if (delta != 0.0f) {
        scale = 1.0f;
        delta = delta * time;
    } else {
        delta = 0.0333667f;
        scale = 1.0f;
        delta = time * delta;
    }
    scale /= delta;
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         ".set reorder\n"
                         : : "r"(out), "r"(motion), "r"(scale) : "memory");
}

float AI_GetAccelB(float x0, float x1, float d, float dt)
{
    float t = (dt < 0.0333667f) ? 0.0333667f : dt;

    return 2.0f * ((x0 - x1) - (x0 - d / t) * 3.0f) / t;
}

float AI_GetAccelA(float x0, float x1, float dt, float v0)
{
    float t = (dt < 0.0333667f) ? 0.0333667f : dt;

    return 2.0f * ((x1 - x0) - v0 * t) / (t * t);
}

float AI_GetAccelA_at0(float x0, float x1, float dt)
{
    dt = (dt < 0.0333667f) ? 0.0333667f : dt;
    return (x1 - x0) * -2.0f / (dt * dt);
}

float AI_GetAccelB_at0(float a, float b, float t)
{
 float step;
 b -= a;
 b += b;
 step = t < 0.0333667f ? 0.0333667f : t;
 return b / step;
}

float AI_GetAccelA3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5)
{
    float temp_f3;
    float var_f16;

    var_f16 = fparg4;
    if (var_f16 < 0.0333667f) {
        var_f16 = 0.0333667f;
    }
    temp_f3 = var_f16 * var_f16;
    return (-2.0f / temp_f3) * (((((6.0f / temp_f3) * (fparg2 - fparg1)) - (2.0f * fparg5)) - ((6.0f / var_f16) * fparg0)) - fparg3);
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecAdd(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

void AI_GetAccelA3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t)
{
    float tmp[4] __attribute__((aligned(16)));
    float t2;

    if (t < 0.033366699f)
        t = 0.033366699f;
    t2 = t * t;
    vecSub(tmp, c, b);
    vecScale(out, tmp, 6.0f / t2);
    vecScale(tmp, e, 2.0f);
    vecSub(out, out, tmp);
    vecScale(tmp, a, 6.0f / t);
    vecSub(out, out, tmp);
    vecSub(out, out, d);
    vecScale(out, out, -2.0f / t2);
}

float AI_GetAccelB3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5)
{
    float var_f16;

    var_f16 = fparg4;
    if (var_f16 < 0.0333667f) {
        var_f16 = 0.0333667f;
    }
    return (6.0f / (var_f16 * var_f16)) * (((((4.0f / var_f16) * (fparg3 - fparg2)) - fparg1) - (fparg0 * 3.0f)) - (fparg5 * var_f16));
}

void AI_GetAccelB3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t)
{
    float tmp[4] __attribute__((aligned(16)));
    float t2;

    if (t < 0.033366699f)
        t = 0.033366699f;
    t2 = t * t;
    vecSub(tmp, d, c);
    vecScale(out, tmp, 4.0f / t);
    vecSub(out, out, b);
    vecScale(tmp, a, 3.0f);
    vecSub(out, out, tmp);
    vecScale(tmp, e, t);
    vecSub(out, out, tmp);
    vecScale(out, out, 6.0f / t2);
}

float AI_GetAccelC3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5)
{
    float var_f17;

    var_f17 = fparg5;
    if (var_f17 < 0.0333667f) {
        var_f17 = 0.0333667f;
    }
    return ((((12.0f / var_f17) * (fparg3 - fparg2)) - ((fparg1 + fparg0) * 6.0f)) + (fparg4 * var_f17)) / var_f17;
}

void AI_GetAccelC3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t)
{
    float tmp[4] __attribute__((aligned(16)));

    if (t < 0.033366699f)
        t = 0.033366699f;
    vecSub(tmp, d, c);
    vecScale(out, tmp, 12.0f / t);
    vecAdd(tmp, b, a);
    vecScale(tmp, tmp, 6.0f);
    vecSub(out, out, tmp);
    vecScale(tmp, e, t);
    vecAdd(out, out, tmp);
    vecScale(out, out, 1.0f / t);
}

static inline float sqrtF(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

float AI_GetTimeFromAccelC3(float a, float b, float c, float d)
{
    float disc;

    if (d < 0.099999997f)
        d = 0.099999997f;
    b = b + a;
    if (c < 0.0f)
        c = -c;
    disc = b * 9.0f * b + d * 12.0f * c;
    if (disc < 0.0f)
        return 0.0f;
    return (b * -3.0f + sqrtF(disc)) / d;
}

float AI_GetVelocity2(float fparg0, float fparg1, float fparg2, float fparg3)
{
    return fparg2 + (fparg0 * 0.5f * fparg3 * fparg3) + (fparg1 * fparg3);
}

float AI_GetVelocity3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4)
{
    return fparg3 + ((fparg0 / 3.0f) * fparg4 * fparg4 * fparg4) + (fparg1 * 0.5f * fparg4 * fparg4) + (fparg2 * fparg4);
}

void AI_GetVelocity3XYZ(float *out, float *a, float *b, float *c, float *d, float t)
{
    float tmp[4] __attribute__((aligned(16)));
    float t2 = t * t;

    vecScale(out, a, t2 * t / 3.0f);
    vecScale(tmp, b, t2 * 0.5f);
    vecAdd(out, out, tmp);
    vecScale(tmp, c, t);
    vecAdd(out, out, tmp);
    vecAdd(out, out, d);
}

float AI_GetPosition3(float fparg0, float fparg1, float fparg2, float fparg3, float fparg4, float fparg5)
{
    float temp_f1;
    float temp_f2;

    temp_f2 = fparg5 * fparg5;
    temp_f1 = temp_f2 * fparg5;
    return fparg3 + ((fparg0 * (temp_f1 * fparg5)) / 12.0f) + ((fparg1 * temp_f1) / 6.0f) + (fparg2 * 0.5f * temp_f2) + (fparg4 * fparg5);
}

void AI_GetPosition3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t)
{
    float tmp[4] __attribute__((aligned(16)));
    float t2 = t * t;
    float t3 = t2 * t;

    vecScale(out, a, t3 * t / 12.0f);
    vecScale(tmp, b, t3 / 6.0f);
    vecAdd(out, out, tmp);
    vecScale(tmp, c, t2 * 0.5f);
    vecAdd(out, out, tmp);
    vecScale(tmp, e, t);
    vecAdd(out, out, tmp);
    vecAdd(out, out, d);
}

float AI_GetRotVelocity(float cur, float diff, float c, float d)
{
    float t = AI_GetInterRatio(diff < 0.0f ? -diff : diff, 3.1415926f, 0.0f, c, d);
    float dt = gcGlobalVar.delta;
    float T, v, acc, target;

    if (t < dt)
        t = dt;
    T = t;
    target = 0.0f;
    if (T < dt)
        T = dt;
    {
        float T1 = MAX(T, 0.033366699f);
        v = ((cur - target) - (cur - diff / T1) * 3.0f) * 2.0f / T1;
    }
    {
        float T2 = MAX(T, 0.033366699f);
        acc = ((target - cur) - v * T2) * 2.0f / (T2 * T2);
    }
    return cur + acc * 0.5f * dt * dt + v * dt;
}

float AI_GetTimeOfCurrMotion(AIObj *obj, float scale)
{
    AIMotionState *m = &obj->motion;
    AIMotionResource *res = m->res;

    if (res != 0) {
        float speed = obj->ctrl->speed;

        return GetMotionResourceFrames(res->frames) * m->rate / (res->fps * speed * scale);
    }
    return 0.0f;
}

int AI_GetCurMotionKind(void *actor)
{
    return (*(int *)((char *)(GetCharacterClass(actor)) + 0x1C0));
}

int AI_GetCurControlMode(void *actor)
{
    return (*(int *)((char *)(GetCharacterClass(actor)) + 0x750));
}

float AI_GetInterRatio(float x, float start, float end, float low, float high)
{
    end -= start;
    if (end == 0.0f) return low;
    return ((x - start) * (high - low)) / end + low;
}

float AI_GetInterRatioOutCut(float value, float low, float high, float start, float end)
{
    float span;
    float result;

    if (value <= low) {
        result = start;
        goto done;
    }
    if (high <= value) {
        result = end;
        goto done;
    }
    span = high - low;
    if (span == 0.0f) {
        result = start;
        goto done;
    }
    return (((value - low) * (end - start)) / span) + start;

done:
    return result;
}

static inline float vecLen2(float *a)
{
    float d;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a) : "$2");
    return d;
}

static inline void vecSubXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}
static inline float perpendicularDot(float *a, float *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

static inline void normalizeLine(float *output, float *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}

static inline void vecScaleW(float *dst, float *v, float s)
{
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "f"(s) : "$2", "memory");
}

static inline void vecAddXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecDist2(float *a, float *b)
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

void AI_GetHitPosPerpendicular(float *out, float *p, float *o, float *e, int clamp)
{
    float dp[4] __attribute__((aligned(16)));
    float dd[4] __attribute__((aligned(16)));
    float t[4] __attribute__((aligned(16)));
    float len2;

    vecSubXYZ(dp, p, o);
    vecSubXYZ(dd, e, o);
    len2 = vecLen2(dd);
    if (len2 != 0.0f)
        vecScaleW(t, dd, perpendicularDot(dp, dd) / len2);
    else
        *(s128 *)t = ZeroVector;
    vecAddXYZ(out, o, t);
    if (clamp) {
        normalizeLine(dp, dp);
        normalizeLine(dd, dd);
        if (perpendicularDot(dp, dd) < 0.0f)
            *(s128 *)out = *(s128 *)o;
        else if (len2 < vecDist2(out, o))
            *(s128 *)out = *(s128 *)e;
    }
}

float AI_GetLengthSquarePerpendicular(float *o, float *dir, float *p)
{
    float dp[4];
    float dd[4];
    float dot;

    vecSubXYZ(dp, p, o);
    vecSubXYZ(dd, dir, o);
    dot = perpendicularDot(dp, dd);
    return vecLen2(dp) - dot * dot / vecLen2(dd);
}

float AI_GetAreaDistScale(float fparg0, float fparg1)
{
    float temp_f0;
    float var_f0;

    var_f0 = fparg0;
    if (!(fparg0 < fparg1)) {
        var_f0 = fparg1;
    }
    temp_f0 = var_f0 / fparg0;
    return temp_f0 * temp_f0;
}

float AI_GetAreaDistScale2(float fparg0, float fparg1)
{
    float var_f0;

    var_f0 = fparg0;
    if (!(fparg0 < fparg1)) {
        var_f0 = fparg1;
    }
    return var_f0 / fparg0;
}

void AI_GetTrgDir(float *output, float *state, float time)
{
    if (state[0x44 / 4] != 0.0f) {
        output[0] = state[0x20 / 4] * state[0x40 / 4];
        output[1] = -(state[0x48 / 4] + time * state[0x48 / 4] / state[0x44 / 4]);
        output[2] = state[0x28 / 4] * state[0x40 / 4];
        output[3] = 0.0f;
        normalizeXYZ(output, output);
    } else {
        *(s128 *)output = *(s128 *)(state + 0x20 / 4);
    }
}

int AI_PlayerParentFlag(int parent, void *actor)
{
    return GetGeometryPointerObject(GetLayoutClass(actor) + 0xC0) == parent;
}

int AI_CheckNormZero(float *v)
{
    if (v[0] < 0.0f) {
        if (!(-0.0001f < v[0]))
            goto nonzero;
    } else if (!(v[0] < 0.0001f)) {
        goto nonzero;
    }
    if (v[1] < 0.0f) {
        if (!(-0.0001f < v[1]))
            goto nonzero;
    } else if (!(v[1] < 0.0001f)) {
        goto nonzero;
    }
    if (v[2] < 0.0f) {
        if (!(-0.0001f < v[2]))
            goto nonzero;
    } else if (!(v[2] < 0.0001f)) {
        goto nonzero;
    }
    return 0;
nonzero:
    return 1;
}

int AI_GetSideSignalFromDirLev(float *a, float *b)
{
    float t[4] __attribute__((aligned(16)));
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vopmula.xyz ACC, vf05, vf06\n"
                         "vopmsub.xyz vf07, vf06, vf05\n"
                         "vsub.w vf07, vf07, vf07\n"
                         "sqc2 vf07, 0(%0)\n"
                         : : "r"(t), "r"(a), "r"(b) : "memory");
    if (0.0f <= t[1])
        return -1;
    return 1;
}

void AI_GetRandomCircleOfsXZ(float *out, float min, float max)
{
    float a = iosGetRandom() * 2.0f * 3.1415926f;
    float r = min + (max - min) * iosGetRandom();
    short ang = (int)(a * 32768.0f / 3.1415926f);

    out[0] = iosGetTableSin(ang) * r;
    out[1] = 0.0f;
    out[2] = iosGetTableCos(ang) * r;
    out[3] = 0.0f;
}

void AI_GetRandomCircleOfsXY(float *out, float min, float max)
{
    float a = iosGetRandom() * 2.0f * 3.1415926f;
    float r = min + (max - min) * iosGetRandom();
    short ang = (int)(a * 32768.0f / 3.1415926f);

    out[0] = iosGetTableCos(ang) * r;
    out[1] = -iosGetTableSin(ang) * r;
    out[2] = 0.0f;
    out[3] = 0.0f;
}

void AI_GetRandomRectOfsXY(float *out, float minX, float maxX, float minY, float maxY)
{
    float sx, sy, t, t2, n, r;

    out[0] = (iosGetRandom() * 2.0f - 1.0f) * maxX;
    out[1] = (iosGetRandom() * 2.0f - 1.0f) * maxY;
    out[2] = 0.0f;
    out[3] = 0.0f;
    if (out[0] < minX && out[1] < minY) {
        sx = (maxX - minX) / minX;
        sy = (maxY - minY) / minY;
        t = out[0] * sx;
        if (out[0] < out[2]) {
            n = -minX;
            r = n + t;
        } else {
            r = minX + t;
        }
        out[0] = r;

        t2 = out[1] * sy;
        if (out[1] < 0.0f) {
            n = -minY;
            out[1] = n + t2;
        } else {
            out[1] = minY + t2;
        }
    }
}

void AI_GetRandomCylinderOfs(float *out, float minR, float maxR, float minH, float maxH)
{
    float a;
    float r;
    float h;
    short ang;

    a = iosGetRandom() * 2.0f * 3.14159265f;
    r = minR + (maxR - minR) * iosGetRandom();
    ang = a * 32768.0f / 3.14159265f;
    out[0] = iosGetTableSin(ang) * r;
    out[1] = 0.0f;
    out[2] = iosGetTableCos(ang) * r;
    out[3] = 0.0f;
    h = minH + (maxH - minH) * iosGetRandom();
    out[1] = iosGetRandom() - 0.5f < 0.0f ? -h : h;
}

void AI_GetNegaVector(void *arg0, void *arg1)
{
    (*(float *)((char *)(arg0) + 0)) = (float) -(*(float *)((char *)(arg1) + 0));
    (*(float *)((char *)(arg0) + 4)) = (float) -(*(float *)((char *)(arg1) + 4));
    (*(float *)((char *)(arg0) + 8)) = (float) -(*(float *)((char *)(arg1) + 8));
    (*(float *)((char *)(arg0) + 0xC)) = (float) (*(float *)((char *)(arg1) + 0xC));
}

int AI_CheckDamage_Bow(void *self, void *actor)
{
    int *d = GetDamageClass(actor);
    if (d != 0 && d[0] == 3 && (d[24] == 1 || d[24] == 2 || d[24] == 4))
        return 1;
    return 0;
}

int AI_CheckDamage_SoundBow(void *self, void *actor)
{
    int *d = GetDamageClass(actor);
    if (d != 0 && d[0] == 3 && d[24] == 3)
        return 1;
    return 0;
}

static inline int checkDamage(void *obj, int type)
{
    int *d = GetDamageClass(obj);

    if ((d != 0) & (d[0] == 1)) {
        if (GetDamagerClassDamageSheetType(d) == type)
            return 1;
    }
    return 0;
}

int AI_CheckDamage_Impact(void *a, void *obj)
{
    return checkDamage(obj, 4);
}

int AI_CheckDamage_Sword(void *a, void *obj)
{
    return checkDamage(obj, 0x1D);
}

int AI_CheckDamage_Reaction(void *a, void *obj)
{
    return checkDamage(obj, 0x1C);
}

int AI_JudgeNotCharaObjFunc(void *actor)
{
    return GetCharacterClass(actor) == 0;
}

int AI_JudgeColAttrFunc(void *surface)
{
    unsigned long attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned long flags = attribute & (0xF800UL << 20);
    unsigned long mode = attribute & (0xF000UL << 30);
    unsigned long kind = attribute & 0x7C00UL;

    if (flags == (0x8000UL << 18) || flags == (0xC000UL << 18) || flags == (0xA000UL << 19) ||
        flags == (0xB800UL << 20) || flags == (0xE000UL << 18) || kind == 0x3C00 || kind == 0x4000 ||
        kind == 0x4400 || kind == 0x4C00 || kind == 0x5400 || kind == 0x5C00 || kind == 0x6400 ||
        kind == 0x6C00 || kind == 0x7400 || kind == 0x7C00 || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

static inline void applyMatrix(AIVector *out, float *m, AIVector *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void scaleVector(AIVector *out, AIVector *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

int AI_CheckViewInCameraClipVolume(AIVector *out, AIVector *pos)
{
    AIVector v;
    float w;

    applyMatrix(&v, get_WVC_matrix(get_transform_matrix_set(get_main_cameraman_camera_obj())), pos);
    w = v.f[3];
    scaleVector(&v, &v, 1.0f / w);
    v.f[3] = w;
    out->q = v.q;
    if (v.f[0] >= -1.0f && v.f[0] <= 1.0f && v.f[1] >= -1.0f && v.f[1] <= 1.0f && w > 0.0f)
        return 1;
    return 0;
}

static inline void rotateDirection(AIVector *out0, float *quat0, AIVector *vec0)
{
    register AIVector *vec __asm__("$2") = vec0;
    register AIVector *out __asm__("$4") = out0;
    register float *quat __asm__("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void rotateTarget(AIVector *out0, float *quat0, AIVector *vec0)
{
    AIVector *vec = vec0;
    register AIVector *out __asm__("$3") = out0;
    register float *quat __asm__("$2") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

int AI_GetQuaternionNodeDirTargetExt(AIVector *outq0, AIVector *pos0, AIVector *offset, AIVector *direction, AIVector *target)
{
    register AIVector *pos __asm__("$16") = pos0;
    register AIVector *outq __asm__("$17") = outq0;
    register char *dv __asm__("$18");
    register AIVector *a2 __asm__("$19") = offset;
    register AIVector *a3 __asm__("$20") = direction;
    char sp[0x50] __attribute__((aligned(16)));
    float d;
    int r;
    register char *p40 __asm__("$4");

    __asm__("" : "+r"(pos), "+r"(outq));
    __asm__("" : "+r"(a2), "+r"(a3));
    dv = sp + 0x20;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dv), "r"(target), "r"(pos) : "memory");
    p40 = sp + 0x40;
    *(s128 *)(sp + 0x40) = *(s128 *)(sp + 0x20);
    __asm__ __volatile__("" : : : "memory");
    *(int *)(sp + 0x44) = 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p40) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(sp + 0x40), "r"(&ZUnitVector) : "$2");
    if (*(float *)(sp + 0x40) <= 0.0f)
        SetQuaternionByCosineAxisRotateVWithNoRegularize(sp, d, &YUnitVector);
    else
        SetQuaternionByCosineAxisRotateVWithNoRegularize(sp, d, &YUnitVectorInv);
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(sp), "r"(sp + 0x10) : "memory");
    rotateTarget((AIVector *)(sp + 0x30), (float *)(sp + 0x10), (AIVector *)dv);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(sp + 0x30), "r"(pos) : "memory");
    r = AI_GetQuaternionNodeDirTarget(outq, pos, a2, a3, (AIVector *)(sp + 0x30));
    if (r != 0) {
        __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                             "lqc2 vf12, 0x0(%1)\n"
                             "vmul.xyzw vf13, vf11, vf12\n"
                             "vaddy.x vf13, vf13, vf13y\n"
                             "vaddz.x vf13, vf13, vf13z\n"
                             "vsubx.w vf13, vf13, vf13x\n"
                             "vmulw.xyz vf14, vf12, vf11w\n"
                             "vmulw.xyz vf15, vf11, vf12w\n"
                             "vopmula.xyz ACC, vf12, vf11\n"
                             "vopmsub.xyz vf16, vf11, vf12\n"
                             "vadd.xyz vf13, vf14, vf15\n"
                             "vadd.xyz vf13, vf13, vf16\n"
                             "sqc2 vf13, 0x0(%1)\n"
                             : : "r"(sp), "r"(outq) : "memory");
        return 1;
    }
    return 0;
}
