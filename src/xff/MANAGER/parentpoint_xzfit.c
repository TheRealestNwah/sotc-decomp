/* MANAGER root dynamics following a parent point: the fit that slides a character along the geometry it is
 * parented to (func_00069300 on entry, parentpointxzfit per frame) and the state transitions into it. */
#include "port.h"
#include "vu0.h"
#include "manager/parentpoint_xzfit.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct {
    int f0;
    int id;
} FinderEntry;
typedef struct {
    Vec4 position;
    Vec4 auxiliary;
    FinderEntry geometry;
} KeepResult;
typedef struct {
    s128 q0;
    s128 q10;
    s128 q20;
    s128 q30;
    s128 q40;
    char x50[0x30];
    int x80;
    int x84[3];
} SlideResult;
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec4f;
typedef struct DldType {
    char x0[0xC];
    int size;
} DldType;
typedef struct DldTable {
    char x0[8];
    DldType *type;
    char xC[4];
    char *data;
} DldTable;
typedef struct {
    char x0[0x20];
    int x20;
} LayoutInfo;
typedef struct {
    char x0[0x174];
    LayoutInfo *x174;
} FitLayoutClass;

extern int DldSysUndefSymbol;
extern Vec4 ZeroPoint;
extern s128 ZeroVector;

extern FitCharacter *GetCharacterClass(void *);
extern FitLayoutClass *GetLayoutClass(int);
extern void *memset(void *, int, int);
extern void ParentLayoutObj(void *, FitGeometry *);
extern void ForceUnparentLayoutObj(int);
extern void CopyGeometryPointer(FitGeometry *, void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerPosition(Vec4 *, void *);
extern void GetGeometryPointerQuaternion(Vec4 *, void *);
extern int *GetGeometryPointerCollisionDB(void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern int ClipCollisionFinderWithKeep4D(KeepResult *, void *, Vec4 *, char *, float);
extern void motrootdyn_parent_from_falldown(void);
extern void motrootdyn_changehcol_from_xz(void *);
extern void charrootdyn_updateCharacterClassParentGeometry(FitCharacter *, Vec4 *, void *);
extern void charrootdyn_getForceNoLimitMode(void *, void *);
extern void charrootdyn_getLimitMode(void *, void *);
/* The two floats are declared before the last two pointers (same registers under EABI): that gives the Original's
   argument setup order. */
extern int charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(void *, void *, void *, float, float, void *,
                                                                    void *);
#ifdef TARGET_PC
#define charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, float, float))charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit)(a0, a1, a2, a5, a6, a3, a4)
#endif
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern int charrootdyn_getCyclicCollisionDetectZY(void *, void *, void *, int, void *, float);
extern void charrootdyn_getGPRelativePositionWithQ(void *, void *, void *, void *);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, int, void *, void *, ParentNode *, float);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern void charrootdyn_getInterpPoint(void *, Vec4 *, void *, float);
extern void charrootdyn_restoreposition(void *, int, void *, void *, void *, int);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, void *, int, ParentNode *, float, float);
extern void charrootdyn_setkeepcolhitstatus(FitCharacter *, void *, void *, void *, void *, float);
extern void charrootdyn_updateParentPointGPInfo(FitCharacter *);
extern int charrootdyn_checkZplane(void *, FitCharacter *, float);
extern void charrootdyn_setHColFindStatus(FitCharacter *, void *, float);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void charrootdyn_getWaterStatus(FitCharacter *, void *, void *, void *, void *, float);
/* Really returns void; declaring an int return moves the getWaterStatus self argument ahead of the table address
   like the Original. */
extern int charrootdyn_getvelocity(void *, void *, void *, float);

static float D_00136BA0[4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 0.0f, 1.0f };
static float D_00136BB0[4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 0.0f, 1.0f };

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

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

static inline void quatRotate(Vec4 *out, Vec4 *q, float *v)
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
    __asm__ __volatile__(QUAT_MATRIX_BODY
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
#endif
}

static inline void quatPosMatrix(Vec4 *out, Vec4 *q, Vec4 *pos)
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
        vu0_store((char *)(out), 14);
        vu0_store((char *)(out) + 0x10, 15);
        vu0_store((char *)(out) + 0x20, 16);
    }
