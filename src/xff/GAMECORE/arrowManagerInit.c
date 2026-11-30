typedef struct ArrowNode {
    char pad0[0xC0];
    struct ArrowNode *next;
    char padC4[0xC];
} ArrowNode;

typedef struct {
    int count;
    ArrowNode *head;
    ArrowNode *tail;
} ArrowList;

typedef struct {
    int f0;
    void *pos;
    void *rot;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
} ArrowInit;

typedef struct {
    ArrowNode pool[25];
    ArrowList active;
    ArrowList free;
} ArrowMgr;
extern ArrowMgr B_001889A0;
extern char rootPtn[];
extern char ZeroPoint[];
extern char ZeroVector[];
extern char IdentityQuaternion[];
extern int LayoutObjDef_BASE_ARROW;
extern int LayoutObjDef_BASE_EXPARROW;
extern int LayoutObjDef_BASE_SOUNDARROW;
extern int LayoutObjDef_BASE_HARPOON;
extern int ScriptAnimationObjDef_ARROW_EXP_HIT;
extern int D_0017A978;
extern int B_00189E08;
extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern void setLayoutClassInitParam(void *, char *, void *, int, ArrowInit *);
extern int GetLayoutObjWorkSize(void *);
extern int iosCreatePartition(void *, int);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void isysJumpSubThread(void (*)(void), int);
extern void func_000318E0(void);

static inline void listInit(ArrowList *l)
{
    l->count = 0;
    *(int *)&l->head = 0;
    *(int *)&l->tail = 0;
}

static inline void listAdd(ArrowList *l, ArrowNode *n)
{
    if (n == 0)
        return;
    if (l->tail != 0)
        l->tail->next = n;
    else
        l->head = n;
    *(int *)&n->next = 0;
    l->tail = n;
    l->count++;
}

void arrowManagerInit(void)
{
    char param[0x80];
    ArrowInit ini;
    ArrowNode *n;
    int i;
    int j;
    int size;
    int work;

    scrInit(isysGetThisSubThread());
    listInit(&B_001889A0.active);
    n = B_001889A0.pool;
    listInit(&B_001889A0.free);
    for (j = 24; j >= 0; j--, n++)
        listAdd(&B_001889A0.free, n);
    ini.f0 = 0;
    ini.pos = ZeroPoint;
    ini.rot = IdentityQuaternion;
    ini.f0C = 0;
    ini.f20 = 0;
    ini.f10 = 0;
    ini.f14 = 0;
    ini.f18 = 0;
    ini.f1C = 1;
    ini.f24 = 0;
    ini.f28 = 0;
    ini.f2C = 1;
    ini.f30 = 0;
    ini.f34 = 0;
    ini.f38 = 0;
    setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_ARROW, &ini);
    size = GetLayoutObjWorkSize(param) + 0x279;
    for (i = 0; i < 3; i++) {
        if (i == 0)
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_EXPARROW, &ini);
        else if (i == 1)
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_SOUNDARROW, &ini);
        else
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_HARPOON, &ini);
        work = GetLayoutObjWorkSize(param) + 0x279;
        if (size < work)
            size = work;
    }
    D_0017A978 = iosCreatePartition(rootPtn, size * 27);
    B_00189E08 = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_EXP_HIT, 0, ZeroVector, IdentityQuaternion, 0);
    _SCRStartLWS(B_00189E08, -1, 1, 0);
    isysJumpSubThread(func_000318E0, 0);
}
