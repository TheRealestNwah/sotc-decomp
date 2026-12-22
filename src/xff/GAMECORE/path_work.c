/* User path work: passage list building over the four path tables, node search, attainment setters and
 * event lines. */
#include "gamecore/path_work.h"
#include "vu0.h"

#define W(type, o) (*(type *)(w + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))

typedef struct {
    char pad[0x134];
    Vec4 *pos;
} LayoutClass;

typedef struct {
    char pad0[0x2EC];
    int x2EC[4];
} GcGlobalVar;

/* Stores through these keep the Original's order. */
typedef union { short s; unsigned int i; } SU;
typedef union { short s; int i; u128 q; } U;

extern char gcGlobalVar[];
extern Vec4 ZeroVector;
extern Vec4 YUnitVector;
extern PathGlobals B_001A03E0;
extern int B_001A03E4;
extern Node B_001A03E8[];
extern PathSet B_001A57E8[];
extern char *B_001A5A4C;

/* One-word statics at 0x1812C4..0x1812F0, in the Original's order. */
extern const int RO_001812C4;
static const int RO_001812D0 = 0x7FFFFFFF;
static const int RO_001812D4 = 0xFFFFFFFF;
extern const float RO_001812D8;
extern const float RO_001812DC;
extern const float RO_001812E0;
extern const float RO_001812E4;
extern float RO_001812E8;
extern const float RO_001812EC;
extern const float RO_001812F0;

