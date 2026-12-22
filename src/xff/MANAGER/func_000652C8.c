#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

/* A foot probe: the bone's packed node reference and its index in the height array. */
typedef struct {
    unsigned int node;
    unsigned int index;
} Entry;

typedef struct {
    unsigned int points;
    float offset;
    float reach;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float slope;
    unsigned char probe;
    unsigned char follow;
} FitDef;

/* A geometry pointer from the collision finder. */
typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

typedef struct {
    char pad0[0x50];
    Vec4 pos;
    char pad60[0x64];
    signed char fixed;
    char padC5[0xB];
} Bone;

extern DldSym *DldSysUndefSymbol;
extern Vec4 ZUnitVector;
extern char *GetCharacterClass(void *);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern int GetSkeletonFocusNode(void *);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, void *, int, int);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern float GetGeometryPointerSurfaceSlopeDegree(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern float GetCharSuspension1D(void *, float, float, float, float, float, float, float, float,
                                 float, float);

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    if (t != 0 && t != DldSysUndefSymbol) {
        return t->data + ((*h >> 18) & 0xFFF) * t->type[3];
    }
    return 0;
}

static inline int dldCount(unsigned int *h)
{
    DldSym *t = dldSym(h);

    if (t != 0 && t != DldSysUndefSymbol) {
        return t->count;
    }
    return 0;
}

static inline void scaleXYZ(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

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

/* The repeated operands give m and quaternion the Original's registers. */
static inline void quatPosToMatrix(void *m, void *quaternion, void *pos)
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(quaternion), "r"(pos), "r"(m), "r"(m), "r"(m),
                           "r"(quaternion));
}

/* Turns the probed positions into heights over the root, scaled by the character's height scale. */
static inline void storeHeights(Matrix *inverse, float base, float scale, Vec4 *out, Entry *e,
                                Vec4 *in, int n)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x10(%0)\n"
                         "lqc2 vf6, 0x20(%0)\n"
                         "lqc2 vf7, 0x30(%0)\n"
                         "qmtc2.ni %1, vf8\n"
                         "qmtc2.ni %2, vf9\n"
                         :
                         : "r"(inverse), "r"(base), "r"(scale));
    while (n-- != 0) {
        __asm__ __volatile__("lqc2 vf1, 0x0(%1)\n"
                             "vmulax.xyzw ACC, vf4, vf1x\n"
                             "vmadday.xyzw ACC, vf5, vf1y\n"
                             "vmaddaz.xyzw ACC, vf6, vf1z\n"
                             "vmaddw.xyzw vf1, vf7, vf1w\n"
                             "vsubx.y vf1, vf1, vf8x\n"
                             "vmulx.y vf1, vf1, vf9x\n"
                             "sqc2 vf1, 0x0(%0)\n"
                             :
                             : "r"(&out[(e->index >> 18) & 0xFFF]), "r"(in)
                             : "memory");
        e++;
        in++;
    }
}

static inline void updateMotionMatrix(void *pos, void *rot, char *c, void *root, void *scale)
{
    GetMotionMatrix(pos, rot, *(void **)(c + 0x358), *(void **)(c + 0x2DC), root, scale);
}

/* Probes the ground under each of def's bones, moves the root to the lowest one through the
 * suspension, and writes the bones' heights to out. The empty asm statements keep the Original's
 * registers. */
