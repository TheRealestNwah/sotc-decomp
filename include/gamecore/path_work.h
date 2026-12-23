#ifndef GAMECORE_PATH_WORK_H
#define GAMECORE_PATH_WORK_H

#include "common.h"

/* GAMECORE user path work (src/xff/GAMECORE/path_work.c). */

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    int i[4];
    s128 q;
} Vec4;

/* A quadword used only as four floats. */
typedef float Vec4f[4] __attribute__((aligned(16)));

/* One entry of the passage list. */
typedef struct {
    Vec4 pos;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} Passage;

/* The same 0x20 bytes where the Original copies them as four doublewords. */
typedef struct {
    union {
        long long d[2];
        float f[4];
        struct { float x, y, z, w; } v;
    } pos;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} __attribute__((aligned(8))) Passage8;

/* The per-character user path work. */
typedef struct PathWork {
    Vec4 pos;                  /* 0x000 */
    Vec4 prevPos;              /* 0x010 */
    Vec4 heading;              /* 0x020 */
    Vec4 x30;                  /* 0x030 */
    int x40;                   /* 0x040 */
    char pad044[0xC];
    Vec4 x50;                  /* 0x050 */
    Vec4 goal;                 /* 0x060 */
    Vec4 lastGoal;             /* 0x070 */
    int goalPoint;             /* 0x080 */
    int goalArea;              /* 0x084 */
    int startPoint;            /* 0x088 */
    int startArea;             /* 0x08C */
    int update;                /* 0x090 */
    int target;                /* 0x094 */
    char link[0xC];            /* 0x098 */
    int linked;                /* 0x0A4 */
    int hasDir;                /* 0x0A8 */
    int locked;                /* 0x0AC */
    Vec4 dir;                  /* 0x0B0 */
    Vec4 prevDir;              /* 0x0C0 */
    Vec4 offset;               /* 0x0D0 */
    int attainMode;            /* 0x0E0 */
    float attainRad;           /* 0x0E4 */
    int stabilizeY;            /* 0x0E8 */
    int angleStabilizeY;       /* 0x0EC */
    int rayByRealCol;          /* 0x0F0 */
    int wideRay;               /* 0x0F4 */
    char pad0F8[0x8];
    union {
        Passage pass[20];      /* 0x100 */
        Passage8 pass8[20];    /* the same, copied as doublewords */
    };
    unsigned int count;        /* 0x380 */
    int execRayChk;            /* 0x384 */
    int lastExecRayChk;        /* 0x388 */
    int forceRouteAttr;        /* 0x38C */
    int routeColCheck;         /* 0x390 */
    int routeLock;             /* 0x394 */
    int playerWayColCheck;     /* 0x398 */
    int x39C;
    int mode;                  /* 0x3A0 */
    int x3A4;
    int x3A8;
    int x3AC;
    char pad3B0[0x4];
    char x3B4[0x4];
    float x3B8;
    int searchPointMax;        /* 0x3BC */
    float x3C0;
    int selfCol;               /* 0x3C4 */
    float reductionCos;        /* 0x3C8 */
    float x3CC;
    float x3D0;
    char pad3D4[0xC];
    Vec4 x3E0;
    float x3F0;
    float x3F4;
    float x3F8;
    float x3FC;
    int x400;
    int x404;
    int finish;                /* 0x408 */
    int x40C;
    int useTemp;               /* 0x410 */
    int createTemp;            /* 0x414 */
    int appending;             /* 0x418 */
    int x41C;
    int x420;
    int x424;
    int x428;
    int x42C;
    int x430;
    int sortCount;             /* 0x434 */
    char pad438[0x1C00];
    int lastSortCount;         /* 0x2038 */
    char pad203C[0x1C00];
    float x3C3C;
    int x3C40;
    int callBack;              /* 0x3C44 */
    int callBackArg;           /* 0x3C48 */
    int *coliGroup;            /* 0x3C4C */
    int type;                  /* 0x3C50 */
    char x3C54[0x4];
} PathWork;

/* One of the four per-area path tables in a set. */
typedef struct {
    char *data;                /* area id at +0x1C */
    void *points;              /* each list starts with its count */
    void *lines;
    void *roots;
    void *goals;
    void *subs;
    int x18;
    void *deads;               /* starts with its count */
    int x20;
} PathE;

