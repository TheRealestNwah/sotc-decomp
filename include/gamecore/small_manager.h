#ifndef GAMECORE_SMALL_MANAGER_H
#define GAMECORE_SMALL_MANAGER_H

#include "port.h"
#include "common.h"
#include "stage_layout.h"

/* Small-animal manager: the two pools of creature nodes in B_0019B870 (B_0019C250 is the second), filled from the
   layout points near the player. */

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    s128 pos;
    char pad10[4];
    short type;
    short max;
    short nflags;
    short flagBase;
    char pad1C[8];
    float radius;
    char pad28[8];
} Point;

typedef struct {
    EE_LONG a;
    EE_LONG b;
} Quad;

typedef struct Node {
    int obj;
    int obj2;
    int loaded;
    int fp;
    int tails;
    char pad14[0xC];
    Point data;
    short id;
    short idx;
    int busy;
    struct Node *next;
} Node;

typedef struct {
    int n;
    Node *head;
    Node *tail;
} List;

typedef struct {
    int id;
    int idx;
    float dist;
    Point *point;
    List list;
} Rec;

typedef struct {
    int count;
    Rec rec[10];
} Table;

typedef struct {
    Table old;
    Table cur;
    List free;
    List pool;
    char pad250[0x9D0 - 0x250];
    int max;
    int group;
    int full;
} Mgr;

typedef struct {
    char pad0[4];
    int stage;
    int flaggedStage;
    int flagged;
    int group;
    char pad14[4];
    void *(*geo)(s128 *, s128 *, void *, Point *, int);
    int needGeo;
    int boss;
    char pad24[0xC];
    int refs;
} AnimalType;

typedef struct {
    char pad0[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    void *a;
    void *pos;
    void *rot;
    void *scale;
    int x8;
    void *model;
    float x40;
    int x44;
    void *geo;
    int z0;
    int z1;
    int one;
    int x14;
    int z2;
    int z3;
} LoadArgs;

typedef struct {
    char a[0x9E0];
    char b[0x13C0 - 0x9E0];
    int f13C0;
    int f13C4;
    int f13C8;
    int f13CC;
    int f13D0;
} SmallMgr;

/* Views of the manager used by the lookup functions. */
typedef struct {
    int id;
    int sub;
    char pad[0x58];
} SObjNode;

typedef struct {
    char pad[0x250];
    SObjNode node[20];
    int n;
    char pad2[0xC];
} SObjSet;

typedef struct SNode {
    int id;
    char pad[0x54];
    struct SNode *next;
} SNode;

typedef struct {
    int a;
    SNode *head;
} SList;

typedef struct {
    char pad[0x10];
    SList list;
    char pad2[4];
} SGroup;

typedef struct {
    int n;
    SGroup grp[20];
    char pad[0x238 - 4 - 20 * 0x1C];
    SList list;
} SReqSet;

typedef struct {
    char *obj;
    char pad4[0x18];
} AnimalEnt;

typedef struct {
    int num;
    char pad4[0x14];
    AnimalEnt ent[1];
} AnimalTable;

typedef struct {
    char pad0[0x10];
    int count;
    Node *head;
    int pad18;
} Group;

typedef struct {
    int count;
    Group groups[20];
    char pad234[4];
    Group extra;
} GroupTable;

/* The fill view of one pool, used by initAnimalPool. */
typedef struct Slot {
    int i0;
    int i4;
    int i8;
    int iC;
    int i10;
    char pad14[0x3C];
    short s50;
    short s52;
    int i54;
    struct Slot *next;
    int pad5C;
} Slot;

typedef struct {
    Slot *first;
    Slot *last;
    int count;
} SlotList;

typedef struct {
    char pad0[0x190];
    float dt;
} GcGlobalVar;

extern SmallMgr B_0019B870;
extern SObjSet B_0019C250;
extern int B_0019CC40;
extern AnimalTypeTable SH_SmallAnimalTypeDEFAULT;
extern GcGlobalVar gcGlobalVar;
extern char rootPtn[], ZeroPoint[];
extern void *DldSysUndefSymbol;
extern const float RO_001800A0;
extern const float RO_001800A4;
extern char *GetLayoutClass(void *);
extern char *getLayoutPointData(void *, int);
extern double difftime(EE_LONG, EE_LONG);
extern int _gameWorkChk(int);
extern int bossStatGetDeadBossNum(void);
extern int gexsFlagChk(int, int);
extern int loadObj(void *, LoadArgs *, void *, void *, int, int);
extern int perceptionExec(void *, void *, float *, void *);
extern int stagemanager_checkstageAlreadyLoadedByStrptr(void *);
extern int stagemanager_getStageNumberWithStageDataStrptr(void *);
extern int tailsFlagChk(int, int);
extern EE_LONG iosGetClockSecond(void *);
extern unsigned int iosGetMallocRootPtnRemainSize(void);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void _gameWorkSet(int, int);
extern void getStageLayoutGeometryPointer(void *, int, void *);
extern void iosGetClock(void *);
extern void isysGroupForExit(void *, int);
extern void stagemanager_loadstage_nowait_norefcount(int);
extern void stagemanager_unloadstageByStrptr_nowait_norefcount(char *);
extern void tailsFlagsAllClr(void);
extern void unloadObj(void *);

void updateSmallManager(void *obj);
void getSmallAnimalSaveTypePos(void (*func)(char *, void *), void *arg);
void initSmallManager(void);
void terminateSmallManager(void);
SObjNode *getSObjNode(int id);
SObjNode *getSObjNodeBySubObj(int id);
void setSObjNodeLock(void *node, int lock);
int deleteRequestSObjNode(int id);
void setTailCutTime(void);
void setSmallManagerSystemLock(int lock);
char *getNearInterestSmallAnimal(void *a, void *b);

#endif /* GAMECORE_SMALL_MANAGER_H */
