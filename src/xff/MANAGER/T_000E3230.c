typedef struct Ptn Ptn;
typedef struct Sheet Sheet;

typedef struct Req {
    int op;
    int flag;
    int a8;
    int aC;
    int a10;
    int a14;
    int a18;
    int a1C;
    int a20;
    int a24;
    int *status;
    struct Req *next;
} Req;

typedef struct {
    Req *head;
    Req *tail;
} Queue;

typedef struct {
    int unknown;
    unsigned char *entries;
    unsigned char *bits;
} SkipInfo;

typedef struct {
    char pad[0x1C];
    void (**fns)(int, int);
} StageSegDef;

extern Ptn rootPtn;
extern SkipInfo B_0015D4A0;
extern StageSegDef _StageSegDef;
extern Sheet *B_00151848;
extern Sheet *B_0015184C;
extern Sheet *B_00151850;
extern Sheet *B_00151854;
extern int B_00151860;
extern Queue B_00155468;
extern Queue B_00155470[5];
extern Req *B_00155478;
extern int D_00139F0C;
extern int D_00139F20;
extern Req *D_00139F24;
extern int D_00139F28;
extern int D_00139F2C;
extern int ischedExecSubThread;

extern void T_000E3150(void);
extern void T_000E47C0(void);
extern void func_000E4800(void);
extern void func_000E48A0(void);
extern void func_000E4990(void);
extern void func_000E4A90(void);
extern void func_000E26D8(void);
extern void func_000E2CC8(int, int, int);
extern void func_000E2FD8(int);
extern void iosAddISchedulerTaskList(void *, int);
extern void sheetfileInit(void);
extern void sheetFileLoadBootData(Ptn *, void *, void *, void *);
extern void sheetMgrResolve(int);
extern void sheetFileLoadRootSegment(Ptn *, void *);
extern void sheetFileLoadSegmentIndex(int, int, Ptn *, void *);
extern void sheetFileLoadMap(int, int, int, int, int, Ptn *, void *);
extern void sheetFileLoadStageTex(int, Ptn *, void *);
extern void sheetFsSetStageTexSegTexSegDef(int, Sheet *);
extern void sheetFsExistTexSegIndexCallBack(void *);
extern void sheetFsLoadAdpcmInt(int, int, int, int, int, int, Ptn *);
extern void sheetFsLoadDirectFile(int, int, int, int, Ptn *);
extern void sheetFsSetSpecialFs(int, int);
extern void iosJumpRecoverPoint(char *);
extern int iosSleepThread(void);
extern int WaitSema(int);
extern int SignalSema(int);

static inline Req *pop(Queue *q)
{
    Req *v = q->head;

    if (v != 0) {
        q->head = v->next;
        if (q->head == 0) {
            q->tail = 0;
        }
    }
    return v;
}

static inline Req *popAny(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        Req *r = pop(&B_00155470[i]);

        if (r != 0) {
            return r;
        }
    }
    return 0;
}

static inline void push(Queue *q, Req *r)
{
    r->next = 0;
    if (q->tail != 0) {
        q->tail->next = r;
    } else {
        q->head = r;
    }
    q->tail = r;
}

static inline void clearLoads(void)
{
    B_00151848 = 0;
    B_0015184C = 0;
    B_00151850 = 0;
    B_00151854 = 0;
}

static inline void loadSegmentIndex(int a8, int aC)
{
    clearLoads();
    sheetFileLoadSegmentIndex(a8, aC, &rootPtn, func_000E48A0);
}

static inline void loadMap(int *p, int a, int b, int c, int d)
{
    clearLoads();
    sheetFileLoadMap(*p, a, b, c, d, &rootPtn, func_000E48A0);
}

/* Cancels the pending load/unload request with the same arguments as req, so
 * that a load and its matching unload drop each other. Returns 1 when found. */
static inline int cancelPair(Req *req, int op0)
{
    Req *e = B_00155478;

    if (e != 0) {
        register int op asm("$6") = op0;

        do {
            if (e->flag & 1) {
                continue;
            }
            if (e->a8 != req->a8) {
                continue;
            }
            if (e->aC != req->aC) {
                continue;
            }
            if ((e->op == 0 && op == 1) || (e->op == 1 && op == 0)) {
                e->flag |= 1;
                return 1;
            }
        } while ((e = e->next) != 0);
    }
    return 0;
}