typedef struct {
    PathE e[4];
    int n;
    int max;
} PathSet;

typedef struct {
    Vec4 pos;
    unsigned int lineCount;
    int pad14;
    int flags;
    short event;
    unsigned short attr;
    short linkArea;
    short linkId;
} Point;

typedef struct {
    short from;
    short to;
    int baseFlags;
    int flags;
    short basePrio;
    unsigned short prio;
    short event0;
    short event1;
    float width;
    float cost;
} Line;

/* Search node for one path point. */
typedef struct Node {
    short id;
    short point;
    short area;
    short parent;
    short line;
    short open;
    float cost;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    Node *head;
    int count;
} NodeList;

/* An entry of the distance-sorted candidate lists. */
typedef struct {
    short point;
    short area;
    float dist;
} PointEntry;

typedef struct {
    unsigned int n;
    PointEntry e[1];
} PointList;

typedef struct {
    Vec4 p;
    Vec4 pos;
} ClipHit;

/* What the collision clip calls fill; only the hit position is read. */
typedef struct {
    char pad0[0x40];
    Vec4 pos;
} ClipResult;

/* The char member makes a store to the works alias count, so count is reloaded on every iteration. */
typedef union {
    PathWork s;
    char alias;
} PathWorkAlias;

typedef struct Link { struct Link *next; struct Link *prev; } Link;

typedef void (*PassFunc)(int, int);

typedef struct {
    int bossColiGroup;
    char pad4[0x5408 - 4];
    PathSet set[4];            /* B_001A57E8 */
    int first;
    int chr;
} PathGlobals;

