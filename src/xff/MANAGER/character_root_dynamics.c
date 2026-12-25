/* Character root dynamics. Functions are in the Original's address order; func_XXXXXXXX are its statics. */

#include "port.h"
#include "vu0_ext.h"
#include "manager/character_root_dynamics.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

#ifdef TARGET_PC
#define PORT_charrootdyn_slidecollisionCB_1(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, int, float, float, int))charrootdyn_slidecollisionCB)(a2, a3, a4, a5, a6, a7, a8, a0, a1, a9)
#else
#define PORT_charrootdyn_slidecollisionCB_1 \
    ((int (*)(float, float, void *, void *, void *, void *, void *, void *, void *, void *))charrootdyn_slidecollisionCB)
#endif
#ifdef TARGET_PC
#define PORT_GetCollisionDBCallBack_2(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, int, int, float, int, int, int, int, int))GetCollisionDBCallBack)(a0, a1, a2, a3, a9, a4, a5, a6, a7, a8)
#else
#define PORT_GetCollisionDBCallBack_2 \
    ((void (*)(void *, void *, void *, void *, int (*)(), int, int, int (*)(), void *, float))GetCollisionDBCallBack)
#endif
#ifdef TARGET_PC
#define PORT_charrootdyn_slidecollisionCB_3(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, int, float, float, int))charrootdyn_slidecollisionCB)(a0, a1, a2, a3, a6, a7, a8, a4, a5, a9)
#else
#define PORT_charrootdyn_slidecollisionCB_3 \
    ((int (*)(void *, void *, void *, void *, float, float, void *, void *, void *, void *))charrootdyn_slidecollisionCB)
#endif
#ifdef TARGET_PC
#define PORT_getAverageNormal_4(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, int, float, float, float))getAverageNormal)(a0, a2, a3, a4, a7, a8, a9, a1, a5, a6)
#else
#define PORT_getAverageNormal_4 \
    ((int (*)(void *, float, void *, int, void *, float, float, int, int, void *))getAverageNormal)
#endif
#ifdef TARGET_PC
#define PORT_GetCollisionDBCallBack_5(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    (((void (*)(int, int, int, int, float, int, int, int, int, int))GetCollisionDBCallBack)(a0, a1, a2, a3, a9, a4, a5, a6, a7, a8), 0)
#else
#define PORT_GetCollisionDBCallBack_5 ((CollDBCallBackF)GetCollisionDBCallBack)
#endif
#ifdef TARGET_PC
#define PORT_charrootdyn_getCollisionDB_6(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, int, float))charrootdyn_getCollisionDB)(a0, a1, a2, a3, a4, a6, a5)
#else
#define PORT_charrootdyn_getCollisionDB_6 \
    ((void (*)(void *, void *, void *, void *, void *, float, void *))charrootdyn_getCollisionDB)
#endif
#ifdef TARGET_PC
#define PORT_func_0005D0B0_7(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, int, int, int, int, float, float, float))func_0005D0B0)(a0, a1, a3, a6, a8, a9, a2, a4, a5)
#else
#define PORT_func_0005D0B0_7 \
    ((void (*)(void *, void *, float, void *, float, float, int, float, int, int))func_0005D0B0)
#endif
#ifdef TARGET_PC
#define PORT_func_000599B8_8(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, int, int, float, float))func_000599B8)(a0, a1, a2, a3, a4, a7, a5, a6)
#else
#define PORT_func_000599B8_8 ((int (*)(void *, void *, void *, void *, void *, float, float, void *))func_000599B8)
#endif
#ifdef TARGET_PC
#define PORT_getAverageNormal_9(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, int, float, float, float))getAverageNormal)(a0, a2, a3, a4, a7, a8, a9, a1, a5, a6)
#else
#define PORT_getAverageNormal_9 \
    ((int (*)(void *, float, void *, void *, void *, float, float, int, int, void *))getAverageNormal)
#endif
#ifdef TARGET_PC
#define xz(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, int, int, float, float, float))xz)(a0, a1, a3, a6, a8, a2, a4, a5)
#endif
#ifdef TARGET_PC
#define swim(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, int, float, float, float, int))swim)(a0, a1, a3, a6, a2, a4, a5, a8)
#endif
#ifdef TARGET_PC
#define pendulum(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, float, float, float))pendulum)(a0, a1, a2, a4, a5)
#endif
#ifdef TARGET_PC
#define parentpointxzfit(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, float, float, float))parentpointxzfit)(a0, a1, a2, a4, a5)
#endif
#ifdef TARGET_PC
#define edgexz(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, float, float, float))edgexz)(a0, a1, a3, a2, a4, a5)
#endif
#ifdef TARGET_PC
#define edgepoint(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, float, float, float))edgepoint)(a0, a1, a2, a4, a5)
#endif
#ifdef TARGET_PC
#define ClipCollisionFinderWithKeepSlopeLimitCB(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, int, float))ClipCollisionFinderWithKeepSlopeLimitCB)(a0, a1, a2, a3, a5, a6, a7, a8, a4)
#endif
#ifdef TARGET_PC
#define ClipCollisionFinderWithKeepSlopeLimit(a0, a1, a2, a3, a4, a5) \
    ((int (*)(int, int, int, int, int, float))ClipCollisionFinderWithKeepSlopeLimit)(a0, a1, a2, a3, a5, a4)
#endif

#ifdef TARGET_PC
#define VU_INVERSE_MATRIX(dst, src) vu0_invert((dst), (src))
#else
#define VU_INVERSE_MATRIX(dst, src) \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n" \
                         "vsubw.x vf25, vf0, vf0w\n" \
                         "vmulx.xyz vf28, vf24, vf25x\n" \
                         "vsub.w vf28, vf28, vf28\n" \
                         "lq $8, 0x0(%1)\n" \
                         "lq $9, 0x10(%1)\n" \
                         "lq $10, 0x20(%1)\n" \
                         "qmfc2 $11, vf0\n" \
                         "pextlw $12, $9, $8\n" \
                         "pextuw $13, $9, $8\n" \
                         "pextlw $14, $11, $10\n" \
                         "pextuw $15, $11, $10\n" \
                         "pcpyld $8, $14, $12\n" \
                         "pcpyud $9, $12, $14\n" \
                         "pcpyld $10, $15, $13\n" \
                         "pcpyud $11, $13, $15\n" \
                         "qmtc2 $8, vf24\n" \
                         "qmtc2 $9, vf25\n" \
                         "qmtc2 $10, vf26\n" \
                         "vmulax.xyzw ACC, vf24, vf28x\n" \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n" \
                         "vsub.w vf29, vf29, vf29\n" \
                         "vadd.w vf29, vf29, vf0\n" \
                         "sqc2 vf24, 0x0(%0)\n" \
                         "sqc2 vf25, 0x10(%0)\n" \
                         "sqc2 vf26, 0x20(%0)\n" \
                         "sqc2 vf29, 0x30(%0)\n" \
                         : : "r"(dst), "r"(src) \
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")
#endif

#define SCALE_RES() do { \
        if (res.f[2] >= 0) res.f[2] *= lim[1]; else res.f[2] *= lim[2]; \
        res.f[0] *= (res.f[0] >= 0) ? lim[3] : lim[4]; \
    } while (0)

#ifdef TARGET_PC
#define APPLY_OFFSET()                                                  \
    do {                                                                \
        s = (int)obj->quaternion;                                                  \
        iosGetStabXZVector(&stab, &v);                                  \
        GetStabYRotQuaternion(&quat, s);                                \
        ASM_BARRIER_VOLATILE("" : : "f"(scale));                        \
        { Vec4 *mp = mat; quatPosToMatrix(mp, &quat, 0); }             \
        ASM_BARRIER_VOLATILE("" : : : "memory");                        \
        do { \
            vu0_store((char *)(&mat[3]), 0); \
        } while (0); \
        VU_INVERSE_MATRIX(inv, mat);                                    \
        vu0_scale3(stab.f, stab.f, lim[0] * scale);                       \
        vu0_apply(&res, inv, &stab);                                     \
        SCALE_RES();                                                    \
        vu0_apply(out, mat, &res);                                       \
    } while (0)
#else
#define APPLY_OFFSET()                                                  \
    do {                                                                \
        s = (int)obj->quaternion;                                                  \
        iosGetStabXZVector(&stab, &v);                                  \
        GetStabYRotQuaternion(&quat, s);                                \
        ASM_BARRIER_VOLATILE("" : : "f"(scale));                        \
        { Vec4 *mp = mat; quatPosToMatrix(mp, &quat, 0); }             \
        ASM_BARRIER_VOLATILE("" : : : "memory");                        \
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&mat[3])); \
        VU_INVERSE_MATRIX(inv, mat);                                    \
        vu0_scale3(stab.f, stab.f, lim[0] * scale);                       \
        vu0_apply(&res, inv, &stab);                                     \
        SCALE_RES();                                                    \
        vu0_apply(out, mat, &res);                                       \
    } while (0)
#endif

#define KIND(n) ((unsigned EE_LONG)(n) << 31)

#define SUB(n) ((n) << 26)

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

#define NEAR(x) ((x) < 0.0f ? -0.1f < (x) : (x) < 0.1f)

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

#define QWORD(p) (((QVec *)(p))->q)

#define isWall(y, slope) \
    (((y) >= 0.0f && (slope) < 2.7888998f) || ((y) < 0.0f && (slope) < 1.7423999f))

#ifdef TARGET_PC
#define SCALE_VEC(VP)                                                        \
    {                                                                        \
        float l2, d, sc;                                                     \
        int iv;                                                              \
        do { \
            int g2[4] = {0}; \
            vu0_load(7, (char *)(VP)); \
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7)); \
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1)); \
            vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2)); \
            __builtin_memcpy(g2, &VF(7), 16); \
            { int t_ = (int)(g2[0]); \
            { __typeof__((l2) + 0) d_; __builtin_memcpy(&d_, &t_, 4); l2 = d_; } \
            } \
        } while (0);         \
        d = l2 - 1.0f;                                                       \
        sc = f;                                                              \
        if (d < 0.0f ? !(d > -0.01f) : !(d < 0.01f))                         \
            sc = f * (1.0f / vu0_sqrt(l2));                                      \
        iv = *(int *)&sc;                                                    \
        do { \
            vu0_load(5, (char *)(VP)); \
            { __typeof__((iv) + 0) t_ = (iv); VF(6) = vu0_bits(&t_, sizeof(t_)); } \
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0)); \
            vu0_store((char *)(tmp), 5); \
        } while (0);     \
    }
#else
#define SCALE_VEC(VP)                                                        \
    {                                                                        \
        float l2, d, sc;                                                     \
        int iv;                                                              \
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"                           \
                             "vmul.xyz vf7, vf7, vf7\n"                      \
                             "vaddy.x vf7, vf7, vf7y\n"                      \
                             "vaddz.x vf7, vf7, vf7z\n"                      \
                             "qmfc2.ni $2, vf7\n"                            \
                             "mtc1 $2, %0\n"                                 \
                             : "=f"(l2) : "r"(VP) : "$2", "memory");         \
        d = l2 - 1.0f;                                                       \
        sc = f;                                                              \
        if (d < 0.0f ? !(d > -0.01f) : !(d < 0.01f))                         \
            sc = f * (1.0f / vu0_sqrt(l2));                                      \
        iv = *(int *)&sc;                                                    \
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                           \
                             "qmtc2.ni %1, vf6\n"                            \
                             "vmulx.xyz vf5, vf5, vf6x\n"                    \
                             "sqc2 vf5, 0x0(%2)\n"                           \
                             : : "r"(VP), "r"(iv), "r"(tmp) : "memory");     \
    }
#endif

#ifdef TARGET_PC
#define sub3(out, a, b)                                                      \
    do {                                                                     \
        do { \
            vu0_load(5, (char *)(a)); \
        } while (0);              \
        do { \
            vu0_load(6, (char *)(b)); \
        } while (0);              \
        do { \
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        } while (0);                    \
        do { \
            vu0_store((char *)(out), 5); \
        } while (0); \
    } while (0)
#else
#define sub3(out, a, b)                                                      \
    do {                                                                     \
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(a));              \
        __asm__ __volatile__("lqc2 vf6, 0x0(%0)\n" : : "r"(b));              \
        __asm__ __volatile__("vsub.xyz vf5, vf5, vf6\n");                    \
        __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory"); \
    } while (0)
#endif

#define QUAT_MATRIX_BODY \
    "vaddw.xyz vf12, vf0, vf0w\n" \
    "lqc2 vf11, 0x0(%1)\n" \
    "vmr32.w vf14, vf0\n" \
    "vmr32.w vf15, vf0\n" \
    "vmr32.w vf16, vf0\n" \
    "vopmula.xyz ACC, vf11, vf12\n" \
    "vmadd.xyz vf11, vf0, vf0\n" \
    "vmadd.xyz vf10, vf11, vf12\n" \
    "vmul.xyz vf13, vf11, vf10\n" \
    "vopmula.xyz ACC, vf11, vf10\n" \
    "vmaddw.xyz vf15, vf10, vf11w\n" \
    "vmsubw.xyz vf16, vf10, vf11w\n" \
    "vopmula.xyz ACC, vf13, vf12\n" \
    "vmadd.xyz vf17, vf13, vf12\n" \
    "vopmula.xyz ACC, vf15, vf12\n" \
    "vmadd.xyz vf15, vf0, vf0\n" \
    "vsub.xyz vf14, vf12, vf17\n" \
    "vmove.yz vf17, vf14\n" \
    "vmove.y vf14, vf16\n" \
    "vmove.y vf16, vf15\n" \
    "vmove.y vf15, vf17\n" \
    "vmove.z vf14, vf15\n" \
    "vmove.z vf15, vf16\n" \
    "vmove.z vf16, vf17\n"

static Surface *func_00059EA0(SurfaceKey *key, SurfaceList *list);
static void func_000586C0(Character *chr, float dt, float invdt);
static int func_00058F50(void *col, CollFilter *f);
static int func_00059628(char *obj, void *edge, void *db, void *db2, void *plane, unsigned flag, Vec4 *pos,
                         void *hint, int arg8);
static int func_000599B8(char *out, void *surface, int n, Vec4 *pt, void *to, void *finder, float slope, float reach);
static int func_0005A078(char *obj, void *edge, void *db, Vec4 *pos, int arg4, void *arg5, void *mtx);
static int func_0005BF30(char *obj, float *out, int arg, int flags, void *mtx, float x, float y, float z);
static void func_0005CD18(void *motion, char *c);
static void func_0005D0B0(void *object, void *unused, void *movement, int unused2, int wind, int useMotion,
                          float unused3, float dt, float inverseDt);
static void func_0005DB18(void *o);
static void func_0005DE30(void *o);
static int func_00064300(void *layout, char *p);
static int func_00064340(void *a, char *b);
static int func_00064660(void *a);
static int func_000649C8(void *surface, signed char *opt);
static void func_00064A88(void *unused, int value, signed char *p);
static int func_00064AB8(void *a, void *b);
static int func_00064D80(int v, IdPair40 *p);

#ifdef TARGET_PC
/* One block, in the Original's order: vectors are read across neighbouring
 * variables, and an optimizer is free to reorder separate ones. */
static struct {
    Vec4 b10, b20;
    float b30[5], b44, b48, b4c;
    float b50[2], b58[2];
    Vec4f b60, b70, b80;
} D_00136B10_block __attribute__((aligned(16)));
#define D_00136B10 D_00136B10_block.b10
#define D_00136B20 D_00136B10_block.b20
#define D_00136B30 D_00136B10_block.b30
#define D_00136B44 D_00136B10_block.b44
#define D_00136B48 D_00136B10_block.b48
#define D_00136B4C D_00136B10_block.b4c
#define D_00136B50 D_00136B10_block.b50
#define D_00136B58 D_00136B10_block.b58
#define D_00136B60 D_00136B10_block.b60
#define D_00136B70 D_00136B10_block.b70
#define D_00136B80 D_00136B10_block.b80
#else
static Vec4 D_00136B10 = { 0 };
static Vec4 D_00136B20 = { 0 };
/* Written as one block in the Original. 0x44 is three scalars because gcc 2.96 would align an array there to 8. */
static float D_00136B30[5] = {0};
static float D_00136B44 = 0.0f;
static float D_00136B48 = 0.0f;
static float D_00136B4C = 0.0f;
static float D_00136B50[2] __attribute__((aligned(16))) = {0};
static float D_00136B58[2] = {0};
static Vec4f D_00136B60 = {0};
static Vec4f D_00136B70 = {0};
static Vec4f D_00136B80 = {0};
#endif

static inline void quatPosToMatrix(void *out, void *quat, void *pos)
{
    vu0_quatToRotation(out, quat);
}

/* Collects the edges of the three neighbours of a surface, or of the surface itself. */
static inline int collectEdges(EdgePointer *edges, void *surface)
{
    SurfaceKey next[4];
    SurfaceKey *k;
    int n = GetCollisionDBNext3(next, surface);
    int count;

    if (n != 0) {
        count = 0;
        for (n--, k = next; n != -1; n--, k++) {
            count += GetCollisionDBEdgeInfoNext3(&edges[count], k);
        }
    } else {
        count = GetCollisionDBEdgeInfoNext3(edges, surface);
    }
    return count;
}

static inline int isEdgeSurface(void *surface)
{
    unsigned EE_LONG a = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG kind = a & 0x7C000000;
    unsigned EE_LONG edge = a & 0x003F800000000000;

    return kind != 0x18000000 && edge != 0x0027800000000000;
}

/* Tries every sample point against one edge. */
static inline int tryEdge(char *out, void *surface, EdgePointer *e, int n, Vec4 *pt, void *to,
                          void *finder, float slope, float reach)
{
    Vec4 h;
    Vec4 v;
    Vec4 side0;
    Vec4 side1;
    int hit = 0;
    void *plane = GetCollisionEdgePointerHVPlane(&h, &v, &side0, &side1, e);

    if (plane != 0 && h.f[1] > slope) {
        for (n--; n != -1; n--, pt++) {
            if (GetPointDistanceFromPlane(&side0, pt) >= reach &&
                GetPointDistanceFromPlane(&side1, pt) >= reach &&
                func_00059628(out, e, surface, &h, &v, plane, pt, to, finder)) {
                hit = 1;
                break;
            }
        }
    }
    return hit;
}

/* Matrix from quaternion and position, position listed before the quaternion and no clobber. */
static inline void quatPosToMatrixPosFirst(void *m, void *qp, void *pos)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(qp));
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
        vu0_load(4, (char *)(pos));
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos), "r"(qp));
#endif
}

/* quatDirZ without the memory clobber: the caller keeps loads cached across it. */
static inline void quatDirZBare(void *out, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(q));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store((char *)(out), 6);
    }
#else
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
        : : "r"(out), "r"(q));
#endif
}

static inline int climb(char *p, void *a, int b, void *c, void *d, void *e, float x, float y, float r, float h)
{
    int found;
    void *other;
    *(float *)(p + 0x38) = y;
    *(float *)(p + 0x3C) = x;
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x80) = 0;
    *(float *)(p + 0x8C) = h;
    found = (int)func_000599B8(p, a, b, c, d, e, r, h);
    if (found == 0) {
        other = func_00059EA0(a, e);
        if (other != 0)
            found = (int)func_000599B8(p, other, b, c, d, e, r, h);
    }
    return found;
}

static inline void quatPosToMatrixPinned(Vec4 *m, Vec4 *qp, Vec4 *pos)
{
    /* The quaternion is pinned to $v1, as in the Original. */
    Vec4 *mm = m;
    register Vec4 *q REGPIN("$3") = qp;
    register Vec4 *pp REGPIN("$5") = pos;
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
        vu0_store((char *)(mm), 14);
        vu0_store((char *)(mm) + 0x10, 15);
        vu0_store((char *)(mm) + 0x20, 16);
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(mm) + 0x30, 4);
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(mm), "r"(pp), "r"(q));
#endif
}

static inline void quatDirZ(void *out, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(q));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store((char *)(out), 6);
    }
#else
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
#endif
}

/* quatDirZ that also hands c back, so gcc stops assuming that c cannot point into the stack.
 * The Original keeps the stores through c ordered against the stack copy that follows. */
static inline char *quatDirZSelf(Vec4 *out, Vec4 *q, char *c)
{
    char *self;

#ifdef TARGET_PC
    {
        self = (c);
        vu0_load(4, (char *)(q));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store((char *)(out), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%2)\n"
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
                         "sqc2 vf6, 0x0(%1)\n"
                         : "=r"(self)
                         : "r"(out), "r"(q), "0"(c)
                         : "memory");
#endif
    return self;
}

static inline void transformPoint(void *out, void *q, void *v, void *pos)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q), "r"(v), "r"(pos));
#endif
}

static inline float distanceXZ(void *a, void *b)
{
    float d;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), 5, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[0]);
        __builtin_memcpy(g2, &vu0_q, 4);
        { int t_ = (int)(g2[0]);
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
#endif
    return d;
}

/* charrootdyn_checkParentGPPlaneDir, inlined. */
static inline int checkParentPlaneDir(void *hit, char *c, float y)
{
    Vec4 dir;
    Vec4 from;
    Vec4 to;
    Vec4 v;

    if (((Character *)c)->parent != 0) {
        quatDirZ(&dir, ((Character *)c)->quaternion);
        GetPlaneFittingVector(&dir, GetGeometryPointerSurfacePlane(c + 0xC0), &dir);
        vu0_normalize3(&dir, &dir);
        vu0_scale3(&dir, &dir, ((Character *)c)->nipLength);
        v.q = ZeroPoint.q;
        v.f[1] = y;
        transformPoint(&from, ((Character *)c)->quaternion, &v, ((Character *)c)->position);
        vu0_add3(&to, &from, &dir);
        return ClipCollisionFinder(hit, &from, &to, c + 0xE20);
    }
    return 0;
}

/* charrootdyn_checkZplane, inlined. */
static inline int checkZplane(void *hit, char *c, float height)
{
    char *o = c;
    Vec4 v;
    Vec4 from;
    Vec4 to;
    Vec4 m[4];
    Vec4 off;

    quatPosToMatrixPinned(m, ((Character *)c)->quaternion, ((Character *)c)->position);
    {
        register Vec4 *zero REGPIN("$3") = &ZeroPoint;

        v.q = zero->q;
    }
    v.f[2] = ((Character *)c)->nipLength;
    vu0_apply(&to, m, &v);
    off.q = (*(Vec4 *)&ZeroVector).q;
    off.f[1] = height;
    vu0_apply(&off, m, &off);
    vu0_add3(&to, &to, &off);
    vu0_add3(&from, *(Vec4 **)(o + 0x138), &off);
    return ClipCollisionFinder(hit, &from, &to, c + 0xE20);
}

static inline void resetFindFlag(char *c)
{
    if (*(int *)(c + 0xF3C) != 0) {
        *(int *)(c + 0xF3C) = 0;
        DeleteTwoWayLink(c + 0xF30);
    }
}

static inline void linkToHitObject(void *hit, void *link)
{
    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(hit)) + 0x118, link);
}

/* charrootdyn_setVColFindFlag, inlined. */
static inline void setFindFlag(char *c, void *hit)
{
    void *link = c + 0xF30;

    if (*(int *)(c + 0xF3C) != 0) {
        *(int *)(c + 0xF3C) = 0;
        DeleteTwoWayLink(link);
    }
    linkToHitObject(hit, link);
    CopyGeometryPointer(c + 0xEF0, hit);
    *(int *)(c + 0xF3C) = 1;
}

/* Looks for a climbable edge above the hit; b is the step direction. */
static inline int findEdge(char *p, void *a, int b, void *from, void *to, void *finder, float x,
                           float y, float r, float h)
{
    int found;
    void *other;

    *(float *)(p + 0x38) = y;
    *(float *)(p + 0x3C) = x;
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x80) = 0;
    *(float *)(p + 0x8C) = h;
    found = (int)func_000599B8(p, a, b, from, to, finder, r, h);
    if (found == 0) {
        other = func_00059EA0(a, finder);
        if (other != 0) {
            found = (int)func_000599B8(p, other, b, from, to, finder, r, h);
        }
    }
    return found;
}

/* Listing from as an unused input keeps it in use past the copies, which orders the
 * parameter saves like the Original. */
static inline void segmentDelta(void *out, void *a, void *b, void *from)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store((char *)(out), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "r"(from)
                         : "memory");
#endif
}

/* How steep a plane is: the square of its normal's height over its horizontal length. */
static inline float slopeSquared(Vec4s *normal, float y)
{
    float across = vu0_lengthSqXZ(normal);

    return across != 0.0f ? y * y / across : 3.40282347e+38f;
}

/* Moves point horizontally onto a steep plane, and past it by keep. push is the part for keep
 * alone. */