static void func_000652C8(Vec4 *out, void *object, Vec4 *plane, FitDef *def, float a, float b)
{
    Matrix m;
    Matrix inverse;
    Vec4 start;
    Vec4 quat;
    char *c = GetCharacterClass(object);
    char *self = c;
    float *scale = (float *)(c + 0x90);

    __asm__("" : "+r"(self));
    quatPosToMatrix(&m, *(void **)(c + 0x13C), c + 0x40);
    matInverse(&inverse, &m);
    start.q = *(s128 *)(c + 0x40);
    updateMotionMatrix(*(void **)(c + 0x158), *(void **)(c + 0x154), self, c + 0x40, scale);
    {
        int count = dldCount(&def->points);
        Entry *points = dldElem(&def->points);
        Entry *e = points;
        float low = 0.0f;
        int i;
        Vec4 feet[count];
        Vec4 contact[count];
        int hits[count];
        float reach = def->reach * *scale;

        for (i = 0; i < count; i++, e++) {
            int node = GetSkeletonFocusNode(e);
            Vec4 *foot = &feet[i];

            if (node > 0 && (node & 0x10000)) {
                Bone *bone = &(*(Bone **)(c + 0x31C))[node & 0xFFFEFFFF];

                if (bone->fixed != 0) {
                    foot->q = bone->pos.q;
                } else {
                    GetMotionNodeQuaternionPosToolCoord(&quat, foot, object, node, 1);
                }
            } else {
                GetMotionNodeQuaternionPosToolCoord(&quat, foot, object, node, 1);
            }
            GetPlaneFittingPoint(foot, plane, foot);
            hits[i] = 0;
            if (def->probe != 0) {
                Hit hit;
                Vec4 from;
                Vec4 to;
                Vec4 up;
                Vec4 down;

                scaleXYZ(&up, plane, reach);
                scaleXYZ(&down, plane, -reach);
                addXYZ(&from, foot, &up);
                addXYZ(&to, foot, &down);
                if (ClipCollisionFinder(&hit, &from, &to, c + 0xE20) != 0 &&
                    GetGeometryPointerSurfaceSlopeDegree(&hit, &ZUnitVector) < def->slope) {
                    float d = GetPointDistanceFromPlane(plane, &hit.pos);

                    hits[i] = 1;
                    ((Vec4 *)(i * 16 + (int)contact))->q = hit.pos.q;
                    low = low <= d ? low : d;
                }
            }
        }
        {
            Vec4 offset;
            Vec4 goal;
            Vec4 local;

            __asm__("");
            low += def->offset;
            scaleXYZ(&offset, plane, low);
            addXYZ(&goal, c + 0x40, &offset);
            matApply(&local, &inverse, &goal);
            local.f[1] -= *(float *)(c + 0x6D4);
            if (*(int *)(c + 0x1134) == 0) {
                *(int *)(c + 0x1138) = 0;
                matApply(c + 0x1150, &m, &local);
                *(s128 *)(c + 0x40) = goal.q;
            } else {
                Vec4 next;
                Vec4 ref;

                next.q = local.q;
                matApply(&ref, &inverse, c + 0x1150);
                next.f[1] =
                    GetCharSuspension1D(c + 0x1138, local.f[1], ref.f[1], local.f[1], def->unkC,
                                        0.0f, def->unk14, def->unk10, def->unk18, a, b);
                *(float *)(c + 0x113C) = local.f[1] - ref.f[1];
                next.f[1] += *(float *)(c + 0x6D4);
                matApply(c + 0x40, &m, &next);
            }
            if (out != 0) {
                matApply(&local, &inverse, &start);
                matApply(&goal, &inverse, c + 0x40);
                if (def->follow != 0) {
                    float d = goal.f[1] - local.f[1];
                    int i;

                    for (i = 0; i < count; i++) {
                        feet[i].f[1] += d;
                        if (hits[i] == 0) {
                            ((Vec4 *)(i * 16 + (int)contact))->q =
                                ((Vec4 *)(i * 16 + (int)feet))->q;
                        }
                    }
                } else {
                    int i;

                    for (i = 0; i < count; i++) {
                        ((Vec4 *)(i * 16 + (int)contact))->q = ((Vec4 *)(i * 16 + (int)feet))->q;
                    }
                }
                storeHeights(&inverse, goal.f[1] - *(float *)(c + 0x6D4), *(float *)(c + 0xA4), out,
                             points, contact, count);
            }
        }
    }
}
