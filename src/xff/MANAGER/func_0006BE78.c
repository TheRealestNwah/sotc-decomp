#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
    Vec4 pad50;
} Hit;

extern void GetGeometryPointerPosition(Vec4 *, void *);
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern const float RO_0013ECBC;
extern int ClipCollisionFinder(Hit *, Vec4 *, Vec4 *, void *);

static inline void quatPosToMatrix(Vec4 *m, void *q, void *p)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : "+r"(p)
                         : "r"(m), "r"(q), "r"(q), "r"(q));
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

static inline void crossXYZ(Vec4 *out, const void *a, const void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalizeTo(Vec4 *d, Vec4 *v)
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
                         : "r"(d), "r"(v)
                         : "memory");
}

/* Looks for the ground under one point next to the character. */
#define PROBE(hitp, out, x, z, finder)                     \
    {                                                      \
        Vec4 p;                                            \
        Vec4 from;                                         \
        Vec4 to;                                           \
        Hit h;                                             \
        int r;                                             \
                                                           \
        p.f[0] = x;                                        \
        p.f[2] = z;                                        \
        p.f[3] = 1.0f;                                     \
        p.f[1] = top;                                      \
        matApply(&from, m, &p);                            \
        p.f[1] = bottom;                                   \
        matApply(&to, m, &p);                              \
        if (ClipCollisionFinder(&h, &from, &to, finder)) { \
            (out).q = h.pos.q;                             \
            r = 1;                                         \
        } else {                                           \
            r = 0;                                         \
        }                                                  \
        hitp = r;                                          \
    }

/* Fits a ground normal from four probes. Returns 0 and the current surface's plane when one of
 * the two directions has no hit. */
static int func_0006BE78(Vec4 *out, char *c, void *finder, float width, float depth, float top,
                         float bottom)
{
    Vec4 pt[8];
    int hit[4];
    Vec4 m[4];
    Vec4 pad[2];
    Vec4 dx;
    Vec4 dz;
    Vec4 pad2;
    void *gp = c + 0xC0;

    GetGeometryPointerPosition(&m[3], gp);
    quatPosToMatrix(m, *(void **)(c + 0x13C), &m[3]);
    /* The first asm makes gcc rebuild the matrix address, the second shifts the issue slots. */
    __asm__ __volatile__("" : : "r"(gp));
    __asm__ __volatile__("");
    PROBE(hit[0], pt[0], width, RO_0013ECBC, finder)
    PROBE(hit[1], pt[1], -width, RO_0013ECBC, finder)
    PROBE(hit[2], pt[2], 0.0f, depth, finder)
    PROBE(hit[3], pt[3], 0.0f, -depth, finder)
    if ((hit[0] == 0 && hit[1] == 0) || (hit[2] == 0 && hit[3] == 0)) {
        out->q = GetGeometryPointerSurfacePlane(gp)->q;
        return 0;
    }
    if (hit[0]) {
        if (hit[1]) {
            subXYZ(&dx, &pt[0], &pt[1]);
        } else {
            subXYZ(&dx, &pt[0], &m[3]);
        }
    } else {
        subXYZ(&dx, &m[3], &pt[1]);
    }
    if (hit[2]) {
        if (hit[3]) {
            subXYZ(&dz, &pt[2], &pt[3]);
        } else {
            subXYZ(&dz, &pt[2], &m[3]);
        }
    } else {
        subXYZ(&dz, &m[3], &pt[3]);
    }
    {
        Vec4 spare;

        crossXYZ(out, &dz, &dx);
    }
    normalizeTo(out, out);
    return 1;
}
