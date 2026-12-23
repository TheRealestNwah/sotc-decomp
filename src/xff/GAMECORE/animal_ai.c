#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0_ext.h"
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
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern float iosGetRandom(void);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, float, void *);
#ifdef TARGET_PC
#define SetQuaternionByCosineAxisRotateVWithNoRegularize(a0, a1, a2) \
    ((void (*)(int, int, float))SetQuaternionByCosineAxisRotateVWithNoRegularize)(a0, a2, a1)
#endif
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
#ifdef TARGET_PC
#define chkNearStickArrow(a0, a1, a2, a3) ((int (*)(int, int, float))chkNearStickArrow)(a0, a1, a3)
#endif
extern int GetMotionResourceFrames(void *);
extern int GetGeometryPointerObject(void *);
extern int *GetDamageClass(void *);
extern int GetDamagerClassDamageSheetType(int *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);
extern void *get_main_cameraman_camera_obj(void);
extern void *get_transform_matrix_set(void *obj);
extern float *get_WVC_matrix(void *set);

/* Random ground point around a layout position: picks a random angle and radius in [min, max], rotates the XZ offset by the quaternion from YUnitVector to dir, then casts a ray of +/-len along dir through ClipCollisionDirectCallBack and copies the 64-byte hit to out. */

static inline AIVector *quatRotate(AIVector *vec0, AIVector *quat)
{
    register AIVector *vec REGPIN("$2") = vec0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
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
    vu0_add3(&L.a, pos, &L.v);
    L.b.q = L.a.q;
    vu0_scale4(&L.t1, dir, len);
    a = &L.a;
    vu0_scale4(&L.t2, dir, -len);
    vu0_add3(a, a, &L.t2);
    vu0_add3(&L.b, &L.b, &L.t1);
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

int AI_CheckNoAngleVec(float *a, float *b)
{
    AIVector na, nb;

    if (!isNonZero(a) || !isNonZero(b))
        return 0;
    vu0_normalize3(&na, a);
    vu0_normalize3(&nb, b);
    if (vu0_dot3(&na, &nb) < 0.0f) {
        if (vu0_dot3(&na, &nb) < -0.9989999532699585f)
            goto zero;
        goto one;
    }
    if (!(vu0_dot3(&na, &nb) > 0.9989999532699585f))
        goto one;
zero:
    return 0;
one:
    return 1;
}

#ifdef TARGET_PC
#define ROTATE_VECTOR(out, vec, quat) \
    { EeReg o0 = EE_REG(out); \
        EeReg o1 = EE_REG(vec); \
        EeReg o2 = EE_REG(quat); \
        vu0_load(8, EE_ADDR(o1, 0x0)); \
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3)); \
        vu0_load(11, EE_ADDR(o2, 0x0)); \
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14)); \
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
        vu0_store(EE_ADDR(o0, 0x0), 10); }
#else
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
#endif

static inline void rotateToTemp(AIVector *dest, float *quat, AIVector *vec)
{
    register AIVector *out REGPIN("$2") = dest;
    ROTATE_VECTOR(out, vec, quat);
}

static inline void nodeSubtract(void *o, void *a, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b));
#endif
}

static inline void quatMul(void *a, void *o)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(a);
        EeReg o1 = EE_REG(o);
        vu0_load(11, EE_ADDR(o0, 0x0));
        vu0_load(12, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o1, 0x0), 13);
    }
#else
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
#endif
}

