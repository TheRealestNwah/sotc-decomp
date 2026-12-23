/* xz Source group: the single function xz, which references nothing section-relative.

   xz: the character-root dynamics XZ mode. It moves the root by the interpolated motion offset,
   stabilizes its rotation and adds wind, fits it to the ground plane and its slide elements,
   runs the slide collision against the regular collision finder (restoring the position when
   nothing was hit), then looks for a landing surface, a parent object to ride and a character
   edge, and finally updates the chain, water and velocity status. Stack layout: one local
   struct at sp+0 (offset, interp, motion and root vectors, then the slide-collision buffers in
   a union with the landing-phase buffers and the matrix pair); the pointer and flag locals are
   declared in the Original's spill-slot order. charrootdyn_slidecollision and
   charrootdyn_detectCharEdge are declared with their float parameters where the Original
   passes them. */
#include "port.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct DldType { char pad[0xC]; int size; } DldType;
typedef struct DldTable { char pad[8]; DldType *type; char pad2[4]; char *data; } DldTable;
extern int DldSysUndefSymbol;
extern s128 ZeroPoint;

extern char *GetCharacterClass(void *);
extern void *memset(void *, int, unsigned int);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern void charrootdyn_updateCharacterClassParentGeometry(char *, s128 *, char *);
extern void StabilizeToYRotQuaternion(void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern int charrootdyn_addWindDynamicsToRoot(char *, float, float);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void charrootdyn_getPlaneYFittingVector(void *, void *, void *);
extern int charrootdyn_addSlideElement(void *, void *, void *, void *, char *, float, float, float, float);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, void *, float);
extern void charrootdyn_acceptMotionRootOffset(void *, char *, float);
extern int GetCollisionEdgeLinkDBVWallFinder(int, void *);
extern void FlushCollisionEdgeLinkDBVWallFinder(int);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, float, void *, int, void *, float);
#ifdef TARGET_PC
#define charrootdyn_slidecollision(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, float, float))charrootdyn_slidecollision)(a0, a1, a2, a3, a5, a6, a7, a4, a8)
#endif
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_restoreposition(void *, void *, void *, void *, void *, int);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void GetGeometryPointerPosition(void *, void *);
extern int ClipCollisionFinderWithKeep(void *, void *, void *, void *, float);
extern void ParentLayoutObj(void *, void *);
extern void charrootdyn_getGPPlaneInfo(char *, void *);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern void charrootdyn_setHColFindStatus(char *, void *, float);
extern int charrootdyn_detectCharEdge(void *, void *, void *, void *, float, void *, void *);
#ifdef TARGET_PC
#define charrootdyn_detectCharEdge(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, int, float))charrootdyn_detectCharEdge)(a0, a1, a2, a3, a5, a6, a4)
#endif
extern int charrootdyn_getNipPlaneStatus(void *, void *, void *);
extern void ForceUnparentLayoutObj(void *);
extern int GetCharaVCollisionStatus(char *);
extern void charrootdyn_getChainStatus(void *);
extern void charrootdyn_getWaterStatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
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

static inline void rotatePoint(void *out, void *point0, void *quaternion)
{
    register void *point REGPIN("$2") = point0;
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
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf08, 0x0(%2)\n"
                         QUAT_MATRIX_BODY
                         "vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf00, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quaternion), "r"(point));
#endif
}

static inline void rotatePointV1(void *out, void *point, void *quaternion)
{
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
    __asm__ __volatile__("lqc2 vf08, 0x0(%2)\n"
                         QUAT_MATRIX_BODY
                         "vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf00, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(oo), "r"(quaternion), "r"(point));
#endif
}

static inline void quatPosMatrix(Vec4 *out, void *q, void *pos)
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
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(pos));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(out) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
#endif
}

static inline void scaleXYZW(void *v, float s0)
{
    register float s REGPIN("$4") = s0;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(v));
        { __typeof__((s) + 0) t_ = (s); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(v), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
#endif
}

