/* MANAGER layout object management: creation, initialization, parenting, per-frame geometry update and release of
 * layout objects. 0x73AC8 to 0x78520. */
#include "port.h"
#include "common.h"
#include "vu0.h"
#include "manager/layoutobj.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct {
    s128 quat;
    s128 pos;
} QuatPos;

extern s128 ZeroVector;
extern s128 ZeroPoint;
extern s128 IdentityQuaternion;
extern s128 All1Vector;
extern s128 XUnitVector;
extern int strcmp(const char *, const char *);
extern char rootPtn[];
extern unsigned short D_00136BE0;
extern unsigned char RO_0013ED60[];

extern char *GetScriptLayoutClass(void *);
extern void *dynamic_cast_to_camera_obj(void *);
extern char *get_camera_obj_layout_class(void *);
extern char *GetLightClass(void *);

extern EE_LONG iosGetTCount(void);
extern char *iosMallocAlign(void *, int, int);
extern void iosCopyMatrix(void *, void *);
extern void iosScaleMatrixV(void *, void *, void *);
extern void iosGetScaleMatrixV(void *, void *);
extern void iosGetScaleInverseVector(void *, void *);
extern void iosPushVu0RegistersToWork(char *);
extern void iosPopVu0RegistersFromWork(char *);

extern void GetGeometryPointerQuatPos(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void *GetGeometryPointerObject(void *);
extern void InitGeometryPointer(void *);
extern void CopyGeometryPointer(void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);

extern void InitTwoWayLink(void *, void *);
extern int DeleteTwoWayLink(void *);
extern int AddTwoWayLinkNext(void *, void *);
extern void DeleteAllTwoWayLink(void *, void (*)(void *));
extern void *GetTwoWayLinkNext(void *);
extern unsigned char *GetTwoWayLinkData(void *);
extern void *GetSubLinkClass(void *);

extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysRequestDeleteObj(void *);
extern void _isysDeleteGroup(void *, void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysSleepSubThread(void);
extern int createScriptObj(void *, void *, void *, int, int, int, int, int);

extern void *GetLayoutObjGroup(void);
extern void *GetLayoutDispObjGroup(void);
extern void *GetCharacterClass(void *);
extern float *GetWindVector(float *, void *);
extern void InitSortObj(GeoDisp *, void *);
extern int InitCollisionWork(void *, void *, void *, int);
extern int GetCollisionWorkSize(void *);
extern void EntryObjectManagerCollisionGroup(void *, void *);
extern void ReleaseCollisionWork(void *);
extern int FlushCollisionWorkByWorkStruct(int, int, int, int);
extern void FlushCollisionWorkImmediate(int);
extern void ChangeCollisionResourceAttribute(void *, int, int, int, int, int, int);
#ifdef TARGET_PC
#define ChangeCollisionResourceAttribute(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, long long, long long, long long, long long, long long, long long))ChangeCollisionResourceAttribute)(a0, a1, a2, a3, a4, a5, a6)
#endif
extern void CreateClothChildLayoutObj(void *, LayoutClothDef *, int);
extern int GetClothWorkSize(int);
extern int InitClothWork(void *, void *, LayoutClothDef *);
extern void FlushClothWork(void *);
extern void SetClothAccessSwitch(int, int);
extern int CheckClothChainExist(int);
extern void SetScriptAnimationObjAccessSwitch(unsigned char *, int);
extern void CopyMultiMatrix(LayoutMatrix *, LayoutMatrix *, short);
extern void modelSetMatrixTransTag(int, char *, int, int);
extern void modelInitDispModelClass(void *, LayoutModel *, LayoutModelRes *, int, int);
extern void modelDeleteDispModelClass(LayoutModel *);
extern void *modelGetName(void *);
extern float GetShadowLength(int);
extern int ModelDispGetWorkSize(int);

static void func_000746A0(unsigned char *object, LayoutDef *definition);
static void func_000748C0(unsigned char *object);
static void func_00074A78(unsigned char *object, LayoutDef *definition, int followParent);
static int func_000781E0(LayoutDef *definition);
static void func_000783D8(void *link);
static void T_000783E0(void *object);
static void T_000784F0(void *object);
static void T_00078508(unsigned char *object);
static int T_00078520(unsigned char *object);

/* GetLayoutClass's body; the other functions have it inlined. */
#define LAYOUT_CLASS_SWITCH(o)                                                                                        \
    switch ((o)[8]) {                                                                                                 \
    case 0xA:                                                                                                         \
        return (LayoutObjClass *)((o) + 0x20);                                                                        \
    case 0xB:                                                                                                         \
        return (LayoutObjClass *)(GetScriptLayoutClass(o) + 0x70);                                                    \
    case 0x11:                                                                                                        \
        return (LayoutObjClass *)get_camera_obj_layout_class(dynamic_cast_to_camera_obj(o));                          \
    case 0x13:                                                                                                        \
        return (LayoutObjClass *)GetLightClass(o);                                                                    \
    case 9:                                                                                                           \
    case 0xD:                                                                                                         \
    case 0x16:                                                                                                        \
        return (LayoutObjClass *)((o) + 0x90);                                                                        \
    default:                                                                                                          \
        return 0;                                                                                                     \
    }

static inline LayoutObjClass *layoutClass(unsigned char *o)
{
    LAYOUT_CLASS_SWITCH(o)
}

/* The rotation matrix of quaternion q, translated to p. A macro, for the register pins at one use. */
#ifdef TARGET_PC
#define QUAT_POS_MATRIX(m, q, p) \
    do { \
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3)); \
        vu0_load(11, (char *)(q)); \
        vu0_mr32(&VF(14), VU0_W, VF(0)); \
        vu0_mr32(&VF(15), VU0_W, VF(0)); \
        vu0_mr32(&VF(16), VU0_W, VF(0)); \
        vu0_opmula(VF(11), VF(12)); \
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0)); \
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12)); \
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10)); \
        vu0_opmula(VF(11), VF(10)); \
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
        vu0_opmula(VF(13), VF(12)); \
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12)); \
        vu0_opmula(VF(15), VF(12)); \
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0)); \
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17)); \
        vu0_move(&VF(17), 6, VF(14)); \
        vu0_move(&VF(14), VU0_Y, VF(16)); \
        vu0_move(&VF(16), VU0_Y, VF(15)); \
        vu0_move(&VF(15), VU0_Y, VF(17)); \
        vu0_move(&VF(14), VU0_Z, VF(15)); \
        vu0_move(&VF(15), VU0_Z, VF(16)); \
        vu0_move(&VF(16), VU0_Z, VF(17)); \
        vu0_store((char *)(m), 14); \
        vu0_store((char *)(m) + 0x10, 15); \
        vu0_store((char *)(m) + 0x20, 16); \
        vu0_load(4, (char *)(p)); \
        vu0_move(&VF(4), VU0_W, VF(0)); \
        vu0_store((char *)(m) + 0x30, 4); \
    } while (0)