static inline void followWall(Vec4s *out, Vec4s *push, Vec4s *point, Vec4s *plane, float keep)
{
    Vec4s across;
    Vec4s move;
    float inverse;

    QWORD(&across) = QWORD(plane);
    across.y = 0.0f;
    vu0_normalize3(&across, &across);
    inverse = 1.0f / vu0_dot3(&across, plane);
    vu0_scale4(push, &across, keep * inverse);
    vu0_scale4(&move, &across, -GetPointDistanceFromPlane(plane, point) * inverse);
    vu0_add3(&move, &move, push);
    vu0_add3(out, point, &move);
}

static inline int layoutLevel(int object)
{
    return FIELD(FIELD(GetLayoutClass(object), char *, 0x174), int, 0x20);
}

static inline void noteHit(SlideResult *out, void *bossInfo, PlaneHit *hit)
{
    int level = layoutLevel(hit->layout.object);

    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
    getBossDBInfo(bossInfo, hit);
}

static inline void copyLayout(SurfaceKey *to, SurfaceKey *from)
{
    to->object = from->object;
    to->index = from->index;
}

static inline void noteHit2(SlideResult *out, void *bossInfo, int object, PlaneHit *hit)
{
    int level = layoutLevel(object);

    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
    getBossDBInfo(bossInfo, hit);
}

static inline void quatToMatrix(Vec4 *m, Vec4 *quat)
{
    register Vec4 *o REGPIN("$3") = m;

#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_store((char *)(o), 14);
        vu0_store((char *)(o) + 0x10, 15);
        vu0_store((char *)(o) + 0x20, 16);
    }
#else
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
                         : "r"(o), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(&m[3]), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m[3]));
#endif
}

/* Rotation and translation as two asms, so the translation address is set up between them. */
static inline void quatPosToMatrixSplit(Vec4 *m, Vec4 *quat, Vec4 *pos)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
    }
#else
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
                         : "r"(m), "r"(quat)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(pos)
                         : "memory");
#endif
}

static inline void clearVec(void *v)
{
#ifdef TARGET_PC
    {
        vu0_store((char *)(v), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v), "r"(v));
#endif
}

static inline void rotate(void *out, void *v, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf00, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(q), "r"(q), "r"(v) : "memory");
#endif
}

static inline int *judgeArg(int *out, char *p, int flag)
{
    out[0] = ((*(unsigned int *)(p + 0x68) >> 11) & 1) ? flag != 0 : 0;
    out[1] = (*(unsigned int *)(p + 0x68) >> 15) & 1;
    return out;
}

static inline int slidecollision(void *a, void *b, void *c, void *d, void *e, void *f, char *o, float g, float h)
{
    int fl[2];

    if (o != 0)
        return PORT_charrootdyn_slidecollisionCB_1(g, h, a, b, c, d, e, f, charrootdyn_slideExceptionJudgeCB,
                judgeArg(fl, o, 1));
    return PORT_charrootdyn_slidecollisionCB_1(g, h, a, b, c, d, e, f, o, 0);
}

static inline void vecZero(void *p)
{
#ifdef TARGET_PC
    {
        __builtin_memset((char *)(p), 0, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(p) : "memory");
#endif
}

static inline void CopyVector3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline float turnAngle(Vec4 *plane, void *q)
{
    Vec4 coord, dir;

    GetPlaneZTopYPlaneCoordQuaternion(&coord, plane);
    vu0_axisZ(&dir, q);
    return GetTurnYAngleFromGlobalDir(&coord, &dir);
}

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quaternion));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion)
                         : "memory");
#endif
}

/* rotatePoint with the final store apart, as the first use needs. */
static inline void rotateBy(void *out, void *point, void *quaternion)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quaternion));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         :
                         : "r"(quaternion)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)" : : "r"(out) : "memory");
#endif
}

static inline int clip(ClipHit *hit, Vec4 *from, Vec4 *to, void *finder, void *callback, void *argument)
{
    if (callback != 0)
        return ClipCollisionFinderCallBack(hit, from, to, finder, callback, argument);
    return ClipCollisionFinder(hit, from, to, finder);
}

/* Finds the ground below or ahead, unless the character would be under its plane. */
static inline int findLanding(ClipHit *hit, Vec4 *start, Vec4 *center, Vec4 *velocity, void *finder,
                              void *callback, void *argument, float height)
{
    Vec4 ahead;
    Vec4 below;
    Vec4 direction;
    int found;

    vu0_normalize3(&direction, velocity);
    vu0_scale3(&direction, &direction, height);
    vu0_add3(&ahead, start, &direction);
    below.q = start->q;
    below.f[1] -= height;
    found = clip(hit, start, &below, finder, callback, argument);
    if (found == 0) {
        if (callback != 0)
            found = ClipCollisionFinderCallBack(hit, start, &ahead, finder, callback, argument);
        else
            found = ClipCollisionFinder(hit, start, &ahead, finder);
    }
    if (found) {
        Vec4 last;
        Vec4 landed;
        Vec4 moved;
        void *entry = GetGeometryPointerCollisionDB(hit);

        vu0_sub3(&moved, &hit->point, start);
        vu0_add3(&landed, center, &moved);
        GetCollisionDBLastPointOnCurrentPlane(&last, entry, &landed);
        return -0.001f <= GetPointDistanceFromPlane(GetCollisionDBPlane(entry), &last);
    }
    return 0;
}

static inline int getWaterStatus(char *c, Vec4 *out, void *group, void *finder, Vec4 *point,
                                 float height)
{
    Vec4 adjusted;
    ClipHit water;
    ClipHit obstacle;
    Vec4 finish;
    ClipHit obstacle2;
    Vec4 finish2;
    int ok;
    float below;

    adjusted.q = point->q;
    adjusted.f[1] += height;
    if (CheckUnderVariableXZSurface(&water, point, &adjusted, group)) {
        finish.q = point->q;
        finish.f[1] += height;
        if (ClipCollisionFinderCallBack(&obstacle, point, &finish, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0) &&
            obstacle.point.f[1] > water.point.f[1]) {
            ok = 0;
        } else {
            ok = 1;
            out->q = water.point.q;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        finish2.q = out->q;
        finish2.f[1] += height + height;
        if (ClipCollisionFinderCallBack(&obstacle2, out, &finish2, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0)) {
            register float y REGPIN("$f0") = out->f[1];

            below = y - obstacle2.point.f[1];
        } else {
            below = -height * 2.0f;
        }
        *(float *)(c + 0x10C4) = below;
        ASM_BARRIER_VOLATILE("" : : : "memory");
        *(char *)(c + 0x362) = 1;
        *(float *)(c + 0x10C8) = out->f[1];
        *(float *)(c + 0x10CC) = out->f[1] - (point->f[1] + height);
    }
    return *(char *)(c + 0x362);
}

/* quatPosToMatrixSplit with its own copies of the pointers and a read-write matrix operand. */
static inline void quatPosToMatrixSplitCopy(float *out0, float *quat, float *pos)
{
    float *out = out0;
    float *pp = pos;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(out) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : "+r"(out) : "r"(pp) : "memory");
#endif
}

static inline void diffq(float *d, float *a, float *b, float *c)
{
    float *p = d;
    GetDifferencialQuaternionWithNoRegularize(p, a, b, c);
}

static inline void gpPos(float *d, void *g)
{
    float *p = d;
    GetGeometryPointerPosition(p, g);
}

/* quatPosToMatrixSplitCopy with the matrix pinned to $v1. */
static inline void quatPosToMatrixSplitV1(float *out0, float *quat, float *pos)
{
    register float *out REGPIN("$3") = out0;
    float *pp = pos;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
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
                         : : "r"(out), "r"(quat) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(out) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : "+r"(out) : "r"(pp) : "memory");
#endif
}

static inline void fitYQ(float *out, float *dir, float *q)
{
    float y[4] __attribute__((aligned(16)));
    float z[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));

    vu0_axisY(y, q);
    vu0_axisZ(z, q);
    GetDifferencialQuaternionWithNoRegularize(d, dir, y, z);
    vu0_quatMul(out, d, q);
    vu0_normalize4To(out, out);
}

static inline void localOffset(Vec4 *local, Vec4 *global, float *q, Vec4 *offset, void *gp)
{
    Vec4 v;
    Vec4 pos;
    Vec4 m[4];
    Vec4 inv[4];

    v.q = offset->q;
    GetGeometryPointerPosition(&pos, gp);
    { float *mp = m[0].f; register Vec4 *pp REGPIN("$4") = &pos;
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
        vu0_store((char *)(mp), 14);
        vu0_store((char *)(mp) + 0x10, 15);
        vu0_store((char *)(mp) + 0x20, 16);
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(mp) + 0x30, 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        "lqc2 vf4, 0x0(%2)\n"
        "vmove.w vf4, vf0\n"
        "sqc2 vf4, 0x30(%1)\n"
        ".set reorder\n"
        : : "r"(q), "r"(mp), "r"(pp));
#endif
    }
    vu0_invert(inv, m);
    vu0_apply(local, inv, &v);
    v.q = local->q;
    local->f[3] = 0.0f;
    local->f[2] = 0.0f;
    local->f[0] = 0.0f;
    v.f[3] = 0.0f;
    v.f[1] = 0.0f;
    vu0_apply(global, m, &v);
    global->f[1] = 0.0f;
}

static inline void interpVector(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f) {
        out->q = a->q;
    } else {
        vu0_lerp4(out, a, b, t);
    }
    out->f[3] = 0.0f;
}

static inline void setFilter(CollFilterObj *w, CollFilter *fp, CollAttr *attr)
{
    if (attr != 0) {
        w->f.fC = attr->b10;
        w->f.f18 = attr->b12;
        w->f.f1C = attr->b14;
        w->f.f20 = attr->b16;
        fp->f0 = attr->b5;
        w->f.f4 = attr->b6;
        w->f.f8 = attr->b7;
        w->f.f10 = attr->b8;
        w->f.f14 = attr->b9;
    } else {
        w->f.f1C = 0;
        w->f.f18 = 0;
        w->f.f14 = 0;
        w->f.f10 = 0;
        w->f.fC = 0;
        w->f.f8 = 0;
        w->f.f4 = 0;
        fp->f0 = 0;
        w->f.f20 = 1;
    }
}

static inline int allSet(CollFilter *fp)
{
    return fp->f0 && fp->f4 && fp->f8 && fp->fC && fp->f10 && fp->f14 && fp->f18 && fp->f1C;
}

/* charrootdyn_getCollisionDB, inlined with a filter callback. */
static inline void getCollisionDB(void *finder, void *group, void *col, void *geom, int (*cb)(),
                                  CollFilterObj *w, CollAttr *attr, float radius)
{
    CollFilter *fp = &w->f;

    setFilter(w, fp, attr);
    PORT_GetCollisionDBCallBack_2(finder, group, col, geom, cb, 0, 0, allSet(fp) ? 0 : func_00058F50, fp, radius);
}

static inline void quatNormalize(void *d, void *a)
{
    vu0_normalize4(d);
}

static inline int hitJudge(void *out, void *from, void *to, void *finder)
{
    return ClipCollisionFinderCallBack(out, from, to, finder, charrootdyn_slideExceptionJudgeCB, 0);
}

/* Slides against walls; the layout definition picks which walls are skipped. */
static inline int slideByDef(void *out, void *from, void *to, void *delta, void *finder, char *def,
                             float radius, Flags *flags)
{
    if (def != 0) {
        register Flags *p REGPIN("$3") = flags;
        Flags *f = p;

        p->a = (*(unsigned int *)(def + 0x68) >> 11) & 1;
        flags->b = (*(unsigned int *)(def + 0x68) >> 15) & 1;
        return PORT_charrootdyn_slidecollisionCB_3(out, from, to, delta, radius, 0.01f, finder, 0,
                charrootdyn_slideExceptionJudgeCB, f);
    }
    return PORT_charrootdyn_slidecollisionCB_3(out, from, to, delta, radius, 0.01f, finder, 0, 0, 0);
}

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline void rotateAndMove(void *out, void *v, void *pos, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(pos));
#endif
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
#endif
}

static inline void resetSlide(char *c)
{
    FIELD(c, char, 0x10A1) = 0;
    FIELD(c, char, 0xC96) = 0;
    vecZero(c + 0xAB0);
    FIELD(c, char, 0xC95) = 0;
    vecZero(c + 0x9D0);
}

static inline void resetVelocity(char *c)
{
    vecZero(c + 0x30);
    *FIELD(c, s128 *, 0x19C) = FIELD(c, s128, 0x30);
    FIELD(FIELD(c, char *, 0x19C), s128, 0x10) = FIELD(c, s128, 0x30);
    FIELD(FIELD(c, char *, 0x19C), unsigned char, 0x8E) = FIELD(c, unsigned char, 0x124);
    FIELD(FIELD(c, char *, 0x19C), s128, 0x30) = ZeroVector;
    FIELD(FIELD(c, char *, 0x19C), int, 0x88) = 0;
}

static inline void resetGeoDynamics(char *c)
{
    FIELD(c, int, 0xA20) = 0;
    resetSlide(c);
    resetVelocity(c);
}

/* Runs the start function of the new kind for the kind it changes from. */
static inline void startDynamics(void *object, unsigned int *kind, void *from, Vec4 *velocity)
{
    DynamicsStart *start = dldEntry(kind);

    if (start != 0) {
        char *c = GetCharacterClass(object);
        void *entry;

        if (((Character *)c)->unkA27 != 0) {
            ((Character *)c)->unkA27 = 0;
            from = 0;
        }
        do {
            entry = dldEntry(&start->from);
            if (entry == 0 || entry == from) {
                if (start->start != 0)
                    start->start(object, c, velocity);
                break;
            }
            start++;
        } while (entry != 0);
    }
}

/* ResetCharacterClassDynamicsElement, inlined. */
static inline void resetElement(char *p)
{
    *(char *)(p + 0x531) = 0;
    *(char *)(p + 0x10C0) = 0;
    *(char *)(p + 0x35D) = 0;
    *(char *)(p + 0x35C) = 0;
    *(char *)(p + 0x35E) = 0;
    *(char *)(p + 0x35F) = 0;
    *(int *)(p + 0xFC0) = 0;
    *(char *)(p + 0x530) = 0;
    *(char *)(p + 0x535) = 0;
    *(char *)(p + 0x10A4) = 0;
    *(char *)(p + 0x10A3) = 0;
    *(char *)(p + 0x10A1) = 0;
    *(char *)(p + 0x10A6) = 0;
    ResetCharacterClassWaterStatus(p);
    UnlinkSecureParentInfo(p + 0xF70);
    if (*(int *)(p + 0xF3C) != 0) {
        *(int *)(p + 0xF3C) = 0;
        DeleteTwoWayLink(p + 0xF30);
    }
    if (*(int *)(p + 0xE70) != 0) {
        *(int *)(p + 0xE70) = 0;
        DeleteTwoWayLink(p + 0xF60);
    }
    UnlinkSecureParentInfo(p + 0xDA0);
    *(int *)(p + 0xFD0) = 0;
    *(int *)(p + 0x610) = 0;
    *(int *)(p + 0x670) = 0;
    ((Character *)p)->attribute = 0;
    *(int *)(p + 0x6B4) = 0;
    *(int *)(p + 0xEE8) = 0;
    *(int *)(p + 0x6B8) = 0;
    *(int *)(p + 0x6C0) = 0;
    ((Character *)p)->plane.q = (*(s128 *)&YUnitVector);
    *(char *)(p + 0xA24) = 1;
    *(char *)(p + 0x10A7) = 0;
    *(char *)(p + 0xA95) = 0;
    *(char *)(p + 0xA94) = 0;
    if (*(int *)(p + 0xFF0) != 0) {
        *(int *)(p + 0xFF0) = 0;
        DeleteTwoWayLink(p + 0x1010);
    }
    *(int *)(p + 0xFF4) = 0;
}

static inline void advance(char *layout, float dt)
{
    Vec4 step;

    vu0_scale3(&step, layout + 0x30, dt);
    vu0_add3(FIELD(layout, void *, 0x134), FIELD(layout, void *, 0x138), &step);
}

static inline void interpolate(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f)
        out->q = a->q;
    else
        vu0_lerp4(out, a, b, t);
    out->f[3] = 1.0f;
}

/* directplay, inlined. */
static inline void playDirectly(void *object, Vec4 *move, float t, float inverseDt)
{
    char *c = GetCharacterClass(object);
    void *rotation = *(void **)&((Character *)c)->quaternion;
    void *turn = c + 0x60;
    Vec4 *position = ((Character *)c)->position;
    void *offset = c + 0x70;
    Vec4 *last = FIELD(c, Vec4 *, 0x138);
    Vec4 *velocity;
    Vec4 to;
    Vec4 scaled;
    Vec4 delta;

    ForceUnparentLayoutObj(object);
    vu0_clear(rotation);
    vu0_clear(turn);
    vecZero(offset);
    vu0_mul3(&scaled, move, c + 0xA0);
    if (((Character *)c)->mode == 1)
        vu0_add3(&to, c + 0x1080, &scaled);
    else
        vu0_add3(&to, c, &scaled);
    vu0_add3(&to, &to, offset);
    interpolate(position, &to, position, t);
    velocity = (Vec4 *)(c + 0x30);
    vu0_sub4(&delta, position, last);
    vu0_scale3(velocity, &delta, inverseDt);
    *(int *)&velocity->f[3] = 0;
    last->q = position->q;
    charrootdyn_getRegularColFinderPosition(c + 0x4C0, c, rotation, position);
    if (FIELD(c, char *, 0x19C) != 0)
        FIELD(FIELD(c, char *, 0x19C), char, 0x8C) = 1;
}

static inline void slowDown(char *c, float dt)
{
    if (FIELD(c, float, 0x34) > 0.0f)
        FIELD(c, float, 0x34) += dt * (FIELD(c, float, 0x34) < 0.0f ? 20.0f : -20.0f);
}

static inline void transformBack(void *out, void *move, void *position, void *rotation)
{
    Vec4 back;

    vu0_scale3(&back, move, -1.0f);
    rotateAndMove(out, &back, position, rotation);
}

static inline void relink(void *parent, void *group, void *pos)
{
    UnlinkSecureParentInfo(parent);
    LinkSecureParentInfoByDBPos(parent, group, pos);
}

/* charrootdyn_memoryposition, inlined. */
static inline void memoryPosition(void *object, void *rotation, void *position, void *move, float t)
{
    char *c = GetCharacterClass(object);
    char **definition = (char **)(c + 0x1C0);
    Vec4 global;

    charrootdyn_getInterpPoint(c + 0x700, move, c + 0x700, t);
    if ((FIELD(*definition, unsigned int, 0x68) >> 25) & 1) {
        if (FIELD(c, int, 0x106C) == 0 && t >= 1.0f) {
            transformBack(&global, move, position, rotation);
            if (((Character *)c)->parent != 0 && (unsigned int)(FIELD(c, int, 0xF0) - 2) < 2u) {
                relink(c + 0x1020, c + 0xC0, &global);
            } else {
                SetGeometryPointerGlobalState(c + 0x1020, rotation, &global);
                FIELD(c, int, 0x106C) = 1;
            }
        }
    } else {
        UnlinkSecureParentInfo(c + 0x1020);
    }
}

/* Puts the character in the group of the object that it stands on. */
static inline void joinParentGroup(void *object, char *orient)
{
    void *gp = orient + 0xC0;
    void *parent = GetGeometryPointerObject(gp);

    if (parent != object) {
        char *c = GetCharacterClass(parent);
        char *layout = GetLayoutClass(parent);

        if (layout != 0 && FIELD(layout, void *, 0x18C) != 0)
            FIELD(layout, LinkFunc *, 0x18C)(object, gp);
        if (c != 0) {
            isysAddGroupWithLinkParam(object, c + 0x10E4, 0, 0);
        } else if (layout != 0) {
            gp = layout + 0xC0;
            if (gp != 0) {
                void *below = GetGeometryPointerObject(gp);

                if (below != 0) {
                    c = GetCharacterClass(below);
                    if (c != 0)
                        isysAddGroupWithLinkParam(object, c + 0x10E4, 0, 0);
                }
            }
        }
    }
}

/* Records the wind's and the speed's strengths along the ground. */
static inline void measureWind(char *c)
{
    Vec4 up;
    Vec4 alongWind;
    Vec4 alongSpeed;

    vu0_axisY(&up, *(void **)&((Character *)c)->quaternion);
    GetPlaneFittingVector(&alongWind, &up, FIELD(c, char *, 0x19C) + 0x60);
    FIELD(c, float, 0x514) = vu0_length3(&alongWind);
    GetPlaneFittingVector(&alongSpeed, &up, FIELD(c, char *, 0x19C) + 0x70);
    FIELD(c, float, 0x518) = vu0_lengthSq3(&alongSpeed);
}

static inline void blendQuaternion(void *out, void *a, void *b, float t)
{
    QVec tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((QVec *)b)->q;
    dot.f = vu0_dot4(a, &tmp);
    if (dot.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    vu0_lerp4(out, a, &tmp, t);
}

static inline int rotationSpeed(float *output, float *quaternion, float scale)
{
    float angle = iosGetACosfExact(quaternion[3]);
    angle = (angle + angle) * scale;
    output[4] = angle;
    if (vu0_lengthSq3(quaternion) != 0.0f && angle != 0.0f) {
        vu0_normalize3(output, quaternion);
        output[3] = 0.0f;
        return 1;
    }
    return 0;
}

static inline void direction(void *out, void *to, void *from)
{
    sub3(out, to, from);
    vu0_normalize3(out, out);
}

/* transformPoint with the point listed before the quaternion, the order these calls need. */
static inline void transformPointQuatLast(void *out, void *v, void *quat, void *pos)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(v), "r"(quat), "r"(pos));
#endif
}

static inline void makePoint(Vec4 *out, float r, float a)
{
    short ang = (int)(a * 32768.0f / 3.1415927f);
    out->i[0] = 0;
    out->f[1] = r * iosGetTableSin(ang);
    out->f[2] = r * iosGetTableCos(ang);
    out->f[3] = 1.0f;
}

static inline int blocked(void *ctx, Vec4 *to, Vec4 *from, void *db, int (*cb)())
{
    return ClipCollisionFinderCallBack(ctx, to, from, db, cb, 0);
}

/* out = rotate v by quat, then translate by pos. */
static inline void quatPosApply(float *out, float *quat, float *pos, float *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" : : "r"(v));
#endif
#ifdef TARGET_PC
    {
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
    }
#else
    __asm__ __volatile__("lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
                         QUAT_MATRIX_BODY
                         : : "r"(pos), "r"(quat) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
#endif
}

static inline void yqFromYDir(float *out, float *dir, float *q)
{
    Vec4f y;
    Vec4f z;
    Vec4f d;

    vu0_axisY(y, q);
    vu0_axisZ(z, q);
    GetDifferencialQuaternionWithNoRegularize(d, dir, y, z);
    vu0_quatMul(out, d, q);
    vu0_normalize4To(out, out);
}

static inline int groundNormals(void *plane, Vec4 *points, int p2, Vec4 *pos, float lim0, float lim1, int p6, int p7,
                                void *gp)
{
    return PORT_getAverageNormal_4(plane,
        lim0, points, p2, pos, lim0, lim1, p6, p7, GetGeometryPointerSurfacePlane(gp));
}

static inline void MakeMatrix(void *dst, void *q, void *pos)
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
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0(%1)\n"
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
                         "sqc2 vf14, 0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         ".set reorder\n"
                         : "+r"(dst) : "r"(q), "r"(pos) : "memory");
#endif
}

/* quatToMatrix without the pin, the fourth row or a clobber. */
static inline void quatToMatrixBare(void *out, void *quat)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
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
                         : : "r"(out), "r"(quat));
#endif
}

static inline int detectEdges(EdgeInfo *info, EdgeObj *obj, void *db, void *a2, void *a3, void *t0, void *t1)
{
    EdgeInfo *p;
    int n = GetCollisionDBEdgeInfoNext3(info, db);
    int res = 0;

    p = info;

    while (n-- != 0) {
        res |= func_0005A078(obj, p++, db, a2, a3, t0, t1);
    }
    return res;
}

/* Matrix from quaternion and position in one asm that clobbers memory. */
static inline void quatPosToMatrixClobber(void *m, void *quat, void *pos)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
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
                         : : "r"(m), "r"(quat), "r"(pos) : "memory");
#endif
}

static inline int isHit(unsigned EE_LONG material)
{
    int r = 0;
    if (material == 0x34000000ULL || material == 0x64000000ULL || material == 0x68000000ULL)
        r = 1;
    return r;
}

/* Matrix from the quaternion qp[1], translation qp[0]. */
static inline void quatToMatrixNext(Vec4 *m_, Vec4 *qp)
{
    register Vec4 *m REGPIN("$2") = m_;
    Vec4 *q1 = qp + 1;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(qp));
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
        vu0_load(4, (char *)(q1));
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q1), "r"(qp) : "memory");
#endif
}

