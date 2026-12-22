#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

static inline void loadPoint(void *point, void *position)
{
    __asm__ __volatile__("lqc2 vf08, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf00\n"
                         :
                         : "r"(position), "r"(point));
}

static inline void quatMatrix(void *quaternion)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf00\n"
                         "vmr32.w vf15, vf00\n"
                         "vmr32.w vf16, vf00\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf00, vf00\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf00, vf00\n"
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
}

static inline void applyPoint(void *out)
{
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf18, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(out));
}

/* A macro with its own block, which keeps the compiler from reusing nodePos's addresses in basePos.
 */
#define MUL_XYZ(v, s)                                   \
    do {                                                \
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"      \
                             "lqc2 vf6, 0x0(%1)\n"      \
                             "vmul.xyz vf5, vf5, vf6\n" \
                             "sqc2 vf5, 0x0(%0)\n"      \
                             :                          \
                             : "r"(v), "r"(s)           \
                             : "memory");               \
    } while (0)

static inline void prepareTransform(void *quaternion, void *position, void *point)
{
    loadPoint(point, position);
    quatMatrix(quaternion);
}

static inline void transformPoint(void *out, void *quaternion, void *position, void *point)
{
    prepareTransform(quaternion, position, point);
    applyPoint(out);
}

extern int GetMotionOptionNodeParentId(void *, int);
extern void GetCharacterClassOptionNodeLocalQuaternionPos(Vec4 *, Vec4 *, char *, int, int);
extern void GetMotionNodeBaseQuaternion(Vec4 *, void *, void *, int);
extern void GetMotionNodeBasePos(Vec4 *, void *, void *, int);
extern int GetSkeletonFocusNode(void *);
extern char *DldSysUndefSymbol;
extern float IdentityQuaternion[];

typedef struct {
    int pad;
    unsigned int ref;
} Entry;

static inline void *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

static inline void basePos(Vec4 *out, void *motion, Vec4 *pos, Vec4 *quat, char *cls, int node)
{
    Vec4 lq;
    Vec4 lp;
    Vec4 q;
    Vec4 p;
    Vec4 *scale = (Vec4 *)(cls + 0x90);
    int parent;

    parent = GetMotionOptionNodeParentId(*(void **)(cls + 0x358), node);
    GetCharacterClassOptionNodeLocalQuaternionPos(&lq, &lp, cls, node, 1);
    if (parent < 0) {
        Vec4 *v = &lp;
        MUL_XYZ(&lp, scale);
        prepareTransform(quat, pos, v);
    } else {
        GetMotionNodeBaseQuaternion(&q, *(void **)(cls + 0x358), motion, parent);
        GetMotionNodeBasePos(&p, *(void **)(cls + 0x358), motion, parent);
        transformPoint(out, &q, &p, &lp);
        MUL_XYZ(out, scale);
        prepareTransform(quat, pos, out);
    }
    applyPoint(out);
}

/* applyPoint's asm lists out twice, which keeps out and the hoisted scale pointer in the
 * Original's s2/s3. The empty asm after
 * the call keeps the loop tail order of the Original. */
typedef struct {
    Vec4 row[4];
} Matrix;

extern Vec4 ZUnitVector;
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalize(void *v)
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
                         : "r"(v), "r"(v)
                         : "memory");
}

static inline void quatMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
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
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void quatConjugate(void *d, void *a)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a)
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

static inline void nodePos(Vec4 *out, char *cls, void *tree, void *motion, int node)
{
    Vec4 local;
    Vec4 *v = &local;

    GetMotionNodeBasePos(&local, tree, motion, node);
    MUL_XYZ(&local, cls + 0x90);
    addXYZ(out, cls + 0x40, v);
}

/* Turns each bone toward its probed position and stores the height left over in the character's
 * expression table. */
static void func_00065DD8(Vec4 *target, char *cls, Entry *list, int count, Matrix *inverse)
{
    char *motion = *(char **)(cls + 0x2E8);
    char *tree = *(char **)(cls + 0x358);

    while (count--) {
        Vec4 base;
        Vec4 tip;
        char *ref = resourceData(&list->ref);
        int node = GetSkeletonFocusNode(ref);
        int end = GetSkeletonFocusNode(ref + 4) & 0xFFFEFFFF;

        nodePos(&base, cls, tree, motion, node);
        basePos(&tip, motion, (Vec4 *)(cls + 0x40), (Vec4 *)IdentityQuaternion, cls, end);
        {
            Vec4 quat;
            Vec4 turned;
            Vec4 dir;
            Vec4 cur;
            Vec4 diff;
            Vec4 parent;

            GetMotionNodeBaseQuaternion(&quat, tree, motion, node);
            subXYZ(&dir, target, &base);
            normalize(&dir);
            subXYZ(&cur, &tip, &base);
            normalize(&cur);
            GetDifferencialQuaternionWithNoRegularize(&diff, &dir, &cur, &ZUnitVector);
            quatMul(&turned, &diff, &quat);
            GetMotionNodeBaseQuaternion(&parent, tree, motion,
                                        *(int *)(*(char **)(tree + 8) + node * 0x40 + 0x38));
            quatConjugate(&diff, &parent);
            quatMul(motion + node * 0x10, &diff, &turned);
            basePos(&turned, motion, (Vec4 *)(cls + 0x40), (Vec4 *)IdentityQuaternion, cls, end);
            subXYZ(&dir, target, &turned);
            dir.f[3] = 0.0f;
            matApply(&dir, inverse, &dir);
            (*(float **)(cls + 0x33C))[end] = dir.f[1];
        }
        list++;
        target++;
    }
}