#else
#define QUAT_POS_MATRIX(m, q, p) \
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n" \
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
                         "vmove.z vf16, vf17\n" \
                         "sqc2 vf14, 0x0(%0)\n" \
                         "sqc2 vf15, 0x10(%0)\n" \
                         "sqc2 vf16, 0x20(%0)\n" \
                         "lqc2 vf4, 0x0(%2)\n" \
                         "vmove.w vf4, vf0\n" \
                         "sqc2 vf4, 0x30(%0)\n" \
                         : : "r"(m), "r"(q), "r"(p) : "memory")
#endif

/* d.xyz = a.xyz * b.xyz. A macro, for the register pins at one use. */
#ifdef TARGET_PC
#define SCALE_BY_INVERSE(a, b, d)                                                                                     \
    do { \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store((char *)(d), 5); \
    } while (0)
#else
#define SCALE_BY_INVERSE(a, b, d)                                                                                     \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                                                                        \
                         "lqc2 vf6, 0x0(%1)\n"                                                                        \
                         "vmul.xyz vf5, vf5, vf6\n"                                                                   \
                         "sqc2 vf5, 0x0(%2)\n"                                                                        \
                         : : "r"(a), "r"(b), "r"(d) : "memory")
#endif

/* The body of UpdateLayoutClassGeometry, which UpdateLayoutClassSimpleGeometry repeats: rebuilds the node matrices
 * from the local ones, as the matrix flags ask. A macro, since only one of the two copies
 * matches as an inline function; SCALE_STMT sets sv = inv * inverseScale, pinned in that one. */
#define UPDATE_GEOMETRY(l, SCALE_STMT)                                                                              \
{                                                                                                                   \
    LayoutMatrix sm;                                                                                                \
    LayoutMatrix tmp;                                                                                               \
    float sv[4] __attribute__((aligned(16)));                                                                       \
    float inv[4] __attribute__((aligned(16)));                                                                      \
    LayoutMatrix a;                                                                                                 \
    LayoutMatrix b;                                                                                                 \
    int n;                                                                                                          \
    int m;                                                                                                          \
    LayoutMatrix *src;                                                                                              \
    LayoutMatrix *fp;                                                                                               \
                                                                                                                    \
    n = l->nodeCount;                                                                                               \
    if (!(l->matrixFlags & 2))                                                                                      \
        goto geometry_end;                                                                                          \
    src = l->matrices;                                                                                              \
    if (l->matrixFlags & 0x10) {                                                                                    \
        LayoutMatrix *p = src;                                                                                      \
        LayoutMatrix *dst = l->inverses;                                                                            \
        int i = n - 1;                                                                                              \
        if (n != 0) {                                                                                               \
            do {                                                                                                    \
                vu0_invert(dst, p);                                                                                 \
                i--;                                                                                                \
                dst++;                                                                                              \
                p++;                                                                                                \
            } while (i != -1);                                                                                      \
        }                                                                                                           \
    }                                                                                                               \
    if (!(l->matrixFlags & 4))                                                                                      \
        goto geometry_end;                                                                                          \
    m = n - 1;                                                                                                      \
    fp = l->nodes;                                                                                                  \
    {                                                                                                               \
        LayoutVec *sc = &l->scale;                                                                                  \
        LayoutMatrix *p = fp;                                                                                       \
        LayoutMatrix *q = src;                                                                                      \
        int i;                                                                                                      \
        for (i = m; i != -1; i--) {                                                                                 \
            iosScaleMatrixV(p, q, sc);                                                                              \
            p++;                                                                                                    \
            q++;                                                                                                    \
        }                                                                                                           \
    }                                                                                                               \
    if (l->matrixFlags & 0x40) {                                                                                    \
        LayoutMatrix *r = l->x16C;                                                                                  \
        LayoutMatrix *q = l->prevNodes;                                                                             \
        LayoutMatrix *p = fp;                                                                                       \
        int i;                                                                                                      \
        iosGetScaleMatrixV(&sm, &l->prevInverseScale);                                                              \
        for (i = m; i != -1; i--) {                                                                                 \
            vu0_mulMatrix(&tmp, &sm, q);                                                                                   \
            vu0_mulMatrix(r, p, &tmp);                                                                                     \
            r++;                                                                                                    \
            p++;                                                                                                    \
            q++;                                                                                                    \
        }                                                                                                           \
    }                                                                                                               \
    if (l->matrixFlags & 0x80) {                                                                                    \
        LayoutMatrix *r = l->x170;                                                                                  \
        LayoutMatrix *q = l->prevNodes;                                                                             \
        LayoutMatrix *p = l->inverses;                                                                              \
        int i = n;                                                                                                  \
        iosGetScaleInverseVector(inv, &l->prevInverseScale);                                                        \
        SCALE_STMT;                                                                                                   \
        iosGetScaleMatrixV(&tmp, sv);                                                                               \
        for (i--; i != -1; i--) {                                                                                   \
            vu0_mulMatrix(&a, &tmp, p);                                                                                    \
            vu0_invert(&b, q);                                                                                      \
            vu0_mulMatrix(r, &b, &a);                                                                                      \
            r++;                                                                                                    \
            p++;                                                                                                    \
            q++;                                                                                                    \
        }                                                                                                           \
    }                                                                                                               \
geometry_end:                                                                                                       \
    ;                                                                                                               \
}

/* Inlined, unlike in UpdateLayoutClassGeometry. */
static inline void updateGeometryPinned(LayoutObjClass *l)
{
    UPDATE_GEOMETRY(l, {
        register float *svp REGPIN("$5") = sv;
        register float *ip REGPIN("$3") = inv;
        register LayoutVec *ap REGPIN("$2") = &l->inverseScale;

        SCALE_BY_INVERSE(ip, ap, svp);
    });
}

void UpdateLayoutClassSimpleGeometry(LayoutObjClass *l, float dt)
{
    if (l->matrixFlags & 1)
        *l->nodeQuats = *l->quat;
    if (l->matrixFlags & 2) {
        register LayoutMatrix *m REGPIN("$2") = l->matrices;
        register s128 *q REGPIN("$3") = l->quat;
        register LayoutVec *p REGPIN("$4") = l->worldPos;

        QUAT_POS_MATRIX(m, q, p);
    }
    updateGeometryPinned(l);
    if (dt != 0.0f) {
        float *v = l->vel;
        vu0_sub4(v, l->worldPos, l->pastPos);
        vu0_scale3(v, v, dt);
    } else {
        *(s128 *)l->vel = ZeroVector;
    }
}

static inline void quatRotate(float *out, float *quat, float *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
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
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quat), "r"(v));
#endif
}

/* vu0.h's vu0_add3(d, d, v) and vu0_quatMul as macros, so register pins reach the asm. */
#ifdef TARGET_PC
#define VU_ADD_XYZ(dst, v)                                                                                            \
    do { \
        vu0_load(5, (char *)(dst)); \
        vu0_load(6, (char *)(v)); \
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store((char *)(dst), 5); \
    } while (0)
#else
#define VU_ADD_XYZ(dst, v)                                                                                            \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                                                                        \
                         "lqc2 vf6, 0x0(%1)\n"                                                                        \
                         "vadd.xyz vf5, vf5, vf6\n"                                                                   \
                         "sqc2 vf5, 0x0(%0)\n"                                                                        \
                         : : "r"(dst), "r"(v) : "memory")