/* Updates the root's velocity, direction, speed, relative rotation and distance moved, in the parent's frame. */
static void func_000586C0(Character *chr, float dt, float invdt)
{
    Vec4 q;
    Vec4 tmp;
    s128 pos;
    s128 pt;
    s128 vel;
    Vec4 *rel = &chr->relQuat;
    void *gp;
    RootDyn *dyn;
    Vec4 *prev;

    if (chr->parent != 0) {
        gp = chr->gp;
        GetGeometryPointerQuaternion(&q, gp);
        vu0_quatConj(&tmp, &chr->prevQuat);
        vu0_quatMul(rel, &q, &tmp);
        vu0_normalize4To(rel, rel);
    } else {
        vu0_clear(rel);
        gp = chr->gp;
    }
    dyn = chr->dyn;
    prev = &dyn->prevVel;
    if (chr->parent != 0) {
        int legal = CheckLegalCollisionGP(gp);
        Vec4 *a, *b;
        GetGeometryPointerPosition((Vec4 *)&pos, gp);
        prev->q = dyn->vel.q;
        if (legal) {
            GetCollisionDBCurrentPointOnLastPlane((Vec4 *)&pt, gp, (Vec4 *)&pos);
            a = (Vec4 *)&pos;
            b = (Vec4 *)&pt;
        } else {
            a = (Vec4 *)&pos;
            b = &chr->dyn->last;
        }
        vu0_sub4(&dyn->vel, a, b);
        vu0_scale3(&dyn->vel, &dyn->vel, invdt);
        if (dt < 0.033333333f) {
            vu0_lerp4(&dyn->vel, &dyn->vel, prev, dt * 30.0f);
        }
        if (chr->dyn->parented != 0) {
            float t = dt * 30.0f;
            float len;
            float s;
            vu0_sub4((Vec4 *)&vel, &dyn->vel, prev);
            vu0_scale3((Vec4 *)&vel, (Vec4 *)&vel, invdt);
            if (0.033333333f < dt) {
                chr->dyn->dirVel.q = vel;
            } else {
                vu0_lerp4(&chr->dyn->dirVel, (Vec4 *)&vel, &chr->dyn->dirVel, t);
            }
            len = vu0_length3((Vec4 *)&vel);
            if (vu0_lengthSq3(&dyn->vel) >= vu0_lengthSq3(prev)) {
                s = len;
            } else {
                s = -len;
            }
            if (!(0.033333333f < dt)) {
                chr->dyn->speed = s * t + chr->dyn->speed * (1.0f - t);
            } else {
                chr->dyn->speed = s;
            }
        } else {
            chr->dyn->dirVel.q = ZeroVector;
            chr->dyn->speed = 0.0f;
        }
        chr->dyn->parented = chr->parent;
    } else {
        {
            s128 q = chr->pos.q;
            dyn->vel.q = q;
        }
        chr->dyn->prevVel.q = chr->pos.q;
        chr->dyn->parented = chr->parent;
        chr->dyn->dirVel.q = ZeroVector;
        chr->dyn->speed = 0.0f;
    }
    if (chr->parent != 0) {
        vu0_sub3(&tmp, &chr->pos, &chr->dyn->vel);
        chr->moved = vu0_length3(&tmp);
    } else {
        chr->moved = vu0_length3(&chr->pos);
    }
}

/* Takes the pending motion-root offset (cleared after reading), limited per axis and sign by the dld limit table
 * of the parent node or else the motion. */
void charrootdyn_acceptMotionRootOffset(Vec4 *out, Character *obj, float scale)
{
    Vec4 v;
    Vec4 stab;
    Vec4 mat[4];
    Vec4 inv[4];
    Vec4 quat;
    Vec4 res;
    float *lim;
    int s;
    Vec4 *ro = &obj->rootOffset;

    v.q = ro->q;
#ifdef TARGET_PC
    {
        __builtin_memset((char *)(ro), 0, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(ro));
#endif
    if (vu0_lengthSq3(&v) > 0) {
        if (obj->node != 0) {
            lim = dldEntry((int *)(obj->node + 0x20));
            if (lim != 0) {
                APPLY_OFFSET();
                return;
            }
        }
        lim = dldEntry((int *)((char *)obj->param + 0xB0));
        if (lim != 0) {
            APPLY_OFFSET();
            return;
        }
    }
#ifdef TARGET_PC
    {
        __builtin_memset((char *)(out), 0, 16);
    }
#else
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(out));
#endif
}

/* Collision callback that filters a surface by its attribute bits and plane. */
static int func_00058F50(void *col, CollFilter *f)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(col);
    unsigned EE_LONG t = attr & KIND(0x1F);
    unsigned EE_LONG k;

    if (t == KIND(6) || t == KIND(10) || t == KIND(5)) {
        return 0;
    }
    k = attr & SUB(0x1F);
    if (!f->f0 && k == SUB(12)) {
        return 0;
    }
    if (!f->f4 && k == SUB(13)) {
        return 0;
    }
    if (k == SUB(27)) {
        return 0;
    }
    if (!f->f8 && k == SUB(9)) {
        return 0;
    }
    if (!f->fC && (t == KIND(4) || t == KIND(23))) {
        return 0;
    }
    if (!f->f18 && k == SUB(1)) {
        return 0;
    }
    if (!f->f1C && k == SUB(18)) {
        return 0;
    }
    if (k == SUB(25)) {
        if (!f->f10 || f->f24 < GetCollisionDBPlane(col)[1]) {
            return 0;
        }
    }
    if (k == SUB(26)) {
        if (!f->f14 || f->f28 < -vu0_dot3(GetCollisionDBPlane(col), f->v30)) {
            return 0;
        }
    }
    if (k == SUB(15) && !f->f20) {
        return 0;
    }
    return (attr & ((unsigned EE_LONG)0xF << 42)) != ((unsigned EE_LONG)2 << 42);
}

/* Collision query with a filter built from the motion's collision attributes. */
int charrootdyn_getCollisionDB(void *a0, void *a1, void *gp, void *a3, void *t0, CollAttr *attr, float r)
{
    char *cls = GetCharacterClass(gp);
    CollFilterObj w;
    CollFilter *fp;
    int ret;
    int all;

    ret = cls[0x52F];
    if (ret) {
        fp = &w.f;
        memset(fp, 0, sizeof(CollFilter));
        w.obj = gp;
        if (attr != 0) {
            w.f.fC = attr->b10;
            w.f.f18 = attr->b12;
            w.f.f1C = attr->b14;
            w.f.f20 = attr->b16;
            fp->f0 = attr->b5;
            w.f.f4 = attr->b6;
            w.f.f8 = attr->b7;
            w.f.f10 = attr->b8;
            w.f.f14 = attr->b9;
        } else {
            w.f.f1C = 0;
            w.f.f18 = 0;
            w.f.f14 = 0;
            w.f.f10 = 0;
            w.f.fC = 0;
            w.f.f8 = 0;
            w.f.f4 = 0;
            fp->f0 = 0;
            w.f.f20 = 1;
        }
        if ((*(unsigned int *)(*(char **)(cls + 0x1140) + 0x9C) >> 1) & 1) {
            float *vel = (float *)(cls + 0x30);
            if (0.001f < vu0_lengthSq3(vel)) {
                vu0_normalize3(w.f.v30, vel);
                if (w.f.f10 && vu0_dot3(YUnitVectorInv, w.f.v30) < *(float *)(cls + 0x424)) {
                    w.f.f10 = 0;
                } else {
                    fp->f24 = *(float *)(cls + 0x428);
                }
                fp->f28 = *(float *)(cls + 0x42C);
            } else {
                w.f.f10 = 0;
                w.f.f14 = 0;
            }
        }
        all = fp->f0 && w.f.f4 && w.f.f8 && w.f.fC && w.f.f10 && w.f.f14 && w.f.f18 && w.f.f1C;
        if (*(int *)(cls + 0x358)) {
            ret = PORT_GetCollisionDBCallBack_5(a0, a1, a3, t0, func_00064300, 0, 0,
                   all ? 0 : func_00058F50, fp, r);
        } else {
            ret = PORT_GetCollisionDBCallBack_5(a0, a1, a3, t0, func_00064340, 0, 0,
                   all ? 0 : func_00058F50, fp, r);
        }
    }
    return ret;
}

void charrootdyn_getParentedEdgeInfo(char *obj, float *plane)
{
    int pts[3];
    float dir[4], cross1[4], cross2[4];
    int ok = 0;
    char *edge;
    int *p0, *p1;
    float deg, y, ang;
    float *pl;
    int one;

    *(int *)(obj + 0x610) = 0;
    if (*(int *)(obj + 0x124) != 0)
        ok = *(int *)(obj + 0xF0) == 4;
    if (ok) {
        edge = obj + 0xC0;
        GetCollisionEdgePointerVertexPoint3(pts, edge);
        p0 = (int *)pts[0];
        p1 = (int *)pts[1];
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(p1));
            vu0_load(6, (char *)(p0));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(dir), 5);
            vu0_load(5, (char *)(dir));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store((char *)(dir), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             "lqc2 vf5, 0x0(%2)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             : : "r"(p1), "r"(p0), "r"(dir) : "memory");
#endif
        deg = GetPlaneSlopeDegree(dir);
        if (deg > 90.0f)
            ang = 90.0f - (180.0f - deg);
        else
            ang = 90.0f - deg;
        *(float *)(obj + 0x624) = ang;
        one = 1;
        ASM_BARRIER_VOLATILE("" : "+r"(one));
        pl = plane;
        *(int *)(obj + 0x610) = one;
        if (pl == 0)
            pl = GetCollisionDBPlane(edge);
        y = pl[1];
        if (y < 0.0f ? y < -0.95f : y > 0.95f) {
            *(int *)(obj + 0x68C) = 0;
        } else if (*(float *)(obj + 0x624) > 85.0f) {
            *(int *)(obj + 0x68C) = 0;
        } else {
            vu0_cross(cross1, dir, YUnitVector);
            vu0_cross(cross2, cross1, dir);
            CompletePlaneD(cross2, p0);
            *(int *)(obj + 0x68C) = GetPointDistanceFromPlane(cross2, (void *)pts[2]) >= 0.0f ? -1 : 1;
        }
    }
}

static int func_00059628(char *obj, void *edge, void *db, void *db2, void *plane, unsigned flag, Vec4 *pos,
                         void *hint, int arg8)
{
    Vec4 p;
    Vec4 nrm;
    Vec4 q;
    Vec4 a[5];
    Vec4 b;
    Vec4 c;
    Vec4 *e[4];
    float rx;
    float rz;
    float dy;
    float d;
    void *n;
    char *dbp;
    float *ang;
    void *pl;
    int ret;

    ret = 0;
    p.q = pos->q;
    rx = *(float *)(obj + 0x38);
    rz = *(float *)(obj + 0x3C);
    p.f[1] = GetYHeightOfPlaneXZProjection(db2, pos);
    dy = p.f[1] - pos->f[1];
    d = ABS(GetPointDistanceFromPlane(plane, pos));
    if (dy * dy + d * d < rx * rx + rz * rz) {
        GetPlaneFittingPoint(&p, plane, &p);
        n = GetCollisionDBPlane(edge);
        vu0_normalize3(&nrm, n);
        vu0_scale3(&nrm, &nrm, 0.01f);
        vu0_add3(&q, &p, &nrm);
        if (ClipCollisionFinder(a, &q, hint, arg8)) {
            GetPlaneFittingPoint(&b, n, hint);
            vu0_add3(&c, &b, &nrm);
            if (ClipCollisionFinder(a, &q, &c, arg8)) {
                GetCollisionEdgePointerVertexPoint3(e, edge);
                vu0_add3(&q, e[2], &nrm);
                if (ClipCollisionFinder(a, &q, &c, arg8))
                    return 0;
            }
        }
        dbp = obj + 0x84;
        if (!GetCollisionEdgePointerOtherSideDBData(dbp, edge))
            return 0;
        CopyCollisionEdge(obj + 0x24, edge);
        GetGeometryPointerWithCollisionEdgeGlobalPoint(obj + 0x40, edge, &p, flag >> 31);
        if (GetCollisionEdgePointerOtherSideDBData(dbp, edge)) {
            *(int *)(obj + 0x80) = 1;
            ang = (float *)(obj + 0x8C);
            pl = GetCollisionDBPlane(dbp);
            *ang = iosGetACosfExact(vu0_dot3(GetCollisionDBPlane(db), pl)) * 57.29578f;
            *(u64 *)(obj + 0x90) = *GetCollisionDBAttributeAdr(dbp);
            GetCollisionDBSurfBoundary(a, db);
            if (GetPointDistanceFromPlane(pl, a) >= 0.0f)
                *ang = 6.2831852f - *ang;
            *ang = -(*ang - 90.0f);
        }
        *(s128 *)obj = pos->q;
        GetPlaneFittingPoint(obj + 0x10, plane, pos);
        *(float *)(obj + 0x38) = dy;
        *(float *)(obj + 0x3C) = d;
        *(int *)(obj + 0x20) = 1;
        ret = 1;
        *(float *)(obj + 0x34) = GetPlaneSlopeDegree(db2);
    }
    return ret;
}

/* Looks for an edge that one of the n points can grab, and checks that nothing is in the way. */
static int func_000599B8(char *out, void *surface, int n, Vec4 *pt, void *to, void *finder,
                         float slope, float reach)
{
    EdgePointer edges[27];
    EdgePointer *e;
    int count = collectEdges(edges, surface);
    int found = 0;

    e = edges;
    while (count--) {
        if (isEdgeSurface(e)) {
            found |= tryEdge(out, surface, e, n, pt, to, finder, slope, reach);
        }
        e++;
    }
    if (found) {
        Vec4 *ends[2];
        Vec4 normal;
        Vec4 offset;
        Vec4 p0;
        Vec4 p1;
        Vec4 left;
        Vec4 right;
        Vec4 dir;
        Vec4 pos;
        Vec4 hit[5];
        void *edge = out + 0x24;
        int haveDir;

        GetCollisionEdgePointerVertexPoint(ends, edge);
        normal.q = ((Vec4 * (*)(void *))GetCollisionDBPlane)(edge)->q;
        if (GetCollisionEdgePointerOtherSideDBData(&offset, edge)) {
            p0.q = ((Vec4 * (*)(void *))GetCollisionDBPlane)(&offset)->q;
            if (p0.f[1] < 0.0f) {
                vu0_add3(&normal, &normal, &p0);
                vu0_normalize3(&normal, &normal);
            }
        }
        haveDir = 0;
        GetGeometryPointerPosition(&pos, out + 0x40);
        vu0_scale4(&offset, &normal, 0.1f);
        vu0_add3(&p0, ends[0], &offset);
        vu0_add3(&p1, ends[1], &offset);
        vu0_add3(&pos, &pos, &offset);
        if (vu0_distSq(&pos, &p0) > 0.25f) {
            vu0_sub3(&dir, &p1, &p0);
            vu0_normalize3(&dir, &dir);
            vu0_scale3(&dir, &dir, 0.5f);
            vu0_sub3(&left, &pos, &dir);
            haveDir = 1;
        } else {
            left.q = p0.q;
        }
        if (vu0_distSq(&pos, &p1) > 0.25f) {
            if (haveDir == 0) {
                vu0_sub3(&dir, &p1, &p0);
                vu0_normalize3(&dir, &dir);
                vu0_scale3(&dir, &dir, 0.5f);
            }
            vu0_add3(&right, &pos, &dir);
        } else {
            right.q = p1.q;
        }
        if (ClipCollisionFinder(hit, &left, &pos, finder)) {
            found = 0;
        } else if (ClipCollisionFinder(hit, &right, &pos, finder)) {
            found = 0;
        }
    }
    return found;
}

static Surface *func_00059EA0(SurfaceKey *key, SurfaceList *list)
{
    Vec4f base;
    Vec4f boundary;
    Vec4f diff;
    Surface *s;
    int id;
    int i;

    if (key->index < 0) {
        i = list->count;
        if (list->limit < i)
            i = list->limit;
        s = list->surfaces;
        id = key->object;
        GetCollisionDBSurfBoundary(base, key);
        for (i--; i != -1; i--, s++) {
            if (s->id == 0)
                continue;
            if (s->id == id)
                continue;
            GetCollisionDBSurfBoundary(boundary, s);
            if (!NEAR(boundary[3] - base[3]))
                continue;
            vu0_sub4(diff, boundary, base);
            if (NEAR(diff[0]) && NEAR(diff[1]) && NEAR(diff[2]))
                return s;
        }
    }
    return 0;
}

static int func_0005A078(char *obj, void *edge, void *db, Vec4 *pos, int arg4, void *arg5, void *mtx)
{
    Vec4 p;
    Vec4 pl2;
    Vec4 pl;
    Vec4 *e[4];
    Vec4 w[8];
    Vec4 a[5];
    void *n;
    void *n2;
    float d;
    Vec4 *v0;
    Vec4 *v1;
    Vec4 *pn;
    Vec4 *pq;
    Vec4 *pa;
    Vec4 *pb;
    Vec4 *pp;
    float s;
    Vec4 *ppl;
    Vec4 *ppl2;

    n = GetCollisionDBPlane(edge);
    GetCollisionEdgePointerVertexPoint(e, edge);
    v0 = e[0];
    v1 = e[1];
    ppl = &pl;
    vu0_sub3(ppl, v1, v0);
    ppl2 = &pl2;
    CompletePlaneD(ppl, v1);
    d = 0.0f;
    if (GetPointDistanceFromPlane(ppl, pos) > 0.0f) {
        d = vu0_distSq(v1, pos);
        p.q = v1->q;
    } else {
        vu0_scale3(ppl2, ppl, -1.0f);
        CompletePlaneD(ppl2, v0);
        if (GetPointDistanceFromPlane(ppl2, pos) > 0.0f) {
            d = vu0_distSq(v0, pos);
            p.q = v0->q;
        } else {
            vu0_sub4(&w[1], pos, v0);
            vu0_cross(&w[0], ppl, &w[1]);
            if (vu0_lengthSq3(&w[0]) < 0.001f) {
                p.q = pos->q;
            } else {
                vu0_cross(&w[0], &w[0], ppl);
                CompletePlaneD(&w[0], v0);
                d = GetPointDistanceSquareFromUnnormalizedPlane(&w[0], pos);
                GetPlaneFittingPointForUnnormalizedPlane(&p, &w[0], pos);
            }
        }
    }
    if (mtx) {
        vu0_apply(&w[0], mtx, &p);
        if (w[0].f[2] <= 0.1f)
            return 0;
    }
    if (d < *(float *)(obj + 0x98) && GetCollisionEdgePointerOtherSideCollisionEdge(&w[1], edge)) {
    n2 = GetCollisionDBPlane(&w[1]);
    pn = &w[2];
    vu0_normalize3(pn, ppl);
    pq = &w[3];
    pa = &w[4];
    pb = &w[5];
    pp = &p;
    s = 0.1f;
    vu0_add3(pq, n, n2);
    vu0_normalize3(pq, pq);
    vu0_scale4(pq, pq, s);
    vu0_add3(pq, pp, pq);
    vu0_cross(pa, n, pn);
    vu0_scale4(pa, pa, s);
    vu0_scale4(&w[6], n, s);
    vu0_add3(pa, pa, &w[6]);
    vu0_add3(pa, pp, pa);
    vu0_cross(pb, pn, n2);
    vu0_scale4(pb, pb, s);
    vu0_scale4(&w[7], n2, s);
    vu0_add3(pb, pb, &w[7]);
    vu0_add3(pb, pp, pb);
        if (!ClipCollisionFinder(a, pa, pq, arg4) && !ClipCollisionFinder(a, pq, pb, arg4)) {
            *(float *)(obj + 0x98) = d;
            GetGeometryPointerWithCollisionEdgeGlobalPoint(obj + 0x40, &w[1], &p, 0);
            *(int *)(obj + 0x20) = 1;
            return 1;
        }
    }
    return 0;
}

void charrootdyn_updateParentPointGPInfo(char *o)
{
    Vec4 hit[5]; Vec4 v; Vec4 from; Vec4 to; Vec4 off; Vec4 matrix[4];
    Vec4 gpPos; Vec4 q; Vec4 dir; Vec4 pos; EE_LONG attr;
    char *gp = o + 0xC0;
    Vec4 *hp = hit;
    Vec4 *plane;
    Vec4 *qp;
    Vec4 *src;
    Vec4 *base = *(Vec4 **)(o + 0x138);
    Vec4 *cur = ((Character *)o)->position;
    Vec4 *rot = ((Character *)o)->quaternion;
    Vec4 *mp = matrix;
    quatPosToMatrixPosFirst(mp, rot, cur);
    { register Vec4 *dp REGPIN("$2") = &D_00136B20;
    dp->f[0] = 0.0f;
    dp->f[2] = 0.0f;
    vu0_apply(&off, matrix, dp); }
    vu0_add3(&from, base, &off);
    v.q = ZeroPoint.q;
    v.f[1] = -((Character *)o)->nipLength;
    vu0_apply(&to, matrix, &v);
    vu0_add3(&to, &to, &off);
    if (ClipCollisionFinderCallBack(hp, &from, &to, o + 0xE20, func_00064660, 0)) {
        GetGeometryPointerPosition(&gpPos, gp);
        if (hit[4].f[1] > gpPos.f[1])
            gp = (char *)hit;
    }
    plane = GetGeometryPointerSurfacePlane(gp);
    STORE_LOW64(GetGeometryPointerSurfaceAttribute, attr, gp);
    ((Character *)o)->attribute = attr;
    ((Character *)o)->attributeCopy = attr;
    ((Character *)o)->slope = GetPlaneSlopeDegree(plane);
    qp = ((Character *)o)->quaternion;
    ((Character *)o)->plane.q = plane->q;
    GetPlaneZTopYPlaneCoordQuaternion(&q, plane);
    { Vec4 *dp = &dir; quatDirZBare(dp, qp);
    ((Character *)o)->frontAngle = GetTurnYAngleFromGlobalDir(&q, dp); }
    src = ((Character *)o)->position;
    pos.q = src->q;
    climb(o + 0x5F0, gp, 1, &pos, src, o + 0xE20, 100.0f, ((Character *)o)->nipLength, 0.5f, 0.0f);
}

/* Looks over the group for a cloth chain that the character can catch. */
void charrootdyn_getChainStatus(void *self)
{
    GeometryPointer best;
    GeometryPointer gp;
    Vec4 pos;
    ClipHit hit;
    Character *cls;
    Character *c;
    float radius;
    float bestDist;
    float d;
    int found;
    void *o;
    int *g;

    cls = GetCharacterClass(self);
    radius = cls->param->chainRadius;
    if (!(0.0f < radius))
        return;
    bestDist = radius * radius;
    found = 0;
    o = 0;
    for (g = isysGroupForFirst(cls->group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        if (o == self)
            continue;
        c = GetCharacterClass(o);
        if (c != 0 && c->noChain != 0)
            continue;
        if (!CheckClothChainDetect(&gp, o, cls->position, radius))
            continue;
        GetGeometryPointerPosition(&pos, &gp);
        d = vu0_distSq(pos.f, cls->position->f);
        if (!(d < bestDist))
            continue;
        if (ClipCollisionFinderCallBack(&hit, cls->position, &pos, cls->clip, charrootdyn_slideExceptionJudgeCB, 0))
            continue;
        bestDist = d;
        found = 1;
        CopyGeometryPointer(&best, &gp);
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    if (found) {
        UnlinkSecureParentInfo(cls->parentInfo);
        LinkSecureParentInfoByGP(cls->parentInfo, &best);
    }
}

/* Probes the ground near a geometry pointer and records the hit, its distance and slope. */
int charrootdyn_getNipPlaneStatus(NipPlaneStatus *out, Character *root, void *geometry)
{
    Vec4 stab;
    Vec4 offset;
    Vec4 pos;
    Vec4 start;
    Vec4 end;
    SurfaceHit hit;
    Vec4 *plane;
    float y;
    int ret;

    plane = GetGeometryPointerSurfacePlane(geometry);
    ret = 0;
    y = plane->f[1];
    if (y < 0.0f ? y < -0.999f : 0.999f < y)
        return ret;
    iosGetStabXZVector(&stab, plane);
    vu0_scale3(stab.f, stab.f, root->nipLength);
    vu0_scale3(offset.f, plane->f, 0.01f);
    GetGeometryPointerPosition(&pos, geometry);
    vu0_add3(start.f, pos.f, offset.f);
    vu0_add3(end.f, start.f, stab.f);
    ret = ClipCollisionFinderWithKeepSlopeLimit(&hit, &start, &end, root->clip, 0.0f, 0);
    if (ret == 0)
        return ret;
    out->hit = 1;
    out->distSq = vu0_distSq(pos.f, hit.pos.f);
    out->slope = GetPlaneSlopeDegree(&hit.plane);
    {
        Vec4 *p = &hit.pos;

        out->pos.q = p->q;
    }
    return 1;
}

/* Checks for a wall in front of the character, records what it hit and looks for an edge to grab. */
int GetCharaVCollisionStatus(char *c)
{
    ClipHit hit;
    int found = 0;
    char *def = ((Character *)c)->node;
    Vec4 *pos = ((Character *)c)->position;

    resetFindFlag(c);
    if (*(int *)(c + 0xE70) != 0) {
        *(int *)(c + 0xE70) = 0;
        DeleteTwoWayLink(c + 0xF60);
    }
    if ((*(unsigned int *)(def + 0x68) >> 22) & 1) {
        if ((*(int *)(*(char **)(c + 0x1140) + 0x9C) & 1) && ((Character *)c)->parent != 0) {
            found = checkParentPlaneDir(&hit, c, *(float *)(c + 0x3D0));
        } else {
            found = checkZplane(&hit, c, *(float *)(c + 0x3D0));
        }
        if (found != 0) {
            float dist = distanceXZ(&hit.point, pos);
            float slope;
            EE_LONG attr;
            char *self;
            Vec4 q;
            Vec4 dir;

            setFindFlag(c, &hit);
            STORE_LOW64(GetGeometryPointerSurfaceAttribute, attr, &hit);
            *(EE_LONG *)(c + 0xF40) = attr;
            slope = GetGeometryPointerSurfaceSlopeDegree(&hit, &(*(Vec4 *)&ZeroVector));
            *(float *)(c + 0xF48) = dist;
            *(float *)(c + 0xF4C) = slope;
            GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(&q, &hit);
            self = quatDirZSelf(&dir, ((Character *)c)->quaternion, c);
            *(float *)(self + 0xF50) = GetTurnYAngleFromGlobalDir(&q, &dir);
            if ((*(unsigned int *)(def + 0x68) >> 23) & 1) {
                char *edge = self + 0xE50;
                Vec4 p;
                float size = ((Character *)self)->nipLength;

                p.q = pos->q;
                if (findEdge(edge, &hit, 1, &p, pos, c + 0xE20, 100.0f, size, 0.5f, 0.0f)) {
                    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(&hit)) + 0x118,
                                      self + 0xF60);
                    *(float *)(self + 0xF48) = *(float *)(self + 0xE8C);
                    if (*(float *)(self + 0xE88) > 0.1f) {
                        *(int *)(edge + 0x98) = 0;
                    } else {
                        *(int *)(self + 0xEE8) = 0;
                    }
                }
            }
        }
    }
    return found;
}