#else
    __asm__ __volatile__(QUAT_MATRIX_BODY
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
#endif
    vu0_setTrans(out, pos);
}

static void charrootdyn_parentpointxzfitstab(FitCharacter *cls, ParentNode *node, Vec4 *keep)
{
    Vec4 q;
    int lim[4];
    FitGeometry g;
    Vec4 pos;
    Vec4 gq;
    Vec4 off;
    Vec4 mat[4];
    Vec4 rel;
    Vec4 *bq2;
    Vec4 inv[4];
    Vec4 *dst;
    unsigned int *attr;
    char *gp;
    Vec4 *bq;
    float slope;
    float y;
    int (*fn)(FitGeometry *);

    gp = cls->ground;
    slope = cls->x40C;
    attr = dldElement((int *)&node->attr);
    if (attr != 0 && (*attr >> 2) & 1) {
        charrootdyn_getForceNoLimitMode(lim, cls);
    } else {
        charrootdyn_getLimitMode(lim, cls);
    }
    q.q = cls->rootQuat->q;
    if (attr != 0) {
        if (*attr & 1) {
            charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(&q, gp, cls->colDB, slope, slope, &q, lim);
            goto normalize;
        }
        if ((*attr >> 1) & 1) {
            charrootdyn_getCompleteFittingYQFromYDir(&q, GetGeometryPointerSurfacePlane(gp), &q);
        normalize:
            vu0_normalize4(&q);
            SetLayoutClassRootQuaternion(cls, &q);
            if (keep != 0) {
                charrootdyn_getLocalOffsetFromParentGP(&cls->x6D0, &q, cls->rootPos, gp);
            }
            return;
        }
    }
    GetGeometryPointerPosition(&pos, gp);
    bq = &cls->xB40;
    GetGeometryPointerQuaternion(&gq, gp);
    if (keep != 0) {
        cls->x6D0.q = keep->q;
    } else {
        vu0_quatMul(&q, &gq, bq);
    }
    D_00136BA0[0] = cls->x6D0.f[0];
    quatRotate(&off, &q, D_00136BA0);
    vu0_add3(&pos, &pos, &off);
    if (!charrootdyn_getCyclicCollisionDetectZY(&g, &pos, &q, 4, cls->colDB, cls->x6D0.f[2])) {
        return;
    }
    if (attr != 0 && (*attr >> 3) & 1) {
        fn = cls->xC30;
        if (fn != 0 && !fn(&g)) {
            charrootdyn_getForceNoLimitMode(lim, cls);
        }
    }
    charrootdyn_getCompleteFittingYQFromYDir(&q, GetGeometryPointerSurfacePlane(&g), &q);
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(&q, &g, cls->colDB, slope, slope, &q, lim);
    vu0_normalize4(&q);
    SetLayoutClassRootQuaternion(cls, &q);
    {
        float m = 0.01f;
        y = cls->x6D0.f[1];
        if (!(m < y)) {
            y = m;
        }
    }
    cls->x6D0.f[1] = y;
    D_00136BB0[1] = y;
    charrootdyn_getGPRelativePositionWithQ(&rel, &g, &q, D_00136BB0);
    quatPosMatrix(mat, &q, &rel);
    if (keep != 0) {
        vu0_invert(inv, mat);
        vu0_apply(&cls->xB30, inv, cls->rootPos);
        DivQuaternion(bq, &q, &gq);
    } else {
        dst = cls->rootPos;
        vu0_apply(dst, mat, &cls->xB30);
    }
}

static inline void rotatePointPinned(void *point, void *quaternion, void *out)
{
    register void *po REGPIN("$5") = out;
    register void *pp REGPIN("$4") = point;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(pp));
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
        vu0_store((char *)(po), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%1)\n"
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
                         : "+r"(po) : "r"(pp), "r"(quaternion) : "memory");
#endif
}

static inline void subXZ(void *out, void *a, void *b)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(5), 5, VF(5), VF(6));
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
#endif
}

