#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char pad0[4];
    short frames;
} Motion;

typedef struct {
    char pad0[0x30];
    int right;
    int left;
    int twist;
    char pad3C[4];
} TreeNode;

typedef struct {
    int unk0;
    int count;
    TreeNode *nodes;
} Tree;

typedef struct {
    char *name;
    char pad4[8];
    char *animation;
} AnimationDefinition;

typedef struct {
    unsigned int animation;
    char pad4[8];
} DefinitionLink;

typedef struct {
    char pad0[0x50];
    unsigned int animation;
    char pad54[8];
    int frames;
} BlendTrack;

typedef struct {
    unsigned int definition;
    unsigned int focus;
    unsigned int flags;
} BlendEntry;

extern int _AnimObjDef;
extern int _BlendMotionDef;
extern char *DldSysUndefSymbol;
extern const char RO_0013E670[];
extern void iosJumpRecoverPoint(const char *, ...);
extern int GetSkeletonFocusNode(void *);
extern void GetMotionFloatFrameNoCaribration(void *, void *, int, float);
extern int func_00032478(void *, void *, float);
extern void func_00032940(void *, void *, int, int, int, float);
extern void func_0003D220(void *, void *, void *, int, int, int, float);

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

static inline float wrapFrame(Motion *motion, float frame)
{
    if (motion->frames == 1) {
        frame -= (float)(int)frame;
    } else {
        int last = motion->frames - 1;

        frame -= (float)(last * (int)(frame / (float)last));
    }
    return frame;
}

static inline void getMotionFloatFrame(void *output, Motion *motion, int count, float frame)
{
    float wrapped = wrapFrame(motion, frame);

    if (wrapped == 0.0f && frame > 0.0f)
        wrapped = (float)(motion->frames - 1);
    GetMotionFloatFrameNoCaribration(output, motion, count, wrapped);
}

static inline Motion *getMotion(unsigned int *reference)
{
    AnimationDefinition *definition = dldEntry(reference);

    if (definition->animation == 0)
        iosJumpRecoverPoint(RO_0013E670, definition->name);
    return *(Motion **)(definition->animation + 0x20);
}

static inline float motionScale(Motion *motion)
{
    unsigned int bits = *(unsigned int *)&motion->frames;

    bits >>= 20;
    return bits != 0 ? (float)bits * 0.000244140625f : 1.0f;
}

static inline void blendMotion(Vec4 *output, Motion *motion, int focus, Tree *tree, Vec4 *twist,
                               float frame)
{
    float t = wrapFrame(motion, frame);
    int frame0 = (int)t;
    int frame1 = frame0 + 1;
    float u = t - (float)frame0;
    int branch;
    int left;
    int right;

    func_00032940(&output[focus], motion, focus, frame0, frame1, u);
    if (twist != 0 && tree->nodes[focus].twist < 0)
        vu0_quatMul(&output[focus], twist, &output[focus]);
    branch = tree->nodes[focus].right;
    left = tree->nodes[branch].left;
    right = tree->nodes[branch].right;
    if (left != -1)
        func_0003D220(output, motion, tree, left, frame0, frame1, u);
    if (right != -1)
        func_0003D220(output, motion, tree, right, frame0, frame1, u);
    func_00032940(&output[branch], motion, branch, frame0, frame1, u);
}

/* Blends a list of motions onto a skeleton: the first drives every node, each later one the
 * branch below its focus node. */
static void func_00039858(Vec4 *output, BlendEntry *entry, float frame, Tree *tree)
{
    Vec4 twist;
    float rate = 1.0f;
    int i = 0;

    while (1) {
        BlendTrack *track = dldEntry(&entry->definition);
        Motion *motion;
        int focus;

        if (track == 0)
            break;
        motion = getMotion(&track->animation);
        focus = GetSkeletonFocusNode(&entry->focus);
        if (i == 0) {
            getMotionFloatFrame(output, motion, tree->count, frame);
            rate = track->frames != 0 ? 1.0f / (float)track->frames : 0.0f;
            rate /= motionScale(motion);
            if (func_00032478(&twist, motion, frame) == 0) {
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&twist) : "memory");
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

static inline char *dldObject(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol ? module : 0;
}

/* Every node's rotation at a frame of an animation or blended motion. */
void GetMotionFloatFrame(void *output, unsigned int *reference, Tree *tree, float frame)
{
    if (*(int **)(dldObject(reference) + 8) == &_AnimObjDef) {
        getMotionFloatFrame(output, getMotion(reference), tree->count, frame);
    } else if (*(int **)(dldObject(reference) + 8) == &_BlendMotionDef) {
        /* The Original doesn't make this one a tail call. */
        do {
            func_00039858(output, dldEntry(reference), frame, tree);
        } while (0);
    }
}
