#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 r[4];
} Matrix;

/* Inverse kinematics state of an option node. */
typedef struct {
    char pad0[0x40];
    Vec4 position;
    char pad50[0x50];
    Vec4 rotation;
    float unkB0;
    float unkB4;
    float unkB8;
    float unkBC;
    int unkC0;
    char unkC4;
    char unkC5;
    char padC6[0xA];
} NodeState;

typedef struct {
    int unk0;
    int nodes;
    char pad8[0x18];
    int optionNodes;
} Skeleton;

typedef struct {
    char pad0[0x40];
    Vec4 position;
    char pad50[0x40];
    Vec4 scale;
    char padA0[0x9C];
    Vec4 *layoutRotation;
    char pad140[0x14];
    Vec4 *baseRotations;
    Matrix *baseMatrices;
    char pad15C[0x18C];
    Vec4 *rotations;
    char pad2EC[0x24];
    Matrix *currentMatrices;
    Vec4 *currentRotations;
    char pad318[0x4];
    NodeState *states;
    float *blendTime;
    float *blendDuration;
    Vec4 *blendRotations;
    char pad32C[0x18];
    Matrix *matrices;
    Vec4 *matrixRotations;
    char pad34C[0xC];
    Skeleton *skeleton;
    char pad35C[0x104];
    Vec4 rootPosition;
    Vec4 rootRotation;
    char pad480[0xAC];
    char ikEnabled;
    char pad52D[0x6];
    char matricesValid;
} CharacterClass;

typedef struct IKContext {
    void *object;
    Vec4 *rotations;
    Matrix *baseMatrices;
    Vec4 *baseRotations;
    Skeleton *skeleton;
    int node;
    void *parameters;
    Vec4 up;
    Matrix world;
    Matrix inverse;
    Vec4 *direction;
    Vec4 *position;
    Vec4 *scale;
} IKContext;

typedef struct {
    unsigned int focus;
    void (*solve)(IKContext *);
    unsigned int parameters;
} IKEntry;

extern char *DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern int GetSkeletonFocusNode(void *);
extern void func_00048058(void *);

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(char **)((char *)reference - offset) : 0;
}

static inline void *dldData(unsigned int *reference)
{
    /* Volatile: the Original reads the reference again for the count. */
    unsigned int offset = *(volatile unsigned int *)reference;
    char *module;

    offset &= 0x3FFFF;
    module = offset != 0 ? *(char **)((char *)reference - offset) : 0;
    return module != 0 && module != DldSysUndefSymbol ? *(void **)(module + 0x10) : 0;
}

static inline int dldCount(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

static inline CharacterClass *characterClass(unsigned char *object)
{
    switch (object[8]) {
    case 9:
        return (CharacterClass *)(object + 0x90);
    case 0x16:
        return (CharacterClass *)(object + 0x90);
    default:
        return 0;
    }
}

static inline void localDirY(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void setGeometryMatrix(void *dst, void *q, void *t)
{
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
                         :
                         : "r"(dst), "r"(q)
                         : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(t));
}

static inline void matInverse(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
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
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline float dot4(void *a, void *b)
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

static inline void scale3(void *d, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(v), "r"(s)
                         : "memory");
}

static inline void scale4(void *d, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(v), "r"(s)
                         : "memory");
}

static inline float notNegative(float x)
{
    if (!(x >= 0.0f))
        x = 0.0f;
    return x;
}

static inline void resetState(NodeState *state)
{
    state->unkC4 = 0;
    state->unkB0 = 0.0f;
    state->unkB8 = 1.0f;
    state->unkB4 = 0.0f;
    state->unkC5 = 0;
    state->unkBC = 100.0f;
    state->unkC0 = 0;
}

static inline void clearState(NodeState *state) { resetState(state); }

