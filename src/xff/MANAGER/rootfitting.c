/* Fits a character's root and feet to the ground it stands on: probes the ground under the feet,
 * moves the root through the suspension and turns the bones to match. */
#include "manager/rootfitting.h"

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

/* A foot probe: the bone's packed node reference, and a data reference whose index is also the
 * bone's place in the height array. */
typedef struct {
    unsigned int node;
    unsigned int ref;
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
    char pad22[2];
    void (*callback)(void *);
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
extern Vec4 IdentityQuaternion;
extern void GetGeometryPointerSurfacePlane(void *);
extern void GetCollisionDBLastPointOnCurrentPlane(float *, void *, int);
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
extern void CompletePlaneD(void *, void *);
extern void regularizeMatAry(void *, int);
extern void CopyMultiQuaternion(void *, void *, int);
extern int GetMotionOptionNodeParentId(void *, int);
extern void GetCharacterClassOptionNodeLocalQuaternionPos(Vec4 *, Vec4 *, char *, int, int);
extern void GetMotionNodeBaseQuaternion(Vec4 *, void *, void *, int);
extern void GetMotionNodeBasePos(Vec4 *, void *, void *, int);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

extern unsigned char D_00136B90[];
extern unsigned char D_00136B94[];
extern int D_00136B98[];

void charrootdyn_debugDispParentGeometryStatus(char *c)
{
    float p[4] __attribute__((aligned(16)));
    GetGeometryPointerSurfacePlane(c + 0xC0);
    GetCollisionDBLastPointOnCurrentPlane(p, c + 0xC0, *(int *)(c + 0x138));
}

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

/* The clobber keeps the next read of h apart from this one, as in the Original. */
static inline int dldCountFlush(unsigned int *h)
{
    DldSym *t = dldSym(h);

    __asm__ __volatile__("" : : : "memory");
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

static inline void subXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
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
static inline void quatPosToMatrixProbe(void *m, void *quaternion, void *pos)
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

static inline void quatPosToMatrix(void *m, void *quaternion, void *pos)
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
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(pos), "r"(pos));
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
                             : "r"(&out[(e->ref >> 18) & 0xFFF]), "r"(in)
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
    quatPosToMatrixProbe(&m, *(void **)(c + 0x13C), c + 0x40);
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
static void func_00065AA8(Vec4 *out, char *cls, Entry *list, int count)
{
    void *motion = *(void **)(cls + 0x2E8);

    while (count--) {
        basePos(out, motion, (Vec4 *)(cls + 0x40), &IdentityQuaternion, cls,
                GetSkeletonFocusNode((char *)dldElem(&list->ref) + 4) & 0xFFFEFFFF);
        __asm__("");
        out++;
        list++;
    }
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
        char *ref = dldElem(&list->ref);
        int node = GetSkeletonFocusNode(ref);
        int end = GetSkeletonFocusNode(ref + 4) & 0xFFFEFFFF;

        nodePos(&base, cls, tree, motion, node);
        basePos(&tip, motion, (Vec4 *)(cls + 0x40), &IdentityQuaternion, cls, end);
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
            basePos(&turned, motion, (Vec4 *)(cls + 0x40), &IdentityQuaternion, cls, end);
            subXYZ(&dir, target, &turned);
            dir.f[3] = 0.0f;
            matApply(&dir, inverse, &dir);
            (*(float **)(cls + 0x33C))[end] = dir.f[1];
        }
        list++;
        target++;
    }
}

static inline void quatAxisY(void *out, void *q)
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

static inline void clearVec(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline void clearVecs(Vec4 *v, int n)
{
    while (n-- != 0) {
        clearVec(v);
        v++;
    }
}

/* Copies the pose's root matrices to the work copy. */
static inline void copyRootMatrices(void *object)
{
    char *c = GetCharacterClass(object);

    regularizeMatAry(*(void **)(c + 0x2DC), *(short *)(c + 0x1B4));
    CopyMultiQuaternion(*(void **)(c + 0x2E8), *(void **)(c + 0x2DC), *(short *)(c + 0x1B4));
}

/* Moves the heights in out toward those in in by rate, in the space of inverse. */
static inline void blendHeights(char *c, Vec4 *in, Matrix *m, Matrix *inverse, int n, int full)
{
    Vec4 *out;
    float rate;

    if (n == 0) {
        return;
    }
    out = *(Vec4 **)(c + 0x338);
    rate = full == 0 ? *(float *)(*(char **)(c + 0x1140) + 0x64) : 1.0f;
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x10(%0)\n"
                         "lqc2 vf6, 0x20(%0)\n"
                         "lqc2 vf7, 0x30(%0)\n"
                         "lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf9, 0x10(%1)\n"
                         "lqc2 vf10, 0x20(%1)\n"
                         "lqc2 vf11, 0x30(%1)\n"
                         "qmtc2.ni %2, vf12\n"
                         :
                         : "r"(m), "r"(inverse), "r"(rate));
    while (n-- != 0) {
        __asm__ __volatile__("lqc2 vf1, 0x0(%1)\n"
                             "lqc2 vf2, 0x0(%0)\n"
                             "vmulax.xyzw ACC, vf8, vf1x\n"
                             "vmadday.xyzw ACC, vf9, vf1y\n"
                             "vmaddaz.xyzw ACC, vf10, vf1z\n"
                             "vmaddw.xyzw vf1, vf11, vf1w\n"
                             "vmulax.xyzw ACC, vf8, vf2x\n"
                             "vmadday.xyzw ACC, vf9, vf2y\n"
                             "vmaddaz.xyzw ACC, vf10, vf2z\n"
                             "vmaddw.xyzw vf2, vf11, vf2w\n"
                             "vsuby.y vf3, vf1, vf2y\n"
                             "vmulx.y vf3, vf3, vf12x\n"
                             "vaddy.y vf2, vf2, vf3y\n"
                             "vmove.xzw vf2, vf1\n"
                             "vmulax.xyzw ACC, vf4, vf2x\n"
                             "vmadday.xyzw ACC, vf5, vf2y\n"
                             "vmaddaz.xyzw ACC, vf6, vf2z\n"
                             "vmaddw.xyzw vf2, vf7, vf2w\n"
                             "sqc2 vf2, 0x0(%0)\n"
                             :
                             : "r"(out), "r"(in)
                             : "memory");
        out++;
        in++;
    }
}

