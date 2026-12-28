/* The GAMECORE extended user path Source group (updateUserPathWorkEx .. getConnectPPointIdx). */

#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "common.h"
#include "gamecore/user_path_ex.h"

static const int RO_00181300 = 20;
static const float RO_00181304 = 0.5f;
static const int RO_0018139C;

extern ObjLayout *GetLayoutClass();
extern int getRootPointIdxForGroupID(char *, int, int, int *);
extern void resetAttackWork(int);
extern void setUserPathMode(void *, int);
extern void *getGoalPointDataByAreaIdx(void *, int, int);
extern void *getSubPointDataByAreaIdx(void *, int, int);
extern void *getRootPointDataByAreaIdx(void *, int, int);
extern short *getChildSubPointIdxArrayByAreaIdx(void *, int, int);
extern short *getChildGoalPointIdxArrayByAreaIdx(void *, int, int);
extern int getPathColiGroup(char *);
extern int pathDetectCollision2(char *, float *, float *, float *, int);
extern void setAttainmentPos(void *, void *);
extern void setAttainmentPosAndDir(void *, float *, float *);
extern void setAttainmentPosAndDirAndLock(char *, float *, float *);
extern void setAttainmentPosAndDirPos(char *, float *, float *);
extern void setAttainmentObj(char *, int);
extern void updateAttackWork2(int, int);
extern void updateAttackWork(int, int);
extern int getWayFinish(char *);
extern int getPassageNum(char *);
extern float iosGetCosf(float);
extern float iosGetRandom(void);
extern void updateUserPathWork(int, char *);
extern void createUserPathWork(int, UserPathWork *, float, float, int);
#ifdef TARGET_PC
#define createUserPathWork(a0, a1, a2, a3, a4) \
    ((void (*)(int, int, int, float, float))createUserPathWork)(a0, a1, a4, a2, a3)
#endif
extern void createAttackWork(int);
extern void deleteUserPathWork(char *);

static int selectSubPoint(UserPathWork *w, char *lay, int area, int cur, int stage);
static int selectGoalPoint(UserPathWork *w, char *lay, int area, int idx, char *lay2);
static int findNearestSubPointOfGoal(UserPathWork *w, char *lay, int area, int idx);
static int attainSubPoint(UserPathWork *w);
static void clearSubPoints(UserPathWork *p);
static void setAttainBeyondGoal(UserPathWork *w, char *layout);
static void startAtNearestSubPoint(UserPathWork *w, char *lay);
static void selectRootGoal(UserPathWork *w, char *a, char *b);
static int compareGoalDistance(UserPathWork *w, char *lay, char *lay2, int g1, int g2);

