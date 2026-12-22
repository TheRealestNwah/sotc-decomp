#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

extern char *DldSysUndefSymbol;
extern Vec4 ZeroVector;
extern Vec4 IdentityQuaternion;
extern char *MotRootDyn_ADDITIONAL;
extern int charrootdyn_getMotionRootInfo(void *, void *, char *, void *, float);
extern void GetMotionFloatFrame(void *, void *, void *, float);
extern void GetMotionIntFrame(void *, void *, int, void *);
extern void GetMotionRootInfo(void *, void *, void *, float, float, float);
extern void GetMotionRootIntFrame(void *, void *, int);
extern void resourceRot(void *, void *, void *, int, void *);
extern float GetDissolveAnimation(void *, int);
extern float GetMorphAnimation(void *, float);
extern void AddSubGeometry(void *, void *, void *, void *, void *, void *, void *, float, float,
                           float, void *, void *, void *, void *);
extern void AddCharacterClassSubGeometries(void *, void *, void *, char *, void *, float, char *);
extern int GetMotionRootDirInfo(void *, void *, float);
extern float GetQuaternionAxisRotInfo(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void MultiGlobalQuaternionToRootSkeleton(void *, void *, void *);
extern void UpdateLayoutClassPastGeometry(char *);

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(char **)((char *)reference - offset) : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((*reference >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline char *characterClass(unsigned char *object)
{
    switch (object[8]) {
    case 9:
        return (char *)object + 0x90;
    case 0x16:
        return (char *)object + 0x90;
    default:
        return 0;
    }
}

static inline void mulVector(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void zeroVector(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline int setRootTurn(Vec4 *turn, void *motion, float frame, float ratio, void *skeleton,
                              void *options)
{
    if (GetMotionRootDirInfo(turn, motion, frame)) {
        if (ratio != 1.0f) {
            Vec4 q;
            Vec4 axis;
            float angle = GetQuaternionAxisRotInfo(&axis, turn);

            SetQuaternionByAxisRotateVWithNoRegularize(
                &q, (int)(angle * (ratio - 1.0f) * 32768.0f / 3.1415927f), &axis);
            MultiGlobalQuaternionToRootSkeleton(skeleton, &q, options);
            vu0_quatMul(turn, turn, &q);
        }
        return 1;
    }
    zeroVector(turn);
    return 0;
}

/* Moves a character to its motion's current frame: root position and shift, node rotations, sub
 * geometry and the root's turn. */
static int func_00041670(unsigned char *object, float rate, float scale)
{
    char *c = characterClass(object);
    void *options = FIELD(c, void *, 0x358);
    char *info = c + 0x1C0;
    void *nodeCount = FIELD(options, void *, 4);
    char *layout = FIELD(c, char *, 0x1140);
    char *motion = FIELD(info, char *, 0);
    char *res;
    float frame;
    int blend;
    int root;
    Vec4 *pos;
    Vec4 *shift;
    Vec4 *size;
    Vec4 *turn;

    FIELD(c, s128, 0x9E0) = ZeroVector.q;
    if (motion == 0)
        return 0;
    res = motion + 0x50;
    frame = FIELD(info, float, 8);
    if (res == 0)
        return 0;
    pos = &FIELD(c, Vec4, 0x4E0);
    shift = &FIELD(c, Vec4, 0x4F0);
    size = &FIELD(c, Vec4, 0x90);
    turn = &FIELD(c, Vec4, 0x490);
    root = 0;
    if (!((FIELD(motion, unsigned int, 0x68) >> 26) & 1))
        root = FIELD(c, char, 0x53B) == 0;
    blend = 0;
    if (!((FIELD(motion, unsigned int, 0x68) >> 17) & 1))
        blend = FIELD(c, char, 0x53A) == 0;
    if (root) {
        if (!charrootdyn_getMotionRootInfo(pos, shift, c, res, scale))
            return 0;
        if (blend) {
            GetMotionFloatFrame(FIELD(c, void *, 0x2D0), res, options, frame);
            resourceRot(FIELD(c, void *, 0x2D0), pos, shift, FIELD(motion, int, 0x34), options);
        } else {
            GetMotionIntFrame(FIELD(c, void *, 0x2D0), res, (int)frame, nodeCount);
        }
    } else {
        if (blend) {
            GetMotionRootInfo(pos, shift, res, frame, FIELD(info, float, 0xC), scale);
            GetMotionFloatFrame(FIELD(c, void *, 0x2D0), res, options, frame);
            resourceRot(FIELD(c, void *, 0x2D0), pos, shift, FIELD(motion, int, 0x34), options);
        } else {
            int intFrame = (int)frame;

            GetMotionRootIntFrame(pos, res, intFrame);
            __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(shift) : "memory");
            GetMotionIntFrame(FIELD(c, void *, 0x2D0), res, intFrame, nodeCount);
        }
    }
    if (root) {
        Vec4 *extra;
        float *offset;

        if (FIELD(c, char *, 0x144) != 0) {
            FIELD(FIELD(c, char *, 0x144), float, 0x244) = GetDissolveAnimation(res, (int)frame);
            FIELD(FIELD(c, char *, 0x144), float, 0x24C) = GetMorphAnimation(res, frame);
        }
        extra = &FIELD(c, Vec4, 0x9F0);
        extra->q = ZeroVector.q;
        if (FIELD(c, char, 0x52E) != 0) {
            Vec4 *identity = &IdentityQuaternion;
            char *additional = MotRootDyn_ADDITIONAL;

            if (FIELD(c, unsigned char, 0xD90) == 2 &&
                (FIELD(c, int, 0xD20) != 0 || FIELD(c, float, 0x734) < 1.0f)) {
                AddSubGeometry(pos, extra, 0, c + 0xD20, FIELD(c, void *, 0x358), size,
                               &IdentityQuaternion, scale, 1.0f, FIELD(c, float, 0x734), c + 0xD60,
                               c + 0xD70, FIELD(c, void *, 0x318), 0);
            }
            AddCharacterClassSubGeometries(pos, extra, 0, c, identity, scale, additional);
            vu0_add3(shift, shift, extra);
            vu0_scale4(extra, extra, rate);
        }
        {
            offset = dldEntry((unsigned int *)(motion + 0x10));
            if (offset != 0) {
                Vector v = {offset[0], offset[1], offset[2], 1.0f};

                vu0_add3(pos, pos, &v);
            }
        }
        mulVector(pos, pos, size);
        mulVector(shift, shift, size);
        vu0_scale3(shift, shift, FIELD(c, float, 0x570));
        vu0_scale4(&FIELD(c, Vec4, 0x9E0), shift, rate);
        if ((FIELD(layout, unsigned int, 0x38) >> 3) & 1) {
            FIELD(c, char, 0x363) = setRootTurn(turn, res, frame, FIELD(c, float, 0x574),
                                                FIELD(c, void *, 0x2D0), options);
        } else {
            zeroVector(turn);
            FIELD(c, char, 0x363) = 0;
        }
    } else {
        FIELD(FIELD(c, char *, 0x144), int, 0x244) = 0;
        FIELD(c, char, 0x363) = 0;
    }
    FIELD(c, void *, 0x510) = dldEntry((unsigned int *)(motion + 8));
    FIELD(c, s128, 0x500) = *FIELD(c, s128 *, 0x138);
    UpdateLayoutClassPastGeometry(c);
    FIELD(c, s128, 0x4D0) = FIELD(c, s128, 0x4C0);
    return 1;
}