extern int memcmp(const void *, const void *, unsigned int);
extern void InitTwoWayLink(void *, void *);
extern int DeleteTwoWayLink(void *);
extern void AddTwoWayLinkNext(void *, void *);
extern char *GetCharacterClass(int);
extern char *GetLayoutClass(void *);
extern int GetStageAreaNumberByPos(void *);
extern int SCRGetFirstObj(void *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void iosUnitMatrix(Vec4 *);
extern float iosGetCosf(float);
extern float iosGetATan2fExact(float, float);
extern float iosGetRandom(void);
extern void StabilizeToYRotQuaternion(void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, void *, int, int, int, int);
extern void ReconstructCollisionEdgeLinkDBVWallFinder(int, void *);
extern int ClipEdgeLinkDBFinder(ClipHit *, void *, void *, int, float);
extern float CalcDistancePointAnd2Point(void *, void *, void *);
extern char *getSCRDataCtrlWork(int);
extern int _getStopCtrlModeBaseMoveWork(char *);
extern Point *getPointData(void *, int);
extern Line *getLineData(void *, int);
extern unsigned short *getConnectLineArray(void *, int);
extern char *getRootPointData(void *, int);
extern void *getGoalPointData(void *, int);
extern void *getSubPointData(void *, int);
extern void *getChildGoalPointIdxArray(void *, int);
extern void *getChildSubPointIdxArray(void *, int);
extern char *getDeadPointData(void *, int);

static void func_000F4148(PathWork *w);
static int func_000F46B8(char *w);
static int func_000F4AC0(char *w, int owner);
static int func_000F4F18(PathWork *g);
static void func_000F5230(PathWork *g, int flag);
static int func_000F56B8(char *w, int startIdx, int startArea, int goalIdx, int goalArea);
static void func_000F5D30(char *w);
static int func_000F6228(char *a);
static void func_000F6418(char *a0, NodeList *list, int a2, int a3, int t0, int t1, float f);
static int func_000F69B8(char *w, char *chara, char *lay);
static int func_000F7630(PathWork *o);
static void func_000F7908(PathWork *g, int obj);
static int chkAttainExecColumn(char *w0, float *pos0, char *cam0, char *src);
static int func_000FA168(char *obj0, int a1, int a2, s128 *src, int t0);
static void func_000FA1D0(PathWork *w, int a1, int a2, int a3);
static void func_000FA2C0(char *pa0);
static void func_000FA2D8(char *cam0, int a10, int a20, int a3, int *cntA0, int *cntB0, int *cntC, int *cnt0, int *flag0, char *vb0, char *va0, float *best0);
static int func_000FA500(void *a, void *b, void *c, Line *p, void *d);
static int func_000FA588(void *a, void *b, void *c, Line *p, void *d);
static int func_000FA610(void *a, void *b, void *c, float max);
static int func_000FA658(void *w, void *pos, int b, int area);
static int func_000FA720(void *w, int x, int y, int a, int b);
static int func_000FA7E0(PathWork *g, int base, int id);
static int func_000FA870(char *w, int point, int area, s128 *pos, int mode, int check, int back, int *tries);
static int func_000FAC10(char *w, void *from, void *to);
static int func_000FACB0(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1);
static int func_000FACE0(char *p, void *a, void *b);
static int func_000FAD10(char *w, void *from, void *to);
static int func_000FAD88(char *p, void *a, void *b);
static int func_000FADD0(void *surface);
static void *func_000FAEC8(PathWork *g);
static int func_000FAF18(PathWork *g, int unused, int idx, int id, float maxDot, float *outDot, int *outIdx, int *outId);
static int func_000FB160(char *p);
static int func_000FB190(int a);
static inline float sqrtF(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* The table of area id in the set of this work's type. */
static inline PathE *findPathE(char *w, int id)
{
    PathSet *s = &B_001A57E8[W(int, 0x3C50)];
    int i;

    for (i = 0; i < s->n; i++) {
        if (id == *(int *)(s->e[i].data + 0x1C))
            return &s->e[i];
    }
    return 0;
}

static inline Point *ptByArea(char *w, int idx, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getPointData(e->points, idx);
    return 0;
}

static inline Line *lnByArea(char *w, int idx, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getLineData(e->lines, idx);
    return 0;
}

static inline unsigned short *clByArea(char *w, int idx, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getConnectLineArray(e->points, idx);
    return 0;
}

/* Passage i, within the array. */
static inline Passage *passSlot(PathWork *w, int i) { return i < 20 ? &w->pass[i] : 0; }
/* Passage i, within the array and the list. */
static inline Passage *passAt(PathWork *w, int i) { return i < 20 && (unsigned int)i < w->count ? &w->pass[i] : 0; }
/* Passage k of the list. */
static inline Passage *listAt(PathWork *w, unsigned int k) { return k < w->count ? &w->pass[k] : 0; }

/* Unit quaternion's local Z axis. */
static inline void quatAxisZ(void *out, void *q)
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

/* |a.xyz - b.xyz|; unlike vu0.h there is no distance helper to share. */
static inline float vecDist(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

/* The transpose-based inverse of a rotation and translation; the Original keeps its temporaries in $8-$15. */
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
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void createUserPathWork(int owner, PathWork *work, int idx, float x, float z)
{
    float r;

    work->coliGroup = &((GcGlobalVar *)gcGlobalVar)->x2EC[work->type = idx];
    work->sortCount = 0;
    work->lastSortCount = 0;
    work->callBack = 0;
    work->callBackArg = 0;
    work->createTemp = 0;
    InitTwoWayLink(work->link, &work->linked);
    work->linked = 0;
    resetUserPathWork(owner, work);
    setPassageRangeData(work, x, z);
    setAttainRangeData(work, ZeroVector.f, 0.0f, 0.0f, 0.0f, 0.0f);
    setRouteMinAngle(work, 0.0f);
    setSearchRouteMaxAngle(work, 3.14159251f);
    setReductionCosUserPathWork(work, 3.14159251f);
    r = *(float *)&RO_001812D0;
    do {
        setSelfColAndNearMinDist(work, 0, r);
        setSearchRadius(work, sqrtF(r));
        setSearchPointMax(work, 0x380);
    } while (0);
    setStabilizeYPathWork(work, 0);
    setRayByRealColPathWork(work, 0);
    setPassageWideRayPathWork(work, 0);
    setAngleStabilizeYPathWork(work, 0);
    setExecRayChkPathWork(work, 1);
    setPathRayWideParam(work, 0, *(float *)&RO_001812D4);
    setForceRouteAttrPathWork(work, 0);
    setRouteColCheckPathWork(work, 1);
    setRouteLockPathWork(work, 0);
    setPlayerWayColCheckPathWork(work, 0);
    setFollowModePathWork(work, 0);
    setRealColJudgeFunc(work, 0);
}

/* Compiled with -fno-strict-aliasing, which lets the 0x10 quad store follow
 * the 0x400 and 0x418 stores as in the Original. Pinning lst (w+0x2038) to s4
 * and oa/ob to s3/s2 fixes the retry loop's s4/s5 swap. Setting tries before
 * the execPointListSort call fixes that call's delay slot. */
void updateUserPathWork(int owner, char *w)
{
    char *cls = GetCharacterClass(owner);
    int pa, pb;

    W(int, 0x400) = 0;
    W(int, 0x418) = 0;
    W(Vec4, 0x10).q = W(u128, 0x0);
    W(int, 0x42C) = -1;
    W(int, 0x430) = -1;
    W(Vec4, 0x0).q = *(u128 *)*(int *)(cls + 0x134);
    quatAxisZ(w + 0x20, *(void **)(cls + 0x13C));
    W(int, 0x3AC) = W(int, 0x3A8);
    W(int, 0x3A8) = GetStageAreaNumberByPos(w);
    setDataHeaderFromAreaIdx(w);
    if (!func_000F6228(w)) {
        W(int, 0x80) = -1;
        W(int, 0x84) = -1;
        W(int, 0x41C) = -1;
        W(int, 0x420) = -1;
        W(int, 0x424) = -1;
        W(int, 0x428) = -1;
        W(int, 0x42C) = -1;
        W(int, 0x430) = -1;
        W(int, 0x88) = -1;
        W(int, 0x8C) = -1;
        switch (W(int, 0x3A4)) {
        case 0:
            W(int, 0x408) = 0;
            func_000F46B8(w);
            break;
        case 1:
            resetPassageWork(w);
            break;
        }
    }
    execPointListSort(w, w + 0x434, w);
    {
        register int oa asm("$19") = W(int, 0x41C);
        register int ob asm("$18") = W(int, 0x420);
        getNearPoint(w, 0, &W(int, 0x41C), &W(int, 0x420), w + 0x434, w, W(int, 0x39C) == 0, 0);
        if (oa != -1 && ob != -1 && W(int, 0x41C) != oa && W(int, 0x420) != ob
            && func_000FA870(w, oa, ob, w, 0, 1, 0, 0)) {
            void *p = getPointDataByAreaIdx(w, W(int, 0x41C), W(int, 0x420));
            void *q = getPointDataByAreaIdx(w, oa, ob);
            if (p != 0 && q != 0) {
                float d = vecDist(w, p) + 0.5f;
                if (vecDist(w, q) < d) {
                    W(int, 0x41C) = oa;
                    W(int, 0x420) = ob;
                }
            }
        }
    }
    if (W(int, 0x388) != W(int, 0x384)) {
        W(int, 0x408) = 0;
        func_000F46B8(w);
    }
    if (W(int, 0x94) != 0) {
        int id = W(int, 0x94);
        if (W(int, 0xA4) == 0) {
            W(int, 0x94) = 0;
            id = 0;
        }
        if (id != 0) {
            char *c2 = GetCharacterClass(id);
            Vec4 v;
            vu0_add4(v.f, *(void **)(c2 + 0x134), w + 0xD0);
            v.f[3] = 1.0f;
            if ((W(int, 0x3C50) != 1 || *(char *)(c2 + 0x10C0) != 0) && memcmp(w + 0x70, v.f, 0xC) != 0) {
                W(int, 0x90) = 1;
                W(u128, 0x60) = v.q;
                W(int, 0x410) = 0;
                W(int, 0x408) = 0;
            }
        }
    }
    if (W(int, 0x3A0) == 0 && W(int, 0x90) != 0) {
        char *tgt = w + 0x60;
        register char *lst asm("$20") = w + 0x2038;
        int tries;
        char *cp;
        tries = 0;
        execPointListSort(w, lst, tgt);
        for (;;) {
            if (getNearPoint(w, 0, &pa, &pb, lst, tgt, W(int, 0x39C) == 0, 1)) {
                if (pa == W(int, 0x80) && pb == W(int, 0x84)) {
                    cp = getPassageWork(w, W(int, 0x380) - 1);
                    if (cp != 0) {
                        if (memcmp(w + 0x70, cp, 0xC) == 0) {
                            int ok = 0;
                            char *ln = getLineDataByAreaIdx(w, *(short *)(cp + 0x16), *(int *)(cp + 0x1C));
                            if (W(int, 0x380) != 1 || ln == 0 || *(unsigned short *)(ln + 0xE) < 0x81
                                || func_000FA658(w, tgt, *(short *)(cp + 0x16), *(int *)(cp + 0x1C)))
                                ok = 1;
                            if (memcmp(w + 0xC0, w + 0xB0, 0xC) != 0 && W(int, 0xA8) != 0)
                                ok = 0;
                            if (ok) {
                                ((Vec4 *)cp)->q = W(u128, 0x60);
                                W(int, 0x90) = 0;
                            }
                        } else if (W(int, 0x384) == 0 && W(int, 0x3C50) == 1) {
                            ((Vec4 *)cp)->q = *(u128 *)tgt;
                            W(int, 0x90) = 0;
                        }
                    }
                } else {
                    unsigned int i;
                    for (i = 0; i < W(unsigned int, 0x380); i++) {
                        char *q = getPassageWork(w, i);
                        if (*(int *)(q + 0x10) != 0 && pa == *(short *)(q + 0x14) && pb == *(int *)(q + 0x1C)) {
                            W(int, 0x380) = i + 1;
                            func_000FA168(w, W(int, 0x80), W(int, 0x84), tgt, -1);
                            W(int, 0x90) = 0;
                            break;
                        }
                    }
                }
                break;
            }
            if (W(int, 0x414) == 0)
                break;
            if (tries == 0) {
                if (W(int, 0x414) == 1 && pathDetectCollision(w, w + 0x60, w, w + 0x60, getPathColiGroupByType(W(int, 0x3C50))))
                    W(int, 0x410) = 1;
                else if (W(int, 0x414) == 2 && pathDetectCollision2(w, w + 0x60, w, w + 0x60, getPathColiGroupByType(W(int, 0x3C50))))
                    W(int, 0x410) = 1;
                else
                    break;
            }
            tries++;
            if (tries >= 2)
                break;
        }
        W(int, 0x80) = pa;
        W(int, 0x84) = pb;
        W(u128, 0x70) = W(u128, 0x60);
    }
    if (W(int, 0x3A0) != W(int, 0x3A4)) {
        switch (W(int, 0x3A0)) {
        case 0:
            W(int, 0x408) = 0;
            func_000F46B8(w);
            break;
        case -1:
            W(int, 0x408) = 0;
            break;
        case 1:
            func_000F5D30(w);
            break;
        }
    }
    switch (W(int, 0x3A0)) {
    case 0:
        if (W(int, 0x90) != 0) {
            W(int, 0x408) = 0;
            if (!func_000F46B8(w))
                break;
        }
        if (W(int, 0x408) == 0)
            func_000F4AC0(w, owner);
        break;
    case 1:
        if (W(int, 0x40C) == 0) {
            if (W(int, 0x380) == 0)
                func_000F5D30(w);
            if (W(int, 0x40C) == 0)
                goto search;
        }
        if (!func_000FAC10(w, w, w + 0x70)) {
            W(int, 0x40C) = 0;
            W(int, 0x80) = -1;
            W(int, 0x84) = -1;
            resetPassageWork(w);
            func_000FA1D0(w, W(int, 0x88), W(int, 0x8C), -1);
            func_000FA2C0(w);
        } else {
            func_000F4AC0(w, owner);
        }
        if (W(int, 0x40C) == 0)
        search:
            func_000F4148(w);
        break;
    }
    if (W(int, 0x3A0) == 0)
        W(int, 0x90) = 0;
    if (W(int, 0x3A0) != -1) {
        char *pw = getPassageWork(w, 0);
        if (pw != 0) {
            while (func_000F69B8(w, cls, cls))
                ;
            if (W(int, 0x3A0) == 1 && W(int, 0x40C) != 0
                && (W(int, 0x380) == 0 || W(int, 0x80) == *(short *)(pw + 0x14))) {
                W(int, 0x40C) = 0;
                W(int, 0x80) = -1;
                W(int, 0x84) = -1;
                resetPassageWork(w);
                func_000FA1D0(w, *(short *)(pw + 0x14), *(int *)(pw + 0x1C), -1);
                func_000FA2C0(w);
            }
        }
    }
    W(int, 0x3A4) = W(int, 0x3A0);
    W(int, 0x388) = W(int, 0x384);
    W(u128, 0xC0) = W(u128, 0xB0);
}

typedef struct {
    s128 pos;
    float lo;
    float hi;
    float ang;
    float h;
} Range;

static inline void matMul(Vec4 *dst, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Classifies pos against the attain range at w+0x3E0, seen from the camera:
 * 1 in range, 5 in range but outside the angle, otherwise 0 outside the
 * angle, 3 too near, 2 too far, 4 above or below. */
int chkAttainExecOffsetData(char *w0, float *pos0, char *cam0, float *off0, char *src0, float ext)
{
    register char *w __asm__("$19") = w0;
    register float *pos __asm__("$21") = pos0;
    register char *cam __asm__("$18") = cam0;
    register float *off __asm__("$16") = off0;
    register char *src __asm__("$17") = src0;
    Vec4 m[4];
    Vec4 unit[4];
    Vec4 d;
    Vec4 c;
    Vec4 q;
    register Range *r __asm__("$20");
    Vec4 *qp;
    register float *cp __asm__("$2");
    register int flag __asm__("$2");
    register s128 tq __asm__("$3");
    register float lo __asm__("$f1");
    float far, len, y, ang;
    register Vec4 *mA __asm__("$2");
    register float *pp __asm__("$3");
    register int t0 __asm__("$8"), t1 __asm__("$9"), t2 __asm__("$10"), t3 __asm__("$11"), t4 __asm__("$12"), t5 __asm__("$13"), t6 __asm__("$14"), t7 __asm__("$15");

    r = (Range *)(w + 0x3E0);
    __asm__("" : "+r"(w), "+r"(pos), "+r"(cam), "+r"(off), "+r"(src));
    __asm__("" : "+r"(r));
    lo = r->lo;
    far = lo + (r->hi - lo);
    iosUnitMatrix(unit);
    tq = r->pos;
    unit[3].q = tq;
    cp = *(float **)(cam + 0x134);
    unit[3].f[3] = 1.0f;
    vu0_add4(c.f, cp, off);
    tq = *(s128 *)(src + 0x470);
    flag = *(int *)(w + 0xE8);
    c.f[3] = 1.0f;
    q.q = tq;
    if (flag != 0) {
        qp = &q;
        StabilizeToYRotQuaternion(qp);
    } else
        qp = &q;
    pp = c.f;
    mA = m;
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
                         : : "r"(mA), "r"(qp), "r"(pp));
    matMul(m, m, unit);
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%8)\n"
                         "sqc2 vf25, 0x10(%8)\n"
                         "sqc2 vf26, 0x20(%8)\n"
                         "sqc2 vf29, 0x30(%8)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(m) : "memory");
    pos[3] = 1.0f;
    vu0_apply(d.f, m, pos);
    y = d.f[1];
    d.f[1] = 0.0f;
    len = vu0_length3(d.f);
    vu0_scale3(d.f, d.f, 1.0f / len);
    ang = iosGetATan2fExact(d.f[0], d.f[2]);
    if (r->lo <= len && len <= far + ext && __builtin_fabsf(y) <= r->h) {
        if (__builtin_fabsf(ang) <= r->ang)
            return 1;
        return 5;
    }
    if (!(__builtin_fabsf(ang) <= r->ang))
        return 0;
    if (len < r->lo)
        return 3;
    if (far + ext < len)
        return 2;
    if (__builtin_fabsf(y) < r->h)
        return 4;
    return 0;
}

/* Collects every path point of the active area (B_001A57E8 table) within
   the squared radius at +0x3B8 of the given object, as 8-byte {index, area, squared distance}
   entries after the count in out[0], then selection-sorts them by distance. The VU distance
   temp and the swap temp share sp+0 in the original (a union here), and the point loop and the
   sort share one counter. */
void execPointListSort(char *obj, int *out, Vec4 *pos)
{
    PointEntry *entries = (PointEntry *)(out + 1);
    PathSet *table;
    float radius;
    float radiusSq;
    unsigned int n = 0;
    unsigned int i;
    int a;
    union { Vec4 v; PointEntry e; } u __attribute__((aligned(16)));

    table = &B_001A57E8[*(int *)(obj + 0x3C50)];
    radius = *(float *)(obj + 0x3B8);
    out[0] = 0;
    radiusSq = radius * radius;
    for (a = 0; a < table->n; a++) {
        int *list = (int *)table->e[a].points;
        int area = *(int *)(table->e[a].data + 0x1C);

        if (list != 0) {
            for (i = 0; i < (unsigned int)*list; i++) {
                void *p = getPointDataByAreaIdx(obj, i, area);
                float d;

                vu0_sub4(&u.v, pos, p);
                d = vu0_dot3(&u.v, &u.v);
                if (d <= radiusSq) {
                    entries[n].dist = d;
                    entries[n].point = i;
                    entries[n].area = area;
                    n++;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        unsigned int best = i;
        unsigned int j;

        for (j = i + 1; j < n; j++) {
            if (entries[j].dist < entries[best].dist)
                best = j;
        }
        u.e = entries[i];
        entries[i] = entries[best];
        entries[best] = u.e;
        out[0]++;
    }
}

/* getNearPoint: picks the nearest usable path point from a list. cnt, dist, area and point are plain locals whose addresses are passed on; arg6 and the loop counter sit on the stack only because the compiler ran out of saved registers and spilled them, so they must not be modelled as struct fields. The list entry is &e[i], computed in the loop, which the compiler turns into a pointer that it initialises after the loop's entry test. */
int getNearPoint(char *w, int mode, int *outArea, int *outPoint, PointList *list, Vec4 *pos, int arg6, int arg7)
{
  int cnt;
  float dist;
  int area;
  int point;
  unsigned int i;
  PointEntry *p;
  PointEntry *e;
  Vec4 *pt;
  float best;
  cnt = 0;
  area = -1;
  point = -1;
  e = list->e;
  best = RO_001812D8;
  *outArea = -1;
  *outPoint = -1;
  if (e != 0)
  {
    dist = best;
    for (i = 0; i < list->n; i++)
      {
      p = &e[i];
    {
      {
        if (func_000FA870(w, p->point, p->area, pos, mode, arg6, arg7, &cnt) == 0)
        {
          goto next;
        }
        pt = (Vec4 *)getPointDataByAreaIdx(w, p->point, p->area);
        if (arg7 != 0)
        {
          goto found;
        }
        if (func_000FAD88(w, pos, pt) == 0)
        {
          if ((mode == 1) && (((int (*)(char *, Vec4 *, int, int, float *, int *, int *, float))func_000FAF18)(w, pos, p->point, p->area, &dist, &area, &point, *((float *) (w + 0x3B4))) != 0))
          {
            goto found;
          }
          if (mode != 0)
          {
            goto unset;
          }
          found:
          *outArea = p->point;

          *outPoint = p->area;
          return 1;
        }
        if (mode != 0)
        {
          goto unset;
        }
        if (pt == 0)
        {
          goto next;
        }
        if (best == RO_001812D8)
        {
          area = p->point;
          point = p->area;
          best = vecDist(pt, pos);
          goto next;
        }
        if ((best + (*((float *) (w + 0x3C0)))) < vecDist(pt, pos))
        {
          *outArea = area;
          *outPoint = point;
          return 1;
        }
        goto next;
        unset:
        if ((area == (-1)) || (point == (-1)))
        {
          area = p->point;
          point = p->area;
        }

        next:
        if ((*((int *) (w + 0x3BC))) <= cnt)
        {
          break;
        }
      }

      }
    }

    if (best != RO_001812D8)
    {
      done:
      *outArea = area;

      *outPoint = point;
      return 1;
    }
  }
  if (mode == 1)
  {
    if ((area != (-1)) && (point != (-1)))
    {
      do { } while (0);
      *outArea = area;
      *outPoint = point;
      return 1;
    }
    return 0;
  }
  return 0;
}

static inline float distXZ(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline int passPoint(PathWork *w, int i)
{
    if ((unsigned int)i >= w->count)
        return -1;
    return w->pass[i].point;
}

static inline int passArea(PathWork *w, int i)
{
    if ((unsigned int)i >= w->count)
        return -1;
    return w->pass[i].area;
}

static inline int addPass(PathWork *w, Vec4 *pos, int point, int area, int line)
{
    if (w->count < 0x13) {
        Passage *e = passSlot(w, w->count);
        e->pos.q = pos->q;
        e->point = point;
        e->area = area;
        e->line = line;
        e->last = 0;
        e->x18 = 0;
        e->x1A = 1;
        w->count++;
        return 1;
    }
    return 0;
}

static inline int otherEnd(Line *line, int cur)
{
    if (cur == line->to)
        return line->from;
    return line->to;
}

/* Extends the character's path by one step: from the last point it collects the reachable neighbours of the highest rank (chosen by turn angle), picks one of them at random and appends it. The candidate lists are variable-length arrays sized by a constant int, so the stack pointer moves; the loop is written with goto because the Original keeps its test at the bottom without a copy at the entry. */
static void func_000F4148(PathWork *w)
{
    Vec4 from;
    char geom[0x50] __attribute__((aligned(16)));
    int flag;
    float best;
    unsigned int found = 0;
    int link;
    int prev = -1;
    int points[RO_001812C4];
    int lines[RO_001812C4];
    int areas[RO_001812C4];
    int prevArea;
    int cur;
    int curArea;
    unsigned short rank;
    unsigned int i;
    unsigned short *list;
    Point *pt;
    Point *lp;

    if (w->count == 0)
        goto out;
    if (w->type != 2 && w->type != 3 && w->routeColCheck != 0) {
        Vec4 *to = (Vec4 *)passAt(w, 0);
        int group = getPathColiGroupByType(w->type);

        if (func_000FACB0(geom, w, to, group, func_000FAEC8(w), pathJudgeFunc) != 0) {
            func_000F5D30(w);
            goto out;
        }
    }
    if (w->type == 1 || w->type == 3) {
        if (w->count >= 2)
            goto out;
        if (w->count == 1 && distXZ(&w->pass[0], w) >= 45.0f) {
            __asm__("");
            goto out;
        }
    } else if (w->count >= 3) {
        goto out;
    }
    if (w->count >= 2) {
        prev = passPoint(w, w->count - 2);
        prevArea = passArea(w, w->count - 2);
        if (prev >= 0)
            from.q = getPointDataByAreaIdx(w, prev, prevArea)->pos.q;
    } else {
        from.q = w->pos.q;
    }
    cur = passPoint(w, w->count - 1);
    curArea = passArea(w, w->count - 1);
    if (cur < 0)
        goto out;
    if (curArea < 0)
        goto out;
    rank = 0;
    pt = getPointDataByAreaIdx(w, cur, curArea);
    list = getConnectLineArrayByAreaIdx(w, cur, curArea);
    flag = 0;
    best = RO_001812DC;
    i = 0;
    goto test;
next:
    {
        Line *line = getLineDataByAreaIdx(w, list[i], curArea);
        int other;

        if (w->forceRouteAttr == 0 && (line->flags & 2) == 0)
            goto skip;
        if ((line->flags & 4) != 0)
            goto skip;
        if (line->prio < rank)
            goto skip;
        if (prev == line->from)
            goto skip;
        if (prev == line->to)
            goto skip;
        if (!((cur == line->to && (line->flags & 0x20) == 0) || (cur == line->from && (line->flags & 0x40) == 0)))
            goto skip;
        other = otherEnd(line, cur);
        if (rank < line->prio) {
            rank = line->prio;
            found = 0;
            flag = 0;
        }
        func_000FA2D8(w, other, curArea, list[i], points, lines, areas, &found, &flag, pt, &from, &best);
    }
skip:
    i++;
test:
    if (i < pt->lineCount)
        goto next;
    if (getConnectPointData(w, pt->linkArea, pt->linkId, &link) != 0)
        func_000FA2D8(w, link, pt->linkArea, -1, points, lines, areas, &found, &flag, pt, &from, &best);
    if (found != 0) {
        unsigned int k = (int)(iosGetRandom() * found);
        int point;
        int line;
        int area;

        if (k >= found)
            k = found - 1;
        point = points[k];
        area = areas[k];
        line = lines[k];
        lp = getPointDataByAreaIdx(w, point, area);
        if (lp == 0)
            goto out;
        if (addPass(w, &lp->pos, point, area, line) == 0)
            goto out;
        passAt(w, w->count - 1)->last = 1;
    } else if (w->count == 0) {
        func_000F5D30(w);
    }
out:;
}

static inline int addPassage(char *w, int a1, int a2, s128 *src, int t0)
{
    int ok = 0;
    int n = W(int, 0x380);

    if ((unsigned)n < 0x13) {
        Passage *e;
        if (n < 0x14)
            e = (Passage *)(w + (n << 5) + 0x100);
        else
            e = 0;
        e->pos.q = *src;
        e->point = a1;
        e->area = a2;
        e->last = 0;
        e->line = t0;
        e->x18 = 0;
        e->x1A = 1;
        ok = 1;
        W(int, 0x380)++;
    }
    return ok;
}

static int func_000F46B8(char *w)
{
    int fresh = 0;
    int found = 0;
    int tried = 0;
    int miss = 0;
    int moved = 0;
    int flag = 0;
    s128 *p;
    int a, b;

    if (W(int, 0x400) != 0)
        return W(int, 0x404);
    W(int, 0x400) = 1;
    W(int, 0x380) = 0;
    if (W(int, 0x384) != 0)
        fresh = func_000FAC10(w, w, w + 0x70) == 0;
    if (W(int, 0x80) != -1 && W(int, 0x84) != -1) {
        p = (s128 *)getPointDataByAreaIdx(w, W(int, 0x80), W(int, 0x84));
        if (W(int, 0x3C50) == 1)
            { unsigned int t = *(unsigned short *)((char *)p + 0x1E); flag = t & 1; }
        miss = func_000FAC10(w, w, p) == 0;
        a = W(int, 0x41C);
        if (W(int, 0x41C) != -1) {
            b = W(int, 0x420);
            if (b != -1) {
                s128 *q = (s128 *)getPointDataByAreaIdx(w, a, b);
                if (q != 0 && addPassage(w, a, b, q, -1))
                    passAt((PathWork *)w, W(int, 0x380) - 1)->last = 1;
                tried = 1;
                found = func_000F4F18((PathWork *)w) != 0;
            }
        }
    }
    if (tried && !found) {
        W(int, 0x380) = 0;
        W(int, 0x404) = 0;
        return 0;
    }
    if (found)
        moved = func_000FA720(w, W(int, 0x41C), W(int, 0x420), W(int, 0x80), W(int, 0x84));
    if (moved == 0) {
        if (fresh && !flag) {
            W(int, 0x380) = 0;
            addPassage(w, W(int, 0x80), W(int, 0x84), (s128 *)(w + 0x70), -1);
            W(int, 0x40) = -1;
            W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
            W(int, 0x404) = 1;
            return 1;
        }
        if (miss) {
            a = W(int, 0x80);
            b = W(int, 0x84);
            W(int, 0x380) = 0;
            {
            s128 *q = (s128 *)getPointDataByAreaIdx(w, a, b);
            if (q != 0 && addPassage(w, a, b, q, -1))
                passAt((PathWork *)w, W(int, 0x380) - 1)->last = 1;
            }
            W(int, 0x40) = -1;
            W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
            addPassage(w, W(int, 0x80), W(int, 0x84), (s128 *)(w + 0x70), -1);
            W(int, 0x404) = 1;
            return 1;
        }
    }
    if (found) {
        W(int, 0x40) = -1;
        W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
        W(int, 0x404) = 1;
        return 1;
    }
fail0:
    W(int, 0x380) = 0;
    W(int, 0x404) = 0;
    return 0;
}

static inline void setPassage(Passage *e, s128 *q, int area, int line, int idx, int flag)
{
    e->point = area;
    e->area = line;
    e->line = idx;
    e->pos.q = *q;
    e->last = 0;
    e->x18 = 0;
    e->x1A = flag;
}

/* Path passage update: picks the next passage entry, restarting the search (func_000F46B8) when the current one is blocked. The empty asm before `goto redo` keeps the Original's separate jump; the one after func_000F7908 keeps its two calls from merging. */
static int func_000F4AC0(char *w, int owner)
{
    s128 pos;
    Passage *e;
    unsigned int n = W(int, 0x380);

    if (n == 0) {
        if (!func_000F46B8(w))
            return 0;
        n = W(int, 0x380);
        if (n == 0)
            return 0;
    }
    if (W(int, 0x39C) != 0) {
        if (n < 2)
            goto end1;
        *passAt((PathWork *)w, 0) = *passAt((PathWork *)w, n - 1);
        W(int, 0x380) = 1;
        goto ret1;
    }
    if (W(int, 0x400) == 0) {
        e = (unsigned)W(int, 0x400) < n ? (Passage *)(w + 0x100) : 0;
        if (e == 0)
            return 0;
        if ((e->last != 0 && func_000FAD10(w, w, e)) || func_000FACE0(w, w, e))
            goto redo;
        if (W(int, 0x3C50) == 1 && W(int, 0x384) != 0) {
            if (!func_000FAC10(w, w, w + 0x70)) {
                __asm__("");
                goto redo;
            }
        }
        if (W(int, 0x41C) != -1 && e->point != -1 && W(int, 0x41C) != e->point) {
            if (func_000F56B8(w, W(int, 0x41C), W(int, 0x420), e->point, e->area)) {
                Node *tbl = B_001A03E8;
                int found = 0;
                int i = func_000FA7E0(w, e->point, e->area);

                while (i != tbl[i].parent) {
                    Line *l = getLineDataByAreaIdx(w, tbl[i].line, tbl[i].area);
                    if (l != 0 && l->prio > 0x80) {
                        if (tbl[i].line != e->line) {
                            found = 1;
                            break;
                        }
                        if (tbl[i].parent == tbl[tbl[i].parent].parent)
                            break;
                    }
                    i = tbl[i].parent;
                }
                if (found) {
                redo:
                    if (!func_000F46B8(w))
                        return 0;
                }
            }
        }
        n = W(int, 0x380);
    }
    if (n == 1) {
        if (memcmp(w + 0x70, w + 0x100, 0xC) == 0) {
            func_000F7908(w, owner);
        ret1:
            __asm__("");
            return 1;
        }
        n = W(int, 0x380);
    }
    if (n == 0)
        goto ret0;
    if (memcmp(w + 0x70, w + (n << 5) + 0xE0, 0xC) != 0)
        func_000F4F18((PathWork *)w);
    func_000F5230(w, W(int, 0x3C50) == 1);
    if (W(int, 0x3C50) == 1) {
    if (W(int, 0x3A0) == 0 && W(unsigned int, 0x380) < 4 && W(unsigned int, 0x380) >= 2) {
        Passage *a = passAt((PathWork *)w, W(int, 0x3A0));
        Passage *b = passAt((PathWork *)w, 1);

        if (pathDetectCollision2(w, &pos, a, b, getPathColiGroupByType(1))) {
            if (!func_000FACE0(w, w, &pos)) {
                Passage *d = (Passage *)(w + 0x100);
                setPassage(d, &pos, a->point, a->area, -1, 1);
                W(int, 0x380) = 1;
                W(s128, 0x60) = pos;
                W(s128, 0x70) = pos;
                W(int, 0x80) = a->point;
                W(int, 0x84) = a->area;
                if (W(int, 0xE0) == 0) {
                    char *cls = GetCharacterClass(owner);
                    if (*(int *)(cls + 0x750) != _getStopCtrlModeBaseMoveWork(getSCRDataCtrlWork(owner) + 0x3D10) && W(int, 0x380) != 0)
                        ((Passage *)getPassageWork(w, 0))->x18 = 1;
                }
            }
        }
        func_000F5230(w, 0);
    }
    func_000F7908(w, owner);
    }
end1:
    return 1;
ret0:
    return 0;
}

static inline void initWay(Passage *w, u128 *pos, int area, int idx, int link)
{
    w->pos.q = *pos;
    w->point = area;
    w->area = idx;
    w->line = link;
    w->last = 0;
    w->x18 = 0;
    w->x1A = 1;
}

static inline int setWay(PathWork *g, int k, u128 *pos, int area, int idx, int link)
{
    if (k < 20) {
        initWay(passSlot(g, k), pos, area, idx, link);
        return 1;
    }
    return 0;
}

/* Appends the path from the current point to the goal onto the way list: walks the parent chain from
 * the goal's node to count its depth (giving up past the group's max), then fills the free way slots back
 * to front from the chain, and appends the goal position itself when the last way is the goal point.
 * Without -fno-strict-aliasing the short and int stores in initWay are
 * ordered apart. */
static int func_000F4F18(PathWork *g)
{
    Node *nodes = B_001A03E8;
    PathSet *gr = &((PathSet *)((char *)B_001A03E8 + 0x5400))[g->type];
    int no;
    int depth;
    int cnt;
    int rem;
    int k;
    int area;
    int idx;
    int link;
    u128 *p;
    Passage *w;

    if (g->appending != 0)
        return 1;
    g->appending = 1;
    if (g->count == 0)
        return 0;
    if (g->count >= 20)
        return 0;
    if (func_000F56B8(g, g->pass[g->count - 1].point, g->pass[g->count - 1].area, g->goalPoint, g->goalArea) == 0) {
        g->count = 0;
        return 0;
    }
    depth = 0;
    no = func_000FA7E0(g, g->goalPoint, g->goalArea);
    rem = 20 - g->count;
    while (no != nodes[no].parent) {
        depth++;
        no = nodes[no].parent;
        if (gr->max < depth)
            return 0;
    }
    area = g->goalPoint;
    cnt = depth;
    depth--;
    idx = g->goalArea;
    no = func_000FA7E0(g, area, idx);
    for (; depth >= 0; depth--) {
        if (depth < rem) {
            k = g->count + depth;
            link = nodes[no].line;
            p = (u128 *)getPointDataByAreaIdx(g, area, idx);
            if (p != 0 && setWay(g, k, p, area, idx, link))
                g->pass[k].last = 1;
        }
        no = nodes[no].parent;
        area = nodes[no].point;
        idx = nodes[no].area;
    }
    if (cnt > 0) {
        g->count += cnt;
        if (g->count >= 20)
            g->count = 20;
    }
    if (g->count < 19 && g->goalPoint == g->pass[g->count - 1].point && g->goalArea == g->pass[g->count - 1].area) {
        u128 *src = &g->lastGoal.q;
        int nl;

        nl = -1;
        initWay(passSlot(g, g->count), src, g->goalPoint, g->goalArea, nl);
        g->count++;
    }
    return 1;
}

static inline Passage8 *listAt8(PathWork *w, unsigned int k)
{
    return k < w->count ? &w->pass8[k] : 0;
}

static inline unsigned short ptFlag(char *p)
{
    return *(unsigned short *)(p + 0x1E) & 1;
}

static inline void popWay(PathWork *g)
{
    unsigned int i;

    if (g->count != 0) {
        for (i = 0; i < g->count - 1; i++) {
            g->pass8[i] = g->pass8[i + 1];
            g->pass8[i].x18 = 0;
        }
        g->count = g->count - 1;
    }
}

static inline void resetPos(PathWork *g)
{
    g->x40 = -1;
    g->x50.q = g->x30.q = g->pos.q;
}

/* Simplifies the start of a user path: while two or more ways remain, drops
 * the first way when a line test (func_000FA500 / func_000FA588) or the direct
 * reachability checks allow it, then resets the work position. */
static void func_000F5230(PathWork *g, int flag)
{
    int cnt;
    Passage8 *a;
    Passage8 *b;
    char *la;
    char *lb;
    int r;
    int r2;

    if (g->execRayChk == 0)
        return;
    if (g->count < 2)
        return;
    cnt = 0;
    if (listAt8(g, 0)->x18 != 0)
        return;
    do {
        a = listAt8(g, 0);
        b = listAt8(g, 1);
        la = (char *)getLineDataByAreaIdx(g, a->line, a->area);
        lb = (char *)getLineDataByAreaIdx(g, b->line, b->area);
        if (a->x1A == 0)
            return;
        if (flag && g->count < 4) {
            char *pa = (char *)getPointDataByAreaIdx(g, a->point, a->area);
            char *pb = (char *)getPointDataByAreaIdx(g, b->point, b->area);

            if (pa != 0 && ptFlag(pa) && (pb == 0 || !ptFlag(pb)))
                return;
        }
        if (g->count == 2 && memcmp(&g->lastGoal, &g->pass[1], 12) == 0 && la != 0 && *(unsigned short *)(la + 0xE) > 0x80) {
            if (!func_000FA500(g, a, b, la, g))
                return;
            if (!func_000F7630(g))
                return;
            ((SU *)&b->line)->s = a->line;
            popWay(g);
            resetPos(g);
            return;
        } else if (la == 0 && lb != 0 && *(unsigned short *)(lb + 0xE) > 0x80) {
            if (!func_000FA588(g, a, b, lb, g))
                return;
            if (!func_000F7630(g))
                return;
            popWay(g);
            resetPos(g);
        } else {
            if (la != 0 && *(unsigned short *)(la + 0xE) > 0x80)
                return;
            if (lb != 0 && *(unsigned short *)(lb + 0xE) > 0x80)
                return;
            if (func_000FACE0(g, g, b)) {
                if (!func_000FB160(g))
                    return;
                r = func_000FAD10(g, g, listAt8(g, 1));
                if (r)
                    return;
                r2 = func_000FACE0(g, g, listAt8(g, r));
                if (r2)
                    return;
                if (!func_000FACE0(g, listAt8(g, r2), listAt8(g, 1)))
                    return;
            }
            if (!func_000F7630(g))
                return;
            popWay(g);
            resetPos(g);
            cnt++;
            if (g->count < 2 && cnt >= 4)
                return;
        }
    } while (g->count >= 2);
}

static inline void addHead(NodeList *list, Node *n)
{
    Node *head = list->head;

    if (head != 0) {
        head->next = n;
        list->head = n;
        n->next = 0;
        list->head->prev = head;
    } else {
        list->head = n;
        n->next = 0;
        list->head->prev = 0;
    }
    list->count++;
}

static inline void removeNode(NodeList *list, Node *n)
{
    if (n->next != 0) {
        if (n->prev != 0) {
            Node *p = &B_001A03E8[n->prev->id];
            Node *q = &B_001A03E8[n->next->id];
            p->next = q;
            q->prev = p;
        } else {
            Node *q = &B_001A03E8[n->next->id];
            q->prev = 0;
        }
    } else if (n->prev != 0) {
        Node *p = &B_001A03E8[n->prev->id];
        list->head = p;
        p->next = 0;
    } else {
        list->head = 0;
    }
    n->next = 0;
    n->prev = 0;
    list->count--;
}

static inline PathSet *getGrp(char *w)
{
    return (PathSet *)((char *)B_001A03E8 + 0x5400) + *(int *)(w + 0x3C50);
}

/* Best-first path search over the area nodes at B_001A03E8 (group table at +0x5400): resets the nodes, then repeatedly expands the newest closed node and moves the cheapest open one over, until the goal is reached. Returns whether the goal has a parent. getGrp being inline keeps the group address one constant; the empty asm keeps the first `return 0` in its own block. */
static int func_000F56B8(char *w, int startIdx, int startArea, int goalIdx, int goalArea)
{
    NodeList open;
    NodeList work;
    int other;
    PathSet *g = getGrp(w);
    Node *nodes = B_001A03E8;
    int k;
    int j;
    unsigned int i;
    int start;
    int goal;
    Node *best;

    if (startIdx >= 0) {
    if (startArea < 0 || goalIdx < 0 || goalArea < 0)
        return 0;
    if (g->max > 0x380)
        return 0;
    k = 0;
    open.head = 0;
    open.count = 0;
    work.head = 0;
    work.count = 0;
    for (j = 0; j < g->n; j++) {
        PathE *e = &g->e[j];

        if (e->points != 0) {
            for (i = 0; i < *(unsigned int *)e->points; i++) {
                Node *n = (Node *)(k * (int)sizeof(Node) + (int)nodes);
                n->id = k;
                n->point = i;
                n->area = *(int *)(e->data + 0x1C);
                n->parent = -1;
                n->cost = RO_001812E0;
                n->open = 1;
                k++;
            }
        }
    }
    start = func_000FA7E0(w, startIdx, startArea);
    goal = func_000FA7E0(w, goalIdx, goalArea);
    {
        Node *n = (Node *)(start * (int)sizeof(Node) + (int)nodes);

        n->parent = start;
        n->cost = 0.0f;
        addHead(&open, n);
    }
    if (nodes[goal].parent != -1)
        return 1;
    do {
        Node *cur = open.head;
        int area = cur->area;
        int idx = cur->point;
        int id = cur->id;
        Point *p = getPointDataByAreaIdx(w, idx, area);
        short *link = getConnectLineArrayByAreaIdx(w, idx, area);
        Point *q;

        for (i = 0; i < p->lineCount; i++) {
            Line *l = getLineDataByAreaIdx(w, link[i], area);

            if ((*(long *)&l->flags & 5) == 1) {
                int to = -1;

                if (idx == l->from && !((int)*(long *)&l->flags & 0x40))
                    to = l->to;
                else if (idx == l->to && !((int)*(long *)&l->flags & 0x20))
                    to = l->from;
                func_000F6418(w, &work, id, to, area, link[i], l->cost);
            }
        }
        q = getConnectPointData(w, p->linkArea, p->linkId, &other);
        if (q != 0)
            func_000F6418(w, &work, id, other, p->linkArea, -1, vecDist(p->pos.f, q->pos.f));
        if (work.count <= 0)
            return 0;
        {
            Node *n = work.head;
            float min = n->cost;

            best = n;
            for (i = 1; i < work.count; i++) {
                n = n->prev;
                if (n->cost < min) {
                    min = n->cost;
                    best = n;
                }
            }
        }
        removeNode(&work, best);
        addHead(&open, best);
        best->open = 0;
    } while (best->point != goalIdx || best->area != goalArea);
    } else {
        __asm__("");
        return 0;
    }
    return nodes[goal].parent != -1;
}

/* The nine words copied from a path object fill one PathE. */
typedef struct {
    int v[9];
} PointWords;

static inline void setPoint(PointWords *p, char *obj)
{
    p->v[0] = I(obj, 0x38);
    p->v[1] = I(obj, 0x3C);
    p->v[2] = I(obj, 0x40);
    p->v[3] = I(obj, 0x44);
    p->v[4] = I(obj, 0x48);
    p->v[5] = I(obj, 0x4C);
    p->v[6] = I(obj, 0x50);
    p->v[7] = I(obj, 0x54);
    p->v[8] = I(obj, 0x58);
}

static inline void addPoint(PathSet *g, char *obj)
{
    PointWords *p = (PointWords *)&g->e[g->n];

    setPoint(p, obj);
    if (p->v[1] != 0)
        g->max += *(int *)p->v[1];
    g->n++;
}

static inline void setFirst(int first)
{
    B_001A03E0.first = first;
    if (first != 0)
        B_001A03E0.chr = (int)GetCharacterClass(first);
    else
        B_001A03E0.chr = 0;
}

/* Refreshes the path table B_001A03E0 every frame: the first script object with its character, and for each of the
 * four path lists the points of its objects and their total count. */
void updatePathInfo(void)
{
    PathSet *base;
    void **it;
    char *obj;
    int i;

    setFirst(SCRGetFirstObj(gcGlobalVar + 0x2B0));
    base = B_001A57E8;
    for (i = 0; i < 4; i++) {
        /* Setting g twice keeps the loop from stepping it as a pointer, as in the Original. */
        PathSet *g = base;

        g = (PathSet *)(i * 0x98 + (int)base);
        g->n = 0;
        g->max = 0;
        obj = 0;
        for (it = isysGroupForFirst(gcGlobalVar + 0x2EC + i * 4, 0); it != 0; it = isysGroupForNext(*&it, 0)) {
            obj = *it;
            addPoint(g, obj);
        }
        if (obj != 0)
            isysGroupForExit(obj, 0);
    }
}

static void func_000F5D30(char *w)
{
    int area = -1;
    int point = -1;

    W(int, 0x408) = 0;
    W(int, 0x380) = 0;
    if (getNearPoint(w, 1, &area, &point, w + 0x434, w, 0, 0)) {
        W(int, 0x88) = area;
        W(int, 0x8C) = point;
        W(int, 0x40C) = 1;
        W(u_long128, 0x60) = W(u_long128, 0x70) = getPointDataByAreaIdx(w, area, point)->pos.q;
        execPointListSort(w, w + 0x2038, w + 0x70);
        if (!getNearPoint(w, 0, (int *)(w + 0x80), (int *)(w + 0x84), w + 0x2038, w + 0x70, !W(int, 0x39C), 1)) {
            W(int, 0x80) = area;
            W(int, 0x84) = point;
        }
    } else {
        W(int, 0x80) = -1;
        W(int, 0x84) = -1;
        W(int, 0x40C) = 0;
    }
}

int widePathCollisionDirect(char *work, float *start, float *end, int n, int flag, int extra, float width)
{
    ClipResult res;
    Vec4f side;
    Vec4f s0;
    Vec4f e0;
    Vec4f off;
    Vec4f a;
    Vec4f b;
    int cnt;
    int grp;
    int (*judge)();
    int hitR;
    int hitL;
    float dR;
    float dL;
    int i;
    int r;

    r = getPathColiGroupByType(*(int *)(work + 0x3C50));
    if (r == 0)
        return r;
    if (ClipCollisionDirectCallBackDoubleSide(&res, start, end, getPathColiGroupByType(*(int *)(work + 0x3C50)), extra, func_000FAEC8(work), 0, 0, pathJudgeFunc, 0) != 0)
        return 1;
    r = 0;
    if (0.0f < width && n > 0) {
        cnt = n * 2 + 1;
        grp = getPathColiGroupByType(*(int *)(work + 0x3C50));
        dR = 0.0f;
        judge = pathJudgeFunc;
        dL = dR;
        hitR = 0;
        hitL = 0;
        vu0_sub4(side, end, start);
        vu0_normalize3(side, side);
        side[3] = 1.0f;
        vu0_cross(side, side, YUnitVector.f);
        vu0_normalize3(side, side);
        side[3] = dR;
        vu0_scale3(off, side, -width);
        hitL = 0;
        vu0_add3(s0, start, off);
        vu0_add3(e0, end, off);
        vu0_scale3(side, side, width / (float)n);
        if (flag) {
            grp = getColiGroupByUserPathWork(work);
            judge = *(int (**)())(work + 0x3C54);
        }
        for (i = hitL; i < cnt; i++) {
            if (i == n)
                continue;
            vu0_scale3(off, side, (float)i);
            vu0_add3(a, s0, off);
            vu0_add3(b, e0, off);
            a[3] = 1.0f;
            b[3] = 1.0f;
            if (ClipCollisionDirectCallBackDoubleSide(&res, a, b, grp, extra, func_000FAEC8(work), 0, 0, judge, 0) != 0) {
                if (i < n) {
                    hitL = 1;
                    dL = vecDist(a, res.pos.f);
                    i = n;
                } else {
                    hitR = 1;
                    dR = vecDist(a, res.pos.f);
                    break;
                }
            }
        }
        if (hitR) {
            r = 2;
            if (hitL) {
                r = 5;
                if (dR < dL)
                    r = 4;
            }
            return r;
        }
        if (hitL)
            return 3;
    }
    return r;
}

static inline PathE *findArea(char *tab, int key)
{
    PathE *it = (PathE *)tab;
    int i;

    for (i = 0; i < *(int *)(tab + 0x90); i++) {
        if (key == *(int *)(it[i].data + 0x1C))
            return &it[i];
    }
    return 0;
}

static inline char *passBytes(char *a, int i, unsigned n)
{
    if (i < 0x14 && (unsigned)i < n)
        return a + 0x100 + i * 0x20;
    return 0;
}

static int func_000F6228(char *a)
{
    unsigned n = *(unsigned *)(a + 0x380);
    int i = 0;
    int key;

    if (n != 0) {
        do {
            key = *(int *)(passBytes(a, i, n) + 0x1C);
            if (key >= 0) {
                if (findArea((char *)B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, key) == 0)
                    return 0;
            }
            i++;
        } while ((unsigned)i < (n = *(unsigned *)(a + 0x380)));
    }
    {
        int k = *(int *)(a + 0x420);
        if (k >= 0) {
            if (findArea((char *)B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, k) == 0)
                return 0;
        }
    }
    {
        int k = *(int *)(a + 0x84);
        if (k >= 0) {
            if (findArea((char *)B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, k) == 0)
                return 0;
        }
    }
    return 1;
}

/* Static path-node relax: finds the node index for key t0 by summing sub-counts over the group entries (group table at B_001A03E8+0x5400, 152 bytes each), then relaxes node cost (stride 0x18) and links it into list a1. Needs -fno-strict-aliasing (list->head is reloaded after the cost store). The Original's loop guard tests sum < count while sum is still 0, then only i < count at the bottom: sum is pinned to $t3 so gcc cannot fold the guard, and the search is a do-while under that guard. Node address is offset-first; the first relax computes the new cost into its own local, and the second keeps the sum in a separate local with an empty memory asm before the cost store, matching the Original's store order. */
static void func_000F6418(char *a0, NodeList *list, int a2, int a3, int t0, int t1, float f)
{
    int cnt;
    register int sum __asm__("$11") = 0;
    int idx;
    Node *n;
    Node *head;
    Node *nodes = B_001A03E8;
    PathSet *tbl = (PathSet *)((char *)nodes + 0x5400);
    PathSet *g = tbl + *(int *)(a0 + 0x3C50);

    if (a3 >= 0 && t0 >= 0) {
        int i;
        i = 0;
        if (sum < g->n) do {
            idx = sum + a3;
            if (t0 == *(int *)(g->e[i].data + 0x1C)) {
                goto found;
            }
            if (g->e[i].points != 0) {
                sum += *(int *)g->e[i].points;
            }
            i++;
        } while (i < g->n);
    }
    idx = -1;
found:
    if (idx == -1) {
        return;
    }
    n = (Node *)(idx * (int)sizeof(Node) + (int)nodes);
    if (n->open == 0) {
        return;
    }
    if (n->parent == -1) {
        float c2;
        n->parent = a2;
        c2 = nodes[a2].cost + f;
        n->line = t1;
        n->cost = c2;
        head = list->head;
        if (head != 0) {
            head->next = n;
            list->head = n;
            n->next = 0;
            list->head->prev = head;
        } else {
            list->head = n;
            n->next = 0;
            list->head->prev = 0;
        }
        list->count++;
    } else {
        float g = nodes[a2].cost + f;
        if (nodes[a2].parent != idx && g < n->cost) {
            n->line = t1;
            n->parent = a2;
            __asm__("" ::: "memory");
            n->cost = g;
        }
    }
}

/* Finds the nearest user-path point whose connected lines match flags,
 * optionally limited to one area; copies its position to out. */
int getNearPointPosUserPathWork(char *w, u_long128 *out, u_long128 *pos, int flags, int area)
{
    PathSet *s = &B_001A57E8[*(int *)(w + 0x3C50)];
    unsigned int best = -1;
    int bestId = -1;
    float bestD = RO_001812E4;
    int i;

    for (i = 0; i < s->n; i++) {
        unsigned int *pts = (unsigned int *)s->e[i].points;
        int id = *(int *)(s->e[i].data + 0x1C);
        unsigned int j;

        if (pts == 0)
            continue;
        for (j = 0; j < *pts; j++) {
            char *pd = (char *)ptByArea(w, j, id);

            if (flags & *(int *)(pd + 0x18)) {
                int hit = 0;
                unsigned short *ln = clByArea(w, j, id);
                unsigned int k;

                for (k = 0; k < *(unsigned int *)(pd + 0x10); k++) {
                    char *l = (char *)lnByArea(w, ln[k], id);

                    if (!(*(int *)(l + 8) & 4) && (flags & *(int *)(l + 8))) {
                        hit = 1;
                        break;
                    }
                }
                if (hit) {
                    float d;

                    __asm__ volatile("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xyz vf7, vf7, vf7\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "qmfc2.ni $2, vf7\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(d) : "r"(pd), "r"(pos) : "$2");
                    if (d < bestD && (area == -1 || *(short *)(pd + 0x1C) == area)) {
                        best = j;
                        bestD = d;
                        bestId = id;
                    }
                }
            }
        }
    }
    if (best != -1) {
        char *pd = (char *)ptByArea(w, best, bestId);

        if (pd) {
            *out = *(u_long128 *)pd;
            return 1;
        }
    }
    return 0;
}

/* Rotation matrix of a quaternion placed at pos. */
static inline void quatToMatrix(void *out, void *quat, void *pos)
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
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void quatToRot(void *out, void *quat)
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
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vecZero(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void levelRot(void *q)
{
    StabilizeToYRotQuaternion(q);
}

/* Passage i of the list, seen as doublewords. */
static inline Passage8 *passage8(char *w, int i)
{
    if (i < 0x14 && (unsigned)i < W(unsigned int, 0x380))
        return (Passage8 *)(w + (i << 5) + 0x100);
    return 0;
}

static inline int clipWay(char *w, void *from, void *to)
{
    char geom[0x50] __attribute__((aligned(16)));
    int group = getPathColiGroupByType(W(int, 0x3C50));

    return func_000FACB0(geom, from, to, group, func_000FAEC8(w), pathJudgeFunc);
}

static inline int clipWideWay(char *w, void *from, void *to)
{
    if (W(int, 0xF4) == 0)
        return clipWay(w, from, to);
    return ((int (*)(void *, void *, void *, float, int, int, int))widePathCollisionDirect)(w, from, to, W(float, 0x3C3C), W(int, 0x3C40), W(int, 0xF0), 0) != 0;
}

static inline int nearPoint(char *w, char *chara, char *lay, Passage8 *cur)
{
    Vec4 rot;
    Vec4 m[4];
    Vec4 pos;
    float y;

    rot.q = *(s128 *)(chara + 0x470);
    if (W(int, 0xE8) != 0)
        levelRot(&rot);
    quatToMatrix(m, &rot, *(void **)(lay + 0x134));
    matInverse((float *)m, (float *)m);
    cur->pos.v.w = 1.0f;
    vu0_apply((float *)&pos, (float *)m, (float *)cur);
    y = pos.v.y;
    *(int *)&pos.v.y = 0;
    if (vu0_dot3(&pos, &pos) <= W(float, 0x3CC) * W(float, 0x3CC) && __builtin_fabsf(y) <= W(float, 0x3D0))
        return 1;
    return 0;
}

static inline int isWide(char *w)
{
    if (W(float, 0x3C3C) > 0.0f && W(int, 0x3C40) > 0)
        return 1;
    return 0;
}

static inline float facesPoint(char *w, char *chara)
{
    Vec4 m[4];
    Vec4 dir;

    quatToRot(m, chara + 0x470);
    vecZero(&m[3]);
    matInverse((float *)m, (float *)m);
    vu0_apply((float *)&dir, (float *)m, (float *)(w + 0xB0));
    *(int *)&dir.v.y = 0;
    vu0_normalize3(&dir, &dir);
    return iosGetATan2fExact(dir.v.x, dir.v.z);
}

/* Has the character reached the current path point? If so, reports it through the callback and shifts the point off the front of the passage list. The test depends on the points left: passed or near the point, or the exact offset (and facing) for the last one. The empty asm in the last else keeps the Original's separate jump. */
static int func_000F69B8(char *w, char *chara, char *lay)
{
    Passage8 *cur = passage8(w, 0);
    int reached = 0;
    int i;

    if (cur == 0)
        return 0;
    if (W(unsigned int, 0x380) >= 2) {
        Vec4 to;
        Vec4 moved;
        Vec4 left;
        float dm;
        float dt;

        vu0_sub4(&moved, w, w + 0x30);
        vu0_sub4(&to, cur, w + 0x30);
        vu0_sub4(&left, cur, w);
        if (W(int, 0xE8) != 0) {
            *(int *)&moved.v.y = 0;
            *(int *)&to.v.y = 0;
            *(int *)&left.v.y = 0;
        }
        dm = vu0_dot3(&moved, &moved);
        dt = vu0_dot3(&to, &to);
        vu0_normalize3(&left, &left);
        vu0_normalize3(&to, &to);
        if (vu0_dot3(&left, &to) < 0.0f && dt < dm)
            reached = 1;
    }
    if (W(int, 0x3A0) == 1 && W(int, 0x394) != 0)
        goto done;
    if (W(int, 0x3A0) == 0 && W(int, 0x380) == 1 && W(float, 0x3F4) == 0.0f)
        goto done;
    if (W(unsigned int, 0x380) >= 2 || W(int, 0x3A0) == 1) {
        if (nearPoint(w, chara, lay, cur)) {
            if (passage8(w, 1) == 0) {
                reached = 1;
            } else if (clipWideWay(w, w, passage8(w, 1)) == 0) {
                reached = 1;
            } else if (isWide(w)) {
                if (clipWay(w, w, passage8(w, 1)) == 0 && clipWideWay(w, passage8(w, 0), passage8(w, 1)) != 0)
                    reached = 1;
            }
        }
    } else if (chkAttainExecOffsetData(w, cur, lay, &ZeroVector, chara, 0.0f) == 1) {
        if (W(int, 0xA8) == 0 || W(float, 0xE4) == 3.1415926f || W(int, 0xE0) != 0 || __builtin_fabsf(facesPoint(w, chara)) < W(float, 0xE4))
            reached = 1;
        else
                __asm__("");
    }
done:
    if (reached != 0) {
        if (W(int, 0x380) == 1 && W(int, 0xAC) != 0) {
            cur->x18 = 1;
            W(int, 0xAC) = 0;
        }
        if (cur->x18 != 0 && W(unsigned int, 0x380) < 2)
            goto fail;
        W(int, 0x424) = cur->point;
        W(int, 0x428) = cur->area;
        W(int, 0x42C) = cur->point;
        W(int, 0x430) = cur->area;
        if (W(void *, 0x3C44) != 0) {
            char *p = (char *)ptByArea(w, cur->point, cur->area);

            if (p != 0)
                W(PassFunc, 0x3C44)(W(int, 0x3C48), *(short *)(p + 0x1C));
        }
        if (W(int, 0x380) != 0) {
            Passage8 *pass = (Passage8 *)(w + 0x100);

            for (i = 0; (unsigned)i < W(int, 0x380) - 1U; i++) {
                *(Passage8 *)(w + (i << 5) + 0x100) = *(Passage8 *)(w + ((i + 1) << 5) + 0x100);
                ((Passage8 *)(w + (i << 5) + 0x100))->x18 = 0;
            }
            W(int, 0x380)--;
        }
        W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
        W(int, 0x40) = -1;
        if (W(int, 0x3A0) == 0 && W(int, 0x380) == 0)
            W(int, 0x408) = 1;
        return 1;
    }
fail:
    return 0;
}

/* Finds the nearest dead point of this kind within radius (reachable ones first, then any) and gives its
 * position and the one of its up to four angles that lies closest to the layout's heading. */
int getDeadPosAndQuaternion(int layout, char *g, s128 *outPos, s128 *outQ, int id, float radius)
{
    float best = RO_001812E8;
    PathSet *ps = &B_001A57E8[*(int *)(g + 0x3C50)];
    char *found = 0;
    int pass;
    char *cls = GetLayoutClass(layout);
    int i;
    unsigned int j;
    s128 tmp[5];

    for (pass = 2; pass > 0; pass--) {
        for (i = 0; i < ps->n; i++) {
            PathE *a = &ps->e[i];

            if (a->deads == 0)
                continue;
            for (j = 0; j < *(int *)a->deads;) {
                char *pt = getDeadPointData(a->deads, j);
                float d = vu0_distSq(*(void **)(cls + 0x134), pt);

                j++;
                if (d < best && d < radius * radius && id == *(short *)(pt + 0x18)) {
                    int ok;

                    /* These rank outQ above pass for the last saved register. */
                    __asm__("");
                    __asm__("");
                    __asm__("");
                    ok = 0;
                    if (pass != 2 || func_000FACB0(tmp, *(void **)(cls + 0x134), pt, getPathColiGroupByType(*(int *)(g + 0x3C50)),
                                                   func_000FAEC8(g), pathJudgeFunc) == 0)
                        ok = 1;
                    __asm__("" : : "f"(radius));
                    if (ok) {
                        found = pt;
                        best = d;
                    }
                }
            }
        }
        if (found != 0) {
            short *ang;
            int k;
            int first;

            __asm__("");
            __asm__("");
            *outPos = *(s128 *)found;
            first = 0;
            *outQ = **(s128 **)(cls + 0x13C);
            quatAxisZ(&tmp[0], *(void **)(cls + 0x13C));
            ang = (short *)(found + 0x10);
            for (k = 0; k < 4; k++) {
                float deg;

                if (ang[k] == -1)
                    continue;
                deg = ang[k];
                if (180.0f < deg)
                    deg += -360.0f;
                GetQuaternionByDegEulerYXZ(&tmp[1], 0.0f, deg, 0.0f);
                if (first == 0) {
                    first = 1;
                    *outQ = tmp[1];
                } else {
                    quatAxisZ(&tmp[2], outQ);
                    quatAxisZ(&tmp[3], &tmp[1]);
                    if (vu0_dot3(&tmp[2], &tmp[0]) < vu0_dot3(&tmp[3], &tmp[0]))
                        *outQ = tmp[1];
                }
            }
            return 1;
        }
    }
    return 0;
}

/* vu0_sub4 with the output operand last. */
static inline void subTo(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline Vec4 *anchorAt(PathWork *o, unsigned int i)
{
    if (i < o->count)
        return &o->pass[i].pos;
    return 0;
}

static inline int blocked(char *hit, PathWork *o, Vec4 *from, Vec4 *to)
{
    int r;

    if (o->selfCol != 0)
        r = ClipCollisionDirectCallBackOneObj(hit, from, to, (void *)o->selfCol, 0, 0, 0, 0);
    else
        r = 0;
    __asm__("" : "+r"(r));
    return r;
}

/* Tests a reach along its first two anchor points: nothing may block the way to them, the second must
 * lie closer to the heading than the first (or within the limit), and the bend towards the third
 * anchor, or the rest direction, must stay within the limit. A limit of -1 accepts every direction. */
static int func_000F7630(PathWork *o)
{
    char hitA[0x50] __attribute__((aligned(16)));
    char hitB[0x50] __attribute__((aligned(16)));
    register int hit __asm__("$2");
    Vec4 *p0 = anchorAt(o, 0);
    Vec4 *p1 = anchorAt(o, 1);

    hit = blocked(hitA, o, &o->pos, p1);
    if (hit)
        return 0;
    hit = blocked(hitB, o, p0, p1);
    if (hit)
        return 0;
    {
        Vec4 d1;
        Vec4 d2;
        Vec4 d3;
        Vec4 d4;
        float a;
        float b;
        float c;
        float d;

        if (o->reductionCos == -1.0f)
            return 1;
        subTo(&d1, p0, &o->pos);
        subTo(&d2, p1, &o->pos);
        vu0_normalize3(&d1, &d1);
        vu0_normalize3(&d2, &d2);
        a = vu0_dot3(&o->heading, &d1);
        b = vu0_dot3(&o->heading, &d2);
        if (!(a <= b)) {
            if (!(o->reductionCos <= b))
                goto zero;
        }
        if (o->count >= 3) {
            subTo(&d3, anchorAt(o, 2), p1);
            vu0_normalize3(&d3, &d3);
        } else {
            if (o->hasDir == 0)
                goto yes;
            d3.q = o->dir.q;
        }
        subTo(&d4, p1, p0);
        vu0_normalize3(&d4, &d4);
        c = vu0_dot3(&d2, &d3);
        d = vu0_dot3(&d4, &d3);
        if (d <= c)
            return 1;
        if (!(o->reductionCos <= c))
            goto zero;
    yes:
        return 1;
    zero:
        return 0;
    }
}

/* vu0_dot3 with a "memory" clobber. */
static inline float dotMem(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

/* vu0_scale3 passing the factor through $3. */
static inline void scaleViaV1(void *d, void *s, float k)
{
    __asm__ __volatile__("mfc1 $3, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $3, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s), "f"(k) : "$3", "memory");
}

/* Rotation matrix of a quaternion, with a zero position row. */
static inline void quatToMatrixZeroPos(Vec4 *out, Vec4 *quat)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&out[3]));
}

/* Called once a user path is down to its last way: when the straight segment
 * to it is blocked (ClipEdgeLinkDBFinder), and the wall faces against the move
 * or the two side probes straddle it, moves the way to 0.1 short of the hit.
 * The way[0] stores are written x10 and x18 before pos, which is how the
 * Original schedules them. */
static void func_000F7908(PathWork *g, int obj)
{
    ClipHit h;
    Vec4 t;
    Vec4 dir;
    ClipHit h1;
    ClipHit h2;
    Vec4 *rp;
    Vec4 a1, a2, b1, b2;
    Vec4 side;
    Vec4 r;
    Vec4 q;
    Vec4 m[4];
    Vec4 o1, o2;
    char *cls;
    int hit;

    if (g->type != 1)
        return;
    if (g->count != 1)
        return;
    cls = GetCharacterClass(obj);
    hit = 0;
    t.q = listAt(g, 0)->pos.q;
    t.f[1] = g->pos.f[1];
    ReconstructCollisionEdgeLinkDBVWallFinder(*(int *)(cls + 0xE40), cls + 0xE20);
    if (ClipEdgeLinkDBFinder(&h, g, &t, *(int *)(cls + 0xE40), 3.0f) == 0)
        return;
    vu0_sub4(&dir, &t, g);
    vu0_normalize3(&dir, &dir);
    if (dotMem(&dir, &h.pos) < -0.93969262f) {
        hit = 1;
    } else {
        vu0_cross(&side, &dir, &YUnitVector);
        vu0_normalize3(&side, &side);
        scaleViaV1(&side, &side, *(float *)(cls + 0x3E4));
        a1.q = g->pos.q;
        b1.q = t.q;
        a2.q = g->pos.q;
        b2.q = t.q;
        vu0_add4(&a1, &a1, &side);
        vu0_add4(&b1, &b1, &side);
        vu0_sub4(&a2, &a2, &side);
        vu0_sub4(&b2, &b2, &side);
        r.i[0] = ClipEdgeLinkDBFinder(&h1, &a1, &b1, *(int *)(cls + 0xE40), 3.0f);
        r.i[1] = ClipEdgeLinkDBFinder(&h2, &a2, &b2, *(int *)(cls + 0xE40), 3.0f);
        if (r.i[0] != 0 && r.i[1] != 0) {
            GetQuaternionByAxisDirZY(&q, &dir, &YUnitVector);
            quatToMatrixZeroPos(m, &q);
            matInverse(m, m);
            vu0_apply(&o1, m, &h1.pos);
            vu0_apply(&o2, m, &h2.pos);
            if (o1.f[0] > 0.0f && o2.f[0] < 0.0f)
                hit = 1;
        }
    }
    rp = &r;
    if (hit) {
        Passage *w;
        register int area __asm__("$6");
        int idx;

        vu0_sub4(rp, g, &h);
        vu0_normalize3(rp, &r);
        scaleViaV1(&r, rp, 0.1f);
        vu0_add4(&r, &h, rp);
        r.f[3] = 1.0f;
        area = I(g, 0x41C);
        idx = I(g, 0x420);
        w = &g->pass[0];
        ((U *)&w->x1A)->s = 1;
        ((U *)&w->point)->s = area;
        ((U *)&w->area)->i = idx;
        ((U *)&w->line)->s = -1;
        ((U *)&w->last)->i = 0;
        ((U *)&w->x18)->s = 0;
        ((U *)&w->pos)->q = r.q;
        g->count = 1;
        g->goal.q = r.q;
        ((U *)&g->lastGoal)->q = r.q;
        g->goalPoint = I(g, 0x41C);
        g->goalArea = I(g, 0x420);
        if (g->attainMode == 0) {
            char *c = GetCharacterClass(obj);
            if (*(int *)(c + 0x750) != _getStopCtrlModeBaseMoveWork(getSCRDataCtrlWork(obj) + 0x3D10)) {
                if (g->count != 0)
                    ((Passage *)getPassageWork(g, 0))->x18 = 1;
            }
        }
    }
}

void delISysPathObj(void)
{

}

void setBossPathColiGroup(int arg0)
{
    B_001A03E0.bossColiGroup = arg0;
}

void setHorsePathColiGroup(int arg0)
{
    B_001A03E4 = arg0;
}

int getPathColiGroup(void *work)
{
    return getPathColiGroupByType(*(int *)((char *)work + 0x3C50));
}

int getPathColiGroupByType(int type)
{
    if (type == 0)
        return B_001A03E0.bossColiGroup;
    if (type == 1)
        return B_001A03E4;
    return 0;
}

int getAimPosFromPathManager(void *m, s128 *out)
{
    s128 *w = getPassageWork(m, 0);
    if (w == 0)
        return 0;
    *out = *w;
    return 1;
}

void *getPassageWork(void *arg0, int arg1) {
    if ((arg1 < 0x14) && ((unsigned int) arg1 < (unsigned int) (*(unsigned int *)((char *)(arg0) + 0x380)))) {
        return arg0 + (arg1 << 5) + 0x100;
    }
    return NULL;
}

int getPassageNum(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x380));
}

void deletePassageWork(PathWorkAlias *m, unsigned int index)
{
    unsigned int i;

    if (m->s.count != 0) {
        for (i = index; i < m->s.count - 1; i++) {
            m->s.pass8[i] = m->s.pass8[i + 1];
            m->s.pass8[i].x18 = 0;
        }
        m->s.count = m->s.count - 1;
    }
}

int setDataHeaderFromAreaIdx(char *w)
{
    return 1;
}

typedef union {
    s128 *v;
    int i;
    s128 q;
} Word;

void resetUserPathWork(int obj, char *w)
{
    char *cc = GetCharacterClass(obj);
    int area;

    *(int *)(w + 0x380) = 0;
    *(int *)(w + 0x90) = 0;
    *(int *)(w + 0xA8) = 0;
    *(int *)(w + 0xAC) = 0;
    *(int *)(w + 0x80) = -1;
    *(int *)(w + 0x84) = -1;
    *(int *)(w + 0x88) = -1;
    *(int *)(w + 0x8C) = -1;
    if (*(int *)(w + 0xA4) != 0) {
        *(int *)(w + 0xA4) = 0;
        DeleteTwoWayLink(w + 0x98);
    }
    *(int *)(w + 0x94) = 0;
    *(int *)(w + 0x408) = 0;
    *(int *)(w + 0x40C) = 0;
    *(int *)(w + 0x410) = 0;
    *(int *)(w + 0x41C) = -1;
    *(int *)(w + 0x420) = -1;
    *(int *)(w + 0x424) = -1;
    *(float *)(w + 0xE4) = 3.14159251f;
    *(int *)(w + 0x428) = -1;
    *(int *)(w + 0x42C) = -1;
    *(int *)(w + 0x430) = -1;
    *(int *)(w + 0xE0) = 0;
    *(int *)(w + 0x3A0) = -1;
    *(int *)(w + 0x3A4) = -1;
    *(s128 *)(w + 0x0) = *((Word *)(cc + 0x134))->v;
    *(s128 *)(w + 0x10) = *((Word *)(cc + 0x134))->v;
    quatAxisZ(w + 0x20, ((Word *)(cc + 0x13C))->v);
    area = GetStageAreaNumberByPos(*(void **)(cc + 0x134));
    *(int *)(w + 0x3A8) = area;
    *(int *)(w + 0x3AC) = area;
    setDataHeaderFromAreaIdx(w);
}

void setRealColJudgeFunc(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C54)) = arg1;
}

int getRealColJudgeFunc(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x3C54));
}

void setSelfColAndNearMinDist(char *p, int a1, float f1)
{
    *(float *)(p + 0x3C0) = f1;
    *(int *)(p + 0x3C4) = a1;
}

int setLockPassageWork(char *work, int locked)
{
    if (*(int *)(work + 0x380) != 0) {
  *(short *)(getPassageWork(work, 0) + 0x18)=locked;
  return 1;
    }
    return 0;
}

void setStabilizeYPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xE8)) = arg1;
}

void setAngleStabilizeYPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xEC)) = arg1;
}

void setRayByRealColPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xF0)) = arg1;
}

void setPassageWideRayPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xF4)) = arg1;
}

void setExecRayChkPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x384)) = arg1;
}

int setRayCutPassageWork(char *work, unsigned int index, int cut)
{
    if (index < *(unsigned int *)(work + 0x380)) {
  *(short *)(getPassageWork(work, index) + 0x1A)=cut;
  return 1;
    }
    return 0;
}

void setForceRouteAttrPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x38C)) = arg1;
}

void setRouteColCheckPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x390)) = arg1;
}

void setRouteLockPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x394)) = arg1;
}

void setPlayerWayColCheckPathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x398)) = arg1;
}

void setFollowModePathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x39C)) = arg1;
}

void setPassageCallBack(char *p, int a1, int a2)
{
    *(int *)(p + 0x3C44) = a2;
    *(int *)(p + 0x3C48) = a1;
}

void deleteUserPathWork(char *p)
{
    if (*(int *)(p + 0xA4) != 0) {
        *(int *)(p + 0xA4) = 0;
        DeleteTwoWayLink((Link *)(p + 0x98));
    }
}

void setUserPathMode(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3A0)) = arg1;
}

void setPassageRangeData(char *p, float f1, float f2)
{
    *(float *)(p + 0x3CC) = f1;
    *(float *)(p + 0x3D0) = f2;
}