int AI_GetQuaternionNodeDirTarget(AIVector *out0, AIVector *pos, AIVector *offset, AIVector *direction, AIVector *target)
{
    register AIVector *outq REGPIN("$19") = out0;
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
        register int result REGPIN("$2");
        float angleBetween, remainingSq, distance;
        register float offsetSq REGPIN("$f12");
        register float distanceSq REGPIN("$f3");
        register float offsetLength REGPIN("$f0");
        {
            register AIVector *first REGPIN("$4") = &q1;
            register AIVector *forward REGPIN("$5") = &ZUnitVector;

            GetDifferencialQuaternionWithNoRegularize(first, forward, direction, &YUnitVector);
        }
        rotateToTemp(&projected, q1.f, offset);
        projected.f[2] = 0;
        vu0_normalize3(&targetUnit, &delta);
        vu0_normalize3(&offsetUnit, &projected);
        vu0_cross(&axis, &targetUnit, &offsetUnit);
        vu0_normalize3(&axis, &axis);
        angleBetween = iosGetACosfExact(vu0_dot3(&offsetUnit, &targetUnit));
        offsetSq = vu0_lengthSq3(&projected);
        distanceSq = vu0_lengthSq3(&delta);
        /* The length difference fills the failure branch delay slot. */
        result = 0;
        ASM_BARRIER("" : "+f"(offsetSq), "+f"(distanceSq), "+r"(result));
        remainingSq = distanceSq - offsetSq;
        if (distanceSq < offsetSq)
            return result;
        offsetLength = vu0_sqrt(offsetSq);
        distance = vu0_sqrt(distanceSq);
        {
            float angle = angleBetween - iosGetACosfExact((remainingSq - offsetSq - distanceSq) / (offsetLength * -2.0f * distance));
            AIVector *second = &q2;
            SetQuaternionByAxisRotateVWithNoRegularizeRadian(second, &axis, angle);
            /* The next rotation forms a fresh address for q2. */
            ASM_BARRIER("" : "+r"(second) : : "memory");
            rotateToTemp(&projected, second->f, &projected);
        }
        {
            register AIVector *vec REGPIN("$3") = &ZUnitVector;
            register AIVector *out REGPIN("$4") = &forwardAxis;
            register float *quat REGPIN("$2") = q2.f;
            ROTATE_VECTOR(out, vec, quat);
        }
        {
            AIVector *rotated = &rotatedUnit;
            AIVector *residual;

            rotatedUnit.q = projected.q;
            vu0_normalize3(rotated, rotated);
            residual = &residualUnit;
            nodeSubtract(residual, &delta, &projected);
            vu0_normalize3(residual, residual);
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
        vu0_normalize3(&unitDirection, direction);
        vu0_normalize3(&unitDelta, &delta);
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
    ObjLayout *lc;
    register char *dir REGPIN("$18");
    register char *v40 REGPIN("$17");
    register char *p0 REGPIN("$4");
    register char *p10 REGPIN("$5");
    register char *p50 REGPIN("$3");
    float dd;
    float a;
    float b;
    float c;
    float len;
    register float dot REGPIN("$f0");
    register float dot2 REGPIN("$f1");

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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(p10);
        EeReg o1 = EE_REG(sp);
        EeReg o2 = EE_REG(dir);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p10), "r"(sp), "r"(dir) : "memory");
#endif
    p0 = sp;
#ifdef TARGET_PC
    v40 = sp + 0x40;
#else
    __asm__("addiu %0, $sp, 0x40" : "=r"(v40));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v40);
        EeReg o1 = EE_REG((char *)lc->worldPos);
        EeReg o2 = EE_REG(p0);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v40), "r"((char *)lc->worldPos), "r"(p0) : "memory");
#endif
    p50 = sp + 0x50;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(p50);
        EeReg o1 = EE_REG(p10);
        EeReg o2 = EE_REG(p0);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(p50), "r"(p10), "r"(p0) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v40);
        EeReg o2 = EE_REG(p50);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(dot, o0);
    }
#else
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
#endif
    a = vu0_lengthSq3(v40);
    b = vu0_lengthSq3(p50);
    dd = a - dot * dot / b;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(sp + 0x30);
        EeReg o2 = EE_REG((char *)lc->worldPos);
        EeReg o3 = EE_REG(sp);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o1, 0x0), 5);
        EE_OUT(len, o0);
    }
#else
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
                         : "=f"(len) : "r"(sp + 0x30), "r"((char *)lc->worldPos), "r"(sp) : "$2", "memory");
#endif
    if (!(dd <= rad * rad))
        return 0;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(dir);
        EeReg o2 = EE_REG(sp + 0x30);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(dot2, o0);
    }
#else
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
#endif
    if (!(0.0f < dot2))
        goto zero;
    if (get_predict_hit_position_nico_sight_on(v40, sight) != 0) {
    c = vu0_dist3b(v40, sp);
        if (c - len < -rad)
            return 0;
    }
    return 1;
zero:
    /* Keep this exit distinct so the final distance branch uses a normal delay slot. */
    ASM_BARRIER_VOLATILE("");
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

    vu0_sub3(d, pos, layout);
    {
        float h = layout->height;

        if (d[1] < 0.0f ? h < -d[1] : h < d[1])
            return 0;
    }
    d[1] = 0.0f;
    len = vu0_length3(d);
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