/* The sheet manager thread (started by sheetMgrInit). Loads the boot data and
 * the root segment, signals readiness through D_00139F28, then sleeps until a
 * request is posted in D_00139F24. Each request reports 0xDEAE while it runs
 * and 0xDEAF (done) or 0xDEB0 (cancelled or skipped) when finished, then goes
 * back to the free list; queued unload-type requests run without sleeping.
 * Needs -fno-strict-aliasing (config/ee_cflags.json): the Original reloads the
 * request fields after every store. The idx and op pins and the empty asm
 * after push give the Original's register allocation and keep the D_00139F20
 * load after the free-list store. */
static void T_000E3230(void)
{
    Req *req;
    int code;
    int *st;
    register int idx asm("$17");
    register int op asm("$5");

    iosAddISchedulerTaskList(T_000E3150, 0);
    D_00139F2C = 1;
    sheetfileInit();
    clearLoads();
    sheetFileLoadBootData(&rootPtn, func_000E4800, func_000E4A90, T_000E47C0);
    sheetMgrResolve(1);
    clearLoads();
    sheetFileLoadRootSegment(&rootPtn, func_000E4990);
    D_00139F28 = 1;
sleep:
    iosSleepThread();
next:
    req = D_00139F24;
    code = 0xDEAE;
    if (req->status != 0) {
        *req->status = code;
    }
    if (req->flag & 1) {
    skip:
        st = req->status;
        code = 0xDEB0;
        goto done;
    }
    op = req->op;
    switch (op) {
    case 0:
        if (D_00139F0C != 0) {
            goto skip;
        }
        if (cancelPair(req, op)) {
            goto skip;
        }
        B_0015D4A0.entries[req->aC]++;
        if (B_0015D4A0.entries[req->aC] >= 2) {
            goto skip;
        }
        loadSegmentIndex(req->a8, req->aC);
        B_0015D4A0.bits[req->aC / 8] |= 1 << (req->aC & 7);
        break;
    case 1:
        if (cancelPair(req, op)) {
            goto skip;
        }
        B_0015D4A0.entries[req->aC]--;
        if (B_0015D4A0.entries[req->aC] != 0) {
            goto skip;
        }
        B_0015D4A0.bits[req->aC / 8] &= ~(1 << (req->aC & 7));
        func_000E2CC8(req->a8, req->aC, 0);
        func_000E26D8();
        break;
    case 2:
        if (D_00139F0C != 0) {
            goto skip;
        }
        loadMap((int *)req->a8, req->a10, req->a18, req->a14, req->a1C);
        break;
    case 3:
        _StageSegDef.fns[2](req->a14, req->a10);
        clearLoads();
        func_000E26D8();
        break;
    case 4:
        if (D_00139F0C != 0) {
            goto skip;
        }
        {
            idx = req->aC;
            if (idx >= 0) {
                clearLoads();
                sheetFileLoadStageTex(idx, &rootPtn, func_000E48A0);
                sheetFsSetStageTexSegTexSegDef(idx, B_00151848);
            }
        }
        break;
    case 5:
        if (req->aC >= 0) {
            func_000E2FD8(req->aC);
        }
        break;
    case 6:
        sheetFsExistTexSegIndexCallBack(func_000E2FD8);
        break;
    case 7:
        sheetFsLoadAdpcmInt(req->a10, req->a14, req->a18, req->a1C, req->a20, req->a24, &rootPtn);
        break;
    case 8:
        sheetFsLoadDirectFile(req->a10, req->a14, req->a18, req->a1C, &rootPtn);
        break;
    case 9:
    case 10:
        break;
    case 11:
        sheetFsSetSpecialFs(req->a18, req->a14);
        break;
    case 12:
        sheetFsSetSpecialFs(0, 0);
        break;
    default:
        iosJumpRecoverPoint("sheetManager: op error\n");
        break;
    }
    st = req->status;
    code = 0xDEAF;
done:
    if (st != 0) {
        *st = code;
    }
    WaitSema(B_00151860);
    push(&B_00155468, req);
    __asm__ __volatile__("");
    if (D_00139F20 != 0 && ischedExecSubThread == 0
        && (D_00139F24->op == 1 || D_00139F24->op == 3 || D_00139F24->op == 5 || D_00139F24->op == 6)) {
        D_00139F24 = popAny();
        SignalSema(B_00151860);
        if (D_00139F24 != 0) {
            goto next;
        }
        goto sleep;
    }
    D_00139F24 = 0;
    SignalSema(B_00151860);
    goto sleep;
}