void setAttainRangeData(char *pa0, char *pa1, float f12, float f13, float f14, float f15)
{
    *(s128 *)(pa0 + 0x3E0) = *(s128 *)(pa1 + 0x0);
    *(float *)(pa0 + 0x3F0) = f12;
    *(float *)(pa0 + 0x3F4) = f13;
    *(float *)(pa0 + 0x3F8) = f14;
    *(float *)(pa0 + 0x3FC) = f15;
}

void setAttainRangeStruct(void *arg0, void *arg1)
{
    (*(long *)((char *)(arg0) + 0x3E0)) = (long) (*(long *)((char *)(arg1) + 0));
    (*(long *)((char *)(arg0) + 0x3E8)) = (long) (*(long *)((char *)(arg1) + 8));
    (*(long *)((char *)(arg0) + 0x3F0)) = (long) (*(long *)((char *)(arg1) + 0x10));
    (*(long *)((char *)(arg0) + 0x3F8)) = (long) (*(long *)((char *)(arg1) + 0x18));
}

void setTmpBasePos(void *object, PathWork *base)
{
    LayoutClass *layout = (LayoutClass *)GetLayoutClass(object);
    s128 position = layout->pos->q;

    base->x40 = -1;
    base->x50.q = position;
}

void setCreateTempAttain(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x414)) = arg1;
}