static inline float lengthSquareXZ(void *a)
{
    float r;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(7, (char *)(a));
        vu0_mul(&VF(7), 5, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        __builtin_memcpy(g2, &VF(7), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2", "memory");
#endif
    return r;
}

void xz(void *id, float *interpIn, s128 *vel, int vcol, int wind, float t, float dt, float vt)
{
    struct {
        Vec4 off;
        Vec4 interp;
        Vec4 mv;
        Vec4 root;
        union {
            struct {
                Vec4 a;
                Vec4 b;
                Vec4 r[9];
            } s;
            struct {
                Vec4 g[6];
                Vec4 gpPos;
                Vec4 landPos;
                Vec4 k;
                Vec4 d;
                Vec4 e;
                Vec4 c0;
                Vec4 c1;
                Vec4 g2[5];
                Vec4 v;
                Vec4 k2;
                Vec4 pad[2];
            } l;
            struct {
                Vec4 pad[9];
                Vec4 inv[4];
                Vec4 mat[4];
            } m;
        } u;
    } L;
    char *gp;
    Vec4 *prev;
    char *parent;
    int edge;
    int hit;
    int slideRes;
    int windRes;
    void *elem;
    char *cls;
    char *geom;
    char *db;
    char *finder;
    Vec4 *pos;
    Vec4 *quat;
    float radius;
    float hgt;
    float y;
    float m;
    float negm;
    float f;
    float ratio;
    float py;
    float oy;
    float mn;
    float f2;
    float *plane;
    int flag;
    int land;
    int parented;
    int gpOn;
    int ret;

    cls = GetCharacterClass(id);
    geom = cls + 0x6D0;
    pos = *(Vec4 **)(cls + 0x134);
    quat = *(Vec4 **)(cls + 0x13C);
    parent = *(char **)(cls + 0x1C0);
    db = cls + 0xE20;
    finder = cls + 0x4C0;
    gp = cls + 0xC0;
    prev = *(Vec4 **)(cls + 0x138);
    radius = *(float *)(cls + 0xE34);
    hit = 0;
    edge = *(int *)(cls + 0xE40);
    windRes = 0;
    elem = dldElement((int *)(parent + 0xC));
    memset(&L.interp, 0, 0x10);
    L.interp.f[3] = 1.0f;
    L.interp.f[1] = interpIn[1];
    charrootdyn_getInterpVector(geom, &L.interp, geom, t);
    charrootdyn_updateCharacterClassParentGeometry(cls, &ZeroPoint, geom);
    StabilizeToYRotQuaternion(quat);
    SetLayoutClassRootQuaternion(cls, quat);
    if (wind != 0) {
        windRes = charrootdyn_addWindDynamicsToRoot(cls, *(float *)(cls + 0x3EC), dt);
    }
    if (*(signed char *)(cls + 0xC96) != 2) {
        {
            register s128 tq REGPIN("$3") = *vel;
            *(s128 *)(cls + 0x6F0) = tq;
        }
        rotatePoint(&L.mv, cls + 0x6F0, quat);
        if (*(int *)(cls + 0x124) != 0 && (*(int *)(parent + 0x18) & 1)) {
            L.mv.f[1] = 0.0f;
            charrootdyn_getPlaneYFittingVector(&L.mv, GetGeometryPointerSurfacePlane(gp), &L.mv);
        }
        scaleXYZW(&L.mv, dt);
        vu0_add3(pos, pos, &L.mv);
    }
    slideRes = charrootdyn_addSlideElement(cls + 0xAB0, pos, cls + 0xAB0, pos, cls, *(float *)(parent + 0x84),
                                           *(float *)(parent + 0x88), 0.7f, dt);
    rotatePointV1(&L.off, cls + 0xE00, quat);
    hgt = *(float *)(cls + 0xE0C);
    charrootdyn_getRegularColFinderPosition(finder, cls, quat, pos);
    charrootdyn_getCollisionDB(db, *(char **)(cls + 0xE38) + *(short *)(cls + 0x370) * 4, id, finder, cls + 0x4D0, parent, radius);
    charrootdyn_acceptMotionRootOffset(&L.root, cls, dt);
    if (vcol != 0) {
        f = *(float *)(cls + 0xE0C);
        vu0_add3(&L.u.s.a, prev, &L.off);
        vu0_add3(&L.u.s.b, pos, &L.off);
        if (edge != 0) {
            if (*(signed char *)(cls + 0xAA0) != 0) {
                GetCollisionEdgeLinkDBVWallFinder(edge, db);
            } else {
                FlushCollisionEdgeLinkDBVWallFinder(edge);
            }
        }
        hit = charrootdyn_slidecollision(L.u.s.r, &L.u.s.a, &L.u.s.b, &L.root, f, db, edge, parent, 0.01f);
        if (hit != 0) {
            if (hit == 2) {
                *(char *)(cls + 0x530) = 1;
            }
            charrootdyn_setkeepcolhitstatus(cls, &L.u.s.r[2], L.u.s.r, &L.u.s.r[3], &L.u.s.r[4], f);
        }
        vu0_sub3(prev, &L.u.s.r[1], &L.off);
        vu0_sub3(pos, L.u.s.r, &L.off);
    } else {
        vu0_add3(pos, pos, &L.root);
    }
    charrootdyn_restoreposition(pos, id, quat, pos, cls + 0x700, *(int *)(cls + 0x124) != 0 && hit == 0 && slideRes == 0 && windRes == 0);
    y = ((float *)geom)[1] + L.off.f[1];
    m = y < hgt ? hgt : y;
    negm = -m;
    land = charrootdyn_getLandingSurface(L.u.l.g, db, pos, pos, negm - (elem == 0 ? *(float *)(cls + 0x3D8) : 0.0f));
    if (land == 0) {
        goto unparent;
    }
    if (*(int *)(*(char **)(cls + 0x1140) + 0x38) & 1) {
        ratio = hgt / y;
        plane = GetGeometryPointerSurfacePlane(L.u.l.g);
        py = plane[1];
        GetGeometryPointerPosition(&L.u.l.gpPos, gp);
        if (hit != 0) {
            if (ratio * ratio > py * py / lengthSquareXZ(plane)) {
                if (L.u.s.r[2].f[1] < L.u.l.gpPos.f[1] + (*(float *)(cls + 0xB54) * dt + dt * -0x1.d66664p+2f * dt)) {
                    land = 0;
                    *(char *)(cls + 0x10A6) = 1;
                }
            }
        }
    }
    if (land == 0) {
        goto unparent;
    }
    GetGeometryPointerPosition(&L.u.l.landPos, L.u.l.g);
    vu0_add3(&L.u.l.landPos, &L.u.l.landPos, geom);
    gpOn = *(int *)(cls + 0x124);
    if (gpOn != 0) {
        GetGeometryPointerPosition(&L.u.l.gpPos, gp);
    }
    parented = 0;
    if (vcol != 0) {
        mn = y;
        if (!(mn < hgt)) {
            mn = hgt;
        }
        oy = L.off.f[1];
        L.u.l.c0.q = pos->q;
        L.u.l.c1.q = L.u.l.landPos.q;
        L.u.l.c0.f[1] += oy;
        L.u.l.c1.f[1] += oy;
        if ((float)ClipCollisionFinderWithKeep(&L.u.l.k, &L.u.l.c0, &L.u.l.c1, db, mn) != 0.0f) {
            if (charrootdyn_getLandingSurface(L.u.l.g2, db, &L.u.l.k, &L.u.l.k, negm - *(float *)(cls + 0x3D8)) != 0) {
                vu0_add3(&L.u.l.v, &L.u.l.g2[4], geom);
                ret = ClipCollisionFinderWithKeep(&L.u.l.k2, pos, &L.u.l.v, db, ((float *)geom)[1] <= *(float *)(cls + 0xE0C) ? ((float *)geom)[1] : *(float *)(cls + 0xE0C));
                pos->q = L.u.l.v.q;
                if (ret != 0) {
                    pos->f[1] = L.u.l.k2.f[1];
                }
                parented = 1;
                ParentLayoutObj(id, L.u.l.g2);
                charrootdyn_getGPPlaneInfo(cls, L.u.l.g2);
            }
        }
    }
    if (parented == 0) {
        ret = ClipCollisionFinderWithKeep(&L.u.l.k, pos, &L.u.l.landPos, db, ((float *)geom)[1] <= *(float *)(cls + 0xE0C) ? ((float *)geom)[1] : *(float *)(cls + 0xE0C));
        pos->q = L.u.l.landPos.q;
        if (ret != 0) {
            pos->f[1] = L.u.l.k.f[1];
        }
        ParentLayoutObj(id, L.u.l.g);
        charrootdyn_getGPPlaneInfo(cls, L.u.l.g);
        vu0_scale3(&L.u.l.k, GetGeometryPointerSurfacePlane(L.u.l.g), -radius);
        vu0_add3(&L.u.l.d, pos, &L.u.l.k);
        if (ClipCollisionFinder(&L.u.l.e, pos, &L.u.l.d, db) != 0) {
            charrootdyn_setHColFindStatus(cls, &L.u.l.e, 0.0f);
        }
    }
    *(float *)(cls + 0x6B8) = *(float *)(cls + 0x6B4);
    *(float *)(cls + 0x6C0) = *(float *)(cls + 0x6BC);
    ASM_BARRIER_VOLATILE("");
    if ((*(unsigned int *)(parent + 0x68) >> 23) & 1) {
        GetGeometryPointerPosition(&L.u.l.k, gp);
        quatPosMatrix(L.u.m.mat, *(void **)(cls + 0x13C), *(void **)(cls + 0x134));
        vu0_invert(L.u.m.inv, L.u.m.mat);
        charrootdyn_detectCharEdge(cls + 0x5F0, gp, &L.u.l.k, db, 100.0f, 0, L.u.m.inv);
    }
    charrootdyn_getNipPlaneStatus(cls + 0xFD0, cls, gp);
    if (gpOn != 0) {
        GetGeometryPointerPosition(&L.u.l.d, gp);
        *(float *)(cls + 0xB54) = (L.u.l.d.f[1] - L.u.l.gpPos.f[1]) * vt;
        goto after;
    }
    goto zero;
unparent:
    ForceUnparentLayoutObj(id);
    *(char *)(cls + 0x35C) = 1;
zero:
    *(float *)(cls + 0xB54) = 0.0f;
after:
    if (vcol != 0) {
        if (*(float *)(cls + 0x3E0) != 0.0f) {
            if (charrootdyn_getLandingSurface(L.u.l.g, db, prev, pos, *(float *)(cls + 0x3E0)) != 0) {
                *(char *)(cls + 0x35E) = 1;
                charrootdyn_setHColFindStatus(cls, L.u.l.g, 0.0f);
            }
        }
    }
    if (((*(unsigned int *)(parent + 0x68) >> 22) & 1) && GetCharaVCollisionStatus(cls) != 0 && *(int *)(cls + 0xE70) != 0) {
        *(int *)(cls + 0x610) = 0;
    }
    charrootdyn_getChainStatus(id);
    if ((*(unsigned int *)(parent + 0x68) >> 24) & 1) {
        charrootdyn_getWaterStatus(cls, L.u.l.g, *(char **)(cls + 0xE38) + *(short *)(cls + 0x370) * 4, db, pos,
                                   -*(float *)(cls + 0x3DC));
    }
    charrootdyn_getvelocity(cls + 0x30, pos, prev, vt);
}