/* Slides the segment from to to along delta, following walls. Returns whether anything was hit. */
int charrootdyn_HslidecollisionCB(SlideResult *out, Vec4s *from, Vec4s *to, Vec4s *delta, float limit,
                                  float keep, void *finder, void *callback, void *argument,
                                  void *argument2, int (*ignore)(SurfaceKey *, SurfaceKey *))
{
    Vec4s end;
    Hit4D first;
    Vec4s start4;
    Vec4s to4;
    Vec4s moved;
    Vec4s target;
    Vec4s start;
    int found;
    Vec4s *q = &to4;
    char *bossInfo = out->bossInfo;

    FIELD(bossInfo, int, 0x30) = 0;
    QWORD(&start4) = QWORD(from);
    QWORD(&to4) = QWORD(to);
    segmentDelta(&moved, q, &start4, from);
    vu0_add3(&end, &to4, delta);
    end.y = to4.y;
    if (callback != 0)
#ifdef TARGET_PC
        found = ((int (*)(void *, void *, void *, void *, void *, float, float, void *, void *,
            void *))ClipCollisionFinderWithKeep4DSlopeLimitCB)(&first, &start4, &end, finder, 0, limit, keep,
            callback, argument, argument2);
#else
        found = ClipCollisionFinderWithKeep4DSlopeLimitCB(&first, &start4, &end, finder, 0);
#endif
    else
#ifdef TARGET_PC
        found = ((int (*)(void *, void *, void *, void *, void *, float,
            float))ClipCollisionFinderWithKeep4DSlopeLimit)(&first, &start4, &end, finder, 0, limit, keep);
#else
        found = ClipCollisionFinderWithKeep4DSlopeLimit(&first, &start4, &end, finder, 0);
#endif
    if (found != 0) {
        Vec4s *normal = &first.hit.normal;
        float distance;
        int level;
        int hit;

        {
            {
                Vec4s push;

                GetNormalPlane(normal, normal);
                distance = GetPointDistanceFromPlane(normal, &start4);
                if (distance < 0.0f) {
                    vu0_scale3(&push, normal, -(distance / vu0_lengthSq3(normal)));
                    vu0_add3(&moved, &moved, &push);
                }
                copyLayout(&out->layout, &first.hit.layout);
                QWORD(&out->normal) = QWORD(&first.hit.normal);
                level = layoutLevel(out->layout.object);
                out->highest = level;
                out->lowest = level;
                getBossDBInfo(bossInfo, &first);
                {
                    Vec4s *plane = normal;
                    float y = first.hit.normal.y;
                    float slope = slopeSquared(plane, y);

                    if (isWall(y, slope)) {
                        followWall(&target, &push, &end, plane, keep);
                        vu0_add3(&start, &first.hit.position, &push);
                    } else {
                        GetPlaneFittingPointForUnnormalizedPlane(&target, normal, &end);
                        QWORD(&start) = QWORD(&first.hit.position);
                    }
                }
            }
        }
        {
            PlaneHit next;

            if (callback != 0)
                hit = ClipCollisionFinderWithKeepSlopeLimitCB(&next, &start, &target, finder, limit,
                                                              0, callback, argument, argument2);
            else
                hit =
                    ClipCollisionFinderWithKeepSlopeLimit(&next, &start, &target, finder, limit, 0);
            if (hit != 0) {
                Vec4s *nextNormal = &next.normal;
                Vec4s *plane;
                PlaneHit *again;
                Vec4s push;
                Vec4s corner;
                Vec4s wall;
                float y;
                float slope;

                GetNormalPlane(nextNormal, nextNormal);
                plane = nextNormal;
                noteHit(out, bossInfo, &next);
                y = next.normal.y;
                slope = slopeSquared(plane, y);
                if (ignore != 0 && ignore(&out->layout, &next.layout) != 0)
                    goto fit;
                if (!isWall(y, slope))
                    goto fit;
                if (GetVirtualVerticalPlane(&wall, &out->normal, nextNormal, &next.position, 0) !=
                    0) {
                    QWORD(&start) = QWORD(&first.hit.position);
                    QWORD(&target) = QWORD(&first.hit.position);
                    goto fit;
                }
                if (wall.y > 0.95f)
                    goto fit;
                GetVirtualVerticalPlane(&corner, &out->normal, nextNormal, &next.position, 1);
                if (corner.y > 0.95f)
                    goto fit;
                if (out->normal.y >= 0.0f && next.normal.y >= 0.0f) {
                    followWall(&target, &push, &target, &corner, 0.0f);
                }
                followWall(&target, &push, &target, &wall, keep);
                vu0_add3(&start, &next.position, &push);
                goto again;
            fit:
                GetNormalPlane(nextNormal, nextNormal);
                GetPlaneFittingPoint(&target, nextNormal, &target);
                vu0_scale3(&push, plane, keep);
                vu0_add3(&target, &target, &push);
                vu0_add3(&start, &start, &push);
            again:
                again = &next;
                if (callback != 0)
                    hit = ClipCollisionFinderWithKeepSlopeLimitCB(
                        again, &start, &target, finder, limit, 0, callback, argument, argument2);
                else
                    hit = ClipCollisionFinderWithKeepSlopeLimit(again, &start, &target, finder,
                                                                limit, 0);
                if (hit != 0) {
                    noteHit2(out, bossInfo, next.layout.object, again);
                    QWORD(&out->position) = QWORD(&next.position);
                } else {
                    QWORD(&out->position) = QWORD(&target);
                }
            } else {
                QWORD(&out->position) = QWORD(&target);
            }
        }
    } else {
        QWORD(&out->position) = QWORD(&end);
    }
    vu0_sub3(&out->moved, &out->position, &moved);
    return found;
}

/* Remembers the surface that was hit and links the character to its object. */
void charrootdyn_setkeepcolhitstatus(char *self, int *a1, float *a2, float *a3, char *obj, float f)
{
    float tmp[4];
    char *link;

    if (*(int *)(self + 0xFF0) != 0) {
        link = self + 0x1010;
        ASM_BARRIER("" :: "r"(link));
        *(int *)(self + 0xFF0) = 0;
        DeleteTwoWayLink(link);
        *(int *)(self + 0xFF4) = 0;
    } else {
        link = self + 0x1010;
        ASM_BARRIER("" :: "r"(link));
        *(int *)(self + 0xFF4) = 0;
    }
    *(int *)(self + 0xFF4) = *(int *)(obj + 0x30);
    if (*(int *)(obj + 0x30) != 0) {
        void *lc = GetLayoutClass(*(int *)(obj + 0x20));
        AddTwoWayLinkNext((char *)lc + 0x118, link);
        { int one = 1; *(int *)(self + 0xFF0) = one; }
        {
            int *s_ = (int *)(obj + 0x20);
            int *d_ = (int *)(self + 0xFF8);
            d_[0] = s_[0];
            d_[1] = s_[1];
        }
        SCALE_VEC(obj + 0x10)
    } else {
        void *lc = GetLayoutClass(a1[0]);
        AddTwoWayLinkNext((char *)lc + 0x118, link);
        { int one = 1; *(int *)(self + 0xFF0) = one; }
        {
            int *d_ = (int *)(self + 0xFF8);
            d_[0] = a1[0];
            d_[1] = a1[1];
        }
        SCALE_VEC(a3)
    }
    vu0_sub3(self + 0x1000, a2, tmp);
}

/* Slides a two-point segment along delta: finds the first hit, projects delta onto its plane, runs the 4D slide
 * query and pushes the result back out of the plane. */
int charrootdyn_slidecollisionCB(SlideHits *out, Vec4 *pos, Vec4 *pos2, Vec4 *delta, void *db, void *e, void *cb,
                                 float f0, float f1, void *flags)
{
    Vec4 end[2];
    ClipHit hit;
    Vec4 seg[2];
    Vec4 proj;
    SlideRes res;
    Vec4 tmp;
    int r;
    int r0;
    SlideSub *sub = (SlideSub *)&out->entry;

    sub->flag = 0;
    {
        s128 *pq = &pos->q;
        seg[0].q = *pq;
    }
    seg[1].q = pos2->q;
    vu0_add3(&end[0], &seg[1], delta);
    vu0_add3(&end[1], pos, delta);
    if (cb != 0)
#ifdef TARGET_PC
        r0 = ((int (*)(void *, void *, void *, void *, void *, float, float, void *, int,
            void *))ClipCollisionFinderWithKeep4DSlopeLimitCB)(&hit, seg, end, db, e, f0, f1, cb, 0, flags);
#else
        r0 = ((int (*)(void *, void *, void *, void *, void *, void *,
            int))ClipCollisionFinderWithKeep4DSlopeLimitCB)(&hit, seg, end, db, e, cb, 0);
#endif
    else
#ifdef TARGET_PC
        r0 = ((int (*)(void *, void *, void *, void *, void *, float,
            float))ClipCollisionFinderWithKeep4DSlopeLimit)(&hit, seg, end, db, e, f0, f1);
#else
        r0 = ClipCollisionFinderWithKeep4DSlopeLimit(&hit, seg, end, db, e);
#endif
    if (r0 != 0) {
        float s = vu0_dot3(&hit.normal, delta) / vu0_lengthSq3(&hit.normal);
        int v;

        vu0_scale3(&proj, &hit.normal, s);
        vu0_add3(&end[0], pos2, &proj);
        vu0_add3(&end[1], pos, &proj);
        v = *(int *)(*(char **)(GetLayoutClass(hit.layout.object) + 0x174) + 0x20);
        out->pad84[0] = out->highest = v;
        getBossDBInfo(sub, &hit);
        if (cb != 0)
            r = SlideCollisionFinder4DCB(&res, pos, end, f0, f1, db, e, cb, flags);
        else
            r = SlideCollisionFinder4D(&res, pos, end, f0, f1, db, e);
        if (r != 0) {
            float d = GetPointDistanceFromPlane(&hit.normal, pos);

            if (d < 0.0f) {
                vu0_scale3(&tmp, &hit.normal, -(d / vu0_lengthSq3(&hit.normal)));
                vu0_add3(&out->previous, pos, &tmp);
                vu0_add3(&out->previous, &out->previous, &proj);
            } else {
                vu0_add3(&out->previous, pos, &proj);
            }
            out->position.q = res.p.q;
            {
                SurfaceKey *dp = (SurfaceKey *)&out->plane;
                dp->object = hit.layout.object;
                dp->index = hit.layout.index;
            }
            out->pad84[0] = res.lo < out->pad84[0] ? res.lo : out->pad84[0];
            out->normal.q = hit.normal.q;
            out->highest = out->highest < res.hi ? res.hi : out->highest;
            if (sub->flag == 0 && res.sub.flag != 0)
                {
                    long long *d = (long long *)sub;
                    long long *s = (long long *)&res.sub;
                    long long x, y;
                    x = s[1]; y = s[0]; d[1] = x; d[0] = y;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    x = s[2]; d[2] = x;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    y = s[3]; d[3] = y;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    x = s[4]; d[4] = x;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    y = s[5]; d[5] = y;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    x = s[6]; d[6] = x;
                    ASM_BARRIER_VOLATILE("" ::: "memory");
                    y = s[7]; d[7] = y;
                }
            return r;
        }
    }
    out->previous.q = end[1].q;
    out->position.q = end[0].q;
    return 0;
}

static const float T_0013EC90[10] = {0.0f,    0.707f, 1.0f,    0.707f, -0.0f,
                                     -0.707f, -1.0f,  -0.707f, 0.0f,   0.707f};

/* Probes a segment of an eight-sided ellipse around obj; on a hit, returns where it crosses and the slope there. */
static int func_0005BF30(char *obj, float *out, int arg, int flags, void *mtx, float x, float y,
                         float z)
{
    Vec4s v0, v1, p0, p1, d, ad, n;
    float sx, sz;
    int i;
    int odd;
    int k;
    float *pq;
    float *pr;
    int ang;
    float c;
    const float *cosT;
    const float *sinT;

    odd = flags & 1;
    flags >>= 1;
    sx = 0.0f;
    if (odd) {
        sx = x;
        if (flags)
            sx = -sx;
    }
    sz = 0.0f;
    if (!odd) {
        sz = z;
        if (flags)
            sz = -sz;
    }
    cosT = &T_0013EC90[2];
    i = 0;
    sinT = cosT - 2;
    for (; i < 8; i++) {
        int j0 = (i + 6) & 7;
        int j1 = (i + 7) & 7;
        {
            register float s0 REGPIN("$f3");
            register float c0 REGPIN("$f2");
            register float s1 REGPIN("$f1");
            register float c1 REGPIN("$f0");
            float zz0, zz1;
            c0 = cosT[j0];
            s0 = sinT[j0];
            c1 = cosT[j1];
            s1 = sinT[j1];
            v0.w = 1.0f;
            v1.w = 1.0f;
            v0.x = c1 * sx;
            v0.y = -s1 * y;
            zz0 = c1 * sz;
            v0.z = zz0;
            ASM_BARRIER("" : "+m"(v0.z) : "f"(zz0));
            v1.x = c0 * sx;
            v1.y = -s0 * y;
            zz1 = c0 * sz;
            v1.z = zz1;
        }
        iosSetCurrentMatrix(mtx);
        iosApplyCurrentMatrix(&p0, &v1);
        iosApplyCurrentMatrix(&p1, &v0);
        if (ClipCollisionFinderCallBack(obj, &p0, &p1, arg, func_00064660, 0)) {
            float *pd = (float *)&d;
            float *pp0 = (float *)&p0;
            vu0_sub3((Vec4s *)pd, &p1, (Vec4s *)pp0);
            iosAbsVector(&ad, pd);
            if (ad.x > ad.y) {
                k = 2;
                if (ad.x > ad.z)
                    k = 0;
            } else {
                k = 1;
                if (!(ad.y > ad.z))
                    k = 2;
            }
            pq = &pd[k];
            pr = &pp0[k];
            ang = (short)(int)(((float)i + (((float *)(obj + 0x40))[k] - *pr) / *pq) * 8192.0f);
            c = -iosGetTableCos(ang);
            n.y = iosGetTableSin(ang) * y;
            n.w = 0;
            n.x = c * sx;
            n.z = c * sz;
            vu0_apply((float *)&n, mtx, (float *)&n);
            vu0_normalize3((float *)&n, (float *)&n);
            *out = vu0_dot3(GetGeometryPointerSurfacePlane(obj), (float *)&n);
            return 1;
        }
    }
    return 0;
}

/* Averages the surface normal under four points around pos: along local x and z. */
int getAverageNormal(Vec4 *normal, Vec4 *out, Vec4 *quat, Vec4 *pos, void *db, SlopeFilter *filter,
                     void *plane, float x, float y, float z)
{
    Vec4 pt[4];
    Vec4 v;
    Vec4 m[4];
    Vec4 inv[4];
    ClipHit hit;
    Vec4 point;
    float t;
    float cosLimit;
    int found;
    float zero;
    ClipHit *h;
    int i;

    if (filter->mode != 0) {
        cosLimit = iosGetTableCos((short)(int)(filter->angle * 32768.0f / 3.1415927f));
    } else {
        cosLimit = 0.0f;
    }
    found = 0;
    D_00136B30[0] = x;
    D_00136B44 = y;
    D_00136B58[0] = z;
    quatToMatrix(m, quat);
    vu0_invert(inv, m);
    vu0_apply(&v, m, (Vec4 *)D_00136B30);
    vu0_add3(&pt[1], pos, &v);
    vu0_sub3(&pt[3], pos, &v);
    vu0_apply(&v, m, (Vec4 *)D_00136B50);
    vu0_add3(&pt[0], pos, &v);
    vu0_sub3(&pt[2], pos, &v);
    quatPosToMatrixSplit(m, quat, pos);
    zero = 0.0f;
    h = &hit;
    for (i = 0; i < 4; i++) {
        if (func_0005BF30(h, &t, db, i, m, x, y, z)) {
            int reject = 0;

            switch (filter->mode) {
            case 2:
                reject = 1;
            case 1:
            default:
                if (filter->cb != 0 && filter->cb(h) == 0) {
                    reject = 1;
                } else {
                    Vec4 *surface = GetGeometryPointerSurfacePlane(h);

                    vu0_apply(&point, inv, surface);
                    if (point.f[1] < cosLimit && GetPointDistanceFromPlane(surface, pos) > zero) {
                        reject = 1;
                    }
                }
                break;
            case 0:
                if (filter->cb != 0) {
                    reject = filter->cb(h) == 0;
                }
                break;
            case 3:
                break;
            }
            GetPlaneFittingPoint(&point, plane, &pt[i]);
            if (reject) {
                out[i].q = point.q;
            } else {
                float w = t;

                if (w < zero) {
                    w = -w;
                }
                vu0_lerp3(&out[i], &hit.point, &point, w);
                found = 1;
            }
        } else {
            GetPlaneFittingPoint(&out[i], plane, &pt[i]);
        }
    }
    vu0_sub4(&hit.position, &out[1], &out[3]);
    vu0_sub4(&hit.normal, &out[0], &out[2]);
    vu0_cross(normal, &hit.normal, &hit.position);
    vu0_normalize3(normal, normal);
    return found;
}

/* clearVec, the first quatToMatrix and the empty asm have no memory clobber: that makes gcc rebuild
 * the stack addresses after them, as in the Original. */
int charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_X(float *out, char *col, int *hit,
                                                               void *gp, int p4, float *q, float x,
                                                               float y, float z)
{
    float *base;
    Vec4f p[2];
    Vec4f res[2];
    Vec4f s[2];
    Vec4f pos;
    float *up;
    Vec4f t;
    Vec4f m[4];
    Vec4f dir;
    Vec4f az;
    Vec4f ax;
    Vec4f ay;
    Vec4f az2;
    Vec4f d;
    int tmp;
    void *plane;
    int i;
    plane = GetGeometryPointerSurfacePlane(gp);
    D_00136B60[0] = x;
    D_00136B70[1] = y;
    D_00136B80[2] = z;
    GetGeometryPointerPosition(pos, gp);
    vu0_quatToRotation((float *)m, q);
    clearVec(m[3]);
    vu0_apply(t, (float *)m, D_00136B80);
    vu0_add3(pos, pos, t);
    vu0_apply(t, (float *)m, D_00136B70);
    vu0_add3(s[0], pos, t);
    vu0_sub3(s[1], pos, t);
    base = pos;
    vu0_apply(t, (float *)m, D_00136B60);
    vu0_add3(p[0], base, t);
    vu0_sub3(p[1], base, t);
    ASM_BARRIER_VOLATILE("");
    {
        float *o = (float *)m;
        ASM_BARRIER_VOLATILE("");
        vu0_quatToRotation(o, q);
        vu0_setTrans(o, pos);
    }
    for (i = 0; i < 2; i++) {
        char *c = col + (i * 0x50);
        hit[i] = func_0005BF30(c, &tmp, p4, (i * 2) + 1, m, x, y, z);
        if (hit[i]) {
            *((s128 *)res[i]) = *((s128 *)(c + 0x40));
        } else {
            GetPlaneFittingPoint(res[i], plane, p[i]);
        }
    }

    vu0_sub4(dir, res[0], res[1]);
    vu0_normalize3(dir, dir);
    vu0_axisZ(az, q);
    vu0_cross(ax, az, dir);
    vu0_normalize3(ax, ax);
    up = ay;
    vu0_axisY(up, q);
    vu0_axisZ(az2, q);
    GetDifferencialQuaternionWithNoRegularize(d, ax, up, az2);
    ASM_BARRIER_VOLATILE("" : :);
    vu0_quatMul(out, d, q);
    vu0_normalize4To(out, out);
    vu0_axisY(up, out);
    return ay[1] < 0.0f;
}

/* Slides the root from its previous to its current position and refreshes the regular collision finder. */
static void func_0005CD18(void *motion, char *c)
{
    struct { float v[4]; char rest[0x80]; } __attribute__((aligned(16))) out;
    Vec4s p0;
    Vec4s p1;
    Vec4s rel;
    s128 *pos = *(s128 **)(c + 0x134);
    s128 *prev = *(s128 **)(c + 0x138);
    void *q = *(void **)(c + 0x13C);
    float r = *(float *)(c + 0xE0C);

    {
        Vec4s *rp = &rel;
        ASM_COPY(rp, rp);
        rotate(rp, c + 0xE00, q);
    }
    vu0_add3(&p0, prev, &rel);
    vu0_add3(&p1, pos, &rel);
    if (slidecollision(&out, &p0, &p1, &ZeroVector, c + 0xE20, 0, *(char **)(c + 0x1C0),
                       r, 0.01f)) {
        vu0_sub3(pos, &out, &rel);
    }
    charrootdyn_getRegularColFinderPosition(c + 0x4D0, c, *(void **)(c + 0x13C), *(void **)(c + 0x138));
    *(s128 *)(c + 0x10B0) = **(s128 **)(c + 0x134);
}

/* Sets up the character class for landing on a geometry pointer. */
void charrootdyn_setLandingStatus(void *obj, void *gp, float scale)
{
    char *c = GetCharacterClass(obj);
    Vec4 pt, ofs, pos;
    Vec4 *plane;

    *(s128 *)(c + 0x6D0) = ZeroVector;
    *(c + 0x10A1) = 0;
    *(c + 0xC96) = 0;
    vecZero(c + 0xAB0);
    *(c + 0xC95) = 0;
    vecZero(c + 0x9D0);
    UnlinkSecureParentInfo(c + 0xF70);
    LinkSecureParentInfoByGP(c + 0xF70, gp);
    *(int *)(c + 0xFC0) = 0;
    charrootdyn_getNipPlaneStatus(c + 0xFD0, c, gp);
    GetGeometryPointerPosition(&pos, gp);
    GetCollisionDBCurrentPointOnLastPlane(&pt, gp, &pos);
    vu0_sub3(&ofs, &pos, &pt);
    vu0_scale3(&ofs, &ofs, scale);
    vu0_sub3(c + 0x540, &ofs, c + 0x30);
    *(c + 0x35D) = 1;
    ParentLayoutObj(obj, gp);
    plane = GetGeometryPointerSurfacePlane(gp);
    {
        long long attr;
        STORE_LOW64(GetGeometryPointerSurfaceAttribute, attr, gp);
        *(long long *)(c + 0x698) = *(long long *)(c + 0x690) = attr;
    }
    ((Character *)c)->slope = GetPlaneSlopeDegree(plane);
    ((Character *)c)->plane.q = plane->q;
    ((Character *)c)->frontAngle = turnAngle(plane, *(void **)&((Character *)c)->quaternion);
    SetLayoutClassRootQuaternion(c, *(void **)&((Character *)c)->quaternion);
    {
        float local[4];
        charrootdyn_getLocalOffsetFromParentGPwithGPCoordinate(local, gp, *(void **)(c + 0x134));
        CopyVector3((float *)(c + 0xA80), local);
    }
}