void AI_GetSmallAnimalAIParam(float *p, AIVector *pos, float *trg, float *quat, float *dirA, float *dirB)
{
    ((AIVector *)p)->q = pos->q;
    p[0x40 / 4] = vu0_dist3(p, trg);
    p[0x44 / 4] = vu0_distXZ(p, trg);
    p[0x48 / 4] = trg[1] - p[1];
    vu0_sub3(p + 0x20 / 4, p, trg);
    ((AIVector *)(p + 0x30 / 4))->q = ((AIVector *)(p + 0x20 / 4))->q;
    p[0x34 / 4] = 0.0f;
    vu0_normalize3(p + 0x20 / 4, p + 0x20 / 4);
    vu0_normalize3(p + 0x30 / 4, p + 0x30 / 4);
    p[0x4C / 4] = vu0_dot3(dirA, p + 0x20 / 4);
    p[0x50 / 4] = vu0_dot3(dirB, p + 0x30 / 4);
    vu0_quatRotate((AIVector *)(p + 0x10 / 4), quat, (AIVector *)(p + 0x20 / 4));
}

void AI_GetYRotQuaternion(float *quaternion, float *src)
{
    AIVector dir;
    float cosine;

    vu0_quatRotate(&dir, src, &ZUnitVector);
    dir.f[1] = 0.0f;
    vu0_normalize3(dir.f, dir.f);
    cosine = vu0_dot3(dir.f, ZUnitVector.f);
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
    vu0_scale4(out, motion, scale);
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

void AI_GetAccelA3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t)
{
    float tmp[4] __attribute__((aligned(16)));
    float t2;

    if (t < 0.033366699f)
        t = 0.033366699f;
    t2 = t * t;
    vu0_sub4(tmp, c, b);
    vu0_scale4(out, tmp, 6.0f / t2);
    vu0_scale4(tmp, e, 2.0f);
    vu0_sub4(out, out, tmp);
    vu0_scale4(tmp, a, 6.0f / t);
    vu0_sub4(out, out, tmp);
    vu0_sub4(out, out, d);
    vu0_scale4(out, out, -2.0f / t2);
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
    vu0_sub4(tmp, d, c);
    vu0_scale4(out, tmp, 4.0f / t);
    vu0_sub4(out, out, b);
    vu0_scale4(tmp, a, 3.0f);
    vu0_sub4(out, out, tmp);
    vu0_scale4(tmp, e, t);
    vu0_sub4(out, out, tmp);
    vu0_scale4(out, out, 6.0f / t2);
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
    vu0_sub4(tmp, d, c);
    vu0_scale4(out, tmp, 12.0f / t);
    vu0_add4(tmp, b, a);
    vu0_scale4(tmp, tmp, 6.0f);
    vu0_sub4(out, out, tmp);
    vu0_scale4(tmp, e, t);
    vu0_add4(out, out, tmp);
    vu0_scale4(out, out, 1.0f / t);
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
    return (b * -3.0f + vu0_sqrt(disc)) / d;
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

    vu0_scale4(out, a, t2 * t / 3.0f);
    vu0_scale4(tmp, b, t2 * 0.5f);
    vu0_add4(out, out, tmp);
    vu0_scale4(tmp, c, t);
    vu0_add4(out, out, tmp);
    vu0_add4(out, out, d);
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

    vu0_scale4(out, a, t3 * t / 12.0f);
    vu0_scale4(tmp, b, t3 / 6.0f);
    vu0_add4(out, out, tmp);
    vu0_scale4(tmp, c, t2 * 0.5f);
    vu0_add4(out, out, tmp);
    vu0_scale4(tmp, e, t);
    vu0_add4(out, out, tmp);
    vu0_add4(out, out, d);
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
    return (GetCharacterClass(actor)->controlMode);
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

static inline void vecScaleW(float *dst, float *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG((float)(s));
        EeReg r2 = {{0}};
        r2 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r2);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "f"(s) : "$2", "memory");
#endif
}

void AI_GetHitPosPerpendicular(float *out, float *p, float *o, float *e, int clamp)
{
    float dp[4] __attribute__((aligned(16)));
    float dd[4] __attribute__((aligned(16)));
    float t[4] __attribute__((aligned(16)));
    float len2;

    vu0_sub3(dp, p, o);
    vu0_sub3(dd, e, o);
    len2 = vu0_lengthSq3(dd);
    if (len2 != 0.0f)
        vecScaleW(t, dd, vu0_dot3(dp, dd) / len2);
    else
        *(s128 *)t = ZeroVector;
    vu0_add3(out, o, t);
    if (clamp) {
        vu0_normalize3(dp, dp);
        vu0_normalize3(dd, dd);
        if (vu0_dot3(dp, dd) < 0.0f)
            *(s128 *)out = *(s128 *)o;
        else if (len2 < vu0_distSq(out, o))
            *(s128 *)out = *(s128 *)e;
    }
}

