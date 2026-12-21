/* MANAGER motion root dynamics XZ-fit group (src/xff/MANAGER/xzfit.c): the
 * motrootdyn_startxz / motrootdyn_startxzfit states, their transitions from
 * xz, falldown, edgepoint, parentpointxzfit and pendulum, and the xzfit
 * per-frame step. */
#include "manager/xzfit.h"

extern int DldSysUndefSymbol;
extern s128 ZeroVector;
extern Vec4 ZeroPoint;
extern VecF XUnitVector;
extern void GetGeometryPointerPosition(void *, void *);
extern char *GetCharacterClass(void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void ParentLayoutObj(void *, void *);
extern void ForceUnparentLayoutObj(void *);
extern void UnlinkSecureParentInfo(void *);
extern void LinkSecureParentInfoByGP(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void SetCharacterClassRootQuaternion(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void UpdateLayoutClassParentGeometry(char *, int, int);
extern void GetGeometryPointerQuatPos(void *, void *);
extern void GetMatrixFromQuatPos(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, int, void *);
extern void charrootdyn_updateCharacterClassParentGeometry(void *, void *, void *);
extern void charrootdyn_parentpointxzfitstab(char *, int, int);
extern int charrootdyn_findLocalYGeometryPoint(void *, void *, void *, void *, float);
extern void charrootdyn_getLimitMode(void *, void *);
extern void charrootdyn_getForceNoLimitMode(void *, void *);
extern void charrootdyn_getNoLimitMode(void *, void *);
extern void charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(void *, void *, void *, void *, void *, float, float);
/* func_0006D2D0 calls the same function with its two floats before the last two pointers. */
extern void charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_Sl(void *, void *, void *, float, float, void *, void *)
    __asm__("charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit");
extern void charrootdyn_getLocalYGlobalXZOffsetFromParentGP(void *, void *, void *, void *, void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern int charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(void *, void *, void *, void *, float, float, void *, void *);
extern int charrootdyn_clipNoStopCollisionFinder(void *, void *, void *, void *);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern int charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, int, float);
extern int **GetAnimationClass(void);
extern void func_0006F488(int, int, float, int, float, float, int, float, int);

static inline void subVector(float *out, void *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

void motrootdyn_startxz(void *obj, char *ch)
{
    char *gp = ch + 0xF70;

    if (*(int *)(ch + 0xFBC) != 0) {
        float pos[4] __attribute__((aligned(16)));
        float *v;

        GetGeometryPointerPosition(pos, gp);
        v = (float *)(ch + 0x6D0);
        subVector(v, *(void **)(ch + 0x134), pos);
        *(int *)(ch + 0x6D0) = 0;
        *(int *)(ch + 0x6D8) = 0;
        ParentLayoutObj(obj, gp);
    } else if (*(int *)(ch + 0x124) != 0) {
        *(int *)(ch + 0x6D0) = 0;
        *(int *)(ch + 0x6D8) = 0;
    } else if (*(int *)(ch + 0xF3C) != 0) {
        ParentLayoutObj(obj, ch + 0xEF0);
    } else {
        ForceUnparentLayoutObj(obj);
    }
    *(s128 *)(ch + 0xAB0) = ZeroVector;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != (int *)DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

/* mode is a 128-bit scalar (the Vec4 the limit-mode getters fill): its address stays an ADDRESSOF through the first CSE pass, so &mode is rebuilt at every call instead of living in a saved register. The fitting call takes its two floats before the last two pointers, as in charrootdyn_parentpointxzfitstab. */
static void func_0006D2D0(void *obj, char *root)
{
    char g[0x50];
    int mode __attribute__((mode(TI)));
    char *gp = root + 0xC0;
    char *db = root + 0xE20;
    char *off = root + 0x6D0;
    char *pos = *(char **)(root + 0x134);
    char *q = *(char **)(root + 0x13C);
    unsigned int *flags;
    float lim;

    if (charrootdyn_findLocalYGeometryPoint(g, q, pos, db, *(float *)(root + 0xE34)) == 0)
        return;
    lim = *(float *)(root + 0x40C);
    ParentLayoutObj(obj, g);
    flags = (unsigned int *)dldResolve((unsigned int *)(*(char **)(root + 0x1C0) + 0xC));
    charrootdyn_getLimitMode(&mode, root);
    if (flags != 0) {
        if (*flags & 1)
            charrootdyn_getForceNoLimitMode(&mode, root);
        if ((*flags >> 1) & 1)
            charrootdyn_getNoLimitMode(&mode, root);
        if ((*flags >> 2) & 1) {
            int (*cb)(void *) = *(int (**)(void *))(root + 0xC30);

            if (cb != 0 && *(int *)(root + 0x124) != 0) {
                if (cb(gp) == 0)
                    charrootdyn_getForceNoLimitMode(&mode, root);
            }
        }
    }
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit_Sl(q, gp, db, lim, lim, q, &mode);
    SetLayoutClassRootQuaternion(root, q);
    charrootdyn_getLocalYGlobalXZOffsetFromParentGP(off, root + 0x6E0, q, pos, gp);
}

static inline void *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != (int *)DldSysUndefSymbol)
        return (void *)(t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3]);
    return 0;
}

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                         "lqc2 vf12, 0(%2)\n"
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
                         "sqc2 vf13, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void zeroVector(void *v)
{
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(v) : "memory");
}

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void subXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void subXYZW(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void dirY(void *out, void *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline void conjugate(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void rotateVector(void *out, void *q, void *v)
{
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
                         : : "r"(out), "r"(q), "r"(v) : "memory");
}

static inline void startxzfitCommon(char *c, Tmp *u)
{
    char *e;

    quatMul(c + 0x470, *(void **)(c + 0x13C), c + 0x490);
    ((Vec4 *)(c + 0xAB0))->q = ZeroVector;
    e = dldElem((unsigned int *)(*(char **)(c + 0x1C0) + 0xC));
    if (e != 0 && (*(unsigned int *)(e + 0x14) >> 1) & 1) {
        u->cm.f.x = *(float *)(e + 0x18);
        u->cm.f.y = *(float *)(e + 0x1C);
        u->cm.f.z = *(float *)(e + 0x20);
        u->cm.f.w = *(float *)(e + 0x24);
        u->cm.v.f = u->cm.f;
        ((Vec4 *)(c + 0xB40))->q = u->cm.v.q;
    } else {
        zeroVector(c + 0xB40);
    }
    *(int *)(c + 0xB50) = 0;
    UnlinkSecureParentInfo(c + 0xAC0);
    zeroVector(c + 0xB30);
}

/* Empty asms that read m at the end and p after ParentLayoutObj keep m in $s6 and cls+0xE20 in $s5 as in the Original. getCompleteFittingPlaneFromStabGPWithSlopeLimit is declared with its two floats before the last two pointers (the same registers under EABI), which gives the Original's argument setup order. */
void motrootdyn_startxzfit(void *m, char *cls)
{
    Vec4 plane;
    Vec4 pd;
    char mode[0x10];
    Vec4 pos;
    Vec4 t;
    Vec4 dy;
    Tmp u;
    int *h = (int *)(cls + 0x1C0);
    char *gp = cls + 0xC0;
    char *db = cls + 0xE20;
    Vec4 *q = *(Vec4 **)(cls + 0x13C);

    if (*(int *)(cls + 0xFBC) != 0) {
        float lim;
        ParentLayoutObj(m, cls + 0xF70);
        charrootdyn_getCompleteFittingYQFromYDir(q, GetGeometryPointerSurfacePlane(gp), q);
        lim = *(float *)(cls + 0x40C);
        charrootdyn_getNoLimitMode(mode, cls);
        charrootdyn_getCompleteFittingPlaneFromStabGPWithSlopeLimit(&plane, &pd, gp, db, lim, lim, q, mode);
        charrootdyn_getCompleteFittingYQFromYDir(q, &plane, q);
        SetCharacterClassRootQuaternion(cls, q);
        charrootdyn_getLocalOffsetFromParentGP(cls + 0x6D0, q, *(void **)(cls + 0x134), gp);
    } else if (*(int *)(cls + 0x124) != 0) {
        GetGeometryPointerPosition(&pos, gp);
        addXYZ(*(void **)(cls + 0x134), &pos, cls + 0x6D0);
        *(float *)(cls + 0x6D4) = GetPointDistanceFromPlane(GetGeometryPointerSurfacePlane(gp), *(void **)(cls + 0x134));
        { float z = 0.0f; *(float *)(cls + 0x6D8) = z; *(float *)(cls + 0x6D0) = z; }
        dirY(&dy, q);
        subXYZ(&t, *(void **)(cls + 0x134), &dy);
        if (charrootdyn_clipNoStopCollisionFinder(u.g, *(void **)(cls + 0x134), &t, db) != 0)
            CopyGeometryPointer(gp, u.g);
    } else if (*(int *)(cls + 0xF3C) != 0) {
        char *p = cls + 0xEF0;
        GetGeometryPointerPosition(&t, p);
        subXYZW(&dy, *(void **)(cls + 0x134), &t);
        charrootdyn_getCompleteFittingYQFromYDir(q, GetGeometryPointerSurfacePlane(p), q);
        { F4 *o = (F4 *)(cls + 0x6D0);
        conjugate(&u.r, q);
        rotateVector(o, &u.r, &dy);
        o->w = 0;
        { float y = o->y; if (!(y > 0.1f)) y = 0.1f; o->y = y; }
        }
        ParentLayoutObj(m, p);
        __asm__("" : : "r"(p));
    } else {
        charrootdyn_getRegularColFinderPosition(cls + 0x4C0, cls, q, *(void **)(cls + 0x134));
        charrootdyn_getCollisionDB(db, (char *)*(int *)(cls + 0xE38) + *(short *)(cls + 0x370) * 4, m, cls + 0x4C0, cls + 0x4D0, *h, *(float *)(cls + 0xE34));
        func_0006D2D0(m, cls);
    }
    startxzfitCommon(cls, &u);
    __asm__("" : : "r"(m));
}

static inline void dirX(VecF *out, VecF *q)
{
    register VecF *o asm("$7") = out;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(o), "r"(q) : "memory");
}

static inline int dirYQ(VecF *out, VecF *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline void dirZ(VecF *out, VecF *q)
{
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline int outerProduct(VecF *out, VecF *a, VecF *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize(VecF *out, VecF *v)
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
                         : : "r"(out), "r"(v) : "memory");
}

static inline float innerProductQ(VecF *a, VecF *b)
{
    float dot;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(dot) : "r"(a), "r"(b));
    return dot;
}

static inline void mulQuat(VecF *out, VecF *a, VecF *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void applyMatrixQ(VecF *out, VecF *m, VecF *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void *parentGeo(char *cls)
{
    if (*(int *)(cls + 0xFBC))
        return cls + 0xF70;
    if (*(int *)(cls + 0x124))
        return cls + 0xC0;
    if (*(int *)(cls + 0xF3C))
        return cls + 0xEF0;
    return 0;
}

static inline void setVec(VecF *v, float *a)
{
    v->f[0] = a[0];
    v->f[1] = a[1];
    v->f[2] = a[2];
    v->f[3] = 1.0f;
}

static inline void flip(VecF *out, VecF *q, float d)
{
    VecF r;

    if (d < 0.0f) {
        SetQuaternionByAxisRotateVWithNoRegularize(&r, -0x8000, &XUnitVector);
        mulQuat(out, q, &r);
    }
}

/* Picks the parent geometry (0xF70, 0xC0 or 0xEF0), puts the A80 offset through the geometry matrix into *134, and aligns the root quaternion so its local Y follows the surface plane, flipping 180 degrees about X when it faces away. */
void motrootdyn_parent_from_falldown(void *m, char *cls)
{
    VecF mat[4];
    VecF qp[2];
    VecF v;
    VecF dx;
    VecF q;
    VecF dz;
    VecF dy;
    void *g = 0;
    VecF *plane;

    g = parentGeo(cls);
    if (g == 0)
        return;
    UpdateLayoutClassParentGeometry(cls, 0, 0);
    GetGeometryPointerQuatPos(qp, g);
    GetMatrixFromQuatPos(mat, qp);
    setVec(&v, (float *)(cls + 0xA80));
    applyMatrixQ(*(VecF **)(cls + 0x134), mat, &v);
    plane = GetGeometryPointerSurfacePlane(g);
    dirX(&dx, *(VecF **)(cls + 0x13C));
    outerProduct(&v, &dx, plane);
    normalize(&v, &v);
    dirZ(&dz, *(VecF **)(cls + 0x13C));
    GetDifferencialQuaternionWithNoRegularize(&q, &v, &dz);
    mulQuat(&q, &q, *(VecF **)(cls + 0x13C));
    dirYQ(&dy, &q);
    flip(&q, &q, innerProductQ(&dy, plane));
    SetLayoutClassRootQuaternion(cls, &q);
}

static inline float innerProduct(void *a, void *b)
{
    register float r __asm__("$2");
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "lqc2 vf6, 0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b));
    {
        register float f __asm__("$f0") = r;
        __asm__ __volatile__("" : "+f"(f));
        return f;
    }
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void startxzfitCommonXz(char *c)
{
    char *e;

    quatMul(c + 0x470, *(void **)(c + 0x13C), c + 0x490);
    ((Vec4 *)(c + 0xAB0))->q = ZeroVector;
    e = dldElem((unsigned int *)(*(char **)(c + 0x1C0) + 0xC));
    if (e != 0 && (*(unsigned int *)(e + 0x14) >> 1) & 1) {
        Vec4 v;
        F4 f;
        f.x = *(float *)(e + 0x18);
        f.y = *(float *)(e + 0x1C);
        f.z = *(float *)(e + 0x20);
        f.w = *(float *)(e + 0x24);
        v.f = f;
        ((Vec4 *)(c + 0xB40))->q = v.q;
    } else {
        zeroVector(c + 0xB40);
    }
    *(int *)(c + 0xB50) = 0;
    UnlinkSecureParentInfo(c + 0xAC0);
    zeroVector(c + 0xB30);
}

/* Refreshes the parent geometry, parents the layout object to the character's F70 geometry when its surface plane matches the C0 one (|dot - 1| < 0.001), applies the limit-mode overrides from the dld flag word, fits the root quaternion, takes the parent offset, runs the shared startxzfit setup and clears the Y of the copied B30 offset. */
void motrootdyn_startxzfit_from_xz(void *m, char *cls)
{
    char mode[0x10];
    char *cc;
    unsigned int *e;
    

    charrootdyn_updateCharacterClassParentGeometry(cls, &ZeroPoint, cls + 0x6D0);
    cc = GetCharacterClass(m);
    if (*(int *)(cc + 0xFBC) != 0) {
        void *p0 = GetGeometryPointerSurfacePlane(cc + 0xC0);
        void *p1 = GetGeometryPointerSurfacePlane(cc + 0xF70);
        float d = ABS(innerProduct(p0, p1) - 1.0f);
        if (d < 0.001f)
            ParentLayoutObj(m, cc + 0xF70);
    }
    e = dldElem((unsigned int *)(*(char **)(cls + 0x1C0) + 0xC));
    charrootdyn_getLimitMode(mode, cls);
    if (e != 0) {
        if (*e & 1)
            charrootdyn_getForceNoLimitMode(mode, cls);
        if ((*e >> 1) & 1)
            charrootdyn_getNoLimitMode(mode, cls);
        if ((*e >> 2) & 1) {
            int (*cb)(void *) = *(int (**)(void *))(cls + 0xC30);
            if (cb != 0 && *(int *)(cls + 0x124) != 0 && cb(cls + 0xC0) == 0)
                charrootdyn_getForceNoLimitMode(mode, cls);
        }
    }
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(*(void **)(cls + 0x13C), cls + 0xC0, cls + 0xE20, *(void **)(cls + 0x13C), mode, *(float *)(cls + 0x40C), *(float *)(cls + 0x40C));
    SetLayoutClassRootQuaternion(cls, *(void **)(cls + 0x13C));
    charrootdyn_getLocalOffsetFromParentGP(cls + 0x6D0, *(void **)(cls + 0x13C), *(void **)(cls + 0x134), cls + 0xC0);
    startxzfitCommonXz(cls);
    ((Vec4 *)(cls + 0xB30))->q = ((Vec4 *)(cls + 0x6D0))->q;
    ((Vec4 *)(cls + 0xB30))->f.y = 0.0f;
    ((Vec4 *)(cls + 0x6D0))->f.z = ((Vec4 *)(cls + 0xB30))->f.y;
    ((Vec4 *)(cls + 0x6D0))->f.x = ((Vec4 *)(cls + 0xB30))->f.y;
}

/* Inverse of a rigid transform: transposed rotation, rotated negated translation. */
#define VU_INVERSE_MATRIX(dst, src) \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n" \
                         "vsubw.x vf25, vf0, vf0w\n" \
                         "vmulx.xyz vf28, vf24, vf25x\n" \
                         "vsub.w vf28, vf28, vf28\n" \
                         "lq $8, 0x0(%1)\n" \
                         "lq $9, 0x10(%1)\n" \
                         "lq $10, 0x20(%1)\n" \
                         "qmfc2.ni $11, vf0\n" \
                         "pextlw $12, $9, $8\n" \
                         "pextuw $13, $9, $8\n" \
                         "pextlw $14, $11, $10\n" \
                         "pextuw $15, $11, $10\n" \
                         "pcpyld $8, $14, $12\n" \
                         "pcpyud $9, $12, $14\n" \
                         "pcpyld $10, $15, $13\n" \
                         "pcpyud $11, $13, $15\n" \
                         "qmtc2.ni $8, vf24\n" \
                         "qmtc2.ni $9, vf25\n" \
                         "qmtc2.ni $10, vf26\n" \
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

static inline void quatPosToMatrix(Vec4 *m0, void *q0, void *p0)
{
    register Vec4 *m __asm__("$3") = m0;
    register void *q __asm__("$2") = q0;
    register void *p __asm__("$4") = p0;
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
                         : : "r"(m), "r"(p), "r"(q));
}

static inline void scaleXYZ(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline void applyMatrix(void *out, Vec4 *m, void *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static void func_0006DFD0(void *motion, char *c, void *p, void *gp)
{
    Vec4 v;
    F4 f;
    Vec4 inv[4];
    Vec4 mat[4];
    Vec4 pos;
    Vec4 off;
    char *e;

    func_0006D2D0(motion, c);
    quatMul(c + 0x470, *(void **)(c + 0x13C), c + 0x490);
    *(s128 *)(c + 0xAB0) = ZeroVector;
    e = dldElem((unsigned int *)(*(char **)(c + 0x1C0) + 0xC));
    if (e != 0 && (*(unsigned int *)(e + 0x14) >> 1) & 1) {
        f.x = *(float *)(e + 0x18);
        f.y = *(float *)(e + 0x1C);
        f.z = *(float *)(e + 0x20);
        f.w = *(float *)(e + 0x24);
        *(F4 *)&v = f;
        do {
            ((Vec4 *)(c + 0xB40))->q = v.q;
        } while (0);
    } else {
        zeroVector(c + 0xB40);
    }
    *(int *)(c + 0xB50) = 0;
    UnlinkSecureParentInfo(c + 0xAC0);
    zeroVector(c + 0xB30);
    quatPosToMatrix(mat, *(void **)(c + 0x13C), *(void **)(c + 0x134));
    VU_INVERSE_MATRIX(inv, mat);
    {
        Vec4 *pp = &pos;

        scaleXYZ(&off, GetGeometryPointerSurfacePlane(gp), 0.1f);
        GetGeometryPointerPosition(pp, gp);
        addXYZ(pp, pp, &off);
        applyMatrix(c + 0xB40, inv, pp);
    }
    __asm__("" : "+r"(c));
    {
        char *s = c + 0xAC0;

        *(float *)(c + 0xB4C) = 0.05f;
        __asm__ __volatile__("" : : : "memory");
        UnlinkSecureParentInfo(s);
        LinkSecureParentInfoByGP(s, gp);
    }
}

static inline float vecDot(float *a, float *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

void motrootdyn_changehcol_from_xz(void *obj)
{
    char *c = GetCharacterClass(obj);
    float *a;
    float *b;
    float d;

    if (*(int *)(c + 0xFBC) != 0) {
        a = GetGeometryPointerSurfacePlane(c + 0xC0);
        b = GetGeometryPointerSurfacePlane(c + 0xF70);
        d = ABS(vecDot(a, b) - 1.0f);
        if (d < 0.001f) {
            ParentLayoutObj(obj, c + 0xF70);
        }
    }
}

void motrootdyn_startxzfit_common(void *motion, char *c)
{
    char *e;

    quatMul(c + 0x470, *(void **)(c + 0x13C), c + 0x490);
    *(s128 *)(c + 0xAB0) = ZeroVector;
    e = dldElem((unsigned int *)(*(char **)(c + 0x1C0) + 0xC));
    if (e != 0 && (*(unsigned int *)(e + 0x14) >> 1) & 1) {
        Vec4 v;
        F4 f;
        f.x = *(float *)(e + 0x18);
        f.y = *(float *)(e + 0x1C);
        f.z = *(float *)(e + 0x20);
        f.w = *(float *)(e + 0x24);
        v.f = f;
        ((Vec4 *)(c + 0xB40))->q = v.q;
    } else {
        zeroVector(c + 0xB40);
    }
    *(int *)(c + 0xB50) = 0;
    UnlinkSecureParentInfo(c + 0xAC0);
    zeroVector(c + 0xB30);
}

void motrootdyn_startxzfit_from_falldown(int arg0, int arg1, int arg2)
{
    ((void (*)())motrootdyn_parent_from_falldown)();
    ((void (*)(int, int, int))motrootdyn_startxzfit)(arg0, arg1, arg2);
}

void motrootdyn_startxzfit_from_edgepoint(void *m, char *c, void *p)
{
    char g[0x40] __attribute__((aligned(16)));
    CopyGeometryPointer(g, c + 0xC0);
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, c + 0x6D0);
    func_0006DFD0(m, c, p, g);
}

void motrootdyn_startxzfit_from_parentpointxzfit(void *m, char *c, void *p)
{
    char g[0x40] __attribute__((aligned(16)));
    CopyGeometryPointer(g, c + 0xC0);
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, c + 0x6D0);
    charrootdyn_parentpointxzfitstab(c, *(int *)(c + 0x1C4), 0);
    func_0006DFD0(m, c, p, g);
}

void motrootdyn_startxzfit_from_pendulum(void *m, char *c, void *p)
{
    char g[0x40] __attribute__((aligned(16)));
    CopyGeometryPointer(g, c + 0xC0);
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, c + 0xC10);
    func_0006DFD0(m, c, p, g);
}

void xzfit(int a, int b, float f0, int c, float f1, float f2, int d, float f3, int e)
{
    unsigned int *h = (unsigned int *)(*GetAnimationClass() + 3);
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *dyn = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
    func_0006F488(a, b, f0, c, f1, f2, d, f3, e);
}
