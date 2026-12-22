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

typedef struct {
    unsigned int points;
    char pad4[0x20];
    void (*callback)(void *);
} FitDef;

extern DldSym *DldSysUndefSymbol;
extern char *GetCharacterClass(void *);
extern void CompletePlaneD(void *, void *);
extern void regularizeMatAry(void *, int);
extern void CopyMultiQuaternion(void *, void *, int);
extern void func_000652C8(Vec4 *, void *, Vec4 *, FitDef *, float, float);
extern void func_00065AA8(Vec4 *, char *, void *, int);
extern void func_00065DD8(Vec4 *, char *, void *, int, Matrix *);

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
