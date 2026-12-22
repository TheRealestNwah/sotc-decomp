#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

extern void *getAnimObjResource(void *);
extern void GetCharacterClassMotionFrontDirection(Vec4 *, char *);
extern void GetMotionFloatFrameWithLimitCaribration(Vec4 *, void *, float, int *);
extern void getMotionFloatFrameWithLimitCaribration(Vec4 *, void *, int, float);
extern void GetMotionFloatFrame(Vec4 *, void *, int *, float);
extern void getMotionFloatFrame(Vec4 *, void *, int, float);
extern int GetScalableTurnQuaternionArray(Vec4 *, Vec4 *, void *, void *, float, float);
extern void GetCharacterClassBaseQ(Vec4 *, Vec4 *, char *);
extern void iosGetStabXZVector(Vec4 *, Vec4 *);
extern float iosGetATan2fExact(float, float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, Vec4 *);
extern void SetLayoutClassRootQuaternion(char *, Vec4 *);
extern Vec4 YUnitVector;
extern Vec4 IdentityQuaternion;

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         "sqc2 vf13, 0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void conjugate(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void rotateVector(void *out, void *q, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         :
                         : "r"(out), "r"(q), "r"(v)
                         : "memory");
}

static inline void quatAxisZ(void *out, void *q)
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
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void matApply(void *out, void *m, void *v)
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
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void quatToRows(void *m, void *quaternion)
{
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
                         :
                         : "r"(quaternion));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(m), "r"(m), "r"(quaternion));
}

static inline void identity(Vec4 *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
}

/* Rotates a direction and keeps its fourth component. */
static inline void turnKeepW(Vec4 *m, Vec4 *v)
{
    float w = v->f[3];

    matApply(v, m, v);
    v->f[3] = w;
}

/* out = in turned about the vertical axis. */
static inline void turnY(Vec4 *out, Vec4 *in, short angle)
{
    Vec4 q;

    SetQuaternionByAxisRotateVWithNoRegularize(&q, (short)-angle, &YUnitVector);
    quatMul(out, in, &q);
}

static inline void frontOf(Vec4 *out, Vec4 *frames, char *c)
{
    Vec4 q;

    GetCharacterClassBaseQ(&q, frames, c);
    quatAxisZ(out, &q);
}

/* The empty asm keeps out in its own register, as in the Original. */
static inline void rotateInto(Vec4 *out, Vec4 *q, Vec4 *v)
{
    Vec4 *o = out;

    __asm__("" : "+r"(o));
    rotateVector(o, q, v);
}

/* Turns the character's root so that a motion change keeps facing the same way. The definition's
 * angle at 0x8C is in degrees; -1000 means no turn, 1000 means work it out from both motions.
 * The bare inner blocks matter: they free their stack slots for the code after them. */
void character_motchange_adjustrootrot(char *c, void *next, char *def, Vec4 *base, float frame)
{
    char *motion = def + 0x50;
    float *root = (float *)(c + 0x1C0);
    Vec4 *inverse = (Vec4 *)(c + 0x5A0);
    int angle = *(int *)(def + 0x8C);
    Vec4 rot;

    if (angle != -1000) {
        if (angle == 1000 && next != 0) {
            {
                Vec4 from;
                Vec4 to;
                Vec4 a;
                int *node = *(int **)(c + 0x358);
                int bones =
                    node != 0 ? node[1] : *(int *)((char *)getAnimObjResource(motion) + 0x14);
                Vec4 frames[bones];

                if (*(float *)(c + 0x724) < 1.0f || motion == 0) {
                    GetCharacterClassMotionFrontDirection(&from, c);
                    conjugate(&a, *(Vec4 **)(c + 0x13C));
                    __asm__ __volatile__("");
                    rotateInto(&from, &a, &from);
                } else {
                    if (node != 0) {
                        GetMotionFloatFrameWithLimitCaribration(frames, motion, frame, node);
                        GetScalableTurnQuaternionArray(&a, frames, motion, node, frame,
                                                       *(float *)(c + 0x574));
                    } else {
                        void *r = getAnimObjResource(motion);

                        getMotionFloatFrameWithLimitCaribration(frames, r,
                                                                *(int *)((char *)r + 0x14), frame);
                    }
                    frontOf(&from, frames, c);
                }
                iosGetStabXZVector(&from, &from);
                if (node != 0) {
                    Vec4 turn;

                    GetMotionFloatFrame(frames, next, node, root[3]);
                    GetScalableTurnQuaternionArray(&turn, frames, next, node, root[3],
                                                   *(float *)(c + 0x574));
                } else {
                    void *r = getAnimObjResource(next);

                    getMotionFloatFrame(frames, r, *(int *)((char *)r + 0x14), root[3]);
                }
                {
                    frontOf(&to, frames, c);
                }
                iosGetStabXZVector(&to, &to);
                {
                    float a = -iosGetATan2fExact(from.f[0], from.f[2]);
                    float b = -iosGetATan2fExact(to.f[0], to.f[2]);
                    short s = (short)((b - a) * 32768.0f / 3.1415926f);

                    turnY(&rot, &IdentityQuaternion, s);
                }
            }
        } else {
            short s = (short)(angle * 32768 / 180);

            turnY(&rot, &IdentityQuaternion, s);
        }
        {
            Vec4 root2;

            quatMul(&root2, *(Vec4 **)(c + 0x13C), &rot);
            SetLayoutClassRootQuaternion(c, &root2);
        }
    } else {
        identity(&rot);
    }
    {
        Vec4 m[4];
        Vec4 q;

        quatMul(&q, base, &rot);
        conjugate(inverse, &q);
        quatToRows(m, inverse);
        identity(&m[3]);
        turnKeepW(m, (Vec4 *)(c + 0xE10));
        matApply(c + 0x700, m, c + 0x700);
        matApply(c + 0x6D0, m, c + 0x6D0);
    }
}