static inline void fitInline(void *id, Vec4 *quat, KeepResult *pt, void *keep)
{
    FitGeometry g;
    Vec4 lim;
    Vec4 pos;
    Vec4f tmp;
    Vec4f v;
    Vec4f *dst;
    FitGeometry g2;
    FitCharacter *c2;
    char *gp;
    char *db;
    int (*fn)(void *, FitGeometry *);
    float d;
    float z;
    float step;
    int i;
    int found;

    c2 = GetCharacterClass(id);
    gp = c2->ground;
    charrootdyn_getLimitMode(&lim, c2);
    GetGeometryPointerPosition(&pos, gp);
    memset(&v, 0, 0x10);
    v.x = pt->position.f[0];
    tmp = v;
    dst = &v;
    rotatePointPinned(&tmp, quat, dst);
    vu0_sub3(&pos, &pos, &v);
    db = c2->colDB;
    z = -pt->position.f[2];
    if (charrootdyn_getCyclicCollisionDetectZY(&g, &pos, quat, 4, db, z) != 0) {
        fn = c2->xA8C;
        if (fn != 0 && fn(id, &g) == 0) {
            d = z * 0.5f;
            step = d;
            found = 0;
            i = c2->xA90;
            while (--i != -1) {
                int r = charrootdyn_getCyclicCollisionDetectZY(&g2, &pos, quat, 4, db, d);
                step *= 0.5f;
                if (r != 0 && fn(id, &g2) != 0) {
                    d += step;
                    found = 1;
                    CopyGeometryPointer(&g, &g2);
                } else {
                    d -= step;
                }
            }
            if (found == 0) {
                if (keep != 0) {
                    CopyGeometryPointer(&g, keep);
                } else {
                    CopyGeometryPointer(&g, gp);
                }
            }
        }
        ParentLayoutObj(id, &g);
        charrootdyn_parentpointxzfitstab(c2, c2->x1C0, (Vec4 *)pt);
    } else if (c2->x124 != 0) {
        charrootdyn_getCompleteFittingYQFromYDir(quat, GetGeometryPointerSurfacePlane(gp), quat);
        charrootdyn_parentpointxzfitstab(c2, c2->x1C0, (Vec4 *)pt);
    }
}

static void func_00069300(void *id, Vec4 *target, void *keep)
{
    KeepResult pt;
    FitCharacter *cls;
    Vec4 *geom;

    cls = GetCharacterClass(id);
    geom = &cls->x6D0;
    charrootdyn_updateCharacterClassParentGeometry(cls, &ZeroPoint, geom);
    if (ClipCollisionFinderWithKeep4D(&pt, cls->prevPos, cls->rootPos, cls->colDB, cls->x3E4) != 0) {
        cls->rootPos->q = pt.position.q;
    }
    subXZ(&pt, target, geom);
    target = cls->rootQuat;
    fitInline(id, target, &pt, keep);
}

static inline void rotatePoint(void *point, void *quaternion, void *out)
{
    /* Pinning the output pointer to $v1 gives the Original's register allocation. */
    register void *oo REGPIN("$3") = out;

#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(point));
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
        vu0_store((char *)(oo), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%1)\n"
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
                         /* No "memory" clobber, so &L.off is formed afresh afterwards like the Original. */
                         : : "r"(oo), "r"(point), "r"(quaternion));
#endif
}