void updateUserPathWorkEx(int owner, UserPathWork *w, int target)
{
    int done = 0;
    ObjLayout *lay = GetLayoutClass(owner);
    char *tlay = GetLayoutClass(target);
    int changed = 0;
    VecQ a;
    VecQ b;
    VecQ c;
    float *goal;
    float *sp;
    int n;

    w->field3CA4 = 0;
    w->field3CA8 = 0;
    w->field3CAC = 0;
    if ((*(EE_LONG *)((char *)w + 0x3C68)) != (*(EE_LONG *)((char *)w + 0x3C70)) || w->field3C7C != 0) {
        w->link[0] = getRootPointIdxForGroupID(w, w->path[2], w->path[3], &w->link[1]);
        changed = 1;
    }
    if (w->path[0] != w->path[1] || changed) {
        resetAttackWork(owner);
        switch (w->path[0]) {
        case -1:
            clearSubPoints(w);
            setUserPathMode(w, -1);
            break;
        case 0:
            clearSubPoints(w);
            setUserPathMode(w, 0);
            break;
        case 1:
            clearSubPoints(w);
            setUserPathMode(w, 1);
            break;
        case 2:
        case 3:
        case 4:
            selectRootGoal(w, lay, tlay);
            startAtNearestSubPoint(w, lay);
            break;
        case 5:
        case 8:
            selectRootGoal(w, lay, tlay);
            goal = getGoalPointDataByAreaIdx(w, w->link[2], w->link[1]);
            sp = getSubPointDataByAreaIdx(w, w->x3C98, w->link[1]);
            if (goal == 0)
                break;
            if (sp == 0 && w->path[0] == 8) {
                startAtNearestSubPoint(w, lay);
                sp = getSubPointDataByAreaIdx(w, w->x3C98, w->link[1]);
            }
            if (sp != 0 && w->link[2] == *(short *)((char *)sp + 0x18)) {
                vu0_sub4(b.f, goal, sp);
                b.f[1] = 0.0f;
                vu0_unit3(b.f);
                if (pathDetectCollision2(w, a.f, sp, goal, getPathColiGroup(w)))
                    c.q = a.q;
                else
                    c.q = *(u_long128 *)goal;
                if (w->path[0] == 5)
                    setAttainmentPos(w, c.f);
                else
                    setAttainmentPosAndDir(w, c.f, b.f);
            } else {
                setAttainmentPos(w, goal);
            }
            setUserPathMode(w, 0);
            break;
        case 6:
            selectRootGoal(w, lay, tlay);
            sp = getGoalPointDataByAreaIdx(w, w->link[2], w->link[1]);
            if (sp == 0)
                break;
            vu0_sub4(b.f, GetLayoutClass(owner)->worldPos, sp);
            b.f[1] = 0.0f;
            vu0_unit3(b.f);
            vu0_scale3(a.f, b.f, *(float *)&w->field3C84);
            vu0_add4(a.f, a.f, sp);
            a.f[3] = 1.0f;
            vu0_scale3(b.f, b.f, -1.0f);
            b.f[3] = 1.0f;
            setAttainmentPosAndDirAndLock(w, a.f, b.f);
            setUserPathMode(w, 0);
            break;
        case 7:
            selectRootGoal(w, lay, tlay);
            setAttainBeyondGoal(w, tlay);
            break;
        case 9:
            w->field3CB0 = 0;
            selectRootGoal(w, lay, tlay);
            w->x3C9C = selectSubPoint(w, lay, w->link[2], -1, w->link[1]);
            attainSubPoint(w);
            break;
        case 10:
            clearSubPoints(w);
            setAttainmentObj(w, target);
            setUserPathMode(w, 0);
            break;
        }
        done = 1;
    }
    if (!done) {
        switch (w->path[0]) {
        case -1:
        case 0:
        case 1:
            updateAttackWork2(owner, target);
            break;
        case 2:
        case 3:
        case 4:
            updateAttackWork2(owner, target);
            if (w->x3C98 == -1)
                break;
            sp = getSubPointDataByAreaIdx(w, w->x3C98, w->link[1]);
            goal = getGoalPointDataByAreaIdx(w, w->link[2], w->link[1]);
            if (getWayFinish(w)) {
                w->field3CA8 = 1;
                break;
            }
            n = getPassageNum(w);
            if (n != 1)
                break;
            vu0_sub4(a.f, sp, lay->worldPos);
            vu0_sub4(b.f, goal, sp);
            vu0_unit3(a.f);
            vu0_unit3(b.f);
            if (w->path[0] == 2) {
                if (iosGetCosf(sp[5] * 0.017453292519943295f) < vu0_dot3(a.f, b.f)) {
                    w->field3CA0 = n;
                    setAttainmentPosAndDirPos(w, sp, goal);
                } else {
                    w->field3CA0 = 0;
                    setAttainmentPos(w, sp);
                }
            } else if (w->path[0] == 3) {
                setAttainmentPosAndDirPos(w, sp, goal);
            } else {
                setAttainmentPosAndDirPos(w, sp, goal);
                if (iosGetCosf(sp[5] * 0.017453292519943295f) < vu0_dot3(a.f, b.f))
                    w->field3CA0 = n;
                else
                    w->field3CA0 = 0;
            }
            break;
        case 5:
        case 6:
        case 8:
            updateAttackWork2(owner, target);
            if (w->link[2] == -1)
                break;
            if (getWayFinish(w))
                w->field3CA4 = 1;
            break;
        case 7:
            updateAttackWork2(owner, target);
            if (w->link[2] == -1)
                break;
            if (getWayFinish(w))
                w->field3CA4 = 1;
            setAttainBeyondGoal(w, tlay);
            break;
        case 9:
            updateAttackWork2(owner, target);
            if (w->x3C9C == -1)
                break;
            if (getWayFinish(w)) {
                w->x3C9C = selectSubPoint(w, lay, w->link[2], w->x3C9C, w->link[1]);
                attainSubPoint(w);
                w->field3CAC = 1;
                w->field3CB0++;
            }
            break;
        case 10:
            updateAttackWork(owner, target);
            break;
        }
    }
    w->path[1] = w->path[0];
    w->path[4] = w->path[2];
    w->path[5] = w->path[3];
    w->field3C7C = 0;
    updateUserPathWork(owner, w);
}