/* Root update while falling: with useMotion the motion drives the root, otherwise gravity does. Slides along
 * walls, then checks landing, being under water and the water surface. */
static void func_0005D0B0(void *object, void *unused, void *movement, int unused2, int wind,
                          int useMotion, float unused3, float dt, float inverseDt)
{
    char *c = GetCharacterClass(object);
    Vec4 last;
    Vec4 motionStep;
    Vec4 step;
    ClipHit hit;
    SlideHits result;
    Vec4 offset;
    Vec4 rootOffset;
    Vec4 from;
    Vec4 to;
    SlideOptions options;
    SlideOptions work;
    Vec4 start;
    int argument[2];
    Vec4 *position = ((Character *)c)->position;
    Vec4 *velocity = (Vec4 *)(c + 0x30);
    void *group = FIELD(c, char *, 0xE38) + FIELD(c, short, 0x370) * 4;
    void *rotation = *(void **)&((Character *)c)->quaternion;
    char **animation = (char **)(c + 0x1C0);
    char *motion = *animation;
    void *finder = c + 0xE20;
    void *finderPosition = c + 0x4C0;
    Vec4 *previous = FIELD(c, Vec4 *, 0x138);
    float finderRadius = ((Character *)c)->nipLength;
    float radius;
    float height;
    int collided;
    unsigned int flags;
    int any;
    int low;
    int bit6;
    int bit11;

    last.q = previous->q;
    ForceUnparentLayoutObj(object);
    if (useMotion) {
        rotateBy(&motionStep, movement, c + 0xB40);
        vu0_scale4(&motionStep, &motionStep, dt);
        vu0_add3(position, position, &motionStep);
        vu0_sub4(&step, position, previous);
        vu0_scale3(velocity, &step, inverseDt);
        *(int *)&velocity->f[3] = 0;
    } else {
        float gravity = FIELD(motion, float, 0x80) * -14.699999f;
        float time;
        float rate;

        velocity->f[1] += gravity * dt;
        time = motion != 0 ? FIELD(c, float, 0x3E8) + FIELD(motion, float, 0x7C)
                           : FIELD(c, float, 0x3E8) + 0.0f;
        rate = time < dt ? 0.0f : 1.0f - dt / time;
        velocity->f[0] *= rate;
        velocity->f[2] *= rate;
        vu0_scale3(&step, velocity, dt);
        step.f[1] += gravity * 0.5f * dt * dt;
        vu0_add3(position, previous, &step);
    }
    if (wind) {
        Vec4 *drift;
        float weight;
        float power = FIELD(c, float, 0x3F0);

        if (FIELD(c, signed char, 0xC95) != 0) {
            vu0_scale3(&step, FIELD(c, char *, 0x19C) + 0x60,
                     dt * power * FIELD(*animation, float, 0x38));
            if (((Character *)c)->parent != 0)
                GetPlaneFittingVector(&step, GetGeometryPointerSurfacePlane(c + 0xC0), &step);
            FIELD(c, signed char, 0xC95) = 0;
        } else {
            vecZero(&step);
        }
        drift = (Vec4 *)(c + 0x9D0);
        weight = dt + dt;
        weight = 1.0f <= weight ? 1.0f : weight;
        vu0_lerp4(drift, &step, drift, weight);
        vu0_add3(FIELD(c, void *, 0x134), FIELD(c, void *, 0x134), drift);
        vu0_lengthSq3(drift);
    }
    charrootdyn_getRegularColFinderPosition(finderPosition, c, rotation, position);
    ((void (*)(void *, void *, void *, void *, void *, void *, float))charrootdyn_getCollisionDB)(finder, group,
        object, finderPosition, c + 0x4D0, motion, finderRadius);
    rotatePoint(&offset, c + 0xE00, rotation);
    charrootdyn_acceptMotionRootOffset(&rootOffset, c, dt);
    radius = FIELD(c, float, 0xE0C);
    vu0_add3(&from, previous, &offset);
    vu0_add3(&to, position, &offset);
    if (((FIELD(FIELD(c, char *, 0x1140), unsigned int, 0x9C) >> 1) & 1) != 0 &&
        (flags = FIELD(motion, unsigned int, 0x68), bit6 = flags >> 6, low = (flags >> 9) | bit6,
         bit11 = flags >> 11, any = ((flags >> 8) | bit11 | low) & 1,
         ((flags >> 15) & 1) == 0 || any)) {
        memset(&work, 0, sizeof(work));
        work.passWater = (FIELD(motion, unsigned int, 0x68) >> 11) & 1;
        work.passSoft = (FIELD(motion, unsigned int, 0x68) >> 15) & 1;
        options = work;
        collided =
            charrootdyn_HslidecollisionCB(&result, &from, &to, &rootOffset, radius, 0.01f, finder,
                                          func_000649C8, func_00064A88, &options, func_00064AB8);
    } else {
        collided = charrootdyn_HslidecollisionCB(&result, &from, &to, &rootOffset, radius, 0.01f,
                                                 finder, 0, 0, 0, 0);
    }
    vu0_sub3(previous, &result.previous, &offset);
    vu0_sub3(position, &result.position, &offset);
    if (collided) {
        charrootdyn_setkeepcolhitstatus(c, &result.plane, position, &result.normal, &result.entry,
                                        FIELD(c, float, 0x3E4));
        GetCollisionDBLastPointOnCurrentPlane(&from, &result.plane, &last);
        if (GetDistanceSquare(&from, position) < 0.001f) {
            FIELD(c, char, 0x535) = 1;
            if (velocity->f[1] < -10.0f) {
                vu0_sub4(&to, position, &last);
                vu0_scale3(velocity, &to, inverseDt);
                *(int *)&velocity->f[3] = 0;
            }
        }
        charrootdyn_getRegularColFinderPosition(finderPosition, c, rotation, position);
    }
    height = FIELD(c, float, 0x3DC);
    {
        to.q = last.q;
        start.q = position->q;
        to.f[1] += offset.f[1];
        start.f[1] += offset.f[1];
        if (findLanding(
                &hit, &start, &to, velocity, finder, charrootdyn_slideExceptionJudgeCB,
                judgeArg(argument, motion, (FIELD(FIELD(c, char *, 0x1140), unsigned int, 0x9C) >> 1) & 1),
                height)) {
            charrootdyn_setLandingStatus(object, &hit, inverseDt);
        } else if (collided && result.normal.f[1] > 0.1f && vu0_lengthSq3(velocity) > 25.0f) {
            vu0_scale3(velocity, velocity, 0.9f);
        }
    }
    {
        Vec4 adjusted;
        ClipHit surface;

        adjusted.q = position->q;
        adjusted.f[1] -= height;
        if (CheckUnderVariableXZSurface(&surface, position, &adjusted, group))
            FIELD(c, char, 0x361) = 1;
        getWaterStatus(c, &surface.point, FIELD(c, char *, 0xE38) + FIELD(c, short, 0x370) * 4,
                       finder, position, -height);
    }
    GetCharaVCollisionStatus(c);
    charrootdyn_getChainStatus(object);
    if (FIELD(c, float, 0x10B4) < position->f[1])
        FIELD(c, s128, 0x10B0) = position->q;
}

static void func_0005DB18(void *o)
{
#ifdef TARGET_PC
    Character *c = ((Character * (*)(void *))GetCharacterClass)(o);
#else
    Character *c = ((Character * (*)(void))GetCharacterClass)();
#endif
    Vec4f q;
    Vec4f y;
    Vec4f z;
    Vec4f d;
    Vec4f v;
    Vec4f pos;
    Vec4f m[4];
    Vec4f inv[4];

    if (c->parent != 0) {
        float *plane = GetGeometryPointerSurfacePlane(c->gp);
        float *cq = c->quaternion;
        float *qp = q;
        float *local;
        float *global;
        vu0_axisY(y, cq);
        vu0_axisZ(z, cq);
        diffq(d, plane, y, z);
        vu0_quatMul(qp, d, cq);
        vu0_normalize4To(qp, qp);
        {
            float *q2 = q;
            *(s128 *)v = *(s128 *)c->position;
            local = c->unk6D0;
            global = c->unk6E0;
            gpPos(pos, c->gp);
            quatPosToMatrixSplitCopy((float *)m, q2, pos);
        }
        vu0_invert((float *)inv, (float *)m);
        vu0_apply(local, (float *)inv, v);
        *(s128 *)v = *(s128 *)local;
        /* Keeps the copy's sq ahead of the zero stores, as in the Original. */
        local[3] = 0.0f;
        local[2] = 0.0f;
        local[0] = 0.0f;
        v[3] = 0.0f;
        v[1] = 0.0f;
        vu0_apply(global, (float *)m, v);
        global[1] = 0.0f;
        SetLayoutClassRootQuaternion(c, q);
    }
    c->unkA27 = 1;
    if (c->parent != 0) {
        GetGeometryPointerPosition(((char *)c->dyn) + 0x20, c->gp);
        GetGeometryPointerQuaternion(c->prevQuat.f, c->gp);
    }
}

static void func_0005DE30(void *o)
{
#ifdef TARGET_PC
    Character *c = ((Character * (*)(void *))GetCharacterClass)(o);
#else
    Character *c = ((Character * (*)(void))GetCharacterClass)();
#endif
    Vec4f q;
    Vec4f y;
    Vec4f z;
    Vec4f d;
    Vec4f m[4];
    Vec4f pos;
    Vec4f inv[4];

    if (c->parent != 0) {
        float *cq = c->quaternion;
        float *yu = YUnitVector;
        float *qp = q;
        float *v;
        float *dst;
        vu0_axisY(y, cq);
        vu0_axisZ(z, cq);
        diffq(d, yu, y, z);
        vu0_quatMul(qp, d, cq);
        vu0_normalize4To(qp, qp);
        {
            float *q2 = q;
            v = c->position;
            gpPos(pos, c->gp);
            dst = c->unk6D0;
            quatPosToMatrixSplitV1((float *)m, q2, pos);
        }
        vu0_invert((float *)inv, (float *)m);
        vu0_apply(dst, (float *)inv, v);
        SetLayoutClassRootQuaternion(c, q);
    }
    c->unkA27 = 1;
    if (c->parent != 0) {
        GetGeometryPointerPosition(((char *)c->dyn) + 0x20, c->gp);
        GetGeometryPointerQuaternion(c->prevQuat.f, c->gp);
    }
}

/* Parents the character to the geometry pointer of its horizontal collision. */
void charrootdyn_parentHColGp(void *o)
{
    char *c = GetCharacterClass(o);
    if (*(int *)(c + 0xFBC) != 0) {
        float *plane;
        ParentLayoutObj(o, c + 0xF70);
        plane = GetGeometryPointerSurfacePlane(c + 0xC0);
        fitYQ(*(float **)&((Character *)c)->quaternion, plane, *(float **)&((Character *)c)->quaternion);
        localOffset((Vec4 *)(c + 0x6D0), (Vec4 *)(c + 0x6E0), *(float **)&((Character *)c)->quaternion,
            ((Character *)c)->position, c + 0xC0);
        SetLayoutClassRootQuaternion(c, *(float **)&((Character *)c)->quaternion);
        UnlinkSecureParentInfo(c + 0xF70);
    }
}

/* Moves a character that rides on a layout node, pushing it out of walls relative to that node. */
void charnodeparent(void *obj, void *move, float rate, void *a2, float f1, float f2, int collide)
{
    char *c = GetCharacterClass(obj);
    Vec4 *pos = ((Character *)c)->position;
    void *q = *(void **)&((Character *)c)->quaternion;
    Vec4 *prev = *(Vec4 **)(c + 0x138);
    float radius = ((Character *)c)->nipLength;
    char *def = ((Character *)c)->node;
    Vec4 *off = (Vec4 *)(c + 0x6D0);
    int *finder = (int *)(c + 0xE20);
    void *col = c + 0x4C0;
    void *gp = c + 0xC0;
    CollFilterObj w = {{0}, obj, GetGeometryPointerObject(gp)};

    {
        Vec4 v;
        Vec4 t;
        SlideHits r;
        Vec4 *vel;

        vu0_add3(&v, move, c + 0x70);
        interpVector(off, &v, off, rate);
        ((void (*)(void *, void *, void *))charrootdyn_updateCharacterClassParentGeometry)(c, &ZeroPoint, off);
        if (collide != 0) {
            charrootdyn_getRegularColFinderPosition(col, c, q, pos);
            getCollisionDB(finder, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, col,
                           c + 0x4D0, func_00064D80, &w, (CollAttr *)def, radius);
            if (*finder != 0) {
                float r0 = *(float *)(c + 0x3E4);
                Vec4 *zero = &(*(Vec4 *)&ZeroVector);
                int hit;
                char *self;

                if (def != 0) {
                    Flags *f = (Flags *)&t;

                    f->a = (*(unsigned int *)(def + 0x68) >> 11) & 1;
                    f->b = (*(unsigned int *)(def + 0x68) >> 15) & 1;
                    hit = PORT_charrootdyn_slidecollisionCB_3(&r, prev, pos, zero, r0, 0.01f, finder, 0,
                            charrootdyn_slideExceptionJudgeCB, f);
                } else {
                    hit = PORT_charrootdyn_slidecollisionCB_3(&r, prev, pos, zero, r0, 0.01f, finder, 0, 0, 0);
                }
                /* Keeps the copy of c in the branch's delay slot, not in the jump before it. */
                self = c;
                if (hit != 0) {
                    pos->q = r.position.q;
                    prev->q = r.previous.q;
                    charrootdyn_setkeepcolhitstatus(self, &r.plane, pos, &r.normal, &r.entry,
                                                    *(float *)(c + 0x3E4));
                }
                GetCharaVCollisionStatus(c);
            }
        }
        vel = (Vec4 *)(c + 0x30);
        vu0_sub4(&t, pos, prev);
        vu0_scale3(vel, &t, f2);
        vel->f[3] = 0.0f;
    }
}

/* Root update without root motion: pushes the character out of walls, then checks ground and water. */
void norootdynamics(void *obj, void *a1, float f0, void *a2, float dt, float f2, int collide,
                    float f3, void *a4)
{
    char *c = GetCharacterClass(obj);
    void *q = *(void **)&((Character *)c)->quaternion;
    Vec4 *pos = ((Character *)c)->position;
    void *prev = *(void **)(c + 0x138);
    SlideHits r;
    Vec4 to;
    Vec4 from;
    Vec4 v;
    Vec4 at;
    Vec4 *vel;

    quatNormalize(q, q);
    ForceUnparentLayoutObj(obj);
    if (collide != 0) {
        void *col = c + 0x4C0;
        char *def = ((Character *)c)->node;
        float radius = ((Character *)c)->nipLength;
        int *finder = (int *)(c + 0xE20);
        Vec4 *off = (Vec4 *)(c + 0x6D0);

        charrootdyn_getRegularColFinderPosition(col, c, q, pos);
        PORT_charrootdyn_getCollisionDB_6(finder,
            *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, obj, col, c + 0x4D0, radius, def);
        if (*finder != 0) {
            float r0 = *(float *)(c + 0xE0C);
            int hit;
            Vec4 *p;

            rotatePoint(&v, c + 0xE00, q);
            vu0_add3(&from, prev, &v);
            vu0_add3(&to, pos, &v);
            /* The Original forms ZeroVector's high half before the branch and never uses it there.
             */
            p = &(*(Vec4 *)&ZeroVector);
            p = &to;
            if (*(unsigned char *)(c + 0xA25) == 1 ||
                (*(unsigned char *)(c + 0xA25) == 2 && p->f[1] >= from.f[1])) {
                hit = charrootdyn_HslidecollisionCB(&r, &from, &to, &(*(Vec4 *)&ZeroVector), r0, 0.01f, finder,
                                                    0, 0, 0, 0);
                ASM_BARRIER("" : "+r"(hit));
            } else {
                hit = slideByDef(&r, &from, &to, &(*(Vec4 *)&ZeroVector), finder, def, r0, (Flags *)&at);
            }
            /* Raises the callback address's allocation priority so it takes $s5. */
            ASM_BARRIER("" : "+r"(hit) : "m"(*(int *)charrootdyn_slideExceptionJudgeCB));
            if (hit != 0) {
                charrootdyn_setkeepcolhitstatus(c, &r.plane, &to, &r.normal, &r.entry, r0);
                if (*(signed char *)(c + 0xB20) == 0) {
                    vu0_sub3(prev, &r.previous, &v);
                }
                vu0_sub3(pos, &r, &v);
            }
            {
                float h = -*(float *)(c + 0x3DC);

                at.q = pos->q;
                at.f[1] += h;
            }
            if (hitJudge(&r, prev, &at, finder) != 0) {
                off->q = (*(Vec4 *)&ZeroVector).q;
                UnlinkSecureParentInfo(c + 0xF70);
                LinkSecureParentInfoByGP(c + 0xF70, &r);
                *(int *)(c + 0xFC0) = 0;
                *(char *)(c + 0x35D) = 1;
            }
            GetCharaVCollisionStatus(c);
        }
        if (*(char *)(def + 0x6B) & 1) {
            getWaterStatus(c, &at, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, finder, pos,
                           -*(float *)(c + 0x3DC));
        }
    }
    vel = (Vec4 *)(c + 0x30);
    vu0_sub4(&r, pos, prev);
    vu0_scale3(vel, &r, f2);
    vel->f[3] = 0.0f;
}