float AI_GetLengthSquarePerpendicular(float *o, float *dir, float *p)
{
    float dp[4];
    float dd[4];
    float dot;

    vu0_sub3(dp, p, o);
    vu0_sub3(dd, dir, o);
    dot = vu0_dot3(dp, dd);
    return vu0_lengthSq3(dp) - dot * dot / vu0_lengthSq3(dd);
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
        vu0_normalize3(output, output);
    } else {
        *(s128 *)output = *(s128 *)(state + 0x20 / 4);
    }
}

int AI_PlayerParentFlag(int parent, void *actor)
{
    return GetGeometryPointerObject(GetLayoutClass(actor)->parentPoint) == parent;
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
    vu0_cross(t, a, b);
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
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG mode = attribute & (0xF000ULL << 30);
    unsigned EE_LONG kind = attribute & 0x7C00ULL;

    if (flags == (0x8000ULL << 18) || flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) ||
        flags == (0xB800ULL << 20) || flags == (0xE000ULL << 18) || kind == 0x3C00 || kind == 0x4000 ||
        kind == 0x4400 || kind == 0x4C00 || kind == 0x5400 || kind == 0x5C00 || kind == 0x6400 ||
        kind == 0x6C00 || kind == 0x7400 || kind == 0x7C00 || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

int AI_CheckViewInCameraClipVolume(AIVector *out, AIVector *pos)
{
    AIVector v;
    float w;

    vu0_apply(&v, get_WVC_matrix(get_transform_matrix_set(get_main_cameraman_camera_obj())), pos);
    w = v.f[3];
    vu0_scale4(&v, &v, 1.0f / w);
    v.f[3] = w;
    out->q = v.q;
    if (v.f[0] >= -1.0f && v.f[0] <= 1.0f && v.f[1] >= -1.0f && v.f[1] <= 1.0f && w > 0.0f)
        return 1;
    return 0;
}

static inline void rotateDirection(AIVector *out0, float *quat0, AIVector *vec0)
{
    register AIVector *vec REGPIN("$2") = vec0;
    register AIVector *out REGPIN("$4") = out0;
    register float *quat REGPIN("$3") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline void rotateTarget(AIVector *out0, float *quat0, AIVector *vec0)
{
    AIVector *vec = vec0;
    register AIVector *out REGPIN("$3") = out0;
    register float *quat REGPIN("$2") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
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
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

int AI_GetQuaternionNodeDirTargetExt(AIVector *outq0, AIVector *pos0, AIVector *offset, AIVector *direction, AIVector *target)
{
    register AIVector *pos REGPIN("$16") = pos0;
    register AIVector *outq REGPIN("$17") = outq0;
    register char *dv REGPIN("$18");
    register AIVector *a2 REGPIN("$19") = offset;
    register AIVector *a3 REGPIN("$20") = direction;
    char sp[0x50] __attribute__((aligned(16)));
    float d;
    int r;
    register char *p40 REGPIN("$4");

    ASM_BARRIER("" : "+r"(pos), "+r"(outq));
    ASM_BARRIER("" : "+r"(a2), "+r"(a3));
    dv = sp + 0x20;

    vu0_sub3(dv, target, pos);
    p40 = sp + 0x40;
    *(s128 *)(sp + 0x40) = *(s128 *)(sp + 0x20);
    ASM_BARRIER_VOLATILE("" : : : "memory");
    *(int *)(sp + 0x44) = 0;
    vu0_unit3(p40);
    d = vu0_dot3(sp + 0x40, &ZUnitVector);
    if (*(float *)(sp + 0x40) <= 0.0f)
        SetQuaternionByCosineAxisRotateVWithNoRegularize(sp, d, &YUnitVector);
    else
        SetQuaternionByCosineAxisRotateVWithNoRegularize(sp, d, &YUnitVectorInv);
    vu0_quatConj(sp + 0x10, sp);
    rotateTarget((AIVector *)(sp + 0x30), (float *)(sp + 0x10), (AIVector *)dv);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(sp + 0x30);
        EeReg o1 = EE_REG(pos);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(sp + 0x30), "r"(pos) : "memory");
#endif
    r = AI_GetQuaternionNodeDirTarget(outq, pos, a2, a3, (AIVector *)(sp + 0x30));
    if (r != 0) {
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(sp);
            EeReg o1 = EE_REG(outq);
            vu0_load(11, EE_ADDR(o0, 0x0));
            vu0_load(12, EE_ADDR(o1, 0x0));
            vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
            vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
            vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
            vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
            vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
            vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
            vu0_opmula(VF(12), VF(11));
            vu0_opmsub(&VF(16), VF(11), VF(12));
            vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
            vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
            vu0_store(EE_ADDR(o1, 0x0), 13);
        }
#else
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
#endif
        return 1;
    }
    return 0;
}