void setAttainmentPos(PathWork *a, Vec4 *pos)
{
    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)a->link);
    }
    a->target = 0;
    a->useTemp = 0;
    a->hasDir = 0;
    a->locked = 0;
}

void setAttainmentObj(char *w, void *obj)
{
    if (obj == *(void **)(w + 0x94))
        return;
    *(int *)(w + 0x90) = 1;
    if (*(int *)(w + 0xA4) != 0) {
        *(int *)(w + 0xA4) = 0;
        DeleteTwoWayLink((Link *)(w + 0x98));
    }
    *(void **)(w + 0x94) = obj;
    if (obj != 0) {
        AddTwoWayLinkNext(GetLayoutClass(obj) + 0x118, w + 0x98);
        *(int *)(w + 0xA4) = 1;
    }
    *(int *)(w + 0x410) = 0;
    *(int *)(w + 0xA8) = 0;
    *(int *)(w + 0xAC) = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(w + 0xD0) : "memory");
}

void setAttainmentPosAndLock(PathWork *a, Vec4 *pos)
{
    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)a->link);
    }
    a->target = 0;
    a->useTemp = 0;
    a->hasDir = 0;
    a->locked = 1;
}

void setAttainmentPosAndDirPos(PathWork *a, Vec4 *pos, Vec4 *target)
{
    Vec4 d;

    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)(a->link));
    }
    a->hasDir = 0;
    a->target = 0;
    a->useTemp = 0;
    a->locked = 0;
    a->hasDir = 1;
    a->prevDir.q = a->dir.q;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&d), "r"(target), "r"(pos) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&d) : "memory");
    a->dir.q = d.q;
    a->dir.f[3] = 1.0f;
}