#endif

#ifdef TARGET_PC
#define VU_QUAT_MUL(dst, a, b)                                                                                        \
    do { \
        vu0_load(11, (char *)(a)); \
        vu0_load(12, (char *)(b)); \
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12)); \
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1)); \
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2)); \
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0)); \
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3)); \
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3)); \
        vu0_opmula(VF(12), VF(11)); \
        vu0_opmsub(&VF(16), VF(11), VF(12)); \
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15)); \
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16)); \
        vu0_store((char *)(dst), 13); \
    } while (0)
#else
#define VU_QUAT_MUL(dst, a, b)                                                                                        \
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"                                                                       \
                         "lqc2 vf12, 0x0(%2)\n"                                                                       \
                         "vmul.xyzw vf13, vf11, vf12\n"                                                               \
                         "vaddy.x vf13, vf13, vf13y\n"                                                                \
                         "vaddz.x vf13, vf13, vf13z\n"                                                                \
                         "vsubx.w vf13, vf13, vf13x\n"                                                                \
                         "vmulw.xyz vf14, vf12, vf11w\n"                                                              \
                         "vmulw.xyz vf15, vf11, vf12w\n"                                                              \
                         "vopmula.xyz ACC, vf12, vf11\n"                                                              \
                         "vopmsub.xyz vf16, vf11, vf12\n"                                                             \
                         "vadd.xyz vf13, vf14, vf15\n"                                                                \
                         "vadd.xyz vf13, vf13, vf16\n"                                                                \
                         "sqc2 vf13, 0x0(%0)\n"                                                                       \
                         : : "r"(dst), "r"(a), "r"(b) : "memory")
#endif

/* If the parent moved this frame along with its own parent, the object did too. */
static inline int followParentMovement(LayoutObjClass *l)
{
    int ok;
    void *obj;
    LayoutObjClass *lay;

    obj = GetGeometryPointerObject(l->geometryPointer);
    if (obj != 0) {
        lay = GetLayoutClass(obj);
        if (lay != 0) {
            LayoutDynamics *st = lay->dynamics;
            if (st != 0) {
                if (st->x8C != 0) {
                    *l->pastPos = l->worldPos->q;
                    ok = 1;
                } else
                    ok = 0;
            } else
                ok = 0;
        } else
            ok = 0;
    } else
        ok = 0;
    if (ok != 0) {
        if (l->dynamics != 0)
            l->dynamics->x8C = 1;
        return 1;
    }
    return 0;
}

/* Places a parented object at its parent's position and rotation, plus the optional offsets. */
static inline int updateParentGeometry(LayoutObjClass *l, float *offset, float *local)
{
    QuatPos qp;
    s128 tmp;

    if (l->dynamics != 0)
        l->dynamics->x8C = 0;
    if (l->hasParent != 0) {
        GetGeometryPointerQuatPos(&qp, l->geometryPointer);
        l->worldPos->q = qp.pos;
        if (offset != 0)
            VU_ADD_XYZ(l->worldPos, offset);
        vu0_quatMul(l->quat, &qp.quat, &l->rootQuat);
        if (local != 0) {
            quatRotate((float *)&tmp, (float *)l->quat, local);
            {
                register LayoutVec *d REGPIN("$2") = l->worldPos;
                register s128 *t REGPIN("$3") = &tmp;
                VU_ADD_XYZ(d, t);
            }
        }
        return followParentMovement(l);
    }
    return 0;
}

/* Drops the parent link, keeping the current rotation as the root rotation. */
static inline void forceUnparent(unsigned char *object)
{
    LayoutObjClass *l = GetLayoutClass(object);

    if (l->hasParent != 0) {
        l->rootQuat = *l->quat;
        SetGeometryPointerGlobalState(l->geometryPointer, &IdentityQuaternion, &ZeroPoint);
        DeleteTwoWayLink(&l->parentLink);
        l->hasParent = 0;
    }
}

int UnparentLayoutObj(unsigned char *object, float *offset, float *local)
{
    LayoutObjClass *l = GetLayoutClass(object);

    if (l->hasParent == 0)
        return 0;
    updateParentGeometry(l, offset, local);
    SetGeometryPointerGlobalState(l->geometryPointer, &IdentityQuaternion, &ZeroPoint);
    l->hasParent = 0;
    DeleteTwoWayLink(&l->parentLink);
    return 1;
}

/* The work size the definition's model matrices and buffers need. Each flag test adds n * 64 itself (a shared unit
 * variable turns the tests into early conditional moves without the Original's xori); the 0x123 constant is an opaque
 * local set before the flag chain. */
static int func_00074270(LayoutDef *w)
{
    int n = w->nodeCount;
    int hasExtra = 0;
    int flags;
    int size;
    int base;
    int total;
    int extra;
    int x;

    if (w->x78 != 0 || w->cloth != 0 || w->shadow != 0 || w->model != 0)
        hasExtra = 1;
    extra = 0x123;
    ASM_BARRIER("" : "+r"(extra));
    flags = w->modelFlags;
    size = 0;
    if (flags & 2)
        size += n * 64;
    if (flags & 4)
        size += n * 64;
    if (flags & 0x10)
        size += n * 64;
    if (flags & 0x20)
        size += n * 64;
    if (flags & 8)
        size += n * 64;
    if (flags & 0x40)
        size += n * 64;
    total = 0;
    if (hasExtra)
        total = extra;
    if (flags & 0x80)
        size += n * 64;
    if (flags & 1)
        size += n * 16;
    base = total + size;
    total = base + 0x33;
    if (w->x38 != 0 || w->cloth != 0)
        total = base + 0xF6;
    if (func_000781E0(w) == 1)
        total += 0x43;
    if (w->model != 0) {
        x = (n * 4 + (n >> 6)) * 32;
        x += 0x73;
        x += ModelDispGetWorkSize(w->model->data);
        total += x;
    }
    return total;
}

/* Allocates the node matrix arrays the flags ask for and initializes the rotations and local matrices. */
static int func_000743D0(void *heap, LayoutObjClass *obj, LayoutMatrix *mat, LayoutMatrix *unused, int count,
                         unsigned flags, int hasCharacter)
{
    float tmp[16];
    char *p;
    int size;
    int i;
    int f1 = flags & 1;
    int f2 = flags & 2;
    int f4 = flags & 4;
    int f10 = flags & 0x10;
    int f20 = flags & 0x20;
    int f8 = flags & 8;
    int f40 = flags & 0x40;
    int f80 = flags & 0x80;

    size = 0;
    if (f2)
        size += count * 64;
    if (f4)
        size += count * 64;
    if (f10)
        size += count * 64;
    if (f20)
        size += count * 64;
    if (f8)
        size += count * 64;
    if (f40)
        size += count * 64;
    if (f80)
        size += count * 64;
    if (f1)
        size += count * 16;
    p = iosMallocAlign(heap, size, 16);
    obj->matrixFlags = flags;
    if (p == 0)
        return 0;
    if (f2) {
        obj->matrices = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->matrices = 0;
    }
    if (f4) {
        obj->nodes = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->nodes = 0;
    }
    if (f10) {
        obj->inverses = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->inverses = 0;
    }
    if (f20) {
        obj->prevNodes = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->prevNodes = 0;
    }
    if (f8) {
        obj->nodes2 = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->nodes2 = 0;
    }
    if (f40) {
        obj->x16C = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->x16C = 0;
    }
    if (f80) {
        obj->x170 = (LayoutMatrix *)p;
        p += count * 64;
    } else {
        obj->x170 = 0;
    }
    if (f1) {
        obj->nodeQuats = (s128 *)p;
    } else {
        p = 0;
        obj->nodeQuats = (s128 *)p;
    }
    vu0_invert(tmp, mat);
    if (f1) {
        for (i = 0; i < count; i++)
            obj->nodeQuats[i] = IdentityQuaternion;
    }
    if (f2) {
        for (i = 0; i < count; i++)
            iosCopyMatrix(&obj->matrices[i], mat);
    }
    return 1;
}

