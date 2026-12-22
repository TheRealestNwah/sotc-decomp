#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) F4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

typedef struct {
    Vec4 q0;
    Vec4 q10;
    Vec4 q20;
    Vec4 q30;
    Vec4 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

extern DldSym *DldSysUndefSymbol;
extern Vec4 ZeroVector;
extern Vec4 ZeroPoint;
extern void *memset(void *, int, unsigned int);
extern char *GetCharacterClass(void *);
extern int charrootdyn_updateCharacterClassParentGeometry(char *, void *, void *);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern void charrootdyn_getLimitMode(void *, char *);
extern void charrootdyn_getForceNoLimitMode(void *, char *);
extern void charrootdyn_getNoLimitMode(void *, char *);
extern int charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(void *, void *, void *,
                                                                       void *, float, float, void *,
                                                                       void *);
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void charrootdyn_getGPRelativePositionWithQ(void *, void *, void *, void *);
extern int charrootdyn_addWindDynamicsToRoot(char *, float, float);
extern int charrootdyn_addSlideElement(void *, void *, void *, void *, char *, float, float, float,
                                       float);
extern int charrootdyn_clipNoStopCollisionFinder(void *, void *, void *, void *);
extern void charrootdyn_getRegularColFinderPosition(void *, char *, void *, void *);
extern int charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, float, void *);
extern void SetCollisionEdgeLinkDBFinderVWallDirectionStatus(void *, void *);
extern void GetCollisionEdgeLinkDBVWallFinder(void *, void *);
extern void FlushCollisionEdgeLinkDBVWallFinder(void *);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, void *, void *, void *, float,
                                      float);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int *GetGeometryPointerCollisionDB(void *);
extern char *GetLayoutClass(int);
extern void ForceUnparentLayoutObj(void *);
extern void ParentLayoutObj(void *, void *);
extern void charrootdyn_restoreposition(void *, void *, void *, void *, void *, int);
extern void GetGeometryPointerPosition(void *, void *);
extern int charrootdyn_checkSlopeLimit(void *, void *, void *, void *);
extern void charrootdyn_getGPPlaneInfo(char *, void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern void charrootdyn_setVColFindFlag(char *, void *, float);
extern void charrootdyn_getOffsetGlobalPos(void *, char *, float, float);
extern int charrootdyn_checkIYplane4D(void *, char *, float, float);
extern int charrootdyn_detectCharClimbableWall(void *, float, float, void *, int, void *, void *,
                                               float, float, void *);
extern void charrootdyn_getUpperEdgeEffectiveHeight(void *, char *, void *, float, float);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void charrootdyn_setHColFindStatus(char *, void *, float);
extern void charrootdyn_getNipPlaneStatus(void *, char *, void *);
extern void charrootdyn_getWaterStatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);
extern void func_0006E2E8(void *, void *, void *, void *, void *, void *, void *, void *, float,
                          float, void *, void *, void *);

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

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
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

static inline void clearVec(void *v) { __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v)); }

static inline void quatNormalize(void *d, void *a)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

/* Picks the slope limit mode from the motion's options. */
static inline void pickLimitMode(void *mode, char *c, unsigned int *opt, void *gp)
{
    charrootdyn_getLimitMode(mode, c);
    if (opt != 0) {
        if (*opt & 1) {
            charrootdyn_getForceNoLimitMode(mode, c);
        }
        if ((*opt >> 1) & 1) {
            charrootdyn_getNoLimitMode(mode, c);
        }
        if (((*opt >> 2) & 1) && *(int (**)(void *))(c + 0xC30) != 0 && *(int *)(c + 0x124) != 0 &&
            (*(int (**)(void *))(c + 0xC30))(gp) == 0) {
            charrootdyn_getForceNoLimitMode(mode, c);
        }
    }
}

/* Scratch vectors of the root update's steps. */
typedef union {
    Hit probe;
    struct {
        Vec4 from;
        Vec4 to;
        Vec4 v;
        Vec4 p;
        Vec4 pad40;
        Hit hit;
    } step;
    struct {
        Hit hit;
        Vec4 p;
        Vec4 at;
        Vec4 o;
        Vec4 pad80;
        Vec4 pad90;
    } wall;
} Work;