void setAttainmentPosAndDirPosAndLock(PathWork *a, Vec4 *pos, Vec4 *target)
{
    Vec4 d;

    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)(a->link));
    }
    a->hasDir = 0;
    a->target = 0;
    a->useTemp = 0;
    a->locked = 0;
    a->prevDir.q = a->dir.q;
    a->hasDir = 1;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(&d), "r"(target), "r"(pos) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&d) : "memory");
    a->dir.q = d.q;
    a->locked = 1;
    a->dir.f[3] = 1.0f;
}

void setAttainmentPosAndDir(PathWork *a, Vec4 *pos, Vec4 *dir)
{
    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)(a->link));
    }
    a->hasDir = 0;
    a->target = 0;
    a->useTemp = 0;
    a->locked = 0;
    a->prevDir.q = a->dir.q;
    a->dir.q = dir->q;
    a->hasDir = 1;
}

void setAttainmentPosAndDirAndLock(PathWork *a, Vec4 *pos, Vec4 *dir)
{
    if (memcmp(&a->goal, pos, 0x10) != 0) {
        a->goal.q = pos->q;
        a->goal.f[3] = 1.0f;
        a->update = 1;
    }
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)(a->link));
    }
    a->hasDir = 0;
    a->locked = 0;
    a->target = 0;
    a->useTemp = 0;
    a->prevDir.q = a->dir.q;
    {
        s128 d = dir->q;

        a->hasDir = 1;
        a->dir.q = d;
    }
    a->locked = 1;
}