/* The two pointers at 0x100 of model buffer i (LayoutModel.buffer): its DMA tag and the node matrices behind it. */
typedef struct {
    char *tag;
    char *nodes;
} BufferLink;
#define BUFFER_LINK(model, i) ((BufferLink *)((char *)((i) * 0x110 + (int)(model)) + 0x110))

/* Allocates the model block and a double-buffered matrix area (2 x size), links both buffers to it, calls
 * modelSetMatrixTransTag for each, then modelInitDispModelClass and wires the shadow or clears it. Both loops share
 * one counter, which also takes the D_00136BE0 post-increment before the 0x262 store. */
static void func_000746A0(unsigned char *o, LayoutDef *p)
{
    LayoutObjClass *lc = layoutClass(o);
    void *mem = *(void **)o;
    char *buf;
    char *m;
    int s3;
    int size;
    int has;
    int i;
    LayoutModelRes *sh;

    if (p->model == 0) {
        lc->model = 0;
        return;
    }
    buf = iosMallocAlign(mem, 0x290, 0x10);
    lc->model = (LayoutModel *)buf;
    has = GetCharacterClass(o) != 0;
    s3 = p->nodeCount;
    size = ((s3 << 2) + (s3 >> 6)) * 16 + 0x20;
    m = iosMallocAlign(mem, size * 2, 0x10);
    i = D_00136BE0++;
    ((unsigned short *)&lc->model->flags)[1] = i;
    for (i = 0; i <= 1; i++) {
        BUFFER_LINK(lc->model, i)->tag = m;
        m += size;
    }
    for (i = 0; i <= 1; i++) {
        BufferLink *e = BUFFER_LINK(lc->model, i);

        e->nodes = e->tag + 0x10;
        modelSetMatrixTransTag(((unsigned short *)&lc->model->flags)[1], BUFFER_LINK(lc->model, i)->tag, s3, has);
    }
    modelInitDispModelClass(mem, lc->model, p->model, p->model->data, p->nodeCount);
    sh = p->shadow;
    if (sh != 0) {
        lc->model->shadow = (char *)sh;
        lc->model->x288 = GetShadowLength(((LayoutModelRes *)lc->model->shadow)->data);
    } else {
        lc->model->shadow = 0;
        lc->model->x288 = 0;
    }
    lc->model->x28C = 1.0f;
}

/* Publishes a finished collision work to the class and the object manager. */
static inline void setCollisionWork(unsigned char *object, int work)
{
    LayoutObjClass *layout = layoutClass(object);

    layout->collisionWork = work;
    layout->collisionEnable = 1;
    layout->collisionWorkSize = GetCollisionWorkSize(layout->collision->data);
    EntryObjectManagerCollisionGroup(object, layout->collisionGroup);
}

/* Task: retries the collision work until it is created or the class stops waiting. A goto loop, so the success path
 * returns through the sibling call. Keeping the entry test in w gives the plain bgez with the hoisted rootPtn lui in
 * its slot, and the do/while(0) around the first call gives the loop alignment before it. */
static void func_000748C0(unsigned char *o)
{
    LayoutObjClass *l;
    int w;

    l = layoutClass(o);
    w = l->collisionWork < 0;
    if (w) {
    loop:
        do {
            w = InitCollisionWork(rootPtn, l->collision->data, l, 1);
        } while (0);
        if (w != 0) {
            setCollisionWork(o, w);
            return;
        }
        isysSleepSubThread();
        if (l->collisionWork < 0)
            goto loop;
    }
}

static inline void initSort(unsigned char *object, LayoutDef *definition)
{
    LayoutObjClass *layout = layoutClass(object);
    void *heap = *(void **)object;

    int sorts = 0;

    if (definition->x78 != 0 || definition->cloth != 0 || definition->shadow != 0 || definition->model != 0)
        sorts = 1;
    if (sorts) {
        GeoDisp *sort = (GeoDisp *)iosMallocAlign(heap, 0xF0, 0x10);

        layout->geo = sort;
        InitSortObj(sort, object);
        sort->draw = definition->draw;
        sort->predraw = definition->predraw;
        sort->update = definition->update;
        sort->check = 0;
        sort->light = definition->light;
    } else {
        layout->geo = (GeoDisp *)0xDEADFACE;
    }
}

static inline void waitCollisionWork(unsigned char *object)
{
    LayoutObjClass *layout = layoutClass(object);

    layout->collisionWork =
        createScriptObj(func_000748C0, object, rootPtn, 0x1000, 0, 1, 0, 0) | 0x80000000;
}

static inline int hasSwitch(LayoutDef *definition)
{
    if (definition->x40 == 0 && definition->x44 == 0 && definition->x48 == 0)
        return 0;
    return 1;
}

static inline void resetDynamics(LayoutObjClass *layout)
{
    if (layout->dynamics != 0) {
        layout->dynamics->x8D = 0;
        layout->dynamics->x8E = 0;
        layout->dynamics->x88 = 0;
        layout->dynamics->x0 = ZeroVector;
        layout->dynamics->x10 = ZeroVector;
        layout->dynamics->x20 = ZeroPoint;
        layout->dynamics->x30 = ZeroVector;
        layout->dynamics->relativeWind.q = ZeroVector;
        layout->dynamics->wind.q = ZeroVector;
        layout->dynamics->x80 = 0;
        layout->dynamics->x84 = 0;
        layout->dynamics->x50 = 0;
        layout->dynamics->x40 = XUnitVector;
        layout->dynamics->x8C = 0;
    }
}

/* Takes over the parent's cloth movement. */
static inline void inheritMovement(unsigned char *object)
{
    LayoutObjClass *layout = layoutClass(object);

    if (layout->hasCloth != 0) {
        LayoutObjClass *parent = layoutClass(layout->source);

        if (parent->dynamics != 0) {
            layout->dynamics->x80 = parent->dynamics->x80;
            layout->dynamics->x84 = parent->dynamics->x84;
            layout->dynamics->relativeWind.q = parent->dynamics->relativeWind.q;
            layout->dynamics->wind.q = parent->dynamics->wind.q;
        } else {
            layout->dynamics->x80 = 0;
            layout->dynamics->x84 = 0;
            layout->dynamics->relativeWind.q = ZeroVector;
            layout->dynamics->wind.q = ZeroVector;
        }
    }
}