/* Moves a character's root for the frame, by the kind of dynamics of its motion. */
void GetCharaRootDynamics(void *object, unsigned int *kind, int collide, int wind, Vec4 *move,
                          Vec4 *last, float speed, float t, float dt, float inverseDt)
{
    char *c = GetCharacterClass(object);
    Vec4 velocity;
    float unused;
    int unparent = 0;
    void *rotation = *(void **)&((Character *)c)->quaternion;
    Vec4 *position = ((Character *)c)->position;

    velocity.q = move->q;
    if ((FIELD(c, unsigned int *, 0x438) == MotRootDyn_FREEFALL ||
         FIELD(c, unsigned int *, 0x438) == MotRootDyn_FREEFALL_FORCESTOP) &&
        FIELD(c, char, 0x529) != 0 && kind != FIELD(c, unsigned int *, 0x438)) {
        vu0_quatMul(rotation, c + 0x4B0, rotation);
        vu0_normalize4To(rotation, rotation);
    }
    if (FIELD(c, unsigned int *, 0x438) == MotRootDyn_DIRECTPLAY)
        resetGeoDynamics(c);
    else
        func_000586C0(c, dt, inverseDt);
    if (((Character *)c)->parent != 0 && CheckLegalCollisionGP(c + 0xC0)) {
        char *layout = GetLayoutClass(GetGeometryPointerObject(c + 0xC0));

        if (FIELD(layout, float, 0x90) < 0.01f || FIELD(layout, float, 0x94) < 0.01f ||
            FIELD(layout, float, 0x9C) < 0.01f) {
            resetGeoDynamics(c);
            unparent = 1;
        }
    }
    startDynamics(object, kind, FIELD(c, void *, 0x438), &velocity);
    position->f[3] = 1.0f;
    resetElement(c);
    FlushCollisionWork(object);
    if (kind != MotRootDyn_XZ && kind != MotRootDyn_FREEFALL &&
        kind != MotRootDyn_FREEFALL_FORCESTOP && kind != MotRootDyn_FALL_WITH_MOTION &&
        kind != MotRootDyn_SWIM && kind != MotRootDyn_XZFIT)
        resetSlide(c);
    unused = t * 0.0f; /* Dead, but it keeps gcc from merging the two tests for XZ. */
    if (kind == MotRootDyn_XZ) {
        velocity.f[1] = velocity.f[1] > 0.01f ? velocity.f[1] : 0.01f;
        xz(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_XZFIT) {
        velocity.f[1] = velocity.f[1] > 0.01f ? velocity.f[1] : 0.01f;
        xzfit(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
        PORT_func_0005D0B0_7(object,
            &velocity, t, last, dt, inverseDt, collide, speed, wind, 0);
        FIELD(c, char, 0x10A7) = 1;
    } else if (kind == MotRootDyn_FALL_WITH_MOTION) {
        PORT_func_0005D0B0_7(object,
            &velocity, t, last, dt, inverseDt, collide, speed, wind, 1);
        FIELD(c, char, 0x10A7) = 1;
    } else if (kind == MotRootDyn_EDGEPOINT) {
        edgepoint(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_PARENTPOINTXZFIT) {
        parentpointxzfit(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_EDGEXZ) {
        edgexz(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_CHAINHANG) {
        pendulum(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_CHARNODE_PARENT) {
        ((DynamicsFunc *)charnodeparent)(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB) {
        char *layout = GetLayoutClass(object);

        StabilizeToYRotQuaternion(FIELD(layout, void *, 0x13C));
        advance(layout, dt);
        ((DynamicsFunc *)norootdynamics)(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_VEL) {
        advance(GetLayoutClass(object), dt);
        ((DynamicsFunc *)norootdynamics)(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_POS_FREE) {
        ((DynamicsFunc *)norootdynamics)(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_DIRECTPLAY) {
        playDirectly(object, &velocity, t, inverseDt);
    } else if (kind == MotRootDyn_PENDULUM) {
        pendulum(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_SWIM) {
        swim(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    }
    if (kind == MotRootDyn_FREEFALL_FORCESTOP)
        slowDown(c, dt);
    position->f[3] = 1.0f;
    if (unparent) {
        FIELD(c, char, 0x531) = 1;
        ForceUnparentLayoutObj(object);
    }
    if (FIELD(c, int, 0x106C) != 0 && ((Character *)c)->parent != 0) {
        void *gp = c + 0x1020;

        if (GetGeometryPointerObject(gp) != GetGeometryPointerObject(c + 0xC0))
            UnlinkSecureParentInfo(gp);
    }
    memoryPosition(object, rotation, position, move, t);
    FIELD(c, char, 0xC95) = 0;
    vu0_normalize4To(rotation, rotation);
    FIELD(c, float, 0x51C) = FIELD(c, float, 0x10B4) - position->f[1];
    if (FIELD(c, char, 0x35D) != 0 || FIELD(c, char, 0x361) != 0)
        FIELD(c, float, 0x520) = FIELD(c, float, 0x51C);
    if ((unsigned int)(FIELD(c, unsigned short, 0x370) - 2) < 2u) {
        char *orient = IsParentCharOrLwsOrient(object);

        if (orient != 0)
            joinParentGroup(object, orient);
    }
    GetLayoutClassWindGeometry(c, FIELD(c, void *, 0x19C));
    measureWind(c);
}

/* Finishes the frame's root motion: carries the rotation on into the nodes and records the root's axis and
 * speed of rotation. */
void GetCharaRootDynamicsAfter(char *c, int kind, float dt, float rate)
{
    void *root = c + 0x4B0;
    QVec *nodes = FIELD(c, QVec *, 0x2E8);
    float ratio = FIELD(c, float, 0x724);

    FIELD(c, unsigned char, 0x10C0) = FIELD(c, unsigned char, 0x124);
    if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
        FIELD(c, char, 0x10C0) = 0;
        if (FIELD(c, char, 0x529) != 0) {
            QVec turn;
            char *damping;
            QVec *node;

            SetQuaternionByAxisRotateVWithNoRegularize(
                &turn, FIELD(FIELD(c, char *, 0x19C), float, 0x50) * dt * 32768.0f / 3.14159265f,
                FIELD(c, char *, 0x19C) + 0x40);
            damping = dldEntry((unsigned int *)(((Character *)c)->node + 0x24));
            if (damping != 0)
                FIELD(FIELD(c, char *, 0x19C), float, 0x50) *= FIELD(damping, float, 0x10);
            vu0_quatMul(root, &turn, root);
            vu0_normalize4To(root, root);
            node = nodes;
            if (FIELD(c, Skel *, 0x358) != 0) {
                Node *tree = FIELD(c, Skel *, 0x358)->nodes;
                int i = 0;

                for (; node != 0; node = i >= 0 ? &nodes[i] : 0) {
                    vu0_quatMul(node, root, node);
                    i = tree[i].next;
                }
            } else {
                vu0_quatMul(node, root, node);
            }
        }
    } else if (kind == MotRootDyn_PENDULUM) {
        { /* the block frees these vectors' stack slots for the next branch */
            QVec position;
            QVec now;
            QVec before;
            QVec *to;
            QVec *from;
            QVec turn;

            GetGeometryPointerPosition(&position, c + 0xC0);
            to = &before;
            direction(to, c + 0xB30, FIELD(c, char *, 0x19C) + 0x20);
            from = &now;
            sub3(from, c + 0xB40, &position);
            vu0_normalize3(from, from);
            GetDifferencialQuaternionWithNoRegularize(&turn, from, to, ((float *)&YUnitVector));
            FIELD(c, char, 0x529) =
                rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)&turn, rate);
            blendQuaternion(root, IdentityQuaternion, root, ratio);
            vu0_normalize4To(root, root);
        }
    } else {
        QVec turn;
        QVec inverse;
        int i;

        vu0_quatConj(&inverse, c + 0xA70);
        vu0_quatMul(&turn, nodes, &inverse);
        vu0_quatMul(&turn, c + 0xA10, &turn);
        FIELD(c, char, 0xA26) = rotationSpeed((float *)(c + 0xA30), (float *)&turn, rate);
        FIELD(c, s128, 0xA70) = nodes->q;
        FIELD(c, char, 0x529) =
            rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)&turn, rate);
        FIELD(c, char, 0x529) =
            rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)(c + 0xA10), rate);
        blendQuaternion(root, IdentityQuaternion, root, ratio);
        vu0_normalize4To(root, root);
        i = 0;
        do {
            vu0_quatMul(&nodes[i], root, &nodes[i]);
            i = FIELD(c, Skel *, 0x358) != 0 ? FIELD(c, Skel *, 0x358)->nodes[i].next : -1;
        } while (i >= 0);
    }
    if (((Character *)c)->parent != 0) {
        GetGeometryPointerPosition(FIELD(c, char *, 0x19C) + 0x20, c + 0xC0);
        GetGeometryPointerQuaternion(c + 0xA00, c + 0xC0);
    }
    if (FIELD(c, char, 0x10A1) != 0) {
        if (FIELD(c, char, 0x10A2) == 0)
            FIELD(c, char, 0x10A3) = 1;
    } else {
        if (FIELD(c, char, 0x10A2) != 0)
            FIELD(c, char, 0x10A4) = 1;
    }
    FIELD(c, unsigned char, 0x10A2) = FIELD(c, unsigned char, 0x10A1);
}

/* Checks what is below the character and parents it to that object, or unparents it. */
int ReparentCharacterObj(void *obj)
{
    char buf[0x50] __attribute__((aligned(16)));
    char *c = GetCharacterClass(obj);
    int mode = *(int *)(c + 0x438);

    if (mode == MotRootDyn_XZFIT) {
        Vec4 up;
        Vec4 top;
        Vec4 bottom;
        Vec4 *u;
        Vec4 *pos;
        int *tbl;
        float one;
        char *k;
        u = &up;
        k = GetCharacterClass(obj);
        one = 1.0f;
        tbl = (int *)(*(short *)(k + 0x370) * 4 + *(int *)(k + 0xE38));
        pos = ((Character *)k)->position;
        vu0_axisY(u, ((Character *)k)->quaternion);
        vu0_scale3(u, u, one);
        vu0_add3(&top, pos, u);
        vu0_sub3(&bottom, pos, u);
        if (ClipCollisionDirect(buf, &top, &bottom, tbl)) {
            ParentLayoutObj(obj, buf);
            return 1;
        }
        ForceUnparentLayoutObj(obj);
        return 0;
    } else if (mode == MotRootDyn_EDGEPOINT || mode == MotRootDyn_EDGEXZ) {
        ForceUnparentLayoutObj(obj);
        /* The Original keeps three separate unparent exits; the asm stops cross-jumping. */
        ASM_BARRIER_VOLATILE("");
        return 0;
    } else if (mode == MotRootDyn_PARENTPOINTXZFIT) {
        s128 pos;
        s128 up;
        s128 top;
        s128 bottom;
        Vec4 *p;
        Vec4 *u;
        int *tbl;
        float one;
        char *k;
        k = GetCharacterClass(obj);
        GetGeometryPointerPosition(&pos, k + 0xC0);
        tbl = (int *)(*(short *)(k + 0x370) * 4 + *(int *)(k + 0xE38));
        p = (Vec4 *)&pos;
        one = 1.0f;
        u = (Vec4 *)&up;
        vu0_axisY(u, ((Character *)k)->quaternion);
        vu0_scale3(u, u, one);
        vu0_add3((Vec4 *)&top, p, u);
        vu0_sub3((Vec4 *)&bottom, p, u);
        if (ClipCollisionDirect(buf, (Vec4 *)&top, (Vec4 *)&bottom, tbl)) {
            ParentLayoutObj(obj, buf);
            return 1;
        }
        ForceUnparentLayoutObj(obj);
        return 0;
    }
    ForceUnparentLayoutObj(obj);
    {
        int r = 0;
        ASM_BARRIER("" : "+r"(r));
        return r;
    }
}

/* Steps a point around a half circle of radius r in the YZ plane, running the collision finder on each segment;
 * returns 1 on the first hit. */
int charrootdyn_getCyclicCollisionDetectZYOneWay(void *ctx, Vec4 *pos, Vec4 *quat, int n, void *db,
                                                 float r)
{
    int (*cb)();
    Vec4 prev;
    Vec4 v;
    Vec4 cur;
    Vec4 w;
    float start;
    float step;
    int i;

    start = (r < 0.0f) ? 0.78539813f : -0.78539813f;
    step = 1.0f / (float)n;
    makePoint(&v, r, start);
    cb = func_00064660;
    transformPointQuatLast(&prev, &v, quat, pos);
    for (i = 0; i < n; i++) {
        float t = (float)(i + 1) * 3.1415927f * step - 0.78539813f;
        if (r < 0.0f)
            t = -t;
        makePoint(&w, r, t);
        transformPointQuatLast(&cur, &w, quat, pos);
        if (blocked(ctx, &cur, &prev, db, cb))
            return 1;
        prev.q = cur.q;
    }
    return 0;
}

int charrootdyn_getCyclicCollisionDetectZY(void *g, Vec4 *pos, Vec4 *quat, int n, char *db, float r)
{
    Vec4 prev;
    Vec4 from;
    Vec4 dir;
    Vec4 a;
    Vec4 b;
    Vec4 dir2;
    float step;
    int i;

    step = 1.0f / n;
    dir.f[0] = 0;
    dir.f[1] = r * iosGetTableSin(0);
    dir.f[2] = r * iosGetTableCos(0);
    dir.f[3] = 1.0f;
    quatPosApply(prev.f, quat->f, pos->f, dir.f);
    from.q = prev.q;
    for (i = 0; i < n;) {
        int next = i + 1;
        float ang = (float)next * 3.14159251f * step;
        short s;

        if (r < 0.0f)
            ang = -ang;
        dir2.f[0] = 0.0f;
        s = ang * 32768.0f / 3.14159251f;
        dir2.f[1] = r * iosGetTableSin(s);
        dir2.f[2] = r * iosGetTableCos(s);
        dir2.f[3] = 1.0f;
        quatPosApply(a.f, quat->f, pos->f, dir2.f);
        if (ClipCollisionFinderCallBack(g, &a, &prev, db, func_00064660, 0) != 0)
            return 1;
        dir2.f[1] = -dir2.f[1];
        quatPosApply(b.f, quat->f, pos->f, dir2.f);
        if (ClipCollisionFinderCallBack(g, &from, &b, db, func_00064660, 0) != 0)
            return 1;
        i = next;
        prev.q = a.q;
        from.q = b.q;
    }
    return 0;
}

void ResetCharacterClassPositionMemoryInfo(void *character)
{
    UnlinkSecureParentInfo((char *)character + 0x1020);
}

/* Clears the flags, links and collision results of the dynamics. */
void ResetCharacterClassDynamicsElement(char *p)
{
    *(char *)(p + 0x531) = 0;
    *(char *)(p + 0x10C0) = 0;
    *(char *)(p + 0x35D) = 0;
    *(char *)(p + 0x35C) = 0;
    *(char *)(p + 0x35E) = 0;
    *(char *)(p + 0x35F) = 0;
    *(int *)(p + 0xFC0) = 0;
    *(char *)(p + 0x530) = 0;
    *(char *)(p + 0x535) = 0;
    *(char *)(p + 0x10A4) = 0;
    *(char *)(p + 0x10A3) = 0;
    *(char *)(p + 0x10A1) = 0;
    *(char *)(p + 0x10A6) = 0;
    ResetCharacterClassWaterStatus(p);
    UnlinkSecureParentInfo(p + 0xF70);
    if (*(int *)(p + 0xF3C) != 0) {
        *(int *)(p + 0xF3C) = 0;
        DeleteTwoWayLink(p + 0xF30);
    }
    if (*(int *)(p + 0xE70) != 0) {
        *(int *)(p + 0xE70) = 0;
        DeleteTwoWayLink(p + 0xF60);
    }
    UnlinkSecureParentInfo(p + 0xDA0);
    *(int *)(p + 0xFD0) = 0;
    *(int *)(p + 0x610) = 0;
    *(int *)(p + 0x670) = 0;
    ((Character *)p)->attribute = 0;
    *(int *)(p + 0x6B4) = 0;
    *(int *)(p + 0xEE8) = 0;
    *(int *)(p + 0x6B8) = 0;
    *(int *)(p + 0x6C0) = 0;
    ((Character *)p)->plane.q = (*(s128 *)&YUnitVector);
    *(char *)(p + 0xA24) = 1;
    *(char *)(p + 0x10A7) = 0;
    *(char *)(p + 0xA95) = 0;
    *(char *)(p + 0xA94) = 0;
    if (*(int *)(p + 0xFF0) != 0) {
        *(int *)(p + 0xFF0) = 0;
        DeleteTwoWayLink(p + 0x1010);
    }
    *(int *)(p + 0xFF4) = 0;
}

int charrootdyn_clipNoStopCollisionFinder(int a, int b, int c, int d)
{
    return ClipCollisionFinderCallBack(a, b, c, d, func_00064660, 0);
}

#ifdef TARGET_PC
int charrootdyn_slidecollision(void *a, void *b, void *c, void *d, void *e, void *f, char *o, float f0, float f1)
#else
int charrootdyn_slidecollision(void *a, void *b, void *c, void *d, void *e, void *f, char *o)
#endif
{
    Flags fl;
    if (o != 0) {
        fl.a = (*(unsigned int *)(o + 0x68) >> 11) & 1;
        fl.b = (*(unsigned int *)(o + 0x68) >> 15) & 1;
#ifdef TARGET_PC
        return ((int (*)(void *, void *, void *, void *, void *, void *, void *, float, float,
            void *))charrootdyn_slidecollisionCB)(a, b, c, d, e, f, charrootdyn_slideExceptionJudgeCB, f0, f1, &fl);
#else
        return ((int (*)(void *, void *, void *, void *, void *, void *, void *,
            void *))charrootdyn_slidecollisionCB)(a, b, c, d, e, f, charrootdyn_slideExceptionJudgeCB, &fl);
#endif
    }
#ifdef TARGET_PC
    return ((int (*)(void *, void *, void *, void *, void *, void *, void *, float, float,
        void *))charrootdyn_slidecollisionCB)(a, b, c, d, e, f, o, f0, f1, 0);
#else
    return ((int (*)(void *, void *, void *, void *, void *, void *, void *, void *))charrootdyn_slidecollisionCB)
        (a, b, c, d, e, f, o, 0);
#endif
}

#ifdef TARGET_PC
int charrootdyn_getCollisionDBwithFunc(void *a0, void *a1, void *a2, void *a3, CollAttr *attr, void *arg, CollFilter *f, float r)
#else
int charrootdyn_getCollisionDBwithFunc(void *a0, void *a1, void *a2, void *a3, CollAttr *attr, void *arg, CollFilter *f)
#endif
{
    int all;

    if (attr != 0) {
        f->fC = attr->b10;
        f->f18 = attr->b12;
        f->f1C = attr->b14;
        f->f20 = attr->b16;
        f->f0 = attr->b5;
        f->f4 = attr->b6;
        f->f8 = attr->b7;
        f->f10 = attr->b8;
        f->f14 = attr->b9;
    } else {
        f->f1C = 0;
        f->f20 = 1;
        f->f18 = 0;
        f->f14 = 0;
        f->f10 = 0;
        f->fC = 0;
        f->f8 = 0;
        f->f4 = 0;
        f->f0 = 0;
    }
    all = f->f0 && f->f4 && f->f8 && f->fC && f->f10 && f->f14 && f->f18 && f->f1C;
#ifdef TARGET_PC
    ((void (*)(void *, void *, void *, void *, float, void *, int, int, void *,
        void *))GetCollisionDBCallBack)(a0, a1, a2, a3, r, arg, 0, 0, all ? 0 : func_00058F50, f);
    return 0;
#else
    return GetCollisionDBCallBack(a0, a1, a2, a3, arg, 0, 0, all ? 0 : func_00058F50, f);
#endif
}

/* Interpolates from a towards b by t. */
void charrootdyn_getInterpVector(float *out, s128 *a, float *b, float t)
{
    if (t >= 1.0f) {
        *(s128 *)out = *a;
    } else {
        vu0_lerp4(out, a, b, t);
    }
    out[3] = 0.0f;
}

/* Interpolates from point a towards point b by t. */
void charrootdyn_getInterpPoint(float *out, s128 *a, float *b, float t)
{
    if (t >= 1.0f) {
        *(s128 *)out = *a;
    } else {
        vu0_lerp4(out, a, b, t);
    }
    out[3] = 1.0f;
}

/* Records the surface attribute, plane, slope and front angle under a geometry pointer. */
void charrootdyn_getGPPlaneInfo(Character *root, void *geometry)
{
    Vec4 top, dir;
    GeometryAttribute attribute;
    Vec4 *q;
    Vec4 *plane;

    plane = GetGeometryPointerSurfacePlane(geometry);
    GetGeometryPointerSurfaceAttribute(&attribute, geometry);
    root->attribute = attribute.words[0];
    root->attributeCopy = attribute.words[0];
    root->slope = GetPlaneSlopeDegree(plane);
    q = root->quaternion;
    root->plane.q = plane->q;
    GetPlaneZTopYPlaneCoordQuaternion(&top, plane);
    vu0_axisZ(&dir, q);
    root->frontAngle = GetTurnYAngleFromGlobalDir(&top, &dir);
}

/* charrootdyn_getGPPlaneInfo with a given plane. */
void charrootdyn_getGPPlaneInfoWithVPlane(Character *root, void *geometry, Vec4 *plane)
{
    Vec4 top, dir;
    GeometryAttribute attribute;
    Vec4 *q;

    GetGeometryPointerSurfaceAttribute(&attribute, geometry);
    root->attribute = attribute.words[0];
    root->attributeCopy = attribute.words[0];
    root->slope = GetPlaneSlopeDegree(plane);
    q = root->quaternion;
    root->plane.q = plane->q;
    GetPlaneZTopYPlaneCoordQuaternion(&top, plane);
    vu0_axisZ(&dir, q);
    root->frontAngle = GetTurnYAngleFromGlobalDir(&top, &dir);
}

void charrootdyn_getUpperEdgeEffectiveHeight(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x98)) = 0;
}

int charrootdyn_checkHangableEdgeWall(void *db)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(db);
    unsigned EE_LONG type = attr & 0x7C000000;
    unsigned EE_LONG edge = attr & 0x003F800000000000;
    int r = 0;
    if (type != 0x18000000) {
        r = 1;
        if (edge == 0x0027800000000000) r = 0;
    }
    return r;
}

int charrootdyn_detectCharClimbableWall(char *p, void *a, void *b, void *c, void *d, void *e, float x, float y,
                                        float r, float h)
{
    int found;
    void *other;
    *(float *)(p + 0x38) = y;
    *(float *)(p + 0x3C) = x;
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x80) = 0;
    *(int *)(p + 0x8C) = 0;
    found = PORT_func_000599B8_8(p, a, b, c, d, r,
        h, e);
    if (found == 0) {
        other = func_00059EA0(a, e);
        if (other != 0)
            found = PORT_func_000599B8_8(p, other,
                b, c, d, r, h, e);
    }
    return found;
}

int charrootdyn_detectCharClimbableWallContinue(void *a0, void *a1, void *a2, void *a3, void *a4, float f0,
                                                float f1, void *a5)
{
    int r = PORT_func_000599B8_8(a0, a1, a2, a3,
        a4, f0, f1, a5);

    if (r == 0) {
        void *next = func_00059EA0(a1, a5);
        if (next != 0)
            r = PORT_func_000599B8_8(a0, next, a2,
                a3, a4, f0, f1, a5);
    }
    return r;
}

int charrootdyn_checkZplane(int arg, char *obj, float height)
{
    Vec4 v;
    Vec4 from;
    Vec4 to;
    Vec4 matrix[4];
    Vec4 offset;
    Vec4 *quat = ((Character *)obj)->quaternion;
    Vec4 *pos = ((Character *)obj)->position;
    quatPosToMatrixPinned(matrix, quat, pos);
    {
        /* The Original addresses ZeroPoint through $v1 and copies it through $v0. */
        register Vec4 *zp REGPIN("$3") = &ZeroPoint;
        v.q = zp->q;
    }
    v.f[2] = ((Character *)obj)->nipLength;
    vu0_apply(&to, matrix, &v);
    offset.q = (*(Vec4 *)&ZeroVector).q;
    offset.f[1] = height;
    vu0_apply(&offset, matrix, &offset);
    vu0_add3(&to, &to, &offset);
    vu0_add3(&from, *(Vec4 **)(obj + 0x138), &offset);
    return ClipCollisionFinder(arg, &from, &to, obj + 0xE20);
}

void charrootdyn_setHColFindStatus(void *arg0, int arg1, float fparg0)
{
    int temp_s0;

    temp_s0 = arg0 + 0xF70;
    UnlinkSecureParentInfo(temp_s0);
    LinkSecureParentInfoByGP(temp_s0, arg1);
    (*(float *)((char *)(arg0) + 0xFC0)) = fparg0;
}

int charrootdyn_getLandingSurface(void *f, void *a, void *b, Vec4 *pos, float y)
{
    Vec4 t;
    t.q = pos->q;
    t.f[1] += y;
    return ClipCollisionFinderCallBack(f, b, &t, a, charrootdyn_slideExceptionJudgeCB, 0) != 0;
}

/* Slide exception judge: decides from a collision's attribute bits. The empty asm keeps a compare constant
 * inside its branch. */
int charrootdyn_slideExceptionJudgeCB(void *gp, int *p)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(gp);
    unsigned EE_LONG lo = attr & 0x7C000000;
    unsigned EE_LONG hi = attr & 0xF80000000;
    if (p != 0) {
        if (p[1] == 0) {  if (hi == 0x480000000) return 0; }
        if (p[0] == 0) goto lot;
    } else {  if (hi == 0x480000000) goto zero;
lot:
        if (lo == 0x14000000) { ASM_BARRIER_VOLATILE("");
zero:
            return 0; }
    }
    return 1;
}

int *charrootdyn_getSlideCollisionJudgeCBArg(int *out, char *p, int flag)
{
    out[0] = ((*(unsigned int *)(p + 0x68) >> 11) & 1) ? flag != 0 : 0;
    out[1] = (*(unsigned int *)(p + 0x68) >> 15) & 1;
    return out;
}

/* Checks whether a point is under a water surface. */
int charrootdyn_checkUnderWater(Vec4 *out, Vec4 *point, void *surface, int *finder, float height)
{
    Vec4 adjusted;
    CollisionPoint water;
    CollisionPoint obstacle;
    Vec4 finish;
    adjusted.q = point->q;
    adjusted.f[1] += height;
    if (CheckUnderVariableXZSurface(&water, point->f, adjusted.f, surface)) {
        finish.q = point->q;
        finish.f[1] += height;
        if (ClipCollisionFinderCallBack((char *)&obstacle, point->f, &finish, finder,
                charrootdyn_slideExceptionJudgeCB, 0) && obstacle.position.f[1] > water.position.f[1])
            return 0;
        out->q = water.position.q;
        return 1;
    }
    return 0;
}

/* Gets the water state at a point and the height of the surface there. */
char charrootdyn_getWaterStatus(char *chr, Vec4 *out, void *unused, int *finder, Vec4 *point, float height)
{
  Vec4 adjusted;
  CollisionPoint water;
  CollisionPoint obstacle;
  Vec4 finish;
  CollisionPoint obstacle2;
  Vec4 finish2;
  int *finder1 = (int *) (chr + 0xE20);
  int ok;
  float below;
  adjusted.q = point->q;
  adjusted.f[1] += height;
  if (CheckUnderVariableXZSurface(&water, point->f, adjusted.f,
      ((*((short *) (chr + 0x370))) * 4) + (*((int *) (chr + 0xE38)))))
  {
    finish.q = point->q;
    finish.f[1] += height;
    if (ClipCollisionFinderCallBack((char *) (&obstacle), point->f, &finish, finder1,
        charrootdyn_slideExceptionJudgeCB, 0) && (obstacle.position.f[1] > water.position.f[1]))
    {
      ok = 0;
    }
    else
    {
      ok = 1;
      out->q = water.position.q;
    }
  }
  else
  {
    ok = 0;
  }
  if (ok)
  {
    finish2.q = out->q;
    finish2.f[1] += height + height;
    if (ClipCollisionFinderCallBack((char *) (&obstacle2), out->f, &finish2, finder,
        charrootdyn_slideExceptionJudgeCB, 0))
    {
      {
        float oy = obstacle2.position.f[1];
        below = out->f[1] - oy;
      }
    }
    else
    {
      below = (-height) * 2.0f;
    }
    *((float *) (chr + 0x10C4)) = below;
    ASM_BARRIER_VOLATILE("" ::: "memory");
    *((char *) (chr + 0x362)) = 1;
    *((float *) (chr + 0x10C8)) = out->f[1];
    *((float *) (chr + 0x10CC)) = out->f[1] - (point->f[1] + height);
  }
  return *((char *) (chr + 0x362));
}

int charrootdyn_addSlideElement(float *vel, float *out, float *src, float *pos, char *obj,
                                float a, float b, float pad, float dt)
{
    Vec4 buf[4];
    float slope = 0.0f;
    float f1;
    float t;
    float len2;
    float *plane;
    float *nv;
    float *no;
    char *g = obj + 0xC0;
    float *zv;

    *(s128 *)vel = *(s128 *)src;
    obj[0x10A1] = 0;
    if (*(int *)(obj + 0x124) != 0) {
        { char *ga = g;
        zv = ((float *)&ZeroVector);
        slope = GetGeometryPointerSurfaceSlopeDegree(ga, zv); }
        plane = GetGeometryPointerSurfacePlane(g);
        vecZero(&buf[2].q);
        vecZero(&buf[1].q);
        no = out;
        nv = pos;
        vecZero(&buf[0].q);
        if (obj[0xC96] != 0) {
            buf[2].q = *(s128 *)zv;
            buf[2].f[1] = -14.699999f;
            GetPlaneFittingVector(buf[1].f, plane, buf[2].f);
            vu0_scale3(buf[1].f, buf[1].f, dt);
            vu0_add3(buf[0].f, buf[0].f, buf[1].f);
            obj[0xC96] = 0;
            obj[0x10A1] = 1;
        }
        vu0_scale3(buf[3].f, vel, dt);
        vu0_add3(no, nv, buf[3].f);
        vu0_add3(vel, vel, buf[0].f);
    }
    f1 = slope > 90.0f ? 90.0f : slope;
    t = f1 * 0.011111111f;
    t = t * t;
    vu0_scale3(vel, vel, iosFastPowf((b - a) * t + a, dt * 30.0f));
    len2 = vu0_lengthSq3(vel);
    if (len2 > 9.9999995e-05f)
        return 1;
    *(s128 *)vel = *(s128 *)((float *)&ZeroVector);
    return 0;
}

/* Clears the velocity and slide state of a character object. */
void ResetCharacterObjGeoDynamics(void *object)
{
    char *c = GetCharacterClass(object);

    *(int *)(c + 0xA20) = 0;
    *(char *)(c + 0x10A1) = 0;
    *(char *)(c + 0xC96) = 0;
    vecZero(c + 0xAB0);
    *(char *)(c + 0xC95) = 0;
    vecZero(c + 0x9D0);
    vecZero(c + 0x30);
    *(s128 *)(*(char **)(c + 0x19C) + 0x0) = ((Character *)c)->pos.q;
    *(s128 *)(*(char **)(c + 0x19C) + 0x10) = ((Character *)c)->pos.q;
    *(unsigned char *)(*(char **)(c + 0x19C) + 0x8E) = *(unsigned char *)(c + 0x124);
    *(s128 *)(*(char **)(c + 0x19C) + 0x30) = ZeroVector;
    *(int *)(*(char **)(c + 0x19C) + 0x88) = 0;
    vecZero(c + 0x880);
    vecZero(c + 0x870);
    vecZero(c + 0x8B0);
    vecZero(c + 0x8E0);
}

void charrootdyn_getvelocity(float *out, float *a, float *b, float s)
{
    float t[4] __attribute__((aligned(16)));
    vu0_sub4(t, a, b);
    vu0_scale3(out, t, s);
    out[3] = 0.0f;
}

