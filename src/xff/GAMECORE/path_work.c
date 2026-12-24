#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* User path work: passage list building over the four path tables, node search, attainment setters and
 * event lines. */
#include "port.h"
#include "script_ctrl_work.h"
#include "object_class.h"
#include "gamecore/path_work.h"
#include "vu0.h"

#ifdef TARGET_PC
#define PORT_isPointInDirection_1(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, float, int, int, int))isPointInDirection)(a0, a1, a2, a3, a7, a4, a5, a6)
#else
#define PORT_isPointInDirection_1 \
    ((int (*)(char *, Vec4 *, int, int, float *, int *, int *, float))isPointInDirection)
#endif
#ifdef TARGET_PC
#define PORT_widePathCollisionDirect_2(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, int, int, float))widePathCollisionDirect)(a0, a1, a2, a4, a5, a6, a3)
#else
#define PORT_widePathCollisionDirect_2 \
    ((int (*)(void *, void *, void *, float, int, int, int))widePathCollisionDirect)
#endif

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
static const int RO_001812D0 = PS2_MAX_BITS;
static const int RO_001812D4 = PS2_MIN_BITS;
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
extern ObjCharacter *GetCharacterClass(int);
extern ObjLayout *GetLayoutClass(void *);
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
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, void *, int, int, int, int);
extern void ReconstructCollisionEdgeLinkDBVWallFinder(int, void *);
extern int ClipEdgeLinkDBFinder(ClipHit *, void *, void *, int, float);
extern float CalcDistancePointAnd2Point(void *, void *, void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(int);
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

static void extendWanderPath(PathWork *w);
static int searchPath(PathWork *w);
static int updatePassage(PathWork *w, int owner);
static int buildPassageFromNodes(PathWork *g);
static void shortenPathStart(PathWork *g, int flag);
static int searchAreaNodes(char *w, int startIdx, int startArea, int goalIdx, int goalArea);
static void startPathAtNearestPoint(PathWork *w);
static int arePathAreasLoaded(PathWork *a);
static void relaxPathNode(PathWork *a0, NodeList *list, int a2, int a3, int t0, int t1, float f);
static int checkPointReached(PathWork *w, char *chara, char *lay);
static int isPathStartUsable(PathWork *o);
static void avoidWallAhead(PathWork *g, int obj);
static int chkAttainExecColumn(PathWork *w0, float *pos0, char *cam0, char *src);
static int addGoalPassage(PathWork *obj0, int a1, int a2, s128 *src, int t0);
static void addPointPassage(PathWork *w, int a1, int a2, int a3);
static void resetPathTrail(PathWork *pa0);
static void scoreWanderCandidate(PathWork *cam0, int a10, int a20, int a3, int *cntA0, int *cntB0, int *cntC,
                                 int *cnt0, int *flag0, char *vb0, char *va0, float *best0);
static int canSkipToNextLine(void *a, void *b, void *c, Line *p, void *d);
static int canSkipFirstLine(void *a, void *b, void *c, Line *p, void *d);
static int isPointNearLine(void *a, void *b, void *c, float max);
static int isPointNearPathLine(void *w, void *pos, int b, int area);
static int hasHighPriorityLine(void *w, int x, int y, int a, int b);
static int getPathNodeNo(PathWork *g, int base, int id);
static int isPathPointUsable(PathWork *w, int point, int area, s128 *pos, int mode, int check, int back, int *tries);
static int isWayBlocked(PathWork *w, void *from, void *to);
static int clipPathRay(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1);
static int isWideWayBlocked(PathWork *p, void *a, void *b);
static int isRayBlocked(PathWork *w, void *from, void *to);
static int isBlockedBySelfCol(PathWork *p, void *a, void *b);
static int pathGroundJudge(void *surface);
static void *getPathObjJudge(PathWork *g);
static int isPointInDirection(PathWork *g, int unused, int idx, int id, float maxDot, float *outDot, int *outIdx,
                              int *outId);
static int hasWideRay(PathWork *p);
static int isNotIgnoredPathObj(int a);
/* The table of area id in the set of this work's type. */
static inline PathE *findPathE(PathWork *w, int id)
{
    PathSet *s = &B_001A57E8[w->type];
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
        setSearchRadius(work, vu0_sqrt(r));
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
void updateUserPathWork(int owner, PathWork *w)
{
    ObjCharacter *cls = GetCharacterClass(owner);
    int pa, pb;

    w->x400 = 0;
    w->appending = 0;
    w->prevPos.q = (*(u128 *)((char *)w + 0x0));
    w->x42C = -1;
    w->x430 = -1;
    w->pos.q = *(u128 *)*(int *)((char *)cls + 0x134);
    vu0_axisZ((char *)&w->heading, (void *)cls->worldQuat);
    w->x3AC = w->x3A8;
    w->x3A8 = GetStageAreaNumberByPos(w);
    setDataHeaderFromAreaIdx(w);
    if (!arePathAreasLoaded(w)) {
        w->goalPoint = -1;
        w->goalArea = -1;
        w->x41C = -1;
        w->x420 = -1;
        w->x424 = -1;
        w->x428 = -1;
        w->x42C = -1;
        w->x430 = -1;
        w->startPoint = -1;
        w->startArea = -1;
        switch (w->x3A4) {
        case 0:
            w->finish = 0;
            searchPath(w);
            break;
        case 1:
            resetPassageWork(w);
            break;
        }
    }
    execPointListSort(w, (char *)&w->sortCount, w);
    {
        register int oa REGPIN("$19") = w->x41C;
        register int ob REGPIN("$18") = w->x420;
        getNearPoint(w, 0, &w->x41C, &w->x420, (char *)&w->sortCount, w, w->x39C == 0, 0);
        if (oa != -1 && ob != -1 && w->x41C != oa && w->x420 != ob
            && isPathPointUsable(w, oa, ob, w, 0, 1, 0, 0)) {
            void *p = getPointDataByAreaIdx(w, w->x41C, w->x420);
            void *q = getPointDataByAreaIdx(w, oa, ob);
            if (p != 0 && q != 0) {
                float d = vu0_dist3(w, p) + 0.5f;
                if (vu0_dist3(w, q) < d) {
                    w->x41C = oa;
                    w->x420 = ob;
                }
            }
        }
    }
    if (w->lastExecRayChk != w->execRayChk) {
        w->finish = 0;
        searchPath(w);
    }
    if (w->target != 0) {
        int id = w->target;
        if (w->linked == 0) {
            w->target = 0;
            id = 0;
        }
        if (id != 0) {
            ObjCharacter *c2 = GetCharacterClass(id);
            Vec4 v;
            vu0_add4(v.f, (void *)c2->worldPos, (char *)&w->offset);
            v.f[3] = 1.0f;
            if ((w->type != 1 || *(char *)((char *)c2 + 0x10C0) != 0) && memcmp(&w->lastGoal, v.f, 0xC) != 0) {
                w->update = 1;
                (*(u128 *)((char *)w + 0x60)) = v.q;
                w->useTemp = 0;
                w->finish = 0;
            }
        }
    }
    if (w->mode == 0 && w->update != 0) {
        char *tgt = (char *)&w->goal;
        register char *lst REGPIN("$20") = (char *)&w->lastSortCount;
        int tries;
        char *cp;
        tries = 0;
        execPointListSort(w, lst, tgt);
        for (;;) {
            if (getNearPoint(w, 0, &pa, &pb, lst, tgt, w->x39C == 0, 1)) {
                if (pa == w->goalPoint && pb == w->goalArea) {
                    cp = getPassageWork(w, *(int *)&w->count - 1);
                    if (cp != 0) {
                        if (memcmp(&w->lastGoal, cp, 0xC) == 0) {
                            int ok = 0;
                            char *ln = getLineDataByAreaIdx(w, *(short *)(cp + 0x16), *(int *)(cp + 0x1C));
                            if (*(int *)&w->count != 1 || ln == 0 || *(unsigned short *)(ln + 0xE) < 0x81
                                || isPointNearPathLine(w, tgt, *(short *)(cp + 0x16), *(int *)(cp + 0x1C)))
                                ok = 1;
                            if (memcmp(&w->prevDir, &w->dir, 0xC) != 0 && w->hasDir != 0)
                                ok = 0;
                            if (ok) {
                                ((Vec4 *)cp)->q = (*(u128 *)((char *)w + 0x60));
                                w->update = 0;
                            }
                        } else if (w->execRayChk == 0 && w->type == 1) {
                            ((Vec4 *)cp)->q = *(u128 *)tgt;
                            w->update = 0;
                        }
                    }
                } else {
                    unsigned int i;
                    for (i = 0; i < w->count; i++) {
                        char *q = getPassageWork(w, i);
                        if (*(int *)(q + 0x10) != 0 && pa == *(short *)(q + 0x14) && pb == *(int *)(q + 0x1C)) {
                            *(int *)&w->count = i + 1;
                            addGoalPassage(w, w->goalPoint, w->goalArea, tgt, -1);
                            w->update = 0;
                            break;
                        }
                    }
                }
                break;
            }
            if (w->createTemp == 0)
                break;
            if (tries == 0) {
                if (w->createTemp == 1 && pathDetectCollision(w, (char *)&w->goal, w, w->goal.f, getPathColiGroupByType(w->type)))
                    w->useTemp = 1;
                else if (w->createTemp == 2 && pathDetectCollision2(w, (char *)&w->goal, w, w->goal.f, getPathColiGroupByType(w->type)))
                    w->useTemp = 1;
                else
                    break;
            }
            tries++;
            if (tries >= 2)
                break;
        }
        w->goalPoint = pa;
        w->goalArea = pb;
        (*(u128 *)((char *)w + 0x70)) = (*(u128 *)((char *)w + 0x60));
    }
    if (w->mode != w->x3A4) {
        switch (w->mode) {
        case 0:
            w->finish = 0;
            searchPath(w);
            break;
        case -1:
            w->finish = 0;
            break;
        case 1:
            startPathAtNearestPoint(w);
            break;
        }
    }
    switch (w->mode) {
    case 0:
        if (w->update != 0) {
            w->finish = 0;
            if (!searchPath(w))
                break;
        }
        if (w->finish == 0)
            updatePassage(w, owner);
        break;
    case 1:
        if (w->x40C == 0) {
            if (*(int *)&w->count == 0)
                startPathAtNearestPoint(w);
            if (w->x40C == 0)
                goto search;
        }
        if (!isWayBlocked(w, w, &w->lastGoal)) {
            w->x40C = 0;
            w->goalPoint = -1;
            w->goalArea = -1;
            resetPassageWork(w);
            addPointPassage(w, w->startPoint, w->startArea, -1);
            resetPathTrail(w);
        } else {
            updatePassage(w, owner);
        }
        if (w->x40C == 0)
        search:
            extendWanderPath(w);
        break;
    }
    if (w->mode == 0)
        w->update = 0;
    if (w->mode != -1) {
        char *pw = getPassageWork(w, 0);
        if (pw != 0) {
            while (checkPointReached(w, cls, cls))
                ;
            if (w->mode == 1 && w->x40C != 0
                && (*(int *)&w->count == 0 || w->goalPoint == *(short *)(pw + 0x14))) {
                w->x40C = 0;
                w->goalPoint = -1;
                w->goalArea = -1;
                resetPassageWork(w);
                addPointPassage(w, *(short *)(pw + 0x14), *(int *)(pw + 0x1C), -1);
                resetPathTrail(w);
            }
        }
    }
    w->x3A4 = w->mode;
    w->lastExecRayChk = w->execRayChk;
    (*(u128 *)((char *)w + 0xC0)) = (*(u128 *)((char *)w + 0xB0));
}

typedef struct {
    s128 pos;
    float lo;
    float hi;
    float ang;
    float h;
} Range;

/* Classifies pos against the attain range at w+0x3E0, seen from the camera:
 * 1 in range, 5 in range but outside the angle, otherwise 0 outside the
 * angle, 3 too near, 2 too far, 4 above or below. */
int chkAttainExecOffsetData(PathWork *w0, float *pos0, char *cam0, float *off0, char *src0, float ext)
{
    register PathWork *w REGPIN("$19") = w0;
    register float *pos REGPIN("$21") = pos0;
    register char *cam REGPIN("$18") = cam0;
    register float *off REGPIN("$16") = off0;
    register char *src REGPIN("$17") = src0;
    Vec4 m[4];
    Vec4 unit[4];
    Vec4 d;
    Vec4 c;
    Vec4 q;
    register Range *r REGPIN("$20");
    Vec4 *qp;
    register float *cp REGPIN("$2");
    register int flag REGPIN("$2");
    register s128 tq REGPIN("$3");
    register float lo REGPIN("$f1");
    float far, len, y, ang;
    register Vec4 *mA REGPIN("$2");
    register float *pp REGPIN("$3");
    register int t0 REGPIN("$8"), t1 REGPIN("$9"), t2 REGPIN("$10"), t3 REGPIN("$11"), t4 REGPIN("$12"), t5 REGPIN("$13"), t6 REGPIN("$14"), t7 REGPIN("$15");

    r = (Range *)&w->x3E0;
    ASM_BARRIER("" : "+r"(w), "+r"(pos), "+r"(cam), "+r"(off), "+r"(src));
    ASM_BARRIER("" : "+r"(r));
    lo = r->lo;
    far = lo + (r->hi - lo);
    iosUnitMatrix(unit);
    tq = r->pos;
    unit[3].q = tq;
    cp = *(float **)(cam + 0x134);
    unit[3].f[3] = 1.0f;
    vu0_add4(c.f, cp, off);
    tq = *(s128 *)(src + 0x470);
    flag = w->stabilizeY;
    c.f[3] = 1.0f;
    q.q = tq;
    if (flag != 0) {
        qp = &q;
        StabilizeToYRotQuaternion(qp);
    } else
        qp = &q;
    pp = c.f;
    mA = m;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(mA);
        EeReg o1 = EE_REG(qp);
        EeReg o2 = EE_REG(pp);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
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
                         : : "r"(mA), "r"(qp), "r"(pp));
#endif
    vu0_mulMatrix(m, m, unit);
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = {{0}};
        EeReg o3 = {{0}};
        EeReg o4 = {{0}};
        EeReg o5 = {{0}};
        EeReg o6 = {{0}};
        EeReg o7 = {{0}};
        EeReg o8 = EE_REG(m);
        vu0_load(24, EE_ADDR(o8, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&o0, EE_ADDR(o8, 0x0), 16);
        ee_load(&o1, EE_ADDR(o8, 0x10), 16);
        ee_load(&o2, EE_ADDR(o8, 0x20), 16);
        o3 = vu0_qmfc2(0);
        o4 = ee_pextlw(o1, o0);
        o5 = ee_pextuw(o1, o0);
        o6 = ee_pextlw(o3, o2);
        o7 = ee_pextuw(o3, o2);
        o0 = ee_pcpyld(o6, o4);
        o1 = ee_pcpyud(o4, o6);
        o2 = ee_pcpyld(o7, o5);
        o3 = ee_pcpyud(o5, o7);
        vu0_qmtc2(24, o0);
        vu0_qmtc2(25, o1);
        vu0_qmtc2(26, o2);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o8, 0x0), 24);
        vu0_store(EE_ADDR(o8, 0x10), 25);
        vu0_store(EE_ADDR(o8, 0x20), 26);
        vu0_store(EE_ADDR(o8, 0x30), 29);
        EE_OUT(t0, o0);
        EE_OUT(t1, o1);
        EE_OUT(t2, o2);
        EE_OUT(t3, o3);
        EE_OUT(t4, o4);
        EE_OUT(t5, o5);
        EE_OUT(t6, o6);
        EE_OUT(t7, o7);
    }