static int selectSubPoint(UserPathWork *w, char *lay, int area, int cur, int stage)
{
    int n = 0;
    char *goal = getGoalPointDataByAreaIdx(w, area, stage);
    short *child = getChildSubPointIdxArrayByAreaIdx(w, area, stage);
    int buf[RO_00181300];
    unsigned int i;
    int r;

    if (goal == 0 || child == 0)
        return -1;
    for (i = 0; i < *(unsigned int *)(goal + 0x14); i++) {
        if (*(int *)(getSubPointDataByAreaIdx(w, child[i], stage) + 0x10) & 2) {
            if (cur != child[i] && (unsigned int)n < 20)
                buf[n++] = child[i];
        }
    }
    if (n > 0) {
        r = iosGetRandom() * n;
        if (r >= n)
            r = n - 1;
        return buf[r];
    }
    return cur;
}

void createUserPathWorkEx(int owner, UserPathWork *work, float arg3, float arg4, int arg2)
{
    work->path[0] = -1;
    work->path[1] = -1;
    work->path[2] = -1;
    work->path[3] = -1;
    work->path[4] = -1;
    work->path[5] = -1;
    work->link[0] = -1;
    work->link[1] = -1;
    work->link[2] = -1;
    work->field3C94 = -1;
    work->field3C7C = 0;
    work->field3C80 = 0;
    work->field3C84 = 0;
    work->field3C78 = 0;
    clearSubPoints((char *)work);
    work->field3CA0 = 1;
    work->field3CA4 = 0;
    work->field3CA8 = 0;
    work->field3CAC = 0;
    work->field3CB0 = 0;
    createUserPathWork(owner, work, arg3, arg4, arg2);
    createAttackWork(owner);
}

void deleteUserPathWorkEx(char *path)
{
    deleteUserPathWork(path);
}

void setUserPathExMode(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C60)) = arg1;
}

void setUserPathGroupID(UserPathWork *p, int a1, int a2)
{
    p->path[2] = a1;
    p->path[3] = a2;
}

int getUserPathExMode(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x3C60));
}

int getPathExFinish(PathEx *p, int kind)
{
    switch (kind) {
    case 2:
    case 3:
    case 4:
        return p->f3CA8;
    case 5:
    case 6:
    case 7:
    case 8:
        return p->f3CA4;
    case 9:
        return p->f3CAC;
    }
    return 0;
}

int getPPointPasasgeNum(UserPathWork *p)
{
    if (p->path[0] != 9) {
        return 0;
    }
    return p->field3CB0;
}

void setGPSelectMode(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C78)) = arg1;
}

void setForceInitPathEx(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C7C)) = arg1;
}

void setGpReferencePathEx(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C80)) = arg1;
}