/* Adds the wind's push to the root. */
int charrootdyn_addWindDynamicsToRoot(char *chr, float power, float rate)
{
  Vec4 wind;
  float t;
  char *new_var;
  if ((*((signed char *) (chr + 0xC95))) != 0)
  {
    vu0_scale3(&wind, (Vec4 *) ((*((char **) (chr + 0x19C))) + 0x60),
               (rate * power) * (*((float *) ((*((char **) (chr + 0x1C0))) + 0x38))));
    if ((*((int *) (chr + 0x124))) != 0)
    {
      GetPlaneFittingVector(&wind, GetGeometryPointerSurfacePlane(chr + 0xC0), &wind);
    }
    *((signed char *) (chr + 0xC95)) = 0;
  }
  else
  {
#ifdef TARGET_PC
{
    __builtin_memset((char *)(&wind), 0, 16);
}
#else
__asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(&wind) : "memory");
#endif
  }
  new_var = chr + 0x9D0;
  t = rate + rate;
  t = (1.0f <= t) ? (1.0f) : (t);
  vu0_lerp4((Vec4 *) new_var, &wind, (Vec4 *) (chr + 0x9D0), t);
  vu0_add3(*((Vec4 **) (chr + 0x134)), *((Vec4 **) (chr + 0x134)), (Vec4 *) (chr + 0x9D0));
  return vu0_lengthSq3((Vec4 *) (chr + 0x9D0)) > 9.99999902e-05f;
}

void charrootdyn_getPlaneYFittingVector(float *out, float *plane, float *v)
{
    float rotation[4] __attribute__((aligned(16)));
    float *q;
    GetDifferencialQuaternionWithNoRegularize(rotation, plane, YUnitVector, ZUnitVector);
    q = rotation;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%0)\n" : : "r"(v));
#endif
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf08x
"
                         "vmadday.xyzw ACC, vf15, vf08y
"
                         "vmaddaz.xyzw ACC, vf16, vf08z
"
                         "vmaddw.xyzw vf10, vf00, vf08w
"
                         "sqc2 vf10, 0x0(%0)
"
                         : : "r"(out), "r"(q) : "memory");
#endif
}

/* Offset of a point in the frame of its parent's geometry pointer. */
void charrootdyn_getLocalOffsetFromParentGP(Vec4 *out, Vec4 *quat, Vec4 *offset, void *geometry)
{
    Vec4 matrix[4];
    Vec4 pos;
    Vec4 inverse[4];

    GetGeometryPointerPosition(&pos, geometry);
    quatPosToMatrixSplit(matrix, quat, &pos);
    vu0_invert(inverse, matrix);
    vu0_apply(out, inverse, offset);
}

/* Turns q so that its Y axis follows dir. */
void charrootdyn_getCompleteFittingYQFromYDir(float *out, float *dir, float *q)
{
    float y[4] __attribute__((aligned(16)));
    float z[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));

    vu0_axisY(y, q);
    vu0_axisZ(z, q);
    GetDifferencialQuaternionWithNoRegularize(d, dir, y, z);
    vu0_quatMul(out, d, q);
    vu0_normalize4To(out, out);
}

#ifdef TARGET_PC
int charrootdyn_findLocalYGeometryPoint(void *finder, float *q, float *pos, void *db, float depth)
#else
void charrootdyn_findLocalYGeometryPoint(void *finder, float *q, float *pos, float depth)
#endif
{
    float point[4] __attribute__((aligned(16))) = { 0.0f, -depth, 0.0f, 1.0f };
    float *dst = point;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf00\n"
                         : : "r"(point), "r"(pos));
#endif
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(dst), 10);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf18, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    return ((int (*)(void *, void *, void *, void *))ClipCollisionFinder)(finder, pos, point, db);
#else
    ((void (*)(void *, void *, void *))ClipCollisionFinder)(finder, pos, point);
#endif
}

#ifdef TARGET_PC
void charrootdyn_findGlobalYGeometryPoint(void *a, void *unused, Vec4 *p, void *db, float y)
#else
void charrootdyn_findGlobalYGeometryPoint(void *a, void *unused, Vec4 *p, float y)
#endif
{
    Vec4 t;
    t.q = p->q;
    t.f[1] += y;
#ifdef TARGET_PC
    ((int (*)(void *, void *, void *, void *))ClipCollisionFinder)(a, p, &t, db);
#else
    ((void (*)(void *, void *, void *))ClipCollisionFinder)(a, p, &t);
#endif
}

/* Runs the collision finder along a segment in the object's own frame. */
int charrootdyn_checkIYplane4D(int arg, char *obj, float z, float x)
{
    Vec4 v; Vec4 from; Vec4 to; Vec4 off; Vec4 matrix[4];
    Vec4 *fp = *(Vec4 **)(obj + 0x138);
    Vec4 *pos = ((Character *)obj)->position;
    Vec4 *mp = matrix;
    ASM_BARRIER("" : "+r"(mp));
    quatPosToMatrixPosFirst(mp, ((Character *)obj)->quaternion, pos);
    { register Vec4 *gp REGPIN("$2") = &D_00136B20;
    gp->f[0] = x;
    gp->f[2] = z;
    vu0_apply(&off, matrix, gp); }
    vu0_add3(&from, fp, &off);
    v.q = ZeroPoint.q;
    v.f[1] = -((Character *)obj)->nipLength;
    vu0_apply(&to, matrix, &v);
    vu0_add3(&to, &to, &off);
    return ClipCollisionFinderCallBack(arg, &from, &to, obj + 0xE20, func_00064660, 0);
}

int charrootdyn_checkIYplane3D(int arg, char *obj, float z, float x)
{
    Vec4 v; Vec4 from; Vec4 to; Vec4 off; Vec4 matrix[4];
    Vec4 *pos = ((Character *)obj)->position;
    Vec4 *mp = matrix;
    quatPosToMatrixPosFirst(mp, ((Character *)obj)->quaternion, pos);
    { register Vec4 *gp REGPIN("$2") = &D_00136B20;
    gp->f[0] = x;
    gp->f[2] = z;
    vu0_apply(&off, matrix, gp); }
    vu0_add3(&from, pos, &off);
    v.q = ZeroPoint.q;
    v.f[1] = -((Character *)obj)->nipLength;
    vu0_apply(&to, matrix, &v);
    vu0_add3(&to, &to, &off);
    return ClipCollisionFinderCallBack(arg, &from, &to, obj + 0xE20, func_00064660, 0);
}

int charrootdyn_checkIYPlane3DWithPos(int arg, char *obj, Vec4 *pos, float z, float x)
{
    Vec4 v; Vec4 from; Vec4 to; Vec4 off; Vec4 matrix[4];
    Vec4 *mp = matrix;
    quatPosToMatrixPosFirst(mp, ((Character *)obj)->quaternion, pos);
    { register Vec4 *gp REGPIN("$2") = &D_00136B20;
    gp->f[0] = x;
    gp->f[2] = z;
    vu0_apply(&off, matrix, gp); }
    vu0_add3(&from, pos, &off);
    v.q = ZeroPoint.q;
    v.f[1] = -((Character *)obj)->nipLength;
    vu0_apply(&to, matrix, &v);
    vu0_add3(&to, &to, &off);
    return ClipCollisionFinderCallBack(arg, &from, &to, obj + 0xE20, func_00064660, 0);
}

int charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(float *out, void *gp, int p2, float *q, int p4,
    float lim0, float lim1)
{
    struct { Vec4f dir; Vec4f pos; Vec4f n[4]; } L;
    int r;
    float *plane;

    GetGeometryPointerPosition(L.pos, gp);
    plane = GetGeometryPointerSurfacePlane(gp);
    ASM_BARRIER_VOLATILE("" : : );
    {
        float *qq = q;
        register float ff REGPIN("$f12");
        void *dd;
        ASM_BARRIER_VOLATILE("" : "+r"(qq));
        ff = lim0;
        dd = L.dir;
        ASM_BARRIER_VOLATILE("" : "+r"(dd));
        r = PORT_getAverageNormal_9(dd,
            ff, L.n[0], qq, L.pos, ff, lim1, p2, p4, plane);
    }
    yqFromYDir(out, L.dir, q);
    return r;
}

/* Fits a plane to the ground around a geometry pointer (average of four normals), moved so that the pointer and
 * all four points lie on or behind it. out gets the offset from the pointer to the plane. */
int charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(void *plane, Vec4 *out, void *gp, int p3, int p4,
                                                                int p5, float lim0, float lim1)
{
    Vec4 pos;
    Vec4 points[4];
    Vec4 sum;
    int ret;
    int i;

    GetGeometryPointerPosition(&pos, gp);
    ret = groundNormals(plane, points, p4, &pos, lim0, lim1, p3, p5, gp);
    sum.q = points[0].q;
    for (i = 1; i < 4; i++)
        vu0_add3(&sum, &sum, &points[i]);
    vu0_scale3(&sum, &sum, 0.25f);
    CompletePlaneD(plane, &sum);
    if (GetPointDistanceFromPlane(plane, &pos) > 0.0f) {
        out->q = (*(Vec4 *)&ZeroVector).q;
    } else {
        for (i = 0; i < 4; i++) {
            Vec4 *point = &points[i];

            if (GetPointDistanceFromPlane(plane, point) > 0.0f)
                CompletePlaneD(plane, point);
        }
        GetPlaneFittingDiffVector(out, plane, &pos);
    }
    return ret;
}

void charrootdyn_getGPRelativePositionWithQ(float *out, void *geo, float *q, float *v)
{
    float offset[4] __attribute__((aligned(16)));
    float *dst = offset;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%0)\n" : : "r"(v));
#endif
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(dst), 10);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf08x
"
                         "vmadday.xyzw ACC, vf15, vf08y
"
                         "vmaddaz.xyzw ACC, vf16, vf08z
"
                         "vmaddw.xyzw vf10, vf00, vf08w
"
                         "sqc2 vf10, 0x0(%0)
"
                         : : "r"(dst), "r"(q) : "memory");
#endif
    GetGeometryPointerPosition(out, geo);
    vu0_add3(out, out, offset);
}

/* Local offset (Y kept) and global XZ offset of a point from its parent's geometry pointer. */
void charrootdyn_getLocalYGlobalXZOffsetFromParentGP(Vec4 *local, Vec4 *global, float *q, Vec4 *offset, void *gp)
{
    Vec4 v;
    Vec4 pos;
    Vec4 m[4];
    Vec4 inv[4];
    Vec4 *pp = &pos;
    register float *qq REGPIN("$17") = q;

    v.q = offset->q;
    GetGeometryPointerPosition(pp, gp);
    { float *mp = m[0].f;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(qq));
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
        vu0_store((char *)(mp), 14);
        vu0_store((char *)(mp) + 0x10, 15);
        vu0_store((char *)(mp) + 0x20, 16);
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(mp) + 0x30, 4);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        "lqc2 vf4, 0x0(%2)\n"
        "vmove.w vf4, vf0\n"
        "sqc2 vf4, 0x30(%1)\n"
        ".set reorder\n"
        : : "r"(qq), "r"(mp), "r"(pp));
#endif
    }
    { register Vec4 *ip REGPIN("$3") = inv; VU_INVERSE_MATRIX(ip, m); }
    vu0_apply(local, inv, &v);
    {
        float z = 0.0f;
        v.q = local->q;
        ASM_BARRIER_VOLATILE("" ::: "memory");
        local->f[3] = z;
        local->f[2] = z;
        local->f[0] = z;
        v.f[3] = z;
        v.f[1] = z;
        vu0_apply(global, m, &v);
        global->f[1] = z;
    }
}

/* Records the strength of the wind on the character. */
#ifdef TARGET_PC
void SetCharacterClassWindDynamics(char *layout, void *vel)
#else
void SetCharacterClassWindDynamics(char *layout)
#endif
{
    Vec4f y, first, second;
#ifdef TARGET_PC
    ((void (*)(void *, void *))GetLayoutClassWindGeometry)(layout, vel);
#else
    ((void (*)(void *))GetLayoutClassWindGeometry)(layout);
#endif
    vu0_axisY(y, *(void **)&((Character *)layout)->quaternion);
    GetPlaneFittingVector(first, y, *(char **)(layout + 0x19C) + 0x60);
    *(float *)(layout + 0x514) = vu0_length3(first);
    GetPlaneFittingVector(second, y, *(char **)(layout + 0x19C) + 0x70);
    *(float *)(layout + 0x518) = vu0_lengthSq3(second);
}

void charrootdyn_setEdgeUpperPlaneInfoFlag(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x20)) = 1;
}

void charrootdyn_resetEdgeUpperPlaneInfoFlag(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x20)) = 0;
}

/* Records a vertical collision hit and links the character to the object hit. */
void charrootdyn_setVColFindFlag(char *p, void *gp, float f)
{
    EE_LONG attr;
    float slope;

    if (*(int *)(p + 0xF3C) != 0) {
        *(int *)(p + 0xF3C) = 0;
        DeleteTwoWayLink((Link *)(p + 0xF30));
    }
    AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(gp)) + 0x118, (Link *)(p + 0xF30));
    CopyGeometryPointer(p + 0xEF0, gp);
    *(int *)(p + 0xF3C) = 1;
    STORE_LOW64(GetGeometryPointerSurfaceAttribute, attr, gp);
    *(EE_LONG *)(p + 0xF40) = attr;
    slope = GetGeometryPointerSurfaceSlopeDegree(gp, &ZeroVector);
    *(float *)(p + 0xF48) = f;
    *(float *)(p + 0xF4C) = slope;
}

void charrootdyn_resetHColFindFlag(void *character)
{
    UnlinkSecureParentInfo((char *)character + 0xF70);
}

void charrootdyn_resetVColFindFlag(char *p)
{
    if (*(int *)(p + 0xF3C) != 0) {
        *(int *)(p + 0xF3C) = 0;
        DeleteTwoWayLink((Link *)(p + 0xF30));
    }
}

void charrootdyn_resetVColEdgeFindFlag(char *p)
{
    if (*(int *)(p + 0xE70) != 0) {
        *(int *)(p + 0xE70) = 0;
        DeleteTwoWayLink((Link *)(p + 0xF60));
    }
}

void charrootdyn_resetChainFindStatus(void *character)
{
    UnlinkSecureParentInfo((char *)character + 0xDA0);
}

void charrootdyn_resetkeepcolhitstatus(void *arg0) {
    if ((*(int *)((char *)(arg0) + 0xFF0)) != 0) {
        (*(int *)((char *)(arg0) + 0xFF0)) = 0;
        DeleteTwoWayLink((Link *)(arg0 + 0x1010));
    }
    (*(int *)((char *)(arg0) + 0xFF4)) = 0;
}

void charrootdyn_restoreposition(float *out, int id, float *quat, float *pos, float *vec, int flag)
{
    Vec4f delta;
    Vec4f rot;
    Vec4f cur;
    Vec4f neg;
    unsigned int **pp;
    char *cc = GetCharacterClass(id);

    pp = (unsigned int **)(cc + 0x1C0);
    if (flag == 0) {
        UnlinkSecureParentInfo(cc + 0x1020);
    }
    if (*(int *)(cc + 0x106C) != 0 && (((*pp)[0x68 / 4] >> 25) & 1) && flag != 0) {
        float *r = rot;
        float negOne = -1.0f;
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(vec));
            { __typeof__((negOne) + 0) t_ = (negOne); VF(6) = vu0_bits(&t_, sizeof(t_)); }
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(neg), 5);
            vu0_load(8, (char *)(neg));
            vu0_load(18, (char *)(pos));
            vu0_move(&VF(18), VU0_W, VF(0));
            vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
            vu0_load(11, (char *)(quat));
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
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
            vu0_store((char *)(r), 10);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%4)\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%5)\n"
                     : 
                     : "r"(vec), "r"(negOne), "r"(neg), "r"(pos), "r"(quat), "r"(r));
#endif
        GetGeometryPointerPosition(cur, cc + 0x1020);
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(cur));
            vu0_load(6, (char *)(rot));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(delta), 5);
            vu0_load(5, (char *)(pos));
            vu0_load(6, (char *)(delta));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(out), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%4)\n"
                     : 
                     : "r"(cur), "r"(rot), "r"(delta), "r"(pos), "r"(out)
                     : "memory");
#endif
    }
}

/* Angle in XZ between the character's front and the top of a plane. */
float charrootdyn_getCharaFront_PlaneTopDifferenceXZAngle(Vec4 *q, void *x)
{
    Vec4 plane, dir;
    GetPlaneZTopYPlaneCoordQuaternion(&plane, x);
    vu0_axisZ(&dir, q);
    return GetTurnYAngleFromGlobalDir(&plane, &dir);
}

void charrootdyn_getRegularColFinderPosition(void *dst, char *a1, void *q, void *pos)
{
    s128 m[4];

    MakeMatrix(m, q, pos);
    vu0_apply(dst, m, a1 + 0x3C0);
}

EE_LONG charrootdyn_getCollisionAttribute(void *geometry)
{
    GeometryAttribute attribute;

    GetGeometryPointerSurfaceAttribute(&attribute, geometry);
    return attribute.words[0];
}

void charrootdyn_getOffsetGlobalPos(Vec4 *out, char *chara, float z, float x)
{
    Vec4 matrix[4];
    float *m = matrix[0].f;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(*(Vec4 **)(chara + 0x13C)));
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
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        ".set reorder\n"
        : : "r"(*(Vec4 **)(chara + 0x13C)), "r"(m));
#endif
    m += 12;
    vu0_clear(m);
    D_00136B10.f[0] = x;
    D_00136B10.f[2] = z;
    vu0_apply(out, matrix, &D_00136B10);
}

void charrootdyn_getForceLimitMode(char *pa0, char *pa1)
{
    ((Vec4 *)(pa0 + 0x0))->i[0] = 2;
    ((Vec4 *)(pa0 + 0x4))->f[0] = 1.5707963f;
    ((Vec4 *)(pa0 + 0x8))->i[0] = ((Vec4 *)(pa1 + 0xC30))->i[0];
}

void charrootdyn_getNoLimitMode(void *arg0, void *arg1)
{
    (*(int *)((char *)(arg0) + 0)) = 0;
    (*(int *)((char *)(arg0) + 4)) = 0;
    (*(int *)((char *)(arg0) + 8)) = (int) (*(int *)((char *)(arg1) + 0xC30));
}

void charrootdyn_getForceNoLimitMode(int *p)
{
    p[0] = 3;
    p[1] = 0;
    p[2] = 0;
}

void charrootdyn_getLimitMode(Vec4 *m, char *c)
{
    if (*(signed char *)(c + 0x52D) != 0) {
        m->i[0] = 1;
        m->f[1] = *(float *)(c + 0x400);
        m->i[2] = *(int *)(c + 0xC30);
    } else {
        m->i[2] = 0;
        m->f[1] = 0.0f;
        m->i[0] = 3;
    }
}

int charrootdyn_checkSlopeLimit(void *chr, float *vec, void *pos, int *cb)
{
    Vec4f m[4];
    Vec4f neg;
    Vec4f res;
    int type = cb[0];
    void *plane;
    int (*fn)(void *);
    float *mp;

    vu0_quatConj(neg, vec);
    mp = m[0];
    quatToMatrixBare(mp, neg);
    vu0_clear(mp + 12);
    plane = GetGeometryPointerSurfacePlane(chr);
    vu0_apply(res, m[0], (float *)plane);
    if (res[1] < iosGetTableCos(0x2AAA)) {
        if (type == 2)
            goto ret0;
        fn = (int (*)(void *))cb[2];
        if (fn != 0 && fn(chr) == 0)
            goto ret0;
        if (type == 1) {
            if (GetPointDistanceFromPlane(plane, pos) > 0.0f)
                goto ret0;
        }
    }
    goto ret1;
ret0:
    return 0;
ret1:
    return 1;
}

int charrootdyn_getMotionRootInfo(void *a, void *b, char *c, void *d, float f)
{
    char *s = c + 0x1C0;

    if (c[0x360] != 0) {
        char *m = *(char **)(s + 4);
        char *res = m + 0x50;
        unsigned int *h;
        unsigned int v;
        int off;
        char *t;
        char *dyn;

        if (res == 0)
            return 0;
        h = (unsigned int *)(m + 8);
        v = *h;
        off = v & 0x3FFFF;
        t = off != 0 ? *(char **)((char *)h - off) : 0;
        dyn = (t != 0 && t != (char *)DldSysUndefSymbol)
            ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
        if (dyn != MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB
            && dyn != MotRootDyn_NOROOTDYNAMICS_VEL
                && dyn != MotRootDyn_NOROOTDYNAMICS_POS_FREE) {
            GetMotionRootShiftInfo(a, b, d, res, *(float *)(s + 8), *(float *)(s + 0xC), *(float *)(s + 0x10),
                                   *(float *)(s + 0x14), f, c + 0x5A0);
            return 1;
        }
    }
    GetMotionRootInfo(a, b, d, *(float *)(s + 8), *(float *)(s + 0xC), f);
    return 1;
}

/* Like charrootdyn_getCyclicCollisionDetectZYOneWay, with a collision callback; dir picks the segment direction. */
int charrootdyn_getCyclicCollisionDetectZYOneWayCB(void *ctx, Vec4 *pos, Vec4 *quat, int n, int dir, void *db, void *cb,
                                                   void *arg, float r)
{
    Vec4 prev;
    Vec4 v;
    Vec4 cur;
    Vec4 w;
    float start;
    float step;
    int i;

    start = (r < 0.0f) ? 0.78539813f : -0.78539813f;
    step = 1.0f / (float)n;
    makePoint(&v, r, start);
    quatPosApply(prev.f, quat->f, pos->f, v.f);
    if (dir != 0) {
        for (i = 0; i < n; i++) {
            float t = (float)(i + 1) * 3.1415927f * step - 0.78539813f;
            if (r < 0.0f)
                t = -t;
            makePoint(&w, r, t);
            quatPosApply(cur.f, quat->f, pos->f, w.f);
            if (ClipCollisionFinderCallBack(ctx, &prev, &cur, db, cb, arg))
                return 1;
            prev.q = cur.q;
        }
    } else {
        for (i = 0; i < n; i++) {
            float t = (float)(i + 1) * 3.1415927f * step - 0.78539813f;
            if (r < 0.0f)
                t = -t;
            makePoint(&w, r, t);
            quatPosApply(cur.f, quat->f, pos->f, w.f);
            if (ClipCollisionFinderCallBack(ctx, &cur, &prev, db, cb, arg))
                return 1;
            prev.q = cur.q;
        }
    }
    return 0;
}

int charrootdyn_getCyclicCollisionDetectZYOneWayComplexCB(void *g, Vec4 *pos, Vec4 *quat, int n, char *db, float r,
                                                          float range)
{
    Vec4 prev;
    Vec4 from;
    Vec4 dir;
    Vec4 a;
    Vec4 b;
    Vec4 dir2;
    float step;
    int i;

    step = 1.0f / n;
    dir.f[0] = 0;
    dir.f[1] = r * iosGetTableSin(0);
    dir.f[2] = r * iosGetTableCos(0);
    dir.f[3] = 1.0f;
    quatPosApply(prev.f, quat->f, pos->f, dir.f);
    from.q = prev.q;
    for (i = 0; i < n;) {
        int next = i + 1;
        float ang = range * (float)next * step;
        short s;

        if (r < 0.0f)
            ang = -ang;
        dir2.f[0] = 0.0f;
        s = ang * 32768.0f / 3.14159251f;
        dir2.f[1] = r * iosGetTableSin(s);
        dir2.f[2] = r * iosGetTableCos(s);
        dir2.f[3] = 1.0f;
        quatPosApply(a.f, quat->f, pos->f, dir2.f);
        if (ClipCollisionFinderCallBack(g, &a, &prev, db, func_00064660, 0) != 0)
            return 1;
        dir2.f[1] = -dir2.f[1];
        quatPosApply(b.f, quat->f, pos->f, dir2.f);
        if (ClipCollisionFinderCallBack(g, &from, &b, db, func_00064660, 0) != 0)
            return 1;
        i = next;
        prev.q = a.q;
        from.q = b.q;
    }
    return 0;
}

/* Splits a quaternion into its rotation axis and speed. */
int GetRootRotStatus(float *output, float *quaternion, float scale)
{
    float angle = iosGetACosfExact(quaternion[3]);
    angle = (angle + angle) * scale;
    output[4] = angle;
    if (vu0_lengthSq3(quaternion) != 0.0f && angle != 0.0f) {
        vu0_normalize3(output, quaternion);
        output[3] = 0.0f;
        return 1;
    }
    return 0;
}

void EnableCharacterObjMotionRootRotDynamics(void *actor)
{
    void *temp_a1;
    void *temp_v0;

    temp_v0 = GetCharacterClass(actor);
    temp_a1 = (*(void **)((char *)(temp_v0) + 0x19C));
    (*(unsigned char *)((char *)(temp_v0) + 0x529)) = (unsigned char) (*(unsigned char *)((char *)(temp_v0) + 0xA26));
    (*(EE_LONG *)((char *)(temp_a1) + 0x40)) = (EE_LONG) (*(EE_LONG *)((char *)(temp_v0) + 0xA30));
    (*(EE_LONG *)((char *)(temp_a1) + 0x48)) = (EE_LONG) (*(EE_LONG *)((char *)(temp_v0) + 0xA38));
    (*(EE_LONG *)((char *)(temp_a1) + 0x50)) = (EE_LONG) (*(EE_LONG *)((char *)(temp_v0) + 0xA40));
    (*(EE_LONG *)((char *)(temp_a1) + 0x58)) = (EE_LONG) (*(EE_LONG *)((char *)(temp_v0) + 0xA48));
}