/* Attaches the object to the geometry pointer's object. */
static inline int forceParent(unsigned char *object, void *geometry)
{
    LayoutObjClass *layout = GetLayoutClass(object);
    void *newParent = GetGeometryPointerObject(geometry);
    char *storedGeometry = layout->geometryPointer;
    void *oldParent = GetGeometryPointerObject(storedGeometry);

    CopyGeometryPointer(storedGeometry, geometry);
    if (layout->hasParent == 0) {
        layout->hasParent = 1;
    } else {
        if (oldParent == newParent)
            return 0;
        DeleteTwoWayLink(&layout->parentLink);
    }
    ASM_BARRIER("" : : "r"(object)); /* Raises the allocation priority of object. */
    if (newParent != 0) {
        LayoutObjClass *parentLayout = GetLayoutClass(newParent);

        AddTwoWayLinkNext(&parentLayout->childLink, &layout->parentLink);
    }
    return 0;
}

/* Saves this frame's position, inverse scale and node matrices as the past ones. */
static inline void updatePastGeometry(LayoutObjClass *l)
{
    *l->pastPos = l->worldPos->q;
    l->prevInverseScale = l->inverseScale.q;
    if (l->matrixFlags & 0x20)
        CopyMultiMatrix(l->prevNodes, l->inverses, l->nodeCount);
}

#define MAX3(x, y, z) ((x) > (y) ? ((x) > (z) ? (x) : (z)) : ((z) < (y) ? (y) : (z)))

/* Initializes a layout object's layout class from its definition: model, sorting, collision, parent link, movement
 * state and cloth. */
static void func_00074A78(unsigned char *object, LayoutDef *definition, int followParent)
{
    void *heap = *(void **)object;
    LayoutObjClass *layout = layoutClass(object);

    iosGetTCount();
    if (definition->x38 != 0 || definition->cloth != 0)
        layout->dynamics = (LayoutDynamics *)iosMallocAlign(heap, 0x90, 0x10);
    else
        layout->dynamics = 0;
    if (hasSwitch(definition) == 1)
        layout->switches = (LayoutSwitch *)iosMallocAlign(heap, 0x10, 0x10);
    else
        layout->switches = 0;
    layout->name = definition->name;
    func_000746A0(object, definition);
    initSort(object, definition);
    layout->localPos = layout->worldPos->q;
    *(s128 *)layout->vel = ZeroVector;
    layout->rootQuat = *layout->quat;
    {
        s128 *scale = definition->scale;

        if (scale == 0)
            scale = &All1Vector;
        layout->scale.q = *scale;
    }
    layout->scale.f[3] = MAX3(layout->scale.f[0], layout->scale.f[1], layout->scale.f[2]);
    iosGetScaleInverseVector(&layout->inverseScale, &layout->scale);
    layout->collisionWorkSize = 0;
    layout->debugReset = 0;
    layout->x1A0 = definition->x20;
    layout->collisionGroup = definition->collision;
    layout->collisionEnable = 0;
    layout->collisionWork = 0;
    layout->collision = 0;
    iosGetTCount();
    if (definition->collision != 0) {
        layout->collision = definition->collision->res;
        if (definition->collision->xE != 0) {
            int work = InitCollisionWork(rootPtn, layout->collision->data, layout, 1);

            if (work != 0)
                setCollisionWork(object, work);
            else
                waitCollisionWork(object);
        } else {
            int work = InitCollisionWork(rootPtn, layout->collision->data, layout, 0);

            if (work != 0)
                setCollisionWork(object, work);
        }
    }
    layout->flushed = 0;
    layout->hasParent = 0;
    InitGeometryPointer(layout->geometryPointer);
    InitTwoWayLink(&layout->parentLink, object);
    InitTwoWayLink(&layout->childLink, object);
    if (definition->parent != 0)
        forceParent(object, definition->parent);
    InitTwoWayLink(&layout->subLink, object);
    layout->x40 = layout->worldPos->q;
    layout->x80 = *layout->quat;
    layout->x1B6 = 0;
    layout->x1B7 = 0;
    if (definition->init != 0)
        definition->init(object);
    layout->x188 = definition->x5C;
    layout->x18C = definition->x70;
    layout->accessSwitch = 1;
    layout->nodeCount = definition->nodeCount;
    resetDynamics(layout);
    if (layout->switches != 0) {
        layout->switches->x0 = definition->x44;
        layout->switches->x4 = definition->x48;
        layout->switches->x8 = definition->x4C;
        layout->switches->xC = definition->x50;
    }
    layout->x1AC = 0;
    if (followParent && layout->hasParent != 0)
        updateParentGeometry(layout, (float *)&ZeroVector, (float *)&ZeroVector);
    UpdateLayoutClassSimpleGeometry(layout, 0.0f);
    updatePastGeometry(layout);
    UpdateLayoutClassSimpleGeometry(layout, 0.0f);
    layout->hasCloth = 0;
    if (definition->cloth != 0) {
        layout->hasCloth = definition->cloth->res->data;
        if (layout->source != 0)
            inheritMovement(object);
        layout->clothWork = InitClothWork(heap, object, definition->cloth);
    }
    layout->releaseArg = definition->releaseArg;
    layout->release = definition->release;
    layout->x150 = 0;
    layout->deleted = 0;
}

/* Initializes a new layout object's layout class from its definition: the base position, rotation and offset, the
 * root matrix (scaled into the second matrix) and the cloth's two matrix banks. */
static int func_000755D0(unsigned char *obj, LayoutDef *def)
{
    void *heap = *(void **)obj;
    LayoutObjClass *lc = layoutClass(obj);
    void *chr;
    LayoutMatrix m;
    LayoutMatrix sm;
    LayoutMatrix *mp;
    s128 *p;
    s128 *q;
    s128 *d;
    s128 *rot;
    LayoutVec *pos;
    LayoutMatrix *smp;
    s128 *scale;
    int j;
    int i;
    LayoutMatrix *src;

    chr = GetCharacterClass(obj);
    lc->source = 0;
    lc->worldPos = (LayoutVec *)&lc->x10;
    lc->pastPos = &lc->x20;
    q = &lc->x50;
    lc->quat = q;
    p = def->pos;
    if (!p)
        p = &ZeroPoint;
    lc->pos = *p;
    p = def->quat;
    if (!p)
        p = &IdentityQuaternion;
    *q = *p;
    d = &lc->worldPos->q;
    p = def->offset;
    if (!p)
        p = &ZeroPoint;
    *d = *p;
    vu0_add3(lc->worldPos, lc->worldPos, lc);
    mp = &m; /* through a register copy, as the Original passes the matrix */
    *lc->pastPos = lc->worldPos->q;
    rot = lc->quat;
    pos = lc->worldPos;
    vu0_quatToRotation(mp, rot);
    vu0_setTrans(mp, pos);
    smp = &sm;
    scale = def->scale;
    if (scale == 0)
        scale = &All1Vector;
    iosScaleMatrixV(smp, &m, scale);
    func_000743D0(heap, lc, &m, smp, def->nodeCount, def->modelFlags, chr != 0);
    func_00074A78(obj, def, 1);
    if (lc->model != 0) {
        for (j = 0; j < 2; j++) {
            src = lc->nodes;
            /* (void *)(offset + base) gives the Original's addu operand order. */
            for (i = 0; i < lc->nodeCount; i++, src++)
                iosCopyMatrix((void *)((i * 4 + ((i + 1) >> 6)) * 16 + (int)BUFFER_LINK(lc->model, j)->nodes), src);
        }
    }
    return 1;
}