#else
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
#endif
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
void execPointListSort(PathWork *obj, int *out, Vec4 *pos)
{
    PointEntry *entries = (PointEntry *)(out + 1);
    PathSet *table;
    float radius;
    float radiusSq;
    unsigned int n = 0;
    unsigned int i;
    int a;
    union { Vec4 v; PointEntry e; } u __attribute__((aligned(16)));

    table = &B_001A57E8[obj->type];
    radius = obj->x3B8;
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
int getNearPoint(PathWork *w, int mode, int *outArea, int *outPoint, PointList *list, Vec4 *pos, int arg6, int arg7)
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
        if (isPathPointUsable(w, p->point, p->area, pos, mode, arg6, arg7, &cnt) == 0)
        {
          goto next;
        }
        pt = (Vec4 *)getPointDataByAreaIdx(w, p->point, p->area);
        if (arg7 != 0)
        {
          goto found;
        }
        if (isBlockedBySelfCol(w, pos, pt) == 0)
        {
          if ((mode == 1) && (PORT_isPointInDirection_1(
                  w, pos, p->point, p->area, &dist, &area, &point, *((float *) (w->x3B4))) != 0))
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
          best = vu0_dist3(pt, pos);
          goto next;
        }
        if ((best + (*((float *) ((char *)&w->x3C0)))) < vu0_dist3(pt, pos))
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
        if ((*((int *) ((char *)&w->searchPointMax))) <= cnt)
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
static void extendWanderPath(PathWork *w)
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

        if (clipPathRay(geom, w, to, group, getPathObjJudge(w), pathJudgeFunc) != 0) {
            startPathAtNearestPoint(w);
            goto out;
        }
    }
    if (w->type == 1 || w->type == 3) {
        if (w->count >= 2)
            goto out;
        if (w->count == 1 && vu0_distXZ(&w->pass[0], w) >= 45.0f) {
            ASM_BARRIER("");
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
        scoreWanderCandidate(w, other, curArea, list[i], points, lines, areas, &found, &flag, pt, &from, &best);
    }
skip:
    i++;
test:
    if (i < pt->lineCount)
        goto next;
    if (getConnectPointData(w, pt->linkArea, pt->linkId, &link) != 0)
        scoreWanderCandidate(w, link, pt->linkArea, -1, points, lines, areas, &found, &flag, pt, &from, &best);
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
        startPathAtNearestPoint(w);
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

static int searchPath(PathWork *w)
{
    int fresh = 0;
    int found = 0;
    int tried = 0;
    int miss = 0;
    int moved = 0;
    int flag = 0;
    s128 *p;
    int a, b;

    if (w->x400 != 0)
        return w->x404;
    w->x400 = 1;
    *(int *)&w->count = 0;
    if (w->execRayChk != 0)
        fresh = isWayBlocked(w, w, &w->lastGoal) == 0;
    if (w->goalPoint != -1 && w->goalArea != -1) {
        p = (s128 *)getPointDataByAreaIdx(w, w->goalPoint, w->goalArea);
        if (w->type == 1)
            { unsigned int t = *(unsigned short *)((char *)p + 0x1E); flag = t & 1; }
        miss = isWayBlocked(w, w, p) == 0;
        a = w->x41C;
        if (w->x41C != -1) {
            b = w->x420;
            if (b != -1) {
                s128 *q = (s128 *)getPointDataByAreaIdx(w, a, b);
                if (q != 0 && addPassage(w, a, b, q, -1))
                    passAt((PathWork *)w, *(int *)&w->count - 1)->last = 1;
                tried = 1;
                found = buildPassageFromNodes((PathWork *)w) != 0;
            }
        }
    }
    if (tried && !found) {
        *(int *)&w->count = 0;
        w->x404 = 0;
        return 0;
    }
    if (found)
        moved = hasHighPriorityLine(w, w->x41C, w->x420, w->goalPoint, w->goalArea);
    if (moved == 0) {
        if (fresh && !flag) {
            *(int *)&w->count = 0;
            addPassage(w, w->goalPoint, w->goalArea, (s128 *)&w->lastGoal, -1);
            w->x40 = -1;
            w->x50.q = w->x30.q = w->pos.q;
            w->x404 = 1;
            return 1;
        }
        if (miss) {
            a = w->goalPoint;
            b = w->goalArea;
            *(int *)&w->count = 0;
            {
            s128 *q = (s128 *)getPointDataByAreaIdx(w, a, b);
            if (q != 0 && addPassage(w, a, b, q, -1))
                passAt((PathWork *)w, *(int *)&w->count - 1)->last = 1;
            }
            w->x40 = -1;
            w->x50.q = w->x30.q = w->pos.q;
            addPassage(w, w->goalPoint, w->goalArea, (s128 *)&w->lastGoal, -1);
            w->x404 = 1;
            return 1;
        }
    }
    if (found) {
        w->x40 = -1;
        w->x50.q = w->x30.q = w->pos.q;
        w->x404 = 1;
        return 1;
    }
fail0:
    *(int *)&w->count = 0;
    w->x404 = 0;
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

/* Path passage update: picks the next passage entry, restarting the search (searchPath) when the current one is
   blocked. The empty asm before `goto redo` keeps the Original's separate jump; the one after avoidWallAhead keeps
   its two calls from merging. */
static int updatePassage(PathWork *w, int owner)
{
    s128 pos;
    Passage *e;
    unsigned int n = *(int *)&w->count;

    if (n == 0) {
        if (!searchPath(w))
            return 0;
        n = *(int *)&w->count;
        if (n == 0)
            return 0;
    }
    if (w->x39C != 0) {
        if (n < 2)
            goto end1;
        *passAt((PathWork *)w, 0) = *passAt((PathWork *)w, n - 1);
        *(int *)&w->count = 1;
        goto ret1;
    }
    if (w->x400 == 0) {
        e = (unsigned)w->x400 < n ? (Passage *)((char *)w + 0x100) : 0;
        if (e == 0)
            return 0;
        if ((e->last != 0 && isRayBlocked(w, w, e)) || isWideWayBlocked(w, w, e))
            goto redo;
        if (w->type == 1 && w->execRayChk != 0) {
            if (!isWayBlocked(w, w, &w->lastGoal)) {
                ASM_BARRIER("");
                goto redo;
            }
        }
        if (w->x41C != -1 && e->point != -1 && w->x41C != e->point) {
            if (searchAreaNodes(w, w->x41C, w->x420, e->point, e->area)) {
                Node *tbl = B_001A03E8;
                int found = 0;
                int i = getPathNodeNo(w, e->point, e->area);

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
                    if (!searchPath(w))
                        return 0;
                }
            }
        }
        n = *(int *)&w->count;
    }
    if (n == 1) {
        if (memcmp(&w->lastGoal, (char *)w + 0x100, 0xC) == 0) {
            avoidWallAhead(w, owner);
        ret1:
            ASM_BARRIER("");
            return 1;
        }
        n = *(int *)&w->count;
    }
    if (n == 0)
        goto ret0;
    if (memcmp(&w->lastGoal, (char *)w + (n << 5) + 0xE0, 0xC) != 0)
        buildPassageFromNodes((PathWork *)w);
    shortenPathStart(w, w->type == 1);
    if (w->type == 1) {
    if (w->mode == 0 && w->count < 4 && w->count >= 2) {
        Passage *a = passAt((PathWork *)w, w->mode);
        Passage *b = passAt((PathWork *)w, 1);

        if (pathDetectCollision2(w, &pos, a, b, getPathColiGroupByType(1))) {
            if (!isWideWayBlocked(w, w, &pos)) {
                Passage *d = (Passage *)((char *)w + 0x100);
                setPassage(d, &pos, a->point, a->area, -1, 1);
                *(int *)&w->count = 1;
                w->goal.q = pos;
                w->lastGoal.q = pos;
                w->goalPoint = a->point;
                w->goalArea = a->area;
                if (w->attainMode == 0) {
                    ObjCharacter *cls = GetCharacterClass(owner);
                    if (cls->controlMode != _getStopCtrlModeBaseMoveWork(getSCRDataCtrlWork(owner)->moveCtrl) && *(int *)&w->count != 0)
                        ((Passage *)getPassageWork(w, 0))->x18 = 1;
                }
            }
        }
        shortenPathStart(w, 0);
    }
    avoidWallAhead(w, owner);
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
static int buildPassageFromNodes(PathWork *g)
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
    if (searchAreaNodes(g, g->pass[g->count - 1].point, g->pass[g->count - 1].area, g->goalPoint, g->goalArea) == 0) {
        g->count = 0;
        return 0;
    }
    depth = 0;
    no = getPathNodeNo(g, g->goalPoint, g->goalArea);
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
    no = getPathNodeNo(g, area, idx);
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
 * the first way when a line test (canSkipToNextLine / canSkipFirstLine) or the direct
 * reachability checks allow it, then resets the work position. */
static void shortenPathStart(PathWork *g, int flag)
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
            if (!canSkipToNextLine(g, a, b, la, g))
                return;
            if (!isPathStartUsable(g))
                return;
            ((SU *)&b->line)->s = a->line;
            popWay(g);
            resetPos(g);
            return;
        } else if (la == 0 && lb != 0 && *(unsigned short *)(lb + 0xE) > 0x80) {
            if (!canSkipFirstLine(g, a, b, lb, g))
                return;
            if (!isPathStartUsable(g))
                return;
            popWay(g);
            resetPos(g);
        } else {
            if (la != 0 && *(unsigned short *)(la + 0xE) > 0x80)
                return;
            if (lb != 0 && *(unsigned short *)(lb + 0xE) > 0x80)
                return;
            if (isWideWayBlocked(g, g, b)) {
                if (!hasWideRay(g))
                    return;
                r = isRayBlocked(g, g, listAt8(g, 1));
                if (r)
                    return;
                r2 = isWideWayBlocked(g, g, listAt8(g, r));
                if (r2)
                    return;
                if (!isWideWayBlocked(g, listAt8(g, r2), listAt8(g, 1)))
                    return;
            }
            if (!isPathStartUsable(g))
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

static inline PathSet *getGrp(PathWork *w)
{
    return (PathSet *)((char *)B_001A03E8 + 0x5400) + w->type;
}

/* Best-first path search over the area nodes at B_001A03E8 (group table at +0x5400): resets the nodes, then repeatedly expands the newest closed node and moves the cheapest open one over, until the goal is reached. Returns whether the goal has a parent. getGrp being inline keeps the group address one constant; the empty asm keeps the first `return 0` in its own block. */
static int searchAreaNodes(char *w, int startIdx, int startArea, int goalIdx, int goalArea)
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
    start = getPathNodeNo(w, startIdx, startArea);
    goal = getPathNodeNo(w, goalIdx, goalArea);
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

            if ((*(EE_LONG *)&l->flags & 5) == 1) {
                int to = -1;

                if (idx == l->from && !((int)*(EE_LONG *)&l->flags & 0x40))
                    to = l->to;
                else if (idx == l->to && !((int)*(EE_LONG *)&l->flags & 0x20))
                    to = l->from;
                relaxPathNode(w, &work, id, to, area, link[i], l->cost);
            }
        }
        q = getConnectPointData(w, p->linkArea, p->linkId, &other);
        if (q != 0)
            relaxPathNode(w, &work, id, other, p->linkArea, -1, vu0_dist3(p->pos.f, q->pos.f));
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
        ASM_BARRIER("");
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

static void startPathAtNearestPoint(PathWork *w)
{
    int area = -1;
    int point = -1;

    w->finish = 0;
    *(int *)&w->count = 0;
    if (getNearPoint(w, 1, &area, &point, (char *)&w->sortCount, w, 0, 0)) {
        w->startPoint = area;
        w->startArea = point;
        w->x40C = 1;
        (*(u_long128 *)((char *)w + 0x60)) = (*(u_long128 *)((char *)w + 0x70)) = getPointDataByAreaIdx(w, area, point)->pos.q;
        execPointListSort(w, (char *)&w->lastSortCount, &w->lastGoal);
        if (!getNearPoint(w, 0, (int *)&w->goalPoint, (int *)&w->goalArea, (char *)&w->lastSortCount, &w->lastGoal, !w->x39C, 1)) {
            w->goalPoint = area;
            w->goalArea = point;
        }
    } else {
        w->goalPoint = -1;
        w->goalArea = -1;
        w->x40C = 0;
    }
}

int widePathCollisionDirect(PathWork *work, float *start, float *end, int n, int flag, int extra, float width)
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

    r = getPathColiGroupByType(work->type);
    if (r == 0)
        return r;
    if (ClipCollisionDirectCallBackDoubleSide(&res, start, end, getPathColiGroupByType(work->type), extra,
                                              getPathObjJudge(work), 0, 0, pathJudgeFunc, 0) != 0)
        return 1;
    r = 0;
    if (0.0f < width && n > 0) {
        cnt = n * 2 + 1;
        grp = getPathColiGroupByType(work->type);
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
            judge = *(int (**)())(work->x3C54);
        }
        for (i = hitL; i < cnt; i++) {
            if (i == n)
                continue;
            vu0_scale3(off, side, (float)i);
            vu0_add3(a, s0, off);
            vu0_add3(b, e0, off);
            a[3] = 1.0f;
            b[3] = 1.0f;
            if (ClipCollisionDirectCallBackDoubleSide(&res, a, b, grp, extra, getPathObjJudge(work), 0, 0, judge,
                                                      0) != 0) {
                if (i < n) {
                    hitL = 1;
                    dL = vu0_dist3(a, res.pos.f);
                    i = n;
                } else {
                    hitR = 1;
                    dR = vu0_dist3(a, res.pos.f);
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

static int arePathAreasLoaded(PathWork *a)
{
    unsigned n = *(unsigned *)((char *)a + 0x380);
    int i = 0;
    int key;

    if (n != 0) {
        do {
            key = *(int *)(passBytes(a, i, n) + 0x1C);
            if (key >= 0) {
                if (findArea((char *)B_001A57E8 + a->type * 0x98, key) == 0)
                    return 0;
            }
            i++;
        } while ((unsigned)i < (n = *(unsigned *)((char *)a + 0x380)));
    }
    {
        int k = a->x420;
        if (k >= 0) {
            if (findArea((char *)B_001A57E8 + a->type * 0x98, k) == 0)
                return 0;
        }
    }
    {
        int k = a->goalArea;
        if (k >= 0) {
            if (findArea((char *)B_001A57E8 + a->type * 0x98, k) == 0)
                return 0;
        }
    }
    return 1;
}

/* Static path-node relax: finds the node index for key t0 by summing sub-counts over the group entries (group table at B_001A03E8+0x5400, 152 bytes each), then relaxes node cost (stride 0x18) and links it into list a1. Needs -fno-strict-aliasing (list->head is reloaded after the cost store). The Original's loop guard tests sum < count while sum is still 0, then only i < count at the bottom: sum is pinned to $t3 so gcc cannot fold the guard, and the search is a do-while under that guard. Node address is offset-first; the first relax computes the new cost into its own local, and the second keeps the sum in a separate local with an empty memory asm before the cost store, matching the Original's store order. */
static void relaxPathNode(PathWork *a0, NodeList *list, int a2, int a3, int t0, int t1, float f)
{
    int cnt;
    register int sum REGPIN("$11") = 0;
    int idx;
    Node *n;
    Node *head;
    Node *nodes = B_001A03E8;
    PathSet *tbl = (PathSet *)((char *)nodes + 0x5400);
    PathSet *g = tbl + a0->type;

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
            ASM_BARRIER("" ::: "memory");
            n->cost = g;
        }
    }
}

/* Finds the nearest user-path point whose connected lines match flags,
 * optionally limited to one area; copies its position to out. */
int getNearPointPosUserPathWork(PathWork *w, u_long128 *out, u_long128 *pos, int flags, int area)
{
    PathSet *s = &B_001A57E8[w->type];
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

                    d = vu0_distSq(pd, pos);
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
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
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
                         : : "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
#endif
    vu0_setTrans(out, pos);
}

static inline void quatToRot(void *out, void *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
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
                         : : "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
#endif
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

static inline int clipWay(PathWork *w, void *from, void *to)
{
    char geom[0x50] __attribute__((aligned(16)));
    int group = getPathColiGroupByType(w->type);

    return clipPathRay(geom, from, to, group, getPathObjJudge(w), pathJudgeFunc);
}

static inline int clipWideWay(PathWork *w, void *from, void *to)
{
    if (w->wideRay == 0)
        return clipWay(w, from, to);
    return PORT_widePathCollisionDirect_2(w, from, to, w->x3C3C, w->x3C40, w->rayByRealCol, 0) != 0;
}

static inline int nearPoint(PathWork *w, char *chara, char *lay, Passage8 *cur)
{
    Vec4 rot;
    Vec4 m[4];
    Vec4 pos;
    float y;

    rot.q = *(s128 *)(chara + 0x470);
    if (w->stabilizeY != 0)
        levelRot(&rot);
    quatToMatrix(m, &rot, *(void **)(lay + 0x134));
    vu0_invert((float *)m, (float *)m);
    cur->pos.v.w = 1.0f;
    vu0_apply((float *)&pos, (float *)m, (float *)cur);
    y = pos.v.y;
    *(int *)&pos.v.y = 0;
    if (vu0_dot3(&pos, &pos) <= w->x3CC * w->x3CC && __builtin_fabsf(y) <= w->x3D0)
        return 1;
    return 0;
}

static inline int isWide(PathWork *w)
{
    if (w->x3C3C > 0.0f && w->x3C40 > 0)
        return 1;
    return 0;
}

static inline float facesPoint(PathWork *w, char *chara)
{
    Vec4 m[4];
    Vec4 dir;

    quatToRot(m, chara + 0x470);
    vu0_clear(&m[3]);
    vu0_invert((float *)m, (float *)m);
    vu0_apply((float *)&dir, (float *)m, w->dir.f);
    *(int *)&dir.v.y = 0;
    vu0_normalize3(&dir, &dir);
    return iosGetATan2fExact(dir.v.x, dir.v.z);
}

/* Has the character reached the current path point? If so, reports it through the callback and shifts the point off the front of the passage list. The test depends on the points left: passed or near the point, or the exact offset (and facing) for the last one. The empty asm in the last else keeps the Original's separate jump. */
static int checkPointReached(PathWork *w, char *chara, char *lay)
{
    Passage8 *cur = passage8(w, 0);
    int reached = 0;
    int i;

    if (cur == 0)
        return 0;
    if (w->count >= 2) {
        Vec4 to;
        Vec4 moved;
        Vec4 left;
        float dm;
        float dt;

        vu0_sub4(&moved, w, (char *)&w->x30);
        vu0_sub4(&to, cur, (char *)&w->x30);
        vu0_sub4(&left, cur, w);
        if (w->stabilizeY != 0) {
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
    if (w->mode == 1 && w->routeLock != 0)
        goto done;
    if (w->mode == 0 && *(int *)&w->count == 1 && w->x3F4 == 0.0f)
        goto done;
    if (w->count >= 2 || w->mode == 1) {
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
        if (w->hasDir == 0 || w->attainRad == 3.1415926f || w->attainMode != 0 || __builtin_fabsf(facesPoint(w, chara)) < w->attainRad)
            reached = 1;
        else
                ASM_BARRIER("");
    }
done:
    if (reached != 0) {
        if (*(int *)&w->count == 1 && w->locked != 0) {
            cur->x18 = 1;
            w->locked = 0;
        }
        if (cur->x18 != 0 && w->count < 2)
            goto fail;
        w->x424 = cur->point;
        w->x428 = cur->area;
        w->x42C = cur->point;
        w->x430 = cur->area;
        if (*(void **)&w->callBack != 0) {
            char *p = (char *)ptByArea(w, cur->point, cur->area);

            if (p != 0)
                (*(PassFunc *)((char *)w + 0x3C44))(w->callBackArg, *(short *)(p + 0x1C));
        }
        if (*(int *)&w->count != 0) {
            Passage8 *pass = (Passage8 *)((char *)w + 0x100);

            for (i = 0; (unsigned)i < *(int *)&w->count - 1U; i++) {
                *(Passage8 *)((char *)w + (i << 5) + 0x100) = *(Passage8 *)((char *)w + ((i + 1) << 5) + 0x100);
                ((Passage8 *)((char *)w + (i << 5) + 0x100))->x18 = 0;
            }
            (*(int *)&w->count)--;
        }
        w->x50.q = w->x30.q = w->pos.q;
        w->x40 = -1;
        if (w->mode == 0 && *(int *)&w->count == 0)
            w->finish = 1;
        return 1;
    }
fail:
    return 0;
}

/* Finds the nearest dead point of this kind within radius (reachable ones first, then any) and gives its
 * position and the one of its up to four angles that lies closest to the layout's heading. */
int getDeadPosAndQuaternion(int layout, PathWork *g, s128 *outPos, s128 *outQ, int id, float radius)
{
    float best = RO_001812E8;
    PathSet *ps = &B_001A57E8[g->type];
    char *found = 0;
    int pass;
    ObjLayout *cls = GetLayoutClass(layout);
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
                float d = vu0_distSq((void *)cls->worldPos, pt);

                j++;
                if (d < best && d < radius * radius && id == *(short *)(pt + 0x18)) {
                    int ok;

                    /* These rank outQ above pass for the last saved register. */
                    ASM_BARRIER("");
                    ASM_BARRIER("");
                    ASM_BARRIER("");
                    ok = 0;
                    if (pass != 2 || clipPathRay(tmp, (void *)cls->worldPos, pt, getPathColiGroupByType(g->type),
                                                 getPathObjJudge(g), pathJudgeFunc) == 0)
                        ok = 1;
                    ASM_BARRIER("" : : "f"(radius));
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

            ASM_BARRIER("");
            ASM_BARRIER("");
            *outPos = *(s128 *)found;
            first = 0;
            *outQ = *(s128 *)cls->worldQuat;
            vu0_axisZ(&tmp[0], (void *)cls->worldQuat);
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
                    vu0_axisZ(&tmp[2], outQ);
                    vu0_axisZ(&tmp[3], &tmp[1]);
                    if (vu0_dot3(&tmp[2], &tmp[0]) < vu0_dot3(&tmp[3], &tmp[0]))
                        *outQ = tmp[1];
                }
            }
            return 1;
        }
    }
    return 0;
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
    ASM_BARRIER("" : "+r"(r));
    return r;
}

/* Tests a reach along its first two anchor points: nothing may block the way to them, the second must
 * lie closer to the heading than the first (or within the limit), and the bend towards the third
 * anchor, or the rest direction, must stay within the limit. A limit of -1 accepts every direction. */
static int isPathStartUsable(PathWork *o)
{
    char hitA[0x50] __attribute__((aligned(16)));
    char hitB[0x50] __attribute__((aligned(16)));
    register int hit REGPIN("$2");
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
        vu0_sub4(&d1, p0, &o->pos);
        vu0_sub4(&d2, p1, &o->pos);
        vu0_normalize3(&d1, &d1);
        vu0_normalize3(&d2, &d2);
        a = vu0_dot3(&o->heading, &d1);
        b = vu0_dot3(&o->heading, &d2);
        if (!(a <= b)) {
            if (!(o->reductionCos <= b))
                goto zero;
        }
        if (o->count >= 3) {
            vu0_sub4(&d3, anchorAt(o, 2), p1);
            vu0_normalize3(&d3, &d3);
        } else {
            if (o->hasDir == 0)
                goto yes;
            d3.q = o->dir.q;
        }
        vu0_sub4(&d4, p1, p0);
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

/* vu0_scale3 passing the factor through $3. */
static inline void scaleViaV1(void *d, void *s, float k)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(s);
        EeReg o2 = EE_REG((float)(k));
        EeReg r3 = {{0}};
        r3 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r3);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $3, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $3, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s), "f"(k) : "$3", "memory");
#endif
}