void setAttainmentObjAndDir(PathWork *a, void *obj, Vec4 *dir)
{
    if ((int)obj != a->target) {
        a->update = 1;
        if (a->linked != 0) {
            a->linked = 0;
            DeleteTwoWayLink((Link *)(a->link));
        }
        a->target = (int)obj;
        if (obj != 0) {
            AddTwoWayLinkNext(GetLayoutClass(obj) + 0x118, a->link);
            a->linked = 1;
        }
        a->useTemp = 0;
        a->hasDir = 0;
        a->locked = 0;
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&a->offset) : "memory");
    }
    {
        s128 prev = a->dir.q;

        a->locked = 0;
        a->hasDir = 1;
        a->prevDir.q = prev;
    }
    a->dir.q = dir->q;
    a->dir.f[3] = 1.0f;
}

void setAttainmentObjAndOffset(PathWork *a, int target, Vec4 *offset)
{
    a->update = 1;
    if (a->linked != 0) {
        a->linked = 0;
        DeleteTwoWayLink((Link *)(a->link));
    }
    a->target = target;
    if (target != 0) {
        AddTwoWayLinkNext(GetLayoutClass((void *)target) + 0x118, a->link);
        a->linked = 1;
    }
    a->useTemp = 0;
    a->hasDir = 0;
    a->locked = 0;
    a->offset.q = offset->q;
}

void setAttainModePathWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xE0)) = arg1;
}

void setAttainRadPathWork(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0xE4)) = fparg0;
}

PathSet *getPathInfo(PathWork *owner)
{
    return &B_001A57E8[owner->type];
}

int getWayFinish(PathWork *way)
{
    int finished = 0;
    if (way->finish != 0) {
        finished = way->count == 0;
    }
    return finished;
}

int getPathStatus(PathWork *w)
{
    switch (w->mode) {
    case 0:
        if (w->count != 0 || w->finish != 0) {
            return 1;
        }
        break;
    case 1:
        if (w->count != 0) {
            return 1;
        }
        break;
    case -1:
        return 1;
    }
    return 0;
}

int useTempAttain(char *p)
{
    if (*(int *)(p + 0x3A0) != 0) {
        goto no;
    }
    if (*(int *)(p + 0x410) == 0) {
        goto no;
    }
    return 1;
no:
    return 0;
}

int getWayForRoute(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x40C));
}

int getLastAttainUpdate(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x90));
}

int getLastPassagePointIdx(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x424));
}

int getLastPassageAreaIdx(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x428));
}

int getNowPassagePointIdx(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x42C));
}

int getNowPassageAreaIdx(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x430));
}

void setRouteMinAngle(void *work, float angle)
{
    *(float *)((char *)work + 0x3B0) = iosGetCosf(angle);
}

void setSearchRouteMaxAngle(void *work, float angle)
{
    if (angle == 3.1415926f) {
        *(float *)((char *)work + 0x3B4) = -1.0f;
    } else {
        *(float *)((char *)work + 0x3B4) = iosGetCosf(angle);
    }
}

void setSearchRadius(char *w, float radius)
{
    if (radius < 0.0f) {
        *(float *)(w + 0x3B8) = sqrtF(RO_001812EC);
    } else {
        *(float *)(w + 0x3B8) = radius;
    }
}

void setSearchPointMax(PathWork *way, int max)
{
    if (max <= 0) {
        way->searchPointMax = 0x380;
    } else {
        way->searchPointMax = max;
    }
}

void setPathRayWideParam(char *p, int a1, float f1)
{
    *(float *)(p + 0x3C3C) = f1;
    *(int *)(p + 0x3C40) = a1;
}

void setReductionCosUserPathWork(void *work, float angle)
{
    if (angle == 3.1415926f) {
        *(float *)((char *)work + 0x3C8) = -1.0f;
    } else {
        *(float *)((char *)work + 0x3C8) = iosGetCosf(angle);
    }
}

void setEventLineAttr(char *w, int id, int attr)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].lines;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *l = getLineData(arr, j);

            if (id == *(short *)(l + 0x10) || id == *(short *)(l + 0x12))
                *(int *)(l + 8) |= attr;
        }
    }
}

void unsetEventLineAttr(char *w, int id, int attr)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].lines;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *l = getLineData(arr, j);

            if (id == *(short *)(l + 0x10) || id == *(short *)(l + 0x12))
                *(int *)(l + 8) &= ~attr;
        }
    }
}

void resetEventLineAttr(char *w, int id)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].lines;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *l = getLineData(arr, j);

            if (id == *(short *)(l + 0x10) || id == *(short *)(l + 0x12))
                *(int *)(l + 8) = *(int *)(l + 4);
        }
    }
}

void allResetLineAttr(char *w)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].lines;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *l = getLineData(arr, j);

            *(int *)(l + 8) = *(int *)(l + 4);
            *(short *)(l + 0xE) = *(short *)(l + 0xC);
        }
    }
}

void setEventLinePrio(char *w, int id, int prio)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].lines;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *l = getLineData(arr, j);

            if (id == *(short *)(l + 0x10) || id == *(short *)(l + 0x12))
                *(short *)(l + 0xE) = prio;
        }
    }
}

void setEventLineDir(void *obj, int id, unsigned int mode)
{
    PathSet *info = getPathInfo(obj);
    int i;

    for (i = 0; i < info->n; i++) {
        unsigned int *g = info->e[i].lines;
        unsigned int j;
        if (!g)
            continue;
        for (j = 0; j < *g; j++) {
            Line *l = getLineData(g, j);
            if (id == l->event0 || id == l->event1) {
                l->flags &= ~0x70;
                switch (mode) {
                case 0:
                    l->flags |= 0x10;
                    break;
                case 1:
                    l->flags |= 0x20;
                    break;
                case 2:
                    l->flags |= 0x40;
                    break;
                }
            }
        }
    }
}

int chkAttainExecLayout(int a, int b, int c, int d)
{
    return chkAttainExecOffsetData(a, b, c, (int *)&ZeroVector, d, 0.0f);
}

int chkAttainExecOffsetRadius(int a, int b, int c, int d)
{
    return ((int (*)())chkAttainExecOffsetData)(a, b, c, &ZeroVector, d);
}

int chkAttainExecOffsetPos(int a, int b, int c, int d)
{
    return ((int (*)(int, int, int, int, float))chkAttainExecOffsetData)(a, b, c, d, 0.0f);
}

static int chkAttainExecColumn(char *w0, float *pos0, char *cam0, char *src)
{
    register char *w __asm__("$17") = w0;
    register float *pos __asm__("$16") = pos0;
    register char *cam __asm__("$18") = cam0;
    char q[0x10] __attribute__((aligned(16)));
    char mtx[0x40] __attribute__((aligned(16)));
    float res[4] __attribute__((aligned(16)));
    register char *m __asm__("$3");
    register int t0 __asm__("$8"), t1 __asm__("$9"), t2 __asm__("$10"), t3 __asm__("$11"), t4 __asm__("$12"), t5 __asm__("$13"), t6 __asm__("$14"), t7 __asm__("$15");
    register char *mA __asm__("$2");
    register char *pp __asm__("$4");
    int flag;
    float dot;
    float y;
    float lim;

    __asm__("" : "+r"(w), "+r"(pos), "+r"(cam));
    flag = *(int *)(w + 0xE8);
    *(s128 *)q = *(s128 *)(src + 0x470);
    if (flag != 0)
        StabilizeToYRotQuaternion(q);
    pp = *(char **)(cam + 0x134);
    __asm__("" : "+r"(pp));
    mA = mtx;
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
                         : : "r"(mA), "r"(q), "r"(pp));
    m = mtx;
    __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq %0, 0x0(%8)\n"
                         "lq %1, 0x10(%8)\n"
                         "lq %2, 0x20(%8)\n"
                         "qmfc2.ni %3, vf0\n"
                         "pextlw %4, %1, %0\n"
                         "pextuw %5, %1, %0\n"
                         "pextlw %6, %3, %2\n"
                         "pextuw %7, %3, %2\n"
                         "pcpyld %0, %6, %4\n"
                         "pcpyud %1, %4, %6\n"
                         "pcpyld %2, %7, %5\n"
                         "pcpyud %3, %5, %7\n"
                         "qmtc2.ni %0, vf24\n"
                         "qmtc2.ni %1, vf25\n"
                         "qmtc2.ni %2, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%8)\n"
                         "sqc2 vf25, 0x10(%8)\n"
                         "sqc2 vf26, 0x20(%8)\n"
                         "sqc2 vf29, 0x30(%8)\n"
                         : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                         : "r"(m) : "memory");
    pos[3] = 1.0f;
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(res), "r"(pos), "r"(m) : "memory");
    y = res[1];
    res[1] = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(res) : "$2");
    lim = *(float *)(w + 0x3CC);
    if (dot <= lim * lim && __builtin_fabsf(y) <= *(float *)(w + 0x3D0))
        return 1;
    return 0;
}

void resetPassageWork(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x380)) = 0;
}

int pathDetectCollision(void *path, Vec4f *out, float *from, float *to, void *obj)
{
    ClipResult res;
    Vec4f d;

    if (obj == 0) {
        return 0;
    }
    if (ClipCollisionDirectCallBackDoubleSide(&res, to, from, obj, 2, func_000FAEC8(path), 0, 0, pathJudgeFunc, 0) == 0) {
        return 0;
    }
    vu0_sub4(d, from, res.pos.f);
    vu0_normalize3(d, d);
    vu0_scale3(d, d, 0.1f);
    vu0_add4(res.pos.f, res.pos.f, d);
    res.pos.f[3] = 1.0f;
    *(u_long128 *)out = res.pos.q;
    return 1;
}

int pathDetectCollision2(void *path, Vec4f *out, float *from, float *to, void *obj)
{
    ClipResult res;
    Vec4f d;

    if (obj == 0) {
        return 0;
    }
    if (ClipCollisionDirectCallBack(&res, from, to, obj, func_000FAEC8(path), 0, 0, pathJudgeFunc, 0) == 0) {
        return 0;
    }
    vu0_sub4(d, from, res.pos.f);
    vu0_normalize3(d, d);
    vu0_scale3(d, d, 0.1f);
    vu0_add4(res.pos.f, res.pos.f, d);
    res.pos.f[3] = 1.0f;
    *(u_long128 *)out = res.pos.q;
    return 1;
}

PathE *getPathDataAddr(char *w, int id)
{
    PathSet *s = &B_001A57E8[*(int *)(w + 0x3C50)];
    int i;
    for (i = 0; i < s->n; i++) {
        if (id == *(int *)(s->e[i].data + 0x1C))
            return &s->e[i];
    }
    return 0;
}

Line *getLineDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getLineData(e->lines, b);
    return 0;
}

Point *getPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getPointData(e->points, b);
    return 0;
}

unsigned short *getConnectLineArrayByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getConnectLineArray(e->points, b);
    return 0;
}

char *getConnectPointData(char *w, int area, int id, unsigned int *out)
{
    PathE *e;
    unsigned int i;
    char *p;

    if (area != -1 && id != -1) {
        e = findPathE(w, area);
        if (e != 0 && (unsigned int *)e->points != 0) {
            for (i = 0; i < *(unsigned int *)e->points; i++) {
                p = (char *)getPointData((unsigned int *)e->points, i);
                if (*(short *)(p + 0x22) == id) {
                    if (out != 0)
                        *out = i;
                    return p;
                }
            }
        }
    }
    return 0;
}

int pathJudgeFunc(void *surface)
{
    unsigned long attribute;
    unsigned long kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    flags = attribute & (0xF800UL << 20);
    kind = attribute & 0x7C000000;
    mode = attribute & (0xF000UL << 30);
    if (attribute & (0x8000UL << 46))
        return 0;
    if (flags == (0x8000UL << 18) || flags == (0xB800UL << 20) || kind == 0x7C000000)
        return 1;
    if (kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xA000UL << 18) ||
        flags == (0xE000UL << 18) || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

int addPassageInsertPos(PathWork *work, void *pos)
{
    int count;
    int i;

    count = work->count;
    if (work->mode != 0)
        return 0;
    if (count == 20)
        count--;
    /* Preserve the original forward overlapping copy; see issue #1073. */
    for (i = 0; i < count; i++)
        work->pass8[i + 1] = work->pass8[i];
    if ((unsigned int)work->count < 20)
        work->count++;
    return forceAddPassageWork(work, -1, -1, pos, -1, 0);
}

int forceSetWayFinish(char *p)
{
    int s;
    if (*(int *)(p + 0x3A0) == 0) {
        s = *(int *)(p + 0x380);
        if (s == 1) {
            resetPassageWork(p);
            *(int *)(p + 0x408) = s;
            return 1;
        }
    }
    return 0;
}

int forceAddPassageWork(PathWork *manager, int id, int param, s128 *pos, int type, int index)
{
    Passage *work = &manager->pass[index];

    if (index < 20) {
        work->pos.q = *pos;
        work->x1A = 1;
        work->point = id;
        work->area = param;
        work->line = type;
        work->x18 = 0;
        work->last = 0;
        return 1;
    }
    return 0;
}

char *getPointDataFromEvent(char *w, int id, int *idx)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    if (idx != 0)
        *idx = -1;
    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].points;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *p = getPointData(arr, j);

            if (p != 0 && id == *(short *)(p + 0x1C)) {
                if (idx != 0)
                    *idx = j;
                return p;
            }
        }
    }
    return 0;
}

static inline char *findPoint(char *w, int id)
{
    PathSet *s = getPathInfo(w);
    int i;
    unsigned int j;

    for (i = 0; i < s->n; i++) {
        int *arr = s->e[i].points;

        if (arr == 0)
            continue;
        for (j = 0; j < *arr; j++) {
            char *p = getPointData(arr, j);

            if (p != 0 && id == *(short *)(p + 0x1C))
                return p;
        }
    }
    return 0;
}

int getPointPosFromEvent(char *w, int id, s128 *out)
{
    char *p = findPoint(w, id);

    if (p != 0) {
        *out = *(s128 *)p;
        return 1;
    }
    return 0;
}