int changedGPIndex(void *a, UserPathWork *w, void *c)
{
    char *l1 = GetLayoutClass(a);
    char *l2 = GetLayoutClass(c);
    int r = selectGoalPoint(w, l1, w->link[0], w->link[1], l2);
    return compareGoalDistance(w, l1, l2, w->link[2], r);
}

int changedAPIndex(void *actor, UserPathWork *work)
{
    return work->x3C98 != findNearestSubPointOfGoal(work, GetLayoutClass(actor), work->link[2], work->link[1]);
}

int changedDPGroupID(int a, UserPathWork *p, int g, int h)
{
    int r = 0;

    if (g == p->path[2]) {
        if (h != p->path[3]) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

void setGpCalcDist(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x3C84)) = fparg0;
}

int getConnectPPointIdx(char *context, int point, int area)
{
    int count = 0;
    char *goal = getGoalPointDataByAreaIdx(context, point, area);
    short *indexAddress = getChildSubPointIdxArrayByAreaIdx(context, point, area);
    if (goal == 0 || indexAddress == 0)
        return 0;
    {
        unsigned int i = 0;
        if (*(unsigned int *)(goal + 0x14) != 0) {
            short *indices = indexAddress;
            do {
                int subPoint = *indices++;
                char *data = getSubPointDataByAreaIdx(context, subPoint, area);
                if (*(int *)(data + 0x10) & 2)
                    ++count;
                ++i;
            } while (i < *(unsigned int *)(goal + 0x14));
        }
    }
    return count;
}

static const int RO_00181390 = PS2_MAX_BITS;

static int selectGoalPoint(UserPathWork *w, char *lay, int area, int idx, char *lay2)
{
    RootPoint *root = getRootPointDataByAreaIdx(w, area, idx);
    short *child = getChildGoalPointIdxArrayByAreaIdx(w, area, idx);
    float best = *(const float *)&RO_00181390;
    int sel = -1;
    unsigned int i;
    V4 pos;

    if (root == 0 || child == 0)
        return -1;
    if (w->field3C78 == 0)
        pos.q = **(s128 **)(lay + 0x134);
    else
        pos.q = **(s128 **)(lay2 + 0x134);
    for (i = 0; i < root->count; i++) {
        float d = vu0_dist3(getGoalPointDataByAreaIdx(w, child[i], idx), pos.f);

        if (d < best) {
            sel = child[i];
            best = d;
        }
    }
    return sel;
}

static const int RO_00181394 = PS2_MAX_BITS;

static int findNearestSubPointOfGoal(UserPathWork *w, char *lay, int area, int idx)
{
    GoalPoint *goal = getGoalPointDataByAreaIdx(w, area, idx);
    short *child = getChildSubPointIdxArrayByAreaIdx(w, area, idx);
    float best = *(const float *)&RO_00181394;
    int sel = -1;
    unsigned int i;

    if (goal == 0 || child == 0)
        return -1;
    for (i = 0; i < goal->count; i++) {
        SubPoint *sp = getSubPointDataByAreaIdx(w, child[i], idx);
        float d = vu0_dist3(sp->pos, *(float **)(lay + 0x134));

        if (d < best && (sp->flags & 1)) {
            sel = child[i];
            best = d;
        }
    }
    return sel;
}

static int attainSubPoint(UserPathWork *w)
{
    void *sp = getSubPointDataByAreaIdx(w, w->x3C9C, w->link[1]);

    if (sp != 0) {
        setAttainmentPos(w, sp);
        setUserPathMode(w, 0);
    }
}

static void clearSubPoints(UserPathWork *p)
{
    p->x3C98 = -1;
    p->x3C9C = -1;
}

static void setAttainBeyondGoal(UserPathWork *w, char *layout)
{
    Vec4 pos;
    Vec4 dir;
    float *goal = getGoalPointDataByAreaIdx(w, w->link[2], w->link[1]);

    if (goal == 0)
        return;
    vu0_sub4(dir, *(float **)(layout + 0x134), goal);
    dir[1] = 0;
    vu0_unit3(dir);
    vu0_scale3(pos, dir, *(float *)&w->field3C84);
    vu0_add4(pos, pos, goal);
    pos[3] = 1.0f;
    dir[3] = 1.0f;
    setAttainmentPosAndDir(w, pos, dir);
    setUserPathMode(w, 0);
}