void createUserPathWork(int owner, PathWork *work, int idx, float x, float z);
void updateUserPathWork(int owner, PathWork *w);
int chkAttainExecOffsetData(PathWork *w0, float *pos0, char *cam0, float *off0, char *src0, float ext);
void execPointListSort(PathWork *obj, int *out, Vec4 *pos);
int getNearPoint(PathWork *w, int mode, int *outArea, int *outPoint, PointList *list, Vec4 *pos, int arg6, int arg7);
void updatePathInfo(void);
int widePathCollisionDirect(PathWork *work, float *start, float *end, int n, int flag, int extra, float width);
int getNearPointPosUserPathWork(PathWork *w, u_long128 *out, u_long128 *pos, int flags, int area);
int getDeadPosAndQuaternion(int layout, PathWork *g, s128 *outPos, s128 *outQ, int id, float radius);
void delISysPathObj(void);
void setBossPathColiGroup(int arg0);
void setHorsePathColiGroup(int arg0);
int getPathColiGroup(void *work);
int getPathColiGroupByType(int type);
int getAimPosFromPathManager(void *m, s128 *out);
void *getPassageWork(void *arg0, int arg1);
int getPassageNum(void *arg0);
void deletePassageWork(PathWorkAlias *m, unsigned int index);
int setDataHeaderFromAreaIdx(char *w);
void resetUserPathWork(int obj, PathWork *w);
void setRealColJudgeFunc(void *arg0, int arg1);
int getRealColJudgeFunc(void *arg0);
void setSelfColAndNearMinDist(PathWork *p, int a1, float f1);
int setLockPassageWork(PathWork *work, int locked);
void setStabilizeYPathWork(void *arg0, int arg1);
void setAngleStabilizeYPathWork(void *arg0, int arg1);
void setRayByRealColPathWork(void *arg0, int arg1);
void setPassageWideRayPathWork(void *arg0, int arg1);
void setExecRayChkPathWork(void *arg0, int arg1);
int setRayCutPassageWork(PathWork *work, unsigned int index, int cut);
void setForceRouteAttrPathWork(void *arg0, int arg1);
void setRouteColCheckPathWork(void *arg0, int arg1);
void setRouteLockPathWork(void *arg0, int arg1);
void setPlayerWayColCheckPathWork(void *arg0, int arg1);
void setFollowModePathWork(void *arg0, int arg1);
void setPassageCallBack(PathWork *p, int a1, int a2);
void deleteUserPathWork(PathWork *p);
void setUserPathMode(void *arg0, int arg1);
void setPassageRangeData(PathWork *p, float f1, float f2);
void setAttainRangeData(PathWork *pa0, char *pa1, float f12, float f13, float f14, float f15);
void setAttainRangeStruct(void *arg0, void *arg1);
void setTmpBasePos(void *object, PathWork *base);
void setCreateTempAttain(void *arg0, int arg1);
void setAttainmentPos(PathWork *a, Vec4 *pos);
void setAttainmentObj(PathWork *w, void *obj);
void setAttainmentPosAndLock(PathWork *a, Vec4 *pos);
void setAttainmentPosAndDirPos(PathWork *a, Vec4 *pos, Vec4 *target);
void setAttainmentPosAndDirPosAndLock(PathWork *a, Vec4 *pos, Vec4 *target);
void setAttainmentPosAndDir(PathWork *a, Vec4 *pos, Vec4 *dir);
void setAttainmentPosAndDirAndLock(PathWork *a, Vec4 *pos, Vec4 *dir);
void setAttainmentObjAndDir(PathWork *a, void *obj, Vec4 *dir);
void setAttainmentObjAndOffset(PathWork *a, int target, Vec4 *offset);
void setAttainModePathWork(void *arg0, int arg1);
void setAttainRadPathWork(void *arg0, float fparg0);
PathSet *getPathInfo(PathWork *owner);
int getWayFinish(PathWork *way);
int getPathStatus(PathWork *w);
int useTempAttain(PathWork *p);
int getWayForRoute(void *arg0);
int getLastAttainUpdate(void *arg0);
int getLastPassagePointIdx(void *arg0);
int getLastPassageAreaIdx(void *arg0);
int getNowPassagePointIdx(void *arg0);
int getNowPassageAreaIdx(void *arg0);
void setRouteMinAngle(void *work, float angle);
void setSearchRouteMaxAngle(void *work, float angle);
void setSearchRadius(PathWork *w, float radius);
void setSearchPointMax(PathWork *way, int max);
void setPathRayWideParam(PathWork *p, int a1, float f1);
void setReductionCosUserPathWork(void *work, float angle);
void setEventLineAttr(char *w, int id, int attr);
void unsetEventLineAttr(char *w, int id, int attr);
void resetEventLineAttr(char *w, int id);
void allResetLineAttr(char *w);
void setEventLinePrio(char *w, int id, int prio);
void setEventLineDir(void *obj, int id, unsigned int mode);
int chkAttainExecLayout(int a, int b, int c, int d);
int chkAttainExecOffsetRadius(int a, int b, int c, int d);
int chkAttainExecOffsetPos(int a, int b, int c, int d);
void resetPassageWork(void *arg0);
int pathDetectCollision(void *path, Vec4f *out, float *from, float *to, void *obj);
int pathDetectCollision2(void *path, Vec4f *out, float *from, float *to, void *obj);
PathE *getPathDataAddr(PathWork *w, int id);
Line *getLineDataByAreaIdx(char *w, int b, int area);
Point *getPointDataByAreaIdx(char *w, int b, int area);
unsigned short *getConnectLineArrayByAreaIdx(char *w, int b, int area);
char *getConnectPointData(char *w, int area, int id, unsigned int *out);
int pathJudgeFunc(void *surface);
int addPassageInsertPos(PathWork *work, void *pos);
int forceSetWayFinish(PathWork *p);
int forceAddPassageWork(PathWork *manager, int id, int param, s128 *pos, int type, int index);
char *getPointDataFromEvent(char *w, int id, int *idx);
int getPointPosFromEvent(char *w, int id, s128 *out);
int getRootPointIdxForGroupID(PathWork *w, int id, int path, int *out);
char *getRootPointDataByAreaIdx(char *w, int b, int area);
void *getGoalPointDataByAreaIdx(char *w, int b, int area);
void *getSubPointDataByAreaIdx(char *w, int b, int area);
void *getChildGoalPointIdxArrayByAreaIdx(char *w, int b, int area);
void *getChildSubPointIdxArrayByAreaIdx(char *w, int b, int area);
void *getColiGroupByUserPathWork(PathWork *w);
#endif