/* Interpolates towards b along the shorter way round. */
static inline void blendQuaternion(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = b->q;
    dot.f = dot4(a, &tmp);
    if (dot.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

/* Applies a motion's inverse kinematics to a character's node rotations, and blends out the nodes
 * that inverse kinematics no longer drives. */
void CalcNodeQuaternionWithIK(unsigned char *object, char *motion, Vec4 *direction, int current,
                              float step)
{
    CharacterClass *c = characterClass(object);
    unsigned int *reference = (unsigned int *)(motion + 0x30);
    IKEntry *entry = dldData(reference);
    int i0, i1, i2, i4, i5;

    if (entry != 0 && c->ikEnabled != 0) {
        int count = dldCount(reference);
        Vec4 *position = &c->position;
        Vec4 *scale = &c->scale;

        GetMotionMatrix(c->baseMatrices, c->baseRotations, c->skeleton, c->rotations, position,
                        scale);
        if (current) {
            c->matrices = c->currentMatrices;
            c->matrixRotations = c->currentRotations;
            c->matricesValid = 0;
        } else {
            c->matrices = c->baseMatrices;
            c->matrixRotations = c->baseRotations;
            c->matricesValid = 1;
        }
        {
            int nodes = c->skeleton->nodes;
            int optionNodes = c->skeleton->optionNodes;
            int nodeUsed[nodes];
            int optionUsed[optionNodes];
            IKContext context;
            Vec4 opposite;

            for (i0 = 0; i0 < nodes; i0++)
                nodeUsed[i0] = 0;
            for (i1 = 0; i1 < optionNodes; i1++)
                optionUsed[i1] = 0;
            context.object = object;
            context.rotations = c->rotations;
            context.baseMatrices = c->baseMatrices;
            context.baseRotations = c->baseRotations;
            context.skeleton = c->skeleton;
            context.scale = scale;
            context.position = position;
            context.direction = direction;
            {
                register Vec4 *up __asm__("$5") = &context.up;

                __asm__("" : "+r"(up));
                localDirY(up, c->layoutRotation);
            }
            {
                Matrix *world = &context.world;
                register Vec4 *origin __asm__("$3");

                __asm__("" : "+r"(world));
                scale3(&opposite, direction, -1.0f);
                origin = position;
                __asm__("" : "+r"(origin));
                setGeometryMatrix(world, &c->rootRotation, origin);
                vu0_apply(&world->r[3], world, &opposite);
                matInverse(&context.inverse, world);
            }
            while (count-- != 0) {
                void (*solve)(IKContext *) = entry->solve;

                context.node = GetSkeletonFocusNode(entry);
                context.parameters = &entry->parameters;
                solve(&context);
                if (context.node > 0 && (context.node & 0x10000))
                    optionUsed[context.node & ~0x10000] = 1;
                else
                    nodeUsed[context.node] = 1;
                entry++;
            }
            for (i2 = 0; i2 < optionNodes; i2++) {
                if (optionUsed[i2] == 0) {
                    NodeState *state = &c->states[i2];

                    state->position.q = c->rootPosition.q;
                    state->rotation.q = IdentityQuaternion.q;
                    clearState(&c->states[i2]);
                }
            }
            for (i2 = 0; i2 < nodes; i2++) {
                float *time = &c->blendTime[i2];

                if (nodeUsed[i2] == 0) {
                    if (*time > 0.0f && c->blendDuration[i2] != 0.0f) {
                        blendQuaternion(&c->rotations[i2], &c->blendRotations[i2],
                                        &c->rotations[i2], *time);
                        vu0_normalize4(&c->rotations[i2]);
                        *time -= step / c->blendDuration[i2];
                        *time = notNegative(*time);
                    }
                }
            }
        }
    } else {
        CharacterClass *owner;
        int count;

        if (c->skeleton != 0) {
            int count = c->skeleton->optionNodes;
            NodeState *state = c->states;

            while (count-- != 0) {
                resetState(state);
                state++;
            }
        }
        owner = characterClass(object);
        count = owner->skeleton->optionNodes;
        for (i4 = 0; i4 < count; i4++) {
            NodeState *state = &owner->states[i4];

            state->position.q = owner->rootPosition.q;
            state->rotation.q = IdentityQuaternion.q;
        }
        if (c->skeleton != 0) {
            int nodes = c->skeleton->nodes;

            for (i5 = 0; i5 < nodes; i5++) {
                c->blendTime[i5] = 0.0f;
                c->blendDuration[i5] = 0.0f;
            }
        }
    }
    func_00048058(object);
}