/* Sets up an alias layout object that shares its parent layout's transform and node pointers, creates its cloth child,
 * adds it to the display and layout groups and numbers its display object. `live` only marks $v0 as used after the
 * last test, which gives the Original's branch-likely form. */
int InitAliasLayoutObj(unsigned char *obj, LayoutDef *def, unsigned char *parent)
{
    LayoutObjClass *src;
    int new_var;
    register int live REGPIN("$2");
    LayoutObjClass *dst;

    src = layoutClass(parent);
    if (src == 0)
        return 0;
    dst = layoutClass(obj);
    dst->worldPos = (LayoutVec *)&src->x10;
    dst->pastPos = &src->x20;
    dst->quat = &src->x50;
    dst->source = parent;
    dst->matrixFlags = 0;
    dst->pastPos = src->pastPos;
    dst->worldPos = src->worldPos;
    dst->quat = src->quat;
    dst->nodeQuats = src->nodeQuats;
    dst->matrices = src->matrices;
    dst->nodes = src->nodes;
    dst->inverses = src->inverses;
    dst->prevNodes = src->prevNodes;
    dst->nodes2 = src->nodes2;
    dst->x16C = src->x16C;
    dst->x170 = src->x170;
    {
        s128 *p = def->pos;
        if (!p)
            p = &ZeroPoint;
        dst->pos = *p;
    }
    func_00074A78(obj, def, 0);
    CreateClothChildLayoutObj(obj, def->cloth, 0);
    if (layoutClass(obj)->model != 0)
        isysAddGroupWithLinkParam(obj, GetLayoutDispObjGroup(), 0, 0);
    isysAddGroupWithLinkParam(obj, GetLayoutObjGroup(), 0, 0);
    new_var = (int)dst->model;
    ASM_BARRIER("" : "+r"(new_var), "=r"(live));
    if (new_var != 0) {
        unsigned short n;

        ASM_BARRIER("" : : "r"(live));
        n = D_00136BE0++;
        ((unsigned short *)&dst->model->flags)[1] = n;
    }
    return 1;
}

/* Releases the parent link and collision work once. */
int FlushLayoutObj(unsigned char *o)
{
    LayoutObjClass *l = layoutClass(o);

    if (l->flushed == 0) {
        forceUnparent(o);
        if (l->collisionWork != 0)
            ReleaseCollisionWork(&l->collisionWork);
        l->flushed = 1;
    }
    return 0;
}