/* Fits the character's root and feet to the plane it stands on. found is a copy of def pinned to
 * $a0, and the empty asm statements keep the Original's address registers. */
static void func_00066578(void *object, char *motion, void *unused, float a, float b)
{
    Vec4 plane;
    Vec4 pos;
    Vec4 point;
    Vec4 offset;
    Matrix m;
    Matrix inverse;
    Vec4 root;
    Matrix rot;
    char *c = GetCharacterClass(object);
    int n = *(int *)(c + 0x420);
    Vec4 heights[n];
    FitDef *def;
    register FitDef *found asm("$4");
    void (*callback)(void *);

    {
        Vec4 *up = &plane;

        __asm__("" : "+r"(up));
        quatAxisY(up, c + 0x80);
        scaleXYZ(&offset, up, -*(float *)(c + 0x6D4));
    }
    addXYZ(&point, c + 0x40, &offset);
    CompletePlaneD(&plane, &point);
    clearVecs(heights, *(int *)(c + 0x420));
    def = dldElem((unsigned int *)(motion + 0x2C));
    found = def;
    quatPosToMatrix(&m, c + 0x80, c + 0x40);
    matInverse(&inverse, &m);
    if (found != 0) {
        func_000652C8(n != 0 ? heights : 0, object, &plane, def, a, b);
        copyRootMatrices(object);
        blendHeights(c, heights, &m, &inverse, n, *(signed char *)(c + 0x528));
        *(char *)(c + 0x528) = 0;
        pos.q = *(s128 *)(c + 0x40);
        callback = def->callback;
        if (callback != 0) {
            int count = dldCountFlush(&def->points);
            void *points = dldElem(&def->points);
            Vec4 work[count];

            func_00065AA8(work, c, points, count);
            callback(object);
            func_00065DD8(work, c, points, count, &inverse);
        }
        *(int *)(c + 0x1134) = 1;
    } else {
        *(int *)(c + 0x1138) = 0;
        copyRootMatrices(object);
        blendHeights(c, heights, &m, &inverse, n, 0);
        pos.q = *(s128 *)(c + 0x40);
        *(int *)(c + 0x1134) = 0;
    }
    quatToRows(&rot, *(void **)(c + 0x13C));
    __asm__("");
    clearVec((char *)&rot + 0x30);
    matApply(&root, &rot, c + 0x6D0);
    subXYZ(c + 0x1150, &pos, &root);
}

int getIkExpressionSwBool(void) { return D_00136B98[0]; }

void *getRootFittingEnableFlag(void) { return D_00136B90; }

void *getRootFittingMode(void) { return D_00136B94; }

void *getIkExpressionSw(void) { return D_00136B98; }

void GetCharacterClassOptionNodeBasePos(Vec4 *out, void *motion, Vec4 *pos, Vec4 *quat, char *cls,
                                        int node)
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
        MUL_XYZ(&lp, scale);
        prepareTransform(quat, pos, &lp);
    } else {
        GetMotionNodeBaseQuaternion(&q, *(void **)(cls + 0x358), motion, parent);
        GetMotionNodeBasePos(&p, *(void **)(cls + 0x358), motion, parent);
        transformPoint(out, &q, &p, &lp);
        MUL_XYZ(out, scale);
        prepareTransform(quat, pos, out);
    }
    applyPoint(out);
}

void resetExpressionLocalHeightDiff(char *c)
{
    int n = 0;
    int *d = *(int **)(c + 0x33C);
    char *m = *(char **)(c + 0x358);
    if (m != 0)
        n = *(int *)(m + 0x20);
    while (n-- != 0)
        *d++ = 0;
}

void CalcRootFitting(void *object, void *arg1, void *arg2, float arg3, float arg4)
{
    char *character = GetCharacterClass(object);
    int count = 0;
    int *flags;
    char *root;

    *(int *)(character + 0x113C) = 0;
    flags = *(int **)(character + 0x33C);
    if (*(char **)(character + 0x358) != 0) {
        count = *(int *)(*(char **)(character + 0x358) + 0x20);
    }
    while (count-- != 0) {
        *flags++ = 0;
    }
    if ((*(unsigned int *)(*(char **)(character + 0x1140) + 0x38) >> 5) & 1) {
        func_00066578(object, arg1, arg2, arg3, arg4);
        return;
    }
    root = GetCharacterClass(object);
    regularizeMatAry(*(void **)(root + 0x2DC), *(short *)(root + 0x1B4));
    CopyMultiQuaternion(*(void **)(root + 0x2E8), *(void **)(root + 0x2DC),
                        *(short *)(root + 0x1B4));
}