/* Rotation matrix of a quaternion, with a zero position row. */
static inline void quatToMatrixZeroPos(Vec4 *out, Vec4 *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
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
        EeReg o0 = EE_REG(&out[3]);
        vu0_store(EE_ADDR(o0, 0x0), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&out[3]));
#endif
}

/* Called once a user path is down to its last way: when the straight segment
 * to it is blocked (ClipEdgeLinkDBFinder), and the wall faces against the move
 * or the two side probes straddle it, moves the way to 0.1 short of the hit.
 * The way[0] stores are written x10 and x18 before pos, which is how the
 * Original schedules them. */
static void avoidWallAhead(PathWork *g, int obj)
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
    ObjCharacter *cls;
    int hit;

    if (g->type != 1)
        return;
    if (g->count != 1)
        return;
    cls = GetCharacterClass(obj);
    hit = 0;
    t.q = listAt(g, 0)->pos.q;
    t.f[1] = g->pos.f[1];
    ReconstructCollisionEdgeLinkDBVWallFinder(cls->edgeLinkDB, cls->finder);
    if (ClipEdgeLinkDBFinder(&h, g, &t, cls->edgeLinkDB, 3.0f) == 0)
        return;
    vu0_sub4(&dir, &t, g);
    vu0_normalize3(&dir, &dir);
    if (vu0_dot3(&dir, &h.pos) < -0.93969262f) {
        hit = 1;
    } else {
        vu0_cross(&side, &dir, &YUnitVector);
        vu0_normalize3(&side, &side);
        scaleViaV1(&side, &side, *(float *)((char *)cls + 0x3E4));
        a1.q = g->pos.q;
        b1.q = t.q;
        a2.q = g->pos.q;
        b2.q = t.q;
        vu0_add4(&a1, &a1, &side);
        vu0_add4(&b1, &b1, &side);
        vu0_sub4(&a2, &a2, &side);
        vu0_sub4(&b2, &b2, &side);
        r.i[0] = ClipEdgeLinkDBFinder(&h1, &a1, &b1, cls->edgeLinkDB, 3.0f);
        r.i[1] = ClipEdgeLinkDBFinder(&h2, &a2, &b2, cls->edgeLinkDB, 3.0f);
        if (r.i[0] != 0 && r.i[1] != 0) {
            GetQuaternionByAxisDirZY(&q, &dir, &YUnitVector);
            quatToMatrixZeroPos(m, &q);
            vu0_invert(m, m);
            vu0_apply(&o1, m, &h1.pos);
            vu0_apply(&o2, m, &h2.pos);
            if (o1.f[0] > 0.0f && o2.f[0] < 0.0f)
                hit = 1;
        }
    }
    rp = &r;
    if (hit) {
        Passage *w;
        register int area REGPIN("$6");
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
            ObjCharacter *c = GetCharacterClass(obj);
            if (c->controlMode != _getStopCtrlModeBaseMoveWork(getSCRDataCtrlWork(obj)->moveCtrl)) {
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

void resetUserPathWork(int obj, PathWork *w)
{
    ObjCharacter *cc = GetCharacterClass(obj);
    int area;

    *(int *)&w->count = 0;
    w->update = 0;
    w->hasDir = 0;
    w->locked = 0;
    w->goalPoint = -1;
    w->goalArea = -1;
    w->startPoint = -1;
    w->startArea = -1;
    if (w->linked != 0) {
        w->linked = 0;
        DeleteTwoWayLink(w->link);
    }
    w->target = 0;
    w->finish = 0;
    w->x40C = 0;
    w->useTemp = 0;
    w->x41C = -1;
    w->x420 = -1;
    w->x424 = -1;
    w->attainRad = 3.14159251f;
    w->x428 = -1;
    w->x42C = -1;
    w->x430 = -1;
    w->attainMode = 0;
    w->mode = -1;
    w->x3A4 = -1;
    w->pos.q = *((Word *)((char *)cc + 0x134))->v;
    w->prevPos.q = *((Word *)((char *)cc + 0x134))->v;
    vu0_axisZ((char *)&w->heading, ((Word *)((char *)cc + 0x13C))->v);
    area = GetStageAreaNumberByPos((void *)cc->worldPos);
    w->x3A8 = area;
    w->x3AC = area;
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

void setSelfColAndNearMinDist(PathWork *p, int a1, float f1)
{
    p->x3C0 = f1;
    p->selfCol = a1;
}

int setLockPassageWork(PathWork *work, int locked)
{
    if (*(int *)&work->count != 0) {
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

int setRayCutPassageWork(PathWork *work, unsigned int index, int cut)
{
    if (index < work->count) {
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

void setPassageCallBack(PathWork *p, int a1, int a2)
{
    p->callBack = a2;
    p->callBackArg = a1;
}

void deleteUserPathWork(PathWork *p)
{
    if (p->linked != 0) {
        p->linked = 0;
        DeleteTwoWayLink((Link *)(p->link));
    }
}

void setUserPathMode(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3A0)) = arg1;
}

void setPassageRangeData(PathWork *p, float f1, float f2)
{
    p->x3CC = f1;
    p->x3D0 = f2;
}

void setAttainRangeData(PathWork *pa0, char *pa1, float f12, float f13, float f14, float f15)
{
    pa0->x3E0.q = *(s128 *)(pa1 + 0x0);
    pa0->x3F0 = f12;
    pa0->x3F4 = f13;
    pa0->x3F8 = f14;
    pa0->x3FC = f15;
}

void setAttainRangeStruct(void *arg0, void *arg1)
{
    (*(EE_LONG *)((char *)(arg0) + 0x3E0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0));
    (*(EE_LONG *)((char *)(arg0) + 0x3E8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 8));
    (*(EE_LONG *)((char *)(arg0) + 0x3F0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x10));
    (*(EE_LONG *)((char *)(arg0) + 0x3F8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x18));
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

void setAttainmentObj(PathWork *w, void *obj)
{
    if (obj == *(void **)&w->target)
        return;
    w->update = 1;
    if (w->linked != 0) {
        w->linked = 0;
        DeleteTwoWayLink((Link *)(w->link));
    }
    *(void **)&w->target = obj;
    if (obj != 0) {
        AddTwoWayLinkNext((char *)GetLayoutClass(obj) + 0x118, w->link);
        w->linked = 1;
    }
    w->useTemp = 0;
    w->hasDir = 0;
    w->locked = 0;
    vu0_clear((char *)&w->offset);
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
    vu0_sub4(&d, target, pos);
    vu0_unit3(&d);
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
    vu0_sub4(&d, target, pos);
    vu0_unit3(&d);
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
            AddTwoWayLinkNext((char *)GetLayoutClass(obj) + 0x118, a->link);
            a->linked = 1;
        }
        a->useTemp = 0;
        a->hasDir = 0;
        a->locked = 0;
        vu0_clear(&a->offset);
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
        AddTwoWayLinkNext((char *)GetLayoutClass((void *)target) + 0x118, a->link);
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

int useTempAttain(PathWork *p)
{
    if (p->mode != 0) {
        goto no;
    }
    if (p->useTemp == 0) {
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

void setSearchRadius(PathWork *w, float radius)
{
    if (radius < 0.0f) {
        w->x3B8 = vu0_sqrt(RO_001812EC);
    } else {
        w->x3B8 = radius;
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

void setPathRayWideParam(PathWork *p, int a1, float f1)
{
    p->x3C3C = f1;
    p->x3C40 = a1;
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

int chkAttainExecOffsetRadius(int a, int b, int c, int d PS2_IMPLICIT(, float ext))
{
#ifdef TARGET_PC
    return chkAttainExecOffsetData((PathWork *)a, (float *)b, (char *)c, (float *)&ZeroVector, (char *)d, ext);
#else
    return ((int (*)())chkAttainExecOffsetData)(a, b, c, &ZeroVector, d);
#endif
}

int chkAttainExecOffsetPos(int a, int b, int c, int d PS2_IMPLICIT(, int e))
{
#ifdef TARGET_PC
    return chkAttainExecOffsetData((PathWork *)a, (float *)b, (char *)c, (float *)d, (char *)e, 0.0f);
#else
    return ((int (*)(int, int, int, int, float))chkAttainExecOffsetData)(a, b, c, d, 0.0f);
#endif
}

static int chkAttainExecColumn(PathWork *w0, float *pos0, char *cam0, char *src)
{
    register PathWork *w REGPIN("$17") = w0;
    register float *pos REGPIN("$16") = pos0;
    register char *cam REGPIN("$18") = cam0;
    char q[0x10] __attribute__((aligned(16)));
    char mtx[0x40] __attribute__((aligned(16)));
    float res[4] __attribute__((aligned(16)));
    register char *m REGPIN("$3");
    register int t0 REGPIN("$8"), t1 REGPIN("$9"), t2 REGPIN("$10"), t3 REGPIN("$11"), t4 REGPIN("$12"), t5 REGPIN("$13"), t6 REGPIN("$14"), t7 REGPIN("$15");
    register char *mA REGPIN("$2");
    register char *pp REGPIN("$4");
    int flag;
    float dot;
    float y;
    float lim;

    ASM_BARRIER("" : "+r"(w), "+r"(pos), "+r"(cam));
    flag = w->stabilizeY;
    *(s128 *)q = *(s128 *)(src + 0x470);
    if (flag != 0)
        StabilizeToYRotQuaternion(q);
    pp = *(char **)(cam + 0x134);
    ASM_BARRIER("" : "+r"(pp));
    mA = mtx;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(mA);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(pp);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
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
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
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
                         : : "r"(mA), "r"(q), "r"(pp));
#endif
    m = mtx;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = {{0}};
        EeReg o3 = {{0}};
        EeReg o4 = {{0}};
        EeReg o5 = {{0}};
        EeReg o6 = {{0}};
        EeReg o7 = {{0}};
        EeReg o8 = EE_REG(m);
        vu0_load(24, EE_ADDR(o8, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&o0, EE_ADDR(o8, 0x0), 16);
        ee_load(&o1, EE_ADDR(o8, 0x10), 16);
        ee_load(&o2, EE_ADDR(o8, 0x20), 16);
        o3 = vu0_qmfc2(0);
        o4 = ee_pextlw(o1, o0);
        o5 = ee_pextuw(o1, o0);
        o6 = ee_pextlw(o3, o2);
        o7 = ee_pextuw(o3, o2);
        o0 = ee_pcpyld(o6, o4);
        o1 = ee_pcpyud(o4, o6);
        o2 = ee_pcpyld(o7, o5);
        o3 = ee_pcpyud(o5, o7);
        vu0_qmtc2(24, o0);
        vu0_qmtc2(25, o1);
        vu0_qmtc2(26, o2);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o8, 0x0), 24);
        vu0_store(EE_ADDR(o8, 0x10), 25);
        vu0_store(EE_ADDR(o8, 0x20), 26);
        vu0_store(EE_ADDR(o8, 0x30), 29);
        EE_OUT(t0, o0);
        EE_OUT(t1, o1);
        EE_OUT(t2, o2);
        EE_OUT(t3, o3);
        EE_OUT(t4, o4);
        EE_OUT(t5, o5);
        EE_OUT(t6, o6);
        EE_OUT(t7, o7);
    }
#else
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
#endif
    pos[3] = 1.0f;
    vu0_apply(res, m, pos);
    y = res[1];
    res[1] = 0.0f;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(res);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(dot, o0);
    }
#else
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
#endif
    lim = w->x3CC;
    if (dot <= lim * lim && __builtin_fabsf(y) <= w->x3D0)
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
    if (ClipCollisionDirectCallBackDoubleSide(&res, to, from, obj, 2, getPathObjJudge(path), 0, 0, pathJudgeFunc,
                                              0) == 0) {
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
    if (ClipCollisionDirectCallBack(&res, from, to, obj, getPathObjJudge(path), 0, 0, pathJudgeFunc, 0) == 0) {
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

PathE *getPathDataAddr(PathWork *w, int id)
{
    PathSet *s = &B_001A57E8[w->type];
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
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    flags = attribute & (0xF800ULL << 20);
    kind = attribute & 0x7C000000;
    mode = attribute & (0xF000ULL << 30);
    if (attribute & (0x8000ULL << 46))
        return 0;
    if (flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || kind == 0x7C000000)
        return 1;
    if (kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0xA000ULL << 18) ||
        flags == (0xE000ULL << 18) || mode == (0x8000ULL << 28))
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

int forceSetWayFinish(PathWork *p)
{
    int s;
    if (p->mode == 0) {
        s = *(int *)&p->count;
        if (s == 1) {
            resetPassageWork(p);
            p->finish = s;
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

int getRootPointIdxForGroupID(PathWork *w, int id, int path, int *out)
{
    PathSet *s = &B_001A57E8[w->type];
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

void *getColiGroupByUserPathWork(PathWork *w)
{
    int v = w->type;
    if (v == 0)
        return gcGlobalVar + 0x238;
    if (v == 1)
        return gcGlobalVar + 0x234;
    return 0;
}

static int addGoalPassage(PathWork *obj0, int a1, int a2, s128 *src, int t0)
{
    register int ok REGPIN("$2") = 0;
    register char *obj REGPIN("$10") = obj0;
    register int n REGPIN("$4") = *(int *)(obj + 0x380);

    if ((unsigned)n < 0x13) {
        Passage *e;
        if (n < 0x14) {
            register int off REGPIN("$2") = n << 5;
            ASM_BARRIER("" : "+r"(off));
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

static void addPointPassage(PathWork *w, int a1, int a2, int a3)
{
    s128 *p = (s128 *)getPointDataByAreaIdx(w, a1, a2);

    if (p == 0)
        return;
    if (addEnt(w, p, a1, a2, a3))
        passAt(w, w->count - 1)->last = 1;
}

static void resetPathTrail(PathWork *pa0)
{
    pa0->x40 = -1;
    pa0->x30.q = pa0->pos.q;
    pa0->x50.q = pa0->pos.q;
}

/* 12-argument candidate scorer. a3 and t2 (the cntB value and the third counter array) live in volatile stack
   locals at sp+0x20/0x24, stored in the prologue and reloaded at each use as in the Original. RO_001812F0 is a const
   read-only static, so its load schedules ahead of the counter stores. The best pin is declared after the va local,
   which makes the prologue load va (sp+0x90) last like the Original. */
static void scoreWanderCandidate(PathWork *cam0, int a10, int a20, int a3, int *cntA0, int *cntB0, int *cntC,
                                 int *cnt0, int *flag0, char *vb0, char *va0, float *best0)
{
    register char *cam REGPIN("$18") = cam0;
    register int a1 REGPIN("$20") = a10;
    register int a2 REGPIN("$30") = a20;
    register int *cntA REGPIN("$21") = cntA0;
    register int *cntB REGPIN("$23") = cntB0;
    register int *cnt REGPIN("$17") = cnt0;
    register int *flag REGPIN("$19") = flag0;
    register char *vb REGPIN("$16") = vb0;
    float d[4] __attribute__((aligned(16)));
    float e[4] __attribute__((aligned(16)));
    float dot;
    char *pd;
    char *va = va0;
    register float *best REGPIN("$22") = best0;
    volatile int sp20 = a3;
    int *volatile sp24 = cntC;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(va);
        EeReg o2 = EE_REG(vb);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(va), "r"(vb) : "memory");
#endif
    pd = ((char *(*)())getPointDataByAreaIdx)(PS2_IMPLICIT((char *)cam0, a10, a20));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(e);
        EeReg o1 = EE_REG(pd);
        EeReg o2 = EE_REG(vb);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(e), "r"(pd), "r"(vb) : "memory");
#endif
    if (*(int *)(cam + 0xEC) != 0) {
        d[1] = 0.0f;
        e[1] = 0.0f;
    }
    vu0_unit3(d);
    vu0_unit3(e);
    dot = vu0_dot3(d, e);
    if (dot <= *(float *)(cam + 0x3B0)) {
        if (*flag != 0) {
            *cnt = 0;
            *flag = 0;
        }
        cntA[*cnt] = a1;
        { register int v REGPIN("$3") = sp20; cntB[*cnt] = v; }
        sp24[*cnt] = a2;
        *cnt += 1;
        *flag = 0;
        *best = RO_001812F0;
    } else if (*cnt == 0 || (*flag != 0 && dot < *best)) {
        { register int one REGPIN("$4") = 1;
        *cnt = 0;
        cntA[0] = a1;
        { register int v REGPIN("$3") = sp20; cntB[*cnt] = v; }
        sp24[*cnt] = a2;
        *best = dot;
        *cnt += 1;
        *flag = one; }
    }
}

static int canSkipToNextLine(void *a, void *b, void *c, Line *p, void *d)
{
    if (((int (*)())isWideWayBlocked)(d, a PS2_IMPLICIT(, c)) == 0)
        return isPointNearLine(c, a, b, p->width);
    return 0;
}

static int canSkipFirstLine(void *a, void *b, void *c, Line *p, void *d)
{
    if (((int (*)())isWideWayBlocked)(d, a PS2_IMPLICIT(, c)) == 0)
        return isPointNearLine(a, c, b, p->width);
    return 0;
}

static int isPointNearLine(void *a, void *b, void *c, float max)
{
    float d = CalcDistancePointAnd2Point(a, b, c);

    if (0.0f <= d && d <= max)
        return 1;
    return 0;
}

static int isPointNearPathLine(void *w, void *pos, int b, int area)
{
    Line *l = getLineDataByAreaIdx(w, b, area);
    void *p0;
    void *p1;

    if (l != 0) {
        p0 = getPointDataByAreaIdx(w, l->from, area);
        p1 = getPointDataByAreaIdx(w, l->to, area);
        if (p0 != 0 && p1 != 0)
            return isPointNearLine(pos, p0, p1, l->width);
    }
    return 0;
}

static int hasHighPriorityLine(void *w, int x, int y, int a, int b)
{
    Node *tbl;
    int i;
    Line *l;

    tbl = B_001A03E8;

    i = getPathNodeNo(w, a, b);
    while (i != tbl[i].parent) {
        l = getLineDataByAreaIdx(w, tbl[i].line, tbl[i].area);
        if (l != 0 && l->prio > 0x80) {
            return 1;
        }
        i = tbl[i].parent;
    }
    return 0;
}

static int getPathNodeNo(PathWork *g, int base, int id)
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
static int isPathPointUsable(PathWork *w, int point, int area, s128 *pos, int mode, int check, int back, int *tries)
{
    Point *p = ptByArea(w, point, area);

    if ((mode == 0 && (p->flags & 1) != 0) || (mode == 1 && (w->forceRouteAttr != 0 || (p->flags & 2) != 0))) {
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
            if ((mask & line->flags) != 0 || (mode == 1 && w->forceRouteAttr != 0)) {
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
                if (back != 0 && w->type == 1)
                    judge = pathGroundJudge;
                group = getPathColiGroupByType(w->type);
                if (clipPathRay(geom, &from, &to, group, getPathObjJudge(w), judge) != 0)
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}

static int isWayBlocked(PathWork *w, void *from, void *to)
{
    char buf[0x50];

    if (w->wideRay == 0) {
        int g = getPathColiGroupByType(w->type);

        return clipPathRay(buf, from, to, g, getPathObjJudge(w), pathJudgeFunc);
    }
    return PORT_widePathCollisionDirect_2(w, from, to, w->x3C3C, w->x3C40, w->rayByRealCol, 0) != 0;
}

static int clipPathRay(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1)
{
    int r = 0;
    if (a3)
        r = ClipCollisionDirectCallBack(a0, a1, a2, a3, t0, 0, 0, t1, 0);
    return r;
}

static int isWideWayBlocked(PathWork *p, void *a, void *b)
{
    return PORT_widePathCollisionDirect_2(p, a, b, p->x3C3C, p->x3C40,
                                   p->rayByRealCol, 0) != 0;
}

static int isRayBlocked(PathWork *w, void *from, void *to)
{
    char buf[0x50];
    int g = getPathColiGroupByType(w->type);

    return clipPathRay(buf, from, to, g, getPathObjJudge(w), pathJudgeFunc);
}

static int isBlockedBySelfCol(PathWork *p, void *a, void *b)
{
    char buf[0x50];
    void *obj = *(void **)&p->selfCol;
    if (obj != 0) {
        return ClipCollisionDirectCallBackOneObj(buf, a, b, obj, 0, 0, 0, 0);
    }
    return 0;
}

static int pathGroundJudge(void *surface)
{
    unsigned EE_LONG attribute;
    unsigned EE_LONG kind, mode, flags;

    attribute = *GetCollisionDBAttributeAdr(surface);
    flags = attribute & (0xF800ULL << 20);
    kind = attribute & 0x7C000000;
    mode = attribute & (0xF000ULL << 30);
    if (attribute & (0x8000ULL << 46))
        return 0;
    if (flags == (0xB800ULL << 20) || kind == 0x7C000000)
        return 1;
    if (kind == 0x64000000 || kind == 0x68000000 || kind == 0x6C000000)
        return 0;
    if (kind == 0x24000000 || flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0x8000ULL << 18) ||
        flags == (0xA000ULL << 18) || flags == (0xE000ULL << 18) || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

static void *getPathObjJudge(PathWork *g)
{
    if (g->type != 1) return 0;
    if (g->playerWayColCheck != 0 && B_001A5A4C != 0 && *(int *)(B_001A5A4C + 0x5B0) != 0) return 0;
    return isNotIgnoredPathObj;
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

static int isPointInDirection(PathWork *g, int unused, int idx, int id, float maxDot, float *outDot, int *outIdx,
                              int *outId)
{
    float v[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    PathE *e = findAreaE(g, id);
    float *pt = e ? (float *)getPointData(e->points, idx) : 0;
    float dot;

    if (maxDot <= -1.0f) return 1;
    vu0_sub4(v, pt, g->pos.f);
    vu0_normalize3(v, v);
    if (g->angleStabilizeY) {
        *(s128 *)b = *(s128 *)g->heading.f;
        *(s128 *)a = *(s128 *)v;
        b[1] = 0.0f;
        a[1] = 0.0f;
        vu0_normalize3(a, a);
        vu0_normalize3(b, b);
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

static int hasWideRay(PathWork *p)
{
    if (0.0f < p->x3C3C && p->x3C40 > 0) {
        return 1;
    }
    return 0;
}

static int isNotIgnoredPathObj(int a)
{
    return *(int *)(B_001A5A4C + 0x5B0) != a;
}