static const int RO_00181398 = PS2_MAX_BITS;

static const int RO_0018139C = PS2_MAX_BITS;

static inline int findNearestSubPoint(UserPathWork *w, char *lay)
{
    int area = w->link[2];
    int idx = w->link[1];
    GoalPoint *goal = getGoalPointDataByAreaIdx(w, area, idx);
    short *child = getChildSubPointIdxArrayByAreaIdx(w, area, idx);
    float best = *(const float *)&RO_00181398;
    int sel = -1;
    unsigned int i;

    if (goal == 0 || child == 0)
        return -1;
    for (i = 0; i < goal->count; i++) {
        SubPoint *sp = getSubPointDataByAreaIdx(w, child[i], idx);
        float d = vu0_dist3(sp->pos, *(float **)(lay + 0x134));

        if (d < best && (sp->flags & 1)) {
            sel = child[i];
            best = d;
        }
    }
    return sel;
}

static void startAtNearestSubPoint(UserPathWork *w, char *lay)
{
    SubPoint *sp;

    w->x3C98 = findNearestSubPoint(w, lay);
    sp = getSubPointDataByAreaIdx(w, w->x3C98, w->link[1]);
    if (sp != 0) {
        setAttainmentPos(w, sp);
        setUserPathMode(w, 0);
        w->field3CA0 = 0;
    }
}

static void selectRootGoal(UserPathWork *w, char *a, char *b)
{
    VecQ pos;
    RootPoint *root;
    short *child;
    float best;
    float d;
    unsigned int i;
    int sel;
    int area;
    int sub;
    int goal;

    if (w->field3C80 == 0)
        return;
    area = w->link[0];
    sub = w->link[1];
    sel = -1;
    root = getRootPointDataByAreaIdx(w, area, sub);
    child = getChildGoalPointIdxArrayByAreaIdx(w, area, sub);
    best = *(const float *)&RO_0018139C;
    if (root == 0 || child == 0) {
        goal = -1;
    } else {
        if (w->field3C78 == 0)
            pos.q = **(u_long128 **)(a + 0x134);
        else
            pos.q = **(u_long128 **)(b + 0x134);
        for (i = 0; i < root->count; i++) {
            d = vu0_dist3(getGoalPointDataByAreaIdx(w, child[i], sub), pos.f);
            if (d < best) {
                sel = child[i];
                best = d;
            }
        }
        goal = sel;
    }
    if (w->field3C94 == w->link[0] && w->link[2] != -1 && w->link[2] != goal) {
        if (compareGoalDistance(w, a, b, w->link[2], goal) == 0)
            return;
        w->link[2] = goal;
        w->field3C94 = w->link[0];
        return;
    }
    w->link[2] = goal;
    w->field3C94 = w->link[0];
}

static int compareGoalDistance(UserPathWork *w, char *lay, char *lay2, int g1, int g2)
{
    float *a = getGoalPointDataByAreaIdx(w, g1, w->link[1]);
    float *b = getGoalPointDataByAreaIdx(w, g2, w->link[1]);
    V4 pos;

    if (a == 0)
        return 1;
#ifdef TARGET_PC
    /* No goal was in reach (g2 is -1). The PS2 reads the point through the null, from low memory, which lies far
     * from any arena, so the old goal stays. */
    if (b == 0)
        return 0;
#endif
    if (w->field3C78 == 0)
        pos.q = **(s128 **)(lay + 0x134);
    else
        pos.q = **(s128 **)(lay2 + 0x134);
    if (vu0_dist3(pos.f, a) - vu0_dist3(pos.f, b) > RO_00181304)
        return 1;
    return 0;
}