/* Calls the release callback, if there is one. */
static inline int callRelease(LayoutObjClass *l)
{
    void (*f)(void *) = l->release;
    int r;

    if (f != 0) {
        f(l->releaseArg);
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* Releases a layout object's attachments (release callback, display model, cloth, collision, two-way links)
 * immediately. */
void FlushLayoutObjImmediate(unsigned char *o)
{
    LayoutObjClass *l = layoutClass(o);
    int w;

    if (callRelease(l))
        l->release = 0;
    ASM_BARRIER_VOLATILE("" : "+r"(o));
    if (l->model != 0) {
        modelDeleteDispModelClass(l->model);
        _isysDeleteGroup(o, GetLayoutDispObjGroup(), 0);
    }
    if (l->hasCloth != 0)
        FlushClothWork(o);
    if (l->collision != 0 && (w = l->collisionWork) != 0) {
        if (w < 0) {
            isysRequestDeleteObj((void *)(w & 0x7FFFFFFF));
            l->collisionWork = 0;
        } else {
            FlushCollisionWorkImmediate(w);
        }
    }
    DeleteAllTwoWayLink(&layoutClass(o)->childLink, T_000783E0);
    DeleteAllTwoWayLink(&l->subLink, func_000783D8);
    {
        register char *p REGPIN("$2");
        l->deleted = 1;
        p = (char *)l->releaseArg;
        if (p)
            *(int *)(p + 8) = 0;
    }
}

void *GetLayoutObjChildWithName(unsigned char *o, char *name)
{
    void *n;
    for (n = GetTwoWayLinkNext(&layoutClass(o)->childLink); n != 0; n = GetTwoWayLinkNext(n)) {
        if (strcmp(layoutClass(GetTwoWayLinkData(n))->name, name) == 0)
            return GetTwoWayLinkData(n);
    }
    return 0;
}

void SaveLayoutObjGroupAllGeo(void)
{
    unsigned char *o = 0;
    void **g;
    LayoutObjClass *l;

    for (g = isysGroupForFirst(GetLayoutObjGroup(), 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (unsigned char *)*g;
        l = layoutClass(o);
        if (l != 0)
            callRelease(l);
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

/* Sets the access switch of the object alone; returns its class if the switch changed. */
static inline LayoutObjClass *setClassSwitch(unsigned char *o, int sw)
{
    LayoutObjClass *c = layoutClass(o);

    if (c && c->accessSwitch != sw) {
        c->accessSwitch = sw;
        if (c->hasCloth)
            SetClothAccessSwitch(c->clothWork, sw);
        return c;
    }
    return 0;
}

int SetLayoutObjAccessSwitch(unsigned char *o, int sw)
{
    LayoutObjClass *c = setClassSwitch(o, sw);
    void *link;

    do {
        if (c == 0)
            return 0;
        for (link = GetTwoWayLinkNext(&c->childLink); link != 0; link = GetTwoWayLinkNext(link)) {
            unsigned char *d = GetTwoWayLinkData(link);

            if (d[8] == 0xD)
                SetScriptAnimationObjAccessSwitch(d, sw);
            else
                SetLayoutObjAccessSwitch(d, sw);
        }
    } while (0);
    return 1;
}

/* Takes the light of the last ancestor that has a model. */
static void func_00076248(unsigned char *o)
{
    unsigned char *r;
    LayoutObjClass *l;
    LayoutObjClass *c;
    unsigned char *p;

    r = 0;
    l = layoutClass(o);
    c = l;

    while (c->hasParent != 0) {
        p = GetGeometryPointerObject(l->geometryPointer);
        c = layoutClass(p);
        if (c->model != 0)
            r = p;
    }
    l->lightParent = r;
}

static inline int clothWorkSize(LayoutDef *definition)
{
    int clothSize = 0;
    if (definition->cloth)
        clothSize = GetClothWorkSize(definition->cloth->res->data);
    return clothSize;
}

static inline int layoutWorkSize(LayoutDef *definition)
{
    int clothSize = clothWorkSize(definition);

    return clothSize + func_00074270(definition);
}

unsigned char *CreateLayoutObj(void *heap, int extra, LayoutDef *definition)
{
    unsigned char *object = _isysCreateObj(heap, 10, 0x1E0,
        extra + layoutWorkSize(definition), (int)T_00078520, 16);
    if (object) {
        func_000755D0(object, definition);
        CreateClothChildLayoutObj(object, definition->cloth, 0);
        if (layoutClass(object)->model)
            isysAddGroupWithLinkParam(object, GetLayoutDispObjGroup(), 0, 0);
        isysAddGroupWithLinkParam(object, GetLayoutObjGroup(), 0, 0);
        isysSetObjImmediateDeleteFunc(object, (int)T_00078508);
    }
    return object;
}

unsigned char *CreateLayoutObjVU0Secure(void *heap, int extra, LayoutDef *definition)
{
    char vu0Registers[0x400] __attribute__((aligned(16)));
    unsigned char *object = _isysCreateObj(heap, 10, 0x1E0,
        extra + layoutWorkSize(definition), (int)T_00078520, 16);
    if (object) {
        iosPushVu0RegistersToWork(vu0Registers);
        func_000755D0(object, definition);
        iosPopVu0RegistersFromWork(vu0Registers);
        CreateClothChildLayoutObj(object, definition->cloth, 1);
        if (layoutClass(object)->model)
            isysAddGroupWithLinkParam(object, GetLayoutDispObjGroup(), 0, 0);
        isysAddGroupWithLinkParam(object, GetLayoutObjGroup(), 0, 0);
        isysSetObjImmediateDeleteFunc(object, (int)T_00078508);
    }
    return object;
}

int GetLayoutObjNum(void *l)
{
    void *last = 0;
    int n = 0;
    void **e;
    for (e = isysGroupForFirst(GetLayoutObjGroup(), 0); e != 0; e = isysGroupForNext(e, 0)) {
        last = *e;
        n++;
    }
    if (last != 0)
        isysGroupForExit(last, 0);
    return n;
}

int GetLayoutDispObjNum(void *l)
{
    void *last = 0;
    int n = 0;
    void **e;
    for (e = isysGroupForFirst(GetLayoutDispObjGroup(), 0); e != 0; e = isysGroupForNext(e, 0)) {
        last = *e;
        n++;
    }
    if (last != 0)
        isysGroupForExit(last, 0);
    return n;
}

LayoutObjClass *GetLayoutClass(unsigned char *o)
{
    LAYOUT_CLASS_SWITCH(o)
}

void SetLayoutUserClipFunc(unsigned char *o, int (*check)(void *))
{
    GeoDisp *p = layoutClass(o)->geo;

    if (p != 0)
        p->check = check;
}

int InitLayoutObj(unsigned char *o, LayoutDef *def)
{
    int r = func_000755D0(o, def);

    CreateClothChildLayoutObj(o, def->cloth, 0);
    if (layoutClass(o)->model != 0)
        isysAddGroupWithLinkParam(o, GetLayoutDispObjGroup(), 0, 0);
    isysAddGroupWithLinkParam(o, GetLayoutObjGroup(), 0, 0);
    return r;
}

unsigned char *CreateAliasLayoutObj(void *heap, int extra, LayoutDef *definition, unsigned char *parent)
{
    int clothSize = clothWorkSize(definition);
    unsigned char *object;

    object = _isysCreateObj(heap, 10, 0x1E0, extra + clothSize, (int)T_00078520, 16);
    if (object) {
        InitAliasLayoutObj(object, definition, parent);
        isysSetObjImmediateDeleteFunc(object, (int)T_00078508);
    }
    return object;
}

int GetLayoutObjWorkSize(LayoutDef *definition)
{
    return layoutWorkSize(definition);
}

int FlushCollisionWork(unsigned char *o)
{
    LayoutObjClass *l = layoutClass(o);
    LayoutCollisionRes *coll = l->collision;
    LayoutCollisionData *work;

    if (coll == 0)
        return 0;
    if (__builtin_expect(l->collisionWork < 0, 1))
        return 0;
    work = coll->data;
    return FlushCollisionWorkByWorkStruct(l->collisionWork, work->x4, work->x10, work->xC);
}

void SetLayoutObjSubDispFunc(unsigned char *o, void (*predraw)(void *, void *, int), int arg)
{
    LayoutObjClass *l = layoutClass(o);
    GeoDisp *p;

    if (l != 0) {
        p = l->geo;
        p->predraw = predraw;
        p->arg = arg;
    }
}

static inline void setParentRotation(unsigned char *object, char *geometry)
{
    LayoutVec rotation;
    LayoutObjClass *layout = GetLayoutClass(object);

    GetGeometryPointerQuaternion(&rotation, geometry);
    DivQuaternion(&layout->rootQuat, layout->quat, &rotation);
}

static inline void setParentLink(unsigned char *object, char *geometry)
{
    LayoutObjClass *layout = GetLayoutClass(object);
    void *parent = GetGeometryPointerObject(geometry);
    void *oldParent = GetGeometryPointerObject(layout->geometryPointer);

    CopyGeometryPointer(layout->geometryPointer, geometry);
    if (layout->hasParent == 0) {
        layout->hasParent = 1;
    } else {
        if (oldParent == parent)
            return;
        DeleteTwoWayLink(&layout->parentLink);
    }
    if (parent != 0)
        AddTwoWayLinkNext(&(GetLayoutClass(parent))->childLink, &layout->parentLink);
}

/* Attaches the object to the geometry pointer's object, keeping its rotation relative to it. */
int ParentLayoutObj(unsigned char *object, char *geometry)
{
    setParentRotation(object, geometry);
    setParentLink(object, geometry);
    return 0;
}

void ForceUnparentLayoutObj(unsigned char *object)
{
    forceUnparent(object);
}

void ForceDeleteLayoutObjChildLink(unsigned char *o)
{
    DeleteAllTwoWayLink(&layoutClass(o)->childLink, T_000784F0);
}

int ForceParentLayoutObj(unsigned char *object, char *geometry)
{
    LayoutObjClass *layout = GetLayoutClass(object);
    char *storedGeometry = layout->geometryPointer;
    void *newParent = GetGeometryPointerObject(geometry);
    void *oldParent = GetGeometryPointerObject(storedGeometry);

    CopyGeometryPointer(storedGeometry, geometry);
    if (layout->hasParent == 0) {
        layout->hasParent = 1;
    } else {
        if (oldParent == newParent)
            return 0;
        DeleteTwoWayLink(&layout->parentLink);
    }
    if (newParent != 0) {
        LayoutObjClass *parentLayout = GetLayoutClass(newParent);

        AddTwoWayLinkNext(&parentLayout->childLink, &layout->parentLink);
    }
    return 0;
}

void AddLayoutObjSubLink(unsigned char *object, unsigned char *subLink)
{
    LayoutObjClass *l = GetLayoutClass(object);
    void *s = GetSubLinkClass(subLink);
    AddTwoWayLinkNext(&l->childLink, s);
}

void ForceUnparentLayoutObjChildLink(unsigned char *o)
{
    DeleteAllTwoWayLink(&layoutClass(o)->childLink, T_000783E0);
}

void SetLayoutClassRootQuaternion(LayoutObjClass *l, LayoutVec *q)
{
    LayoutVec g;
    *l->quat = q->q;
    if (l->hasParent != 0) {
        GetGeometryPointerQuaternion(&g, l->geometryPointer);
        DivQuaternion(&l->rootQuat, q, &g);
    }
}

int UpdateLayoutClassParentGeometry(LayoutObjClass *l, float *offset, float *local)
{
    return updateParentGeometry(l, offset, local);
}

void *GetLayoutClassObjectName(LayoutObjClass *l)
{
    LayoutModel *model = l->model;

    if (model != 0) {
        ModelData *data = model->data;

        if (data != 0)
            return modelGetName(data->shape);
    }
    return RO_0013ED60;
}

void UpdateLayoutClassPastSimpleGeometry(LayoutObjClass *l)
{
    updatePastGeometry(l);
}

static inline void quatPosApply(float *out, float *quat, float *pos, float *v)
{
    register float *o REGPIN("$3") = out;
    register float *q REGPIN("$2") = quat;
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
        vu0_store((char *)(o), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                         "lqc2 vf18, 0x0(%2)\n"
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
                         : : "r"(o), "r"(q), "r"(pos), "r"(v));
#endif
}

/* Like UpdateLayoutClassParentGeometry, with the object's own local position and rotation. */
int UpdateLayoutClassParentSimpleGeometry(LayoutObjClass *l)
{
    QuatPos qp;

    if (l->dynamics != 0)
        l->dynamics->x8C = 0;
    if (l->hasParent != 0) {
        GetGeometryPointerQuatPos(&qp, l->geometryPointer);
        l->worldPos->q = qp.pos;
        {
            register s128 *d REGPIN("$4") = l->quat;
            *d = qp.quat;
        }
        quatPosApply((float *)l->worldPos, (float *)l->quat, (float *)l->worldPos, (float *)&l->localPos);
        {
            register s128 *d REGPIN("$4") = l->quat;
            VU_QUAT_MUL(d, &qp.quat, &l->rootQuat);
        }
        return followParentMovement(l);
    }
    return 0;
}

void UpdateLayoutClassGeometry(LayoutObjClass *l)
{
    UPDATE_GEOMETRY(l, vu0_mul3(sv, inv, &l->inverseScale));
}

void UpdateLayoutClassPastGeometry(LayoutObjClass *l)
{
    updatePastGeometry(l);
}

LayoutObjClass *SetLayoutObjAccessSwitchThisObjOnly(unsigned char *object, int enabled)
{
    return setClassSwitch(object, enabled);
}

void GetLayoutClassWindGeometry(LayoutObjClass *obj, float *vel)
{
    float tmp[4] __attribute__((aligned(16)));
    float neg[4] __attribute__((aligned(16)));
    float rel[4] __attribute__((aligned(16)));
    float len;
    float *wind;

    wind = GetWindVector(&len, obj->worldPos);
    if (vel != 0) {
        vu0_scale3(tmp, vel, -1.0f);
        vu0_add3(obj->dynamics->relativeWind.f, tmp, wind);
        obj->dynamics->x80 = vu0_length3(obj->dynamics->relativeWind.f);
    } else {
        obj->dynamics->relativeWind.q = *(s128 *)wind;
        obj->dynamics->x80 = len;
    }
    vu0_scale3(neg, obj->vel, -1.0f);
    vu0_add3(rel, wind, neg);
    obj->dynamics->x84 = vu0_length3(rel);
    obj->dynamics->wind.q = *(s128 *)wind;
}

void SetLayoutClassScaleElem(LayoutObjClass *layout, LayoutVec *scale, int inverse)
{
    float maximum;
    layout->scale.q = scale->q;
    maximum = MAX3(layout->scale.f[0], layout->scale.f[1], layout->scale.f[2]);
    layout->scale.f[3] = maximum;
    if (inverse)
        iosGetScaleInverseVector(&layout->inverseScale, &layout->scale);
    else
        layout->inverseScale.q = ZeroPoint;
}

int CheckLayoutObjChainExist(unsigned char *o)
{
    LayoutObjClass *l = layoutClass(o);

    if (l != 0)
        return CheckClothChainExist(l->clothWork);
    return 0;
}

void SetLayoutObjDebugResetFunc(unsigned char *o, void (*func)(void *))
{
    layoutClass(o)->debugReset = func;
}

void CallLayoutObjDebugResetFunc(unsigned char *o)
{
    void (*f)(void *) = layoutClass(o)->debugReset;

    if (f != 0)
        f(o);
}

int GetLayoutClassCollisionBoundaryInfo(LayoutVec *out, LayoutObjClass *layout)
{
    LayoutCollisionRes *col = layout->collision;

    if (col != 0) {
        LayoutCollisionData *data = col->data;

        out->q = layout->worldPos->q;
        out->f[3] = data->radius * layout->scale.f[0];
        return 0;
    }
    out->q = ZeroVector;
    return -1;
}

void SetLayoutObjCollisionEnableFlag(unsigned char *o, int flag)
{
    LayoutObjClass *l = layoutClass(o);

    if (l->collisionWork != 0)
        l->collisionEnable = flag;
}

int GetLayoutObjCollisionEnableFlag(unsigned char *o)
{
    return layoutClass(o)->collisionEnable;
}

void SetLayoutClassCollisionWorkAdr(LayoutObjClass *layout, int work)
{
    layout->collisionWork = work;
}

void ChangeLayoutObjCollisionResourceAttribute(unsigned char *o, int a, int b, int c, int d, int e, int f)
{
    void *r = layoutClass(o)->collision->data;

    if (r != 0)
        ChangeCollisionResourceAttribute(r, a, b, c, d, e, f);
}

int SaveLayoutObjGeo(unsigned char *o)
{
    LayoutObjClass *l = layoutClass(o);

    if (l == 0)
        return -2;
    return callRelease(l) ? 0 : -1;
}

void GetLayoutRootMatrix(void *dst, LayoutObjClass *l)
{
    QUAT_POS_MATRIX(dst, l->quat, l->worldPos);
}

int GetLayoutParentObj(LayoutObjClass *l)
{
    if (l->hasParent != 0)
        return (int)GetGeometryPointerObject(l->geometryPointer);
    return 0;
}

int getSeqNo(void)
{
    return D_00136BE0++;
}

static int func_000781E0(LayoutDef *definition)
{
    if (definition->x40 || definition->x44 || definition->x48)
        return 1;
    return 0;
}

int GetAliasLayoutObjWorkSize(LayoutDef *definition)
{
    return clothWorkSize(definition);
}

void UpdateAliasLayoutObjClothGeometry(unsigned char *o)
{
    inheritMovement(o);
}

static void func_000783D8(void *link)
{
    *(int *)link = 0;
}

static void T_000783E0(void *object)
{
    unsigned char *o = object;

    if (layoutClass(o) != 0)
        forceUnparent(o);
    else if (GetSubLinkClass(o) != 0)
        isysRequestDeleteObj(o);
}

static void T_000784F0(void *object)
{
    isysRequestDeleteObj(object);
}

static void T_00078508(unsigned char *object)
{
    FlushLayoutObjImmediate(object);
}

static int T_00078520(unsigned char *object)
{
    return FlushLayoutObj(object);
}