void parentpointxzfit(int id, float *vel, float t, float unused, float dt)
{
    struct {
        SlideResult r;
        s128 a;
        s128 b;
        s128 off;
    } L;
    FitCharacter *cls;
    Vec4 *pos;
    Vec4 *quat;
    Vec4 *prev;
    Vec4 *geom;
    char *finder;
    char *db;
    float radius;
    ParentNode *parent;
    ParentNode **pp;
    s128 *po;

    cls = GetCharacterClass((void *)id);
    pos = cls->rootPos;
    geom = &cls->x6D0;
    quat = cls->rootQuat;
    finder = cls->finder;
    radius = cls->xE34;
    pp = &cls->x1C0;
    parent = *pp;
    db = cls->colDB;
    prev = cls->prevPos;
    charrootdyn_updateCharacterClassParentGeometry(cls, &ZeroPoint, geom);
    charrootdyn_getRegularColFinderPosition(finder, cls, quat, pos);
    charrootdyn_getCollisionDB(db, cls->xE38 + cls->x370 * 4, id, finder, cls->x4D0, parent, radius);
    if (cls->x124 != 0) {
        charrootdyn_getInterpVector(geom, vel, geom, t);
        charrootdyn_getInterpPoint(&cls->xB30, &ZeroPoint, &cls->xB30, t);
        charrootdyn_restoreposition(pos, id, cls->rootQuat, pos, cls->x700, 0);
        charrootdyn_parentpointxzfitstab(cls, *pp, 0);
        rotatePoint(&cls->xE00, quat, &L.off);
        {
            s128 *aa = &L.a;
            po = &L.off;
            /* Forms &L.a before &L.off, as the Original does. */
            ASM_BARRIER_VOLATILE("" : "+r"(po) : "r"(aa));
            vu0_add3(aa, prev, po);
        }
        vu0_add3(&L.b, pos, po);
        if (charrootdyn_slidecollision(&L.r, &L.a, &L.b, &ZeroVector, db, 0, parent, cls->xE00.f[3], 0.01f) != 0) {
            charrootdyn_setkeepcolhitstatus(cls, &L.r.q20, &L.r, &L.r.q30, &L.r.q40, cls->x3E4);
            vu0_sub3(prev, &L.r.q10, po);
            vu0_sub3(pos, &L.r, po);
            if (GetLayoutClass(*GetGeometryPointerCollisionDB(cls->ground))->x174->x20 < L.r.x80) {
                ForceUnparentLayoutObj(id);
                cls->x531 = 1;
                goto end;
            }
        }
        charrootdyn_updateParentPointGPInfo(cls);
    }
end:
    if (charrootdyn_checkZplane(&L.r, cls, 0.0f) != 0) {
        charrootdyn_setHColFindStatus(cls, &L.r, 0.0f);
    }
    if (charrootdyn_getLandingSurface(&L.r, db, prev, pos, -vel[2] - cls->x3E4) != 0) {
        charrootdyn_setHColFindStatus(cls, &L.r, 0.0f);
    }
    charrootdyn_getWaterStatus(cls, &L.r, cls->xE38 + cls->x370 * 4, db, pos, -cls->x3DC);
    charrootdyn_getvelocity(&cls->velocity, pos, prev, dt);
}

void motrootdyn_startparentpointxzfit_from_pendulum(void *a, FitCharacter *c, void *keep)
{
    char *g = c->ground;
    Vec4 *q = c->rootQuat;

    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, c->xC10);
    charrootdyn_getCompleteFittingYQFromYDir(q, GetGeometryPointerSurfacePlane(g), q);
    charrootdyn_parentpointxzfitstab(c, c->x1C0, keep);
}

void motrootdyn_startparentpointxzfit(void *a, FitCharacter *c, Vec4 *target)
{
    func_00069300(a, target, 0);
}

void motrootdyn_startparentpointxzfit_from_falldown(void *actor, FitCharacter *c, Vec4 *target)
{
    char *g = c->ground;

#ifdef TARGET_PC
    ((void (*)(void *, void *))motrootdyn_parent_from_falldown)(actor, c);
#else
    motrootdyn_parent_from_falldown();
#endif
    if (c->xF70.x4C) {
        ParentLayoutObj(actor, &c->xF70);
    } else if (!c->x124 && c->xEF0.x4C) {
        ParentLayoutObj(actor, &c->xEF0);
    }
    charrootdyn_getLocalOffsetFromParentGP(&c->x6D0, c->rootQuat, c->rootPos, g);
    func_00069300(actor, target, 0);
}

void motrootdyn_startparentpointxzfit_from_xzfit(void *a, FitCharacter *c, Vec4 *target)
{
    func_00069300(a, target, c->xB0C ? c->xAC0 : 0);
}

void motrootdyn_startparentpointxzfit_from_xz(void *m, FitCharacter *c, Vec4 *target)
{
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, &c->x6D0);
    motrootdyn_changehcol_from_xz(m);
    func_00069300(m, target, 0);
}