int getRootPointIdxForGroupID(char *w, int id, int path, int *out)
{
    PathSet *s = &B_001A57E8[*(int *)(w + 0x3C50)];
    PathE *e;
    unsigned int i;
    int k;

    if (path < 0) {
        for (k = 0; k < s->n; k++) {
            PathE *p = &s->e[k];

            if (p->roots != 0) {
                for (i = 0; i < *(unsigned int *)p->roots; i++) {
                    if (id == *(int *)(getRootPointData(p->roots, i) + 0x10)) {
                        *out = *(int *)(p->data + 0x1C);
                        return i;
                    }
                }
            }
        }
    } else {
        e = getPathDataAddr(w, path);
        if (e != 0 && e->roots != 0) {
            for (i = 0; i < *(unsigned int *)e->roots; i++) {
                if (id == *(int *)(getRootPointData(e->roots, i) + 0x10)) {
                    *out = *(int *)(e->data + 0x1C);
                    return i;
                }
            }
        }
    }
    *out = -1;
    return -1;
}

char *getRootPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getRootPointData(e->roots, b);
    return 0;
}

void *getGoalPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getGoalPointData(e->goals, b);
    return 0;
}

void *getSubPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getSubPointData(e->subs, b);
    return 0;
}

void *getChildGoalPointIdxArrayByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getChildGoalPointIdxArray(e->roots, b);
    return 0;
}

void *getChildSubPointIdxArrayByAreaIdx(char *w, int b, int area)
{
    PathE *e = findPathE(w, area);

    if (e != 0)
        return getChildSubPointIdxArray(e->goals, b);
    return 0;
}

void *getColiGroupByUserPathWork(char *w)
{
    int v = *(int *)(w + 0x3C50);
    if (v == 0)
        return gcGlobalVar + 0x238;
    if (v == 1)
        return gcGlobalVar + 0x234;
    return 0;
}

static int func_000FA168(char *obj0, int a1, int a2, s128 *src, int t0)
{
    register int ok __asm__("$2") = 0;
    register char *obj __asm__("$10") = obj0;
    register int n __asm__("$4") = *(int *)(obj + 0x380);

    if ((unsigned)n < 0x13) {
        Passage *e;
        if (n < 0x14) {
            register int off __asm__("$2") = n << 5;
            __asm__("" : "+r"(off));
            e = (Passage *)(obj + off + 0x100);
        } else {
            e = 0;
        }
        e->pos.q = *src;
        e->x1A = 1;
        e->point = a1;
        e->area = a2;
        e->x18 = 0;
        e->line = t0;
        e->last = 0;
        ok = 1;
        *(int *)(obj + 0x380) = *(int *)(obj + 0x380) + 1;
    }
    return ok;
}

static inline int addEnt(PathWork *w, s128 *p, int a1, int a2, int a3)
{
    Passage *e;

    if ((unsigned)w->count >= 0x13)
        return 0;
    e = passSlot(w, w->count);
    e->pos.q = *p;
    e->x1A = 1;
    e->point = a1;
    e->area = a2;
    e->line = a3;
    e->x18 = 0;
    e->last = 0;
    w->count++;
    return 1;
}

static void func_000FA1D0(PathWork *w, int a1, int a2, int a3)
{
    s128 *p = (s128 *)getPointDataByAreaIdx(w, a1, a2);

    if (p == 0)
        return;
    if (addEnt(w, p, a1, a2, a3))
        passAt(w, w->count - 1)->last = 1;
}

static void func_000FA2C0(char *pa0)
{
    *(int *)(pa0 + 0x40) = -1;
    *(s128 *)(pa0 + 0x30) = *(s128 *)(pa0 + 0x0);
    *(s128 *)(pa0 + 0x50) = *(s128 *)(pa0 + 0x0);
}

/* 12-argument candidate scorer. a3 and t2 (the cntB value and the third counter array) live in volatile stack
   locals at sp+0x20/0x24, stored in the prologue and reloaded at each use as in the Original. RO_001812F0 is a const
   read-only static, so its load schedules ahead of the counter stores. The best pin is declared after the va local,
   which makes the prologue load va (sp+0x90) last like the Original. */
static void func_000FA2D8(char *cam0, int a10, int a20, int a3, int *cntA0, int *cntB0, int *cntC, int *cnt0, int *flag0, char *vb0, char *va0, float *best0)
{
    register char *cam __asm__("$18") = cam0;
    register int a1 __asm__("$20") = a10;
    register int a2 __asm__("$30") = a20;
    register int *cntA __asm__("$21") = cntA0;
    register int *cntB __asm__("$23") = cntB0;
    register int *cnt __asm__("$17") = cnt0;
    register int *flag __asm__("$19") = flag0;
    register char *vb __asm__("$16") = vb0;
    float d[4] __attribute__((aligned(16)));
    float e[4] __attribute__((aligned(16)));
    float dot;
    char *pd;
    char *va = va0;
    register float *best __asm__("$22") = best0;
    volatile int sp20 = a3;
    int *volatile sp24 = cntC;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(va), "r"(vb) : "memory");
    pd = ((char *(*)())getPointDataByAreaIdx)();
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(e), "r"(pd), "r"(vb) : "memory");
    if (*(int *)(cam + 0xEC) != 0) {
        d[1] = 0.0f;
        e[1] = 0.0f;
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(e) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(d), "r"(e) : "$2");
    if (dot <= *(float *)(cam + 0x3B0)) {
        if (*flag != 0) {
            *cnt = 0;
            *flag = 0;
        }
        cntA[*cnt] = a1;
        { register int v __asm__("$3") = sp20; cntB[*cnt] = v; }
        sp24[*cnt] = a2;
        *cnt += 1;
        *flag = 0;
        *best = RO_001812F0;
    } else if (*cnt == 0 || (*flag != 0 && dot < *best)) {
        { register int one __asm__("$4") = 1;
        *cnt = 0;
        cntA[0] = a1;
        { register int v __asm__("$3") = sp20; cntB[*cnt] = v; }
        sp24[*cnt] = a2;
        *best = dot;
        *cnt += 1;
        *flag = one; }
    }
}

static int func_000FA500(void *a, void *b, void *c, Line *p, void *d)
{
    if (((int (*)())func_000FACE0)(d, a) == 0)
        return func_000FA610(c, a, b, p->width);
    return 0;
}

static int func_000FA588(void *a, void *b, void *c, Line *p, void *d)
{
    if (((int (*)())func_000FACE0)(d, a) == 0)
        return func_000FA610(a, c, b, p->width);
    return 0;
}

static int func_000FA610(void *a, void *b, void *c, float max)
{
    float d = CalcDistancePointAnd2Point(a, b, c);

    if (0.0f <= d && d <= max)
        return 1;
    return 0;
}

static int func_000FA658(void *w, void *pos, int b, int area)
{
    Line *l = getLineDataByAreaIdx(w, b, area);
    void *p0;
    void *p1;

    if (l != 0) {
        p0 = getPointDataByAreaIdx(w, l->from, area);
        p1 = getPointDataByAreaIdx(w, l->to, area);
        if (p0 != 0 && p1 != 0)
            return func_000FA610(pos, p0, p1, l->width);
    }
    return 0;
}

static int func_000FA720(void *w, int x, int y, int a, int b)
{
    Node *tbl;
    int i;
    Line *l;

    tbl = B_001A03E8;

    i = func_000FA7E0(w, a, b);
    while (i != tbl[i].parent) {
        l = getLineDataByAreaIdx(w, tbl[i].line, tbl[i].area);
        if (l != 0 && l->prio > 0x80) {
            return 1;
        }
        i = tbl[i].parent;
    }
    return 0;
}

static int func_000FA7E0(PathWork *g, int base, int id)
{
    PathSet *t = &B_001A57E8[g->type];
    int sum = 0;
    int i;
    if (base >= 0 && id >= 0) {
        for (i = 0; i < t->n; i++) {
            if (id == *(int *)(t->e[i].data + 0x1C)) return sum + base;
            if (t->e[i].points != 0) sum += *(int *)t->e[i].points;
        }
    }
    return -1;
}

/* Can the path point be used in this mode, and is it reachable from pos? mode 0 needs flag 1 on the point, mode 1 flag 2 (unless w+0x38C allows any); it must also have a usable line. With check set, the way between pos and the point is tested for collision, from the point when back is set. */
static int func_000FA870(char *w, int point, int area, s128 *pos, int mode, int check, int back, int *tries)
{
    Point *p = ptByArea(w, point, area);

    if ((mode == 0 && (p->flags & 1) != 0) || (mode == 1 && (W(int, 0x38C) != 0 || (p->flags & 2) != 0))) {
        int found = 0;
        unsigned short *list = clByArea(w, point, area);
        int mask = 1;
        unsigned int i;

        if (mode != 0)
            mask = mode == 1 ? 2 : 0;

        for (i = 0; i < p->lineCount; i++) {
            Line *line = lnByArea(w, list[i], area);

            if ((line->flags & 4) != 0)
                continue;
            if ((mask & line->flags) != 0 || (mode == 1 && W(int, 0x38C) != 0)) {
                found = 1;
                break;
            }
        }
        if (found != 0) {
            if (check != 0) {
                char geom[0x50] __attribute__((aligned(16)));
                s128 from;
                s128 to;
                int (*judge)() = pathJudgeFunc;
                int group;

                if (tries != 0)
                    (*tries)++;
                if (back == 0) {
                    from = *pos;
                    to = p->pos.q;
                } else {
                    from = p->pos.q;
                    to = *pos;
                }
                if (back != 0 && W(int, 0x3C50) == 1)
                    judge = func_000FADD0;
                group = getPathColiGroupByType(W(int, 0x3C50));
                if (func_000FACB0(geom, &from, &to, group, func_000FAEC8(w), judge) != 0)
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}

static int func_000FAC10(char *w, void *from, void *to)
{
    char buf[0x50];

    if (*(int *)(w + 0xF4) == 0) {
        int g = getPathColiGroupByType(*(int *)(w + 0x3C50));

        return func_000FACB0(buf, from, to, g, func_000FAEC8(w), pathJudgeFunc);
    }
    return ((int (*)(void *, void *, void *, float, int, int, int))widePathCollisionDirect)(w, from, to, *(float *)(w + 0x3C3C), *(int *)(w + 0x3C40), *(int *)(w + 0xF0), 0) != 0;
}

static int func_000FACB0(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1)
{
    int r = 0;
    if (a3)
        r = ClipCollisionDirectCallBack(a0, a1, a2, a3, t0, 0, 0, t1, 0);
    return r;
}

static int func_000FACE0(char *p, void *a, void *b)
{
    return ((int (*)(void *, void *, void *, float, int, int, int))widePathCollisionDirect)(p, a, b, *(float *)(p + 0x3C3C), *(int *)(p + 0x3C40),
                                   *(int *)(p + 0xF0), 0) != 0;
}

static int func_000FAD10(char *w, void *from, void *to)
{
    char buf[0x50];
    int g = getPathColiGroupByType(*(int *)(w + 0x3C50));

    return func_000FACB0(buf, from, to, g, func_000FAEC8(w), pathJudgeFunc);
}

static int func_000FAD88(char *p, void *a, void *b)
{
    char buf[0x50];
    void *obj = *(void **)(p + 0x3C4);
    if (obj != 0) {
        return ClipCollisionDirectCallBackOneObj(buf, a, b, obj, 0, 0, 0, 0);
    }
    return 0;
}

static int func_000FADD0(void *surface)
{
    unsigned long attribute;
    unsigned long kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    flags = attribute & (0xF800UL << 20);
    kind = attribute & 0x7C000000;
    mode = attribute & (0xF000UL << 30);
    if (attribute & (0x8000UL << 46))
        return 0;
    if (flags == (0xB800UL << 20) || kind == 0x7C000000)
        return 1;
    if (kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0x8000UL << 18) ||
        flags == (0xA000UL << 18) || flags == (0xE000UL << 18) || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

static void *func_000FAEC8(PathWork *g)
{
    if (g->type != 1) return 0;
    if (g->playerWayColCheck != 0 && B_001A5A4C != 0 && *(int *)(B_001A5A4C + 0x5B0) != 0) return 0;
    return func_000FB190;
}

static inline void normalizeXYZ(float *output, const float *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}

static inline PathE *findAreaE(PathWork *g, int id)
{
    PathSet *t = &B_001A57E8[g->type];
    int i;
    for (i = 0; i < t->n; i++) {
        if (id == *(int *)(t->e[i].data + 0x1C)) return &t->e[i];
    }
    return 0;
}

static int func_000FAF18(PathWork *g, int unused, int idx, int id, float maxDot, float *outDot, int *outIdx, int *outId)
{
    float v[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    PathE *e = findAreaE(g, id);
    float *pt = e ? (float *)getPointData(e->points, idx) : 0;
    float dot;

    if (maxDot <= -1.0f) return 1;
    vu0_sub4(v, pt, g->pos.f);
    normalizeXYZ(v, v);
    if (g->angleStabilizeY) {
        *(s128 *)b = *(s128 *)g->heading.f;
        *(s128 *)a = *(s128 *)v;
        b[1] = 0.0f;
        a[1] = 0.0f;
        normalizeXYZ(a, a);
        normalizeXYZ(b, b);
        dot = vu0_dot3(a, b);
    } else {
        dot = vu0_dot3(v, g->heading.f);
    }
    if (dot < maxDot) {
        if (outDot != 0 && *outDot < dot) {
            *outDot = dot;
            if (outIdx) *outIdx = idx;
            if (outId) *outId = id;
        }
        return 0;
    }
    return 1;
}

static int func_000FB160(char *p)
{
    if (0.0f < *(float *)(p + 0x3C3C) && *(int *)(p + 0x3C40) > 0) {
        return 1;
    }
    return 0;
}

static int func_000FB190(int a)
{
    return *(int *)(B_001A5A4C + 0x5B0) != a;
}