int charrootdyn_detectCharEdge(EdgeObj *obj, void *db, void *a2, void *a3, void *t0, void *t1, float r)
{
    EdgeInfo info[9];
    void *db2;
    int res;

    obj->unk20 = 0;
    obj->unk38 = r;
    obj->unk80 = 0;
    obj->unk8C = 0;
    obj->unk3C = r;
    obj->unk98 = r;
    res = detectEdges(info, obj, db, a2, a3, t0, t1);
    if (res == 0) {
        db2 = func_00059EA0(db, a3);
        if (db2 != 0) {
            res = detectEdges(info, obj, db2, a2, a3, t0, t1);
        }
    }
    return res;
}

int charrootdyn_isParentToEdge(void *arg0)
{
    int var_v1;

    var_v1 = 0;
    if ((*(int *)((char *)(arg0) + 0x124)) != 0) {
        var_v1 = (*(int *)((char *)(arg0) + 0xF0)) == 4;
    }
    return var_v1;
}

void charrootdyn_getGPPlaneInfoByCollisionDBData(char *ch, void *db)
{
    Vec4 quat;
    Vec4 dir;
    Vec4 *plane;
    unsigned EE_LONG attr;
    void *rot;

    plane = ((Vec4 * (*)(void *))GetCollisionDBPlane)(db);
    attr = *GetCollisionDBAttributeAdr(db);
    *(unsigned EE_LONG *)(ch + 0x698) = *(unsigned EE_LONG *)(ch + 0x690) = attr;
    ((Character *)ch)->slope = GetPlaneSlopeDegree(plane);
    rot = *(void **)&((Character *)ch)->quaternion;
    ((Character *)ch)->plane.q = plane->q;
    GetPlaneZTopYPlaneCoordQuaternion(&quat, plane);
    vu0_axisZ(&dir, rot);
    ((Character *)ch)->frontAngle = GetTurnYAngleFromGlobalDir(&quat, &dir);
}

#ifdef TARGET_PC
int charrootdyn_updateCharacterClassParentGeometry(char *c, void *offset, void *local)
#else
int charrootdyn_updateCharacterClassParentGeometry(char *c)
#endif
{
    Mat44 m;
    float *out;
    float *v;

#ifdef TARGET_PC
    if (((int (*)(void *, void *, void *))UpdateLayoutClassParentGeometry)(c, offset, local) == 0
        && *(signed char *)(c + 0x10A0) == 0)
#else
    if (UpdateLayoutClassParentGeometry(c) == 0 && *(signed char *)(c + 0x10A0) == 0)
#endif
        return 0;
    out = (float *)(c + 0x4D0);
    **(s128 **)(c + 0x138) = **(s128 **)(c + 0x134);
    {
        float *p = *(float **)(c + 0x134);
        float *q = *(float **)(c + 0x13C);
        ASM_BARRIER("" : "+r"(q));
        quatPosToMatrixClobber(&m, q, p);
    }
    v = (float *)(c + 0x3C0);
    ASM_BARRIER("" : "+r"(v));
    vu0_apply(out, &m, v);
    return 1;
}

void charrootdyn_getLocalOffsetFromParentGPwithGPCoordinate(Vec4 *out, void *geometry, Vec4 *offset)
{
    Vec4 quatPos[2];
    Vec4 matrix[4];
    Vec4 inverse[4];

    GetGeometryPointerQuatPos(quatPos, geometry);
    GetMatrixFromQuatPos(matrix, quatPos);
    vu0_invert(inverse, matrix);
    vu0_apply(out, inverse, offset);
}

void charrootdyn_setFallDownLandingOffset(Character *dyn, void *pos)
{
    float offset[4];

    charrootdyn_getLocalOffsetFromParentGPwithGPCoordinate(offset, pos, dyn->position);
    CopyVector3(&dyn->fallDownLandingOffset, offset);
}

void charrootdyn_getEdgeEffectivityCheckRayPosition(void *out0, void *out1,
                                                  void *out2, void *a, void *b,
                                                  void *position, void *normal,
                                                  float factor)
{
    s128 temporary[2];

    vu0_add3(out0, a, b);
    vu0_normalize3(out0, out0);
    vu0_scale4(out0, out0, factor);
    vu0_add3(out0, position, out0);
    vu0_cross(out1, a, normal);
    vu0_scale4(out1, out1, factor);
    vu0_scale4(&temporary[0], a, factor);
    vu0_add3(out1, out1, &temporary[0]);
    vu0_add3(out1, position, out1);
    vu0_cross(out2, normal, b);
    vu0_scale4(out2, out2, factor);
    vu0_scale4(&temporary[1], b, factor);
    vu0_add3(out2, out2, &temporary[1]);
    vu0_add3(out2, position, out2);
}

void *getEdgeHangDebugFlag(void)
{
    return D_00136B00;
}

void *getAirResistEnableFlag(void)
{
    return D_00136B04;
}

void *getDisableExtendWallFlag(void)
{
    return D_00136B08;
}

static int func_00064300(void *layout, char *p)
{
    void *owner = *(void **)(p + 0x40);
    if (layout != owner && *(void **)(GetLayoutClass(layout) + 0x194) != owner) {
        return 1;
    }
    return 0;
}

static int func_00064340(void *a, char *b)
{
    char *ori;
    int *p;
    int n;
    int i;
    int j;

    if (a == *(void **)(b + 0x40)) {
    found:
        return 0;
    }
    ori = GetScrLwsOriClass(a);
    if (ori != 0) {
        n = *(int *)(*(char **)(ori + 0x11F8) + 0x30);
        p = *(int **)(ori + 0x1200);
        for (i = 0; i < n; i++, p += 0x14) {
            if (*p == *(int *)(b + 0x40))
                goto found;
        }
    } else {
        ori = GetScrLwsOriClass(*(void **)(b + 0x40));
        if (ori == 0)
            return 1;
        n = *(int *)(*(char **)(ori + 0x11F8) + 0x30);
        p = *(int **)(ori + 0x1200);
        for (j = 0; j < n; j++, p += 0x14) {
            if (*p == (int)a)
                goto found;
        }
    }
    return 1;
}

void charrootdyn_exchangeEdgePointOtherSideSurface(void *actor)
{
    int var_v1;
    void *temp_a0;
    void *temp_v0;

    temp_v0 = GetCharacterClass(actor);
    var_v1 = 0;
    temp_a0 = temp_v0 + 0xC0;
    if ((*(int *)((char *)(temp_v0) + 0x124)) != 0) {
        var_v1 = (*(int *)((char *)(temp_v0) + 0xF0)) == 4;
    }
    if (var_v1 == 0) {
        return;
    }
    ExchangeGeometryPointerCollisionEdgeOtherSideInfo(temp_a0, temp_a0);
    motrootdyn_setupedgepoint(temp_v0);
}

/* Checks the direction to the parent's surface plane. */
int charrootdyn_checkParentGPPlaneDir(int arg, char *obj, float y)
{
    Vec4 dir;
    Vec4 from;
    Vec4 to;
    Vec4 v;
    float scale;

    if (((Character *)obj)->parent != 0) {
    vu0_axisZ(dir.f, ((Character *)obj)->quaternion);
    GetPlaneFittingVector(&dir, GetGeometryPointerSurfacePlane(obj + 0xC0), &dir);
    vu0_unit3(dir.f);
    scale = ((Character *)obj)->nipLength;
    vu0_mulBy3(dir.f, scale);
    v.q = ZeroPoint.q;
    v.f[1] = y;
    {
    float *fp_ = from.f;
    Vec4 *qp_ = ((Character *)obj)->quaternion;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v.f));
        vu0_load(18, (char *)(((Character *)obj)->position));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(qp_));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(fp_), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(fp_), "r"(qp_), "r"(v.f),
                             "r"(((Character *)obj)->position));
#endif
    }
    {
    float *tp_ = to.f;
    float *fq_ = from.f;
    vu0_add3(tp_, fq_, dir.f);
    return ClipCollisionFinder(arg, (Vec4 *)fq_, (Vec4 *)tp_, obj + 0xE20);
    }
    }
    return 0;
}

static int func_00064660(void *a)
{
    return (*GetCollisionDBAttributeAdr(a) & 0x7C000000) != 0x30000000;
}

/* Records the root position relative to what the character stands on. */
int charrootdyn_memoryposition(float t, int unused, float *q, float *pos, float *v)
{
    Vec4f res;
    Vec4f neg;
    int r = 0;
    int ofs;
    char *parent;
#ifdef TARGET_PC
    char *c = ((char * (*)(int))GetCharacterClass)(unused);
#else
    char *c = ((char * (*)(void))GetCharacterClass)();
#endif
    char **pm = (char **)(c + 0x1C0);

    ASM_BARRIER("" : "+r"(r));
    ofs = 0x700;
    charrootdyn_getInterpPoint((float *)(c + 0x700), v, (float *)(c + ofs), t);
    parent = *pm;
    ASM_BARRIER("");
    if ((*(unsigned int *)(parent + 0x68) >> 25) & 1) {
        if (*(int *)(c + 0x106C) == 0 && t >= 1.0f) {
            float negOne = -1.0f;
            float *out = res;

            ASM_BARRIER("" : "+r"(out));
#ifdef TARGET_PC
            {
                vu0_load(5, (char *)(v));
                { __typeof__((negOne) + 0) t_ = (negOne); VF(6) = vu0_bits(&t_, sizeof(t_)); }
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                vu0_store((char *)(neg), 5);
                vu0_load(8, (char *)(neg));
                vu0_load(18, (char *)(pos));
                vu0_move(&VF(18), VU0_W, VF(0));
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
                vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
                vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
                vu0_store((char *)(out), 10);
            }
#else
            __asm__ __volatile__(
                "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             "lqc2 vf8, 0x0(%2)\n"
                             "lqc2 vf18, 0x0(%3)\n"
                             "vmove.w vf18, vf0\n"
                             "vaddw.xyz vf12, vf0, vf0w\n"
                             "lqc2 vf11, 0x0(%4)\n"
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
                             "vmaddw.xyzw vf10, vf18, vf8w\n"
                             "sqc2 vf10, 0x0(%5)\n"
                : : "r"(v), "r"(negOne), "r"(neg), "r"(pos), "r"(q), "r"(out));
#endif
            r = 1;
            ASM_BARRIER("");
            if (((Character *)c)->parent != 0 && (unsigned int)(*(int *)(c + 0xF0) - 2) < 2u) {
                relink(c + 0x1020, c + 0xC0, res);
            } else {
                SetGeometryPointerGlobalState(c + 0x1020, q, res);
                *(int *)(c + 0x106C) = 1;
            }
        }
    } else {
        UnlinkSecureParentInfo(c + 0x1020);
    }
    return r;
}

void charrootdyn_setChainFindStatus(void *parent, int group)
{
    char *work = (char *)parent + 0xDA0;

    UnlinkSecureParentInfo(work);
    LinkSecureParentInfoByGP(work, group);
}

void motrootdyn_startfreefall(int arg0, int arg1)
{
    ((void (*)(int, void *, int))charrootdyn_updateCharacterClassParentGeometry)(arg1,
        ((unsigned char *)&ZeroPoint), arg1 + 0x6D0);
    func_0005CD18(arg0, arg1);
}

void motrootdyn_startfreefall_from_pendulum(void *motion, char *chara)
{
    float offset[4] __attribute__((aligned(16)));
    float *dst = offset;
    float *q = (float *)(chara + 0x5A0);
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(chara + 0xC10));
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%0)\n" : : "r"(chara + 0xC10));
#endif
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(dst), 10);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf08x
"
                         "vmadday.xyzw ACC, vf15, vf08y
"
                         "vmaddaz.xyzw ACC, vf16, vf08z
"
                         "vmaddw.xyzw vf10, vf00, vf08w
"
                         "sqc2 vf10, 0x0(%0)
"
                         : : "r"(dst), "r"(q) : "memory");
#endif
    ((void (*)(void *, void *, void *))charrootdyn_updateCharacterClassParentGeometry)(chara, ((float *)&ZeroPoint),
        offset);
    func_0005CD18(motion, chara);
}

static int func_000649C8(void *surface, signed char *opt)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG material = attribute & 0x7C000000ULL;
    int hit;

    if (opt[0] != 0 && material == 0x14000000ULL)
        return 0;
    if (opt[1] == 0 && (attribute & (0xF800ULL << 20)) == (0x9000ULL << 19))
        return 0;
    opt[4] = isHit(material);
    hit = opt[4];
    if (opt[2] != 0) {
        if (hit == 0)
            return 1;
        if ((attribute & (0x8000ULL << 47)) == 0)
            return 0;
    }
    return 1;
}

static void func_00064A88(void *unused, int value, signed char *p)
{
    if (p[4] != 0) {
        p[3] = 1;
        return;
    }
    if (value == 1) {
        p[2] = value;
    }
}

static int func_00064AB8(void *a, void *b)
{
    unsigned EE_LONG t;
    int r;

    t = *GetCollisionDBAttributeAdr(a) & 0x7C000000;
    if (t == 0x34000000 || t == 0x64000000 || t == 0x68000000) {
        return 1;
    }
    t = *GetCollisionDBAttributeAdr(b) & 0x7C000000;
    r = 0;
    if (t == 0x34000000 || t == 0x64000000 || t == 0x68000000) {
        r = 1;
    }
    return r;
}

#ifdef TARGET_PC
int freefallnostab(int a, int b, int c, int d, int e, float t, float dt, float inverseDt)
#else
int freefallnostab(int a, int b, int c, int d, int e)
#endif
{
#ifdef TARGET_PC
    ((void (*)(int, int, int, int, int, int, float, float, float))func_0005D0B0)(a, b, c, d, e, 0, t, dt,
        inverseDt);
    return 0;
#else
    return ((int (*)())func_0005D0B0)(a, b, c, d, e, 0);
#endif
}

void motrootdyn_startmotionfall(void *motion, char *c)
{
    Vec4 dir;
    Vec4 axis;
    char *info;

    func_0005CD18(motion, c);
    ((Vec4 *)(c + 0xB30))->q = ((Vec4 *)(c + 0x30))->q;
    info = c + 0x1C0;
    if (GetMotionRootDirInfo(&dir, *(int *)info + 0x50, *(float *)(info + 8)) != 0) {
        vu0_axisY(&axis, *(Vec4 **)(c + 0x13C));
        GetQuaternionByAxisDirZY((Vec4 *)(c + 0xB40), &YUnitVector, &axis);
#ifdef TARGET_PC
        {
            vu0_load(11, (char *)(&dir));
            vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
            vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
            vu0_store((char *)(&dir), 11);
        }
#else
        __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
            "vsubw.x vf5, vf0, vf0w\n"
            "vmulx.xyz vf11, vf11, vf5x\n"
            "sqc2 vf11, 0x0(%0)\n"
            : : "r"(&dir) : "memory");
#endif
        vu0_quatMul(c + 0xB40, c + 0xB40, &dir);
    } else {
        ((Vec4 *)(c + 0xB40))->q = (*(Vec4 **)(c + 0x13C))->q;
        StabilizeToYRotQuaternion((Vec4 *)(c + 0xB40));
    }
}

#ifdef TARGET_PC
int motionfall(int a, int b, int c, int d, int e, float t, float dt, float inverseDt)
#else
int motionfall(int a, int b, int c, int d, int e)
#endif
{
#ifdef TARGET_PC
    ((void (*)(int, int, int, int, int, int, float, float, float))func_0005D0B0)(a, b, c, d, e, 1, t, dt,
        inverseDt);
    return 0;
#else
    return ((int (*)())func_0005D0B0)(a, b, c, d, e, 1);
#endif
}

void charrootdyn_resetRootDynamicsWithLowerCollisionForXZ(void *o)
{
    char buf[0x50] __attribute__((aligned(16)));
    Vec4 p;
    char *c = GetCharacterClass(o);
    Vec4 *pos = ((Character *)c)->position;
    p.q = pos->q;
    p.f[1] += -1.0f;
    if (ClipCollisionFinderCallBack(buf, pos, &p, c + 0xE20, charrootdyn_slideExceptionJudgeCB, 0))
        ParentLayoutObj(o, buf);
    func_0005DE30(o);
}

void charrootdyn_resetRootDynamicsWithLowerCollisionForXZFit(void *o)
{
    char buf[0x50] __attribute__((aligned(16)));
    Vec4 p;
    char *c = GetCharacterClass(o);
    Vec4 *pos = ((Character *)c)->position;
    p.q = pos->q;
    p.f[1] += -1.0f;
    if (ClipCollisionFinderCallBack(buf, pos, &p, c + 0xE20, charrootdyn_slideExceptionJudgeCB, 0))
        ParentLayoutObj(o, buf);
    func_0005DB18(o);
}

static int func_00064D80(int v, IdPair40 *p)
{
    if (v == p->a || v == p->b)
        return 0;
    return 1;
}

void motrootdyn_startcharnodeparent(void *unused, char *obj_)
{
    register char *obj REGPIN("$16") = obj_;
    Vec4 matrix[4];
    Vec4 quatPos[2];

    GetGeometryPointerQuatPos(quatPos, obj + 0xC0);
    quatToMatrixNext(matrix, quatPos);
    vu0_invert(matrix, matrix);
    vu0_apply(obj + 0x6D0, matrix, ((Character *)obj)->position);
}

void norootdynamics_vel_xzstab(void *obj, void *a1, void *a2, void *a3, void *a4, float f0, float dt,
                               float f2, float f3)
{
    float vel[4] __attribute__((aligned(16)));
    char *cls = GetLayoutClass(obj);
    float *src;
    unsigned int bits;

    StabilizeToYRotQuaternion(*(void **)(cls + 0x13C));
    src = (float *)(cls + 0x30);

#ifdef TARGET_PC
    {
        { float t_ = (dt);
        { __typeof__((bits) + 0) d_; __builtin_memcpy(&d_, &t_, 4); bits = d_; }
        }
        vu0_load(5, (char *)(src));
        { __typeof__((bits) + 0) t_ = (bits); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(vel), 5);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 %0, %3\n"
                         "lqc2 vf5, 0(%2)\n"
                         "qmtc2.ni %0, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0(%1)\n"
                         ".set reorder\n"
                         : "=r"(bits) : "r"(vel), "r"(src), "f"(dt) : "memory");
#endif
    /* Does nothing, but keeps cls live in its own register. */
    cls++;
    cls--;
    vu0_add3(*(void **)(cls + 0x134), *(void **)(cls + 0x138), vel);
    norootdynamics(obj, a1, f0, a2, dt, f2, a3, f3, a4);
}

/* Runs norootdynamics with the velocity from the layout class. */
void norootdynamics_vel(void *obj, void *a1, void *a2, void *a3, void *a4, float f0, float dt, float f2,
                        float f3)
{
    float vel[4] __attribute__((aligned(16)));
    char *cls = GetLayoutClass(obj);
    float *src = (float *)(cls + 0x30);
    unsigned int bits;

#ifdef TARGET_PC
    {
        { float t_ = (dt);
        { __typeof__((bits) + 0) d_; __builtin_memcpy(&d_, &t_, 4); bits = d_; }
        }
        vu0_load(5, (char *)(src));
        { __typeof__((bits) + 0) t_ = (bits); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(vel), 5);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 %0, %3\n"
                         "lqc2 vf5, 0(%2)\n"
                         "qmtc2.ni %0, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0(%1)\n"
                         ".set reorder\n"
                         : "=r"(bits) : "r"(vel), "r"(src), "f"(dt) : "memory");
#endif
    /* Does nothing, but keeps cls live in its own register. */
    cls++;
    cls--;
    vu0_add3(*(void **)(cls + 0x134), *(void **)(cls + 0x138), vel);
    norootdynamics(obj, a1, f0, a2, dt, f2, a3, f3, a4);
}

/* Root dynamics that plays the motion's movement directly. */
void directplay(int obj, float *vec, float t, float pad, float scale)
{
    s128 buf[3];
#ifdef TARGET_PC
    Character *c = (Character *)((void * (*)(int))GetCharacterClass)(obj);
#else
    Character *c = (Character *)((void * (*)(void))GetCharacterClass)();
#endif
    s128 *q70;
    float *q60;
    float *p134;
    float *p13c;
    float *p138;
    float *v1;
    float *bp;
    s128 qq;
    void *a0r;
    void *a1r;
    register void *a2r REGPIN("$6");
    void *a3r;
    register int tb REGPIN("$8");
    float *pb2;
    float onef;
    float *pv30;
    register float *pb1 REGPIN("$5");
    float *pva;
    union { float f; int i; } si;
#ifdef TARGET_PC
    float frame[2][4]; /* the PS2 frame's scratch vectors at sp+0x10 and sp+0x20 */
#endif

    p13c = *(float **)((char *)c + 0x13C);
    q70 = &c->unk70;
    p134 = *(float **)((char *)c + 0x134);
    q60 = c->unk60;
    p138 = *(float **)((char *)c + 0x138);
    ForceUnparentLayoutObj(obj);
#ifdef TARGET_PC
    {
        vu0_store((char *)(p13c), 0);
        vu0_store((char *)(q60), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n"
                         "sqc2 vf0, 0x0(%1)\n"
                         : : "r"(p13c), "r"(q60) : "memory");
#endif
    vecZero(q70);
#ifdef TARGET_PC
    pb1 = frame[0];
#else
    __asm__ __volatile__("addiu %0, $29, 0x10" : "=r"(pb1));
#endif
#ifdef TARGET_PC
    {
        pva = (void *)((char *)(c) + 0xA0);
    }
#else
    __asm__ __volatile__("addiu %0, %1, 0xA0" : "=r"(pva) : "r"(c));
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(vec));
        vu0_load(6, (char *)(pva));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(pb1), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(vec), "r"(pva), "r"(pb1) : "memory");
#endif
    if (c->mode == 1) {
        vu0_add3(buf, c->unk1080, pb1);
    } else {
        vu0_add3(buf, c, pb1);
    }
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(buf));
        vu0_load(6, (char *)(q70));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(buf), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(buf), "r"(q70) : "memory");
#endif
    bp = (float *)buf;
    if (t >= 1.0f) {
        *(s128 *)p134 = buf[0];
    } else {
#ifdef TARGET_PC
        {
            { float t_ = (t);
            { __typeof__((tb) + 0) d_; __builtin_memcpy(&d_, &t_, 4); tb = d_; }
            }
        }
#else
        __asm__ __volatile__("mfc1 %0, %1" : "=r"(tb) : "f"(t));
#endif
#ifdef TARGET_PC
        {
            { __typeof__((tb) + 0) t_ = (tb); VF(7) = vu0_bits(&t_, sizeof(t_)); }
            vu0_load(5, (char *)(bp));
            vu0_load(6, (char *)(p134));
            vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
            vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
            vu0_store((char *)(p134), 9);
        }
#else
        __asm__ __volatile__("qmtc2.ni %0, vf7\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsubx.w vf8, vf0, vf7x\n"
                             "vmulax.xyzw ACC, vf5, vf7x\n"
                             "vmaddw.xyzw vf9, vf6, vf8w\n"
                             "sqc2 vf9, 0x0(%2)\n"
                             : : "r"(tb), "r"(bp), "r"(p134) : "memory");
#endif
    }
    onef = 1.0f;
    pv30 = c->pos.f;
#ifdef TARGET_PC
    pb2 = frame[1];
#else
    __asm__ __volatile__("addiu %0, $29, 0x20" : "=r"(pb2));
#endif
    p134[3] = onef;
    vu0_sub4(pb2, p134, p138);
    si.f = scale;
    v1 = pv30;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(pb2));
        { __typeof__((si.i) + 0) t_ = (si.i); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(v1), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(pb2), "r"(si.i), "r"(v1) : "memory");
#endif
    v1[3] = 0;
    a2r = p13c;
    a3r = p134;
    ASM_BARRIER_VOLATILE("" : "+r"(a3r));
    a0r = (char *)c + 0x4C0;
#ifdef TARGET_PC
    {
        { __typeof__((qq) + 0) d_; __builtin_memcpy(&d_, (char *)(p134), 16); qq = d_; }
    }
#else
    __asm__ __volatile__("lq %0, 0x0(%1)" : "=r"(qq) : "r"(p134));
#endif
    a1r = c;
    ASM_BARRIER_VOLATILE("" : "+r"(a1r) : : "memory");
    *(s128 *)p138 = qq;
    charrootdyn_getRegularColFinderPosition(a0r, a1r, a2r, a3r);
    if (*(char **)((char *)c + 0x19C))
        *(*(char **)((char *)c + 0x19C) + 0x8C) = 1;
}
