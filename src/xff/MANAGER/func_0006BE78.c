#include "port.h"
#include "vu0.h"
#include "common.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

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
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
        vu0_load(4, (char *)(p));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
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
#endif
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
        vu0_apply(&from, m, &p);                            \
        p.f[1] = bottom;                                   \
        vu0_apply(&to, m, &p);                              \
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
    ASM_BARRIER_VOLATILE("" : : "r"(gp));
    ASM_BARRIER_VOLATILE("");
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
            vu0_sub3(&dx, &pt[0], &pt[1]);
        } else {
            vu0_sub3(&dx, &pt[0], &m[3]);
        }
    } else {
        vu0_sub3(&dx, &m[3], &pt[1]);
    }
    if (hit[2]) {
        if (hit[3]) {
            vu0_sub3(&dz, &pt[2], &pt[3]);
        } else {
            vu0_sub3(&dz, &pt[2], &m[3]);
        }
    } else {
        vu0_sub3(&dz, &m[3], &pt[3]);
    }
    {
        Vec4 spare;

        vu0_cross(out, &dz, &dx);
    }
    vu0_normalize3(out, out);
    return 1;
}