/* Root update of a character standing or walking on a surface. */
static void func_0006F488(void *obj, float *move, float rate, float *vel, float dt, float dt2,
                          int collide, float unused, int wind)
{
    char *c = GetCharacterClass(obj);
    char *def = *(char **)(c + 0x1C0);
    void *pos = *(void **)(c + 0x134);
    float *off = (float *)(c + 0x6D0);
    void *q = *(void **)(c + 0x13C);
    void *finder = c + 0xE20;
    char *gp = c + 0xC0;
    void *prev = *(void **)(c + 0x138);
    void *col = c + 0x4C0;
    float radius = *(float *)(c + 0xE34);
    void *edge = *(void **)(c + 0xE40);
    float limit = *(float *)(c + 0x40C);
    unsigned int *opt = dldElem((unsigned int *)(def + 0xC));
    void *drift;
    int windy;
    int slide;
    int hit;
    F4 start;
    F4 rel;
    F4 foot;
    F4 base;
    Vector mode;
    Vector plane;
    Vector dq;
    Matrix m;
    Vector newpos;
    Vector oldpos;
    SlideResult r;
    Vector v;
    Vector w;
    Vector to;
    Work u;

    memset(&rel, 0, sizeof(rel));
    rel.y = move[1];
    start = rel;
    charrootdyn_getInterpVector(off, &start, off, rate);
    drift = c + 0xB30;
    charrootdyn_getInterpVector(drift, &ZeroVector, drift, rate);
    charrootdyn_getInterpVector(c + 0x6E0, &ZeroVector, c + 0x6E0, rate);
    if (*(int *)(c + 0x124) != 0) {
        float h;

        windy = 0;
        h = 0.01f <= off[1] ? off[1] : 0.01f;
        memset(&rel, 0, sizeof(rel));
        rel.y = h;
        memset(&base, 0, sizeof(base));
        base.y = -(*(float *)(c + 0x3D8) + rel.y);
        foot = base;
        charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, &ZeroPoint);
        quatNormalize(q, q);
        pickLimitMode(&mode, c, opt, gp);
        charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(&plane, &base, gp, finder,
                                                                    limit, limit, c + 0x470, &mode);
        *(s128 *)dq = *(s128 *)q;
        charrootdyn_getCompleteFittingYQFromYDir(q, &plane, q);
        quatConjugate(&dq, &dq);
        quatMul(&dq, &dq, q);
        quatConjugate(&dq, &dq);
        rotatePoint(off, off, &dq);
        charrootdyn_getGPRelativePositionWithQ(pos, gp, q, &rel);
        addXYZ(pos, pos, &base);
        if (wind != 0) {
            windy = charrootdyn_addWindDynamicsToRoot(c, *(float *)(c + 0x3EC), dt);
        }
        hit = 0;
        slide = 0;
        quatToRows(&m, q);
        clearVec(&m.row[3]);
        *(s128 *)newpos = *(s128 *)pos;
        *(s128 *)oldpos = *(s128 *)pos;
        if (*(signed char *)(c + 0xC96) != 2) {
            w[0] = vel[0] * dt;
            w[1] = 0.0f;
            w[2] = vel[2] * dt;
            w[3] = 0.0f;
            *(F4 *)v = *(F4 *)w;
            matApply(&w, &m, &v);
            addXYZ(&newpos, &newpos, &w);
        }
        if ((*(unsigned int *)(def + 0x68) >> 21) & 1) {
            slide = charrootdyn_addSlideElement(c + 0xAB0, &newpos, c + 0xAB0, &newpos, c,
                                                *(float *)(def + 0x84), *(float *)(def + 0x88),
                                                0.7f, dt);
        }
        {
            *(s128 *)w = *(s128 *)newpos;
            matApply(&v, &m, &foot);
            addXYZ(&to, &w, &v);
            if (charrootdyn_clipNoStopCollisionFinder(&u.probe, &w, &to, finder) != 0) {
                matApply(&v, &m, &rel);
                addXYZ(&newpos, &u.probe.pos, &v);
            }
        }
        charrootdyn_getRegularColFinderPosition(col, c, q, &newpos);
        charrootdyn_getCollisionDB(finder, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, obj,
                                   col, c + 0x4D0, radius, def);
        if (collide != 0) {
            int grab = 0;

            rotatePoint(&u.step.v, c + 0xE00, q);
            addXYZ(&u.step.from, prev, &u.step.v);
            addXYZ(&u.step.to, &newpos, &u.step.v);
            if (edge != 0) {
                if (*(signed char *)(c + 0xB10) != 0 && (opt == 0 || !((*opt >> 3) & 1))) {
                    if (*(signed char *)(c + 0xB11) != 0) {
                        quatAxisY(&u.step.p, q);
                        SetCollisionEdgeLinkDBFinderVWallDirectionStatus(edge, &u.step.p);
                    }
                    GetCollisionEdgeLinkDBVWallFinder(edge, finder);
                    grab = 0;
                    if (opt != 0 && ((opt[5] >> 1) & 1)) {
                        grab = 1;
                    }
                } else {
                    FlushCollisionEdgeLinkDBVWallFinder(edge);
                }
            }
            hit = charrootdyn_slidecollision(&r, &u.step.from, &u.step.to, &ZeroVector, finder,
                                             grab ? 0 : edge, def, *(float *)(c + 0xE0C), 0.01f);
            if (hit != 0) {
                charrootdyn_setkeepcolhitstatus(c, &r.q20, &r, &r.q30, &r.q40,
                                                *(float *)(c + 0x3E4));
                subXYZ(prev, &r.q10, &u.step.v);
                subXYZ(pos, &r, &u.step.v);
                if (*(int *)(*(char **)(GetLayoutClass(*GetGeometryPointerCollisionDB(gp)) +
                                        0x174) +
                             0x20) < r.x80) {
                    ForceUnparentLayoutObj(obj);
                    goto unparent;
                }
            } else {
                *(s128 *)pos = *(s128 *)newpos;
            }
            if (grab != 0) {
                func_0006E2E8(pos, q, pos, &oldpos, c + 0xB40, c + 0xB50, opt, c + 0xAC0,
                              *(float *)(c + 0x6D4), dt, edge, finder, *(void **)(c + 0xC30));
            }
        }
        charrootdyn_restoreposition(pos, obj, q, pos, c + 0x700,
                                    *(int *)(c + 0x124) != 0 && hit == 0 && slide == 0 &&
                                        windy == 0);
        {
            u.step.from.q = *(s128 *)pos;
            matApply(&u.step.v, &m, &foot);
            addXYZ(&u.step.to, &u.step.from, &u.step.v);
            GetGeometryPointerPosition(&u.step.p, gp);
            if (charrootdyn_clipNoStopCollisionFinder(&u.step.hit, &u.step.from, &u.step.to,
                                                      finder) != 0 &&
                charrootdyn_checkSlopeLimit(&u.step.hit, q, &u.step.p, &mode) != 0) {
                ParentLayoutObj(obj, &u.step.hit);
            } else if (*(int *)mode != 0) {
                *(char *)(c + 0x35C) = 1;
            }
            charrootdyn_getGPPlaneInfo(c, gp);
            charrootdyn_getLocalOffsetFromParentGP(off, *(void **)(c + 0x13C), pos, gp);
            off[0] = 0.0f;
            *(float *)(c + 0x6D8) = 0.0f;
            matApply(&u.step.p, &m, drift);
            addXYZ(pos, pos, &u.step.p);
        }
        if ((*(unsigned int *)(def + 0x68) >> 22) & 1) {
            charrootdyn_setVColFindFlag(c, gp, off[1]);
        }
        if ((*(unsigned int *)(def + 0x68) >> 23) & 1) {
            int found = 0;

            charrootdyn_getOffsetGlobalPos(&u.wall.o, c, 0.3f, 0.0f);
            addXYZ(&u.wall.p, pos, &u.wall.o);
            if (charrootdyn_checkIYplane4D(&u.wall.hit, c, 0.3f, 0.0f) != 0) {
                u.wall.at.q = u.wall.hit.pos.q;
                found =
                    charrootdyn_detectCharClimbableWall(c + 0xE50, 100.0f, radius, &u.wall.hit, 2,
                                                        &u.wall.p, pos, 0.5f, 0.0f, finder) != 0;
            }
            if (found) {
                if (0.1f < *(float *)(c + 0xE88)) {
                    charrootdyn_getUpperEdgeEffectiveHeight(c + 0xE50, c, c + 0xE60,
                                                            *(float *)(c + 0x3E4), radius + radius);
                } else {
                    *(float *)(c + 0xEE8) = 0.0f;
                }
                *(float *)(c + 0xE88) += 0.3f;
                charrootdyn_setVColFindFlag(c, c + 0xE90, *(float *)(c + 0xE8C));
            }
        }
        if (((*(unsigned int *)(def + 0x68) >> 22) & 1) && collide != 0) {
            if (charrootdyn_getLandingSurface(&u.probe, finder, &r, &r,
                                              -*(float *)(c + 0x394) - *(float *)(c + 0x3D8)) ==
                0) {
                *(char *)(c + 0x35C) = 1;
            }
        }
    } else {
    unparent:
        *(char *)(c + 0x531) = 1;
    }
    if ((*(unsigned int *)(def + 0x68) >> 22) & 1) {
        if (charrootdyn_getLandingSurface(&m, finder, pos, pos, -move[1] - *(float *)(c + 0x3E4)) !=
            0) {
            charrootdyn_setHColFindStatus(c, &m, 0.0f);
            charrootdyn_getNipPlaneStatus(c + 0xFD0, c, &m);
        }
    }
    if ((*(unsigned int *)(def + 0x68) >> 24) & 1) {
        charrootdyn_getWaterStatus(c, &foot, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4,
                                   finder, pos, -*(float *)(c + 0x3DC));
    }
    charrootdyn_getvelocity(c + 0x30, pos, prev, dt2);
}
