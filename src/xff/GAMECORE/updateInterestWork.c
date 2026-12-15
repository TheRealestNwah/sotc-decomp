/* Matches with -O2 -G0 -fno-strict-aliasing (try_compilers MATCH?); needs a
 * config/ee_cflags.json entry for the file. Without the flag: 118 differing words
 * (iw->cur is kept in a register across the float stores instead of reloaded).
 * The count's resolve is written inline (not a second helper) so its stack slot is
 * allocated first; the empty asm keeps kind = 0 from being hoisted above
 * getPathInfo; pri is pinned to $f21; the giv-style path loop guard puts the pe
 * copy after the bound test. */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int unk0;
    float pri;
    float time;
    float cool;
    unsigned int ctrl;
    float wait;
} InterestEnt;

typedef struct {
    InterestEnt *cur;
    float time;
    int id;
    int kind;
} InterestWork;

typedef struct {
    char *owner;
    char pad4[0x14];
    unsigned int *list;
    char pad1C[0x8];
} PathEnt;

typedef struct {
    PathEnt ent[4];
    int num;
} PathInfo;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0xC8];
    char coll[4];
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;
extern int *DldSysUndefSymbol;
static const union { unsigned int i; float f; } RO_00181714 = { 0xFFFFFFFF };
extern InterestEnt *SCRInterest_SMALLANIMAL;
extern int playerPlaneJudgeFunc();

extern char *getSCRDataCtrlWork(void *);
extern PathInfo *getPathInfo(char *);
extern int getPathDataAddr(char *, int);
extern int getWayFinish(char *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern char *getInterestPointData(unsigned int *, int);
extern int perceptionExec(void *, char *, void *, void *);
extern char *getNearInterestSmallAnimal(void *, char *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(), int);
extern void setAttainmentPos(char *, void *);
extern void _setExecBaseMoveWork(void *, int);
extern void _sendStopKeyMoveWork(void *, void *, int);

static inline InterestEnt *dldBase(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (InterestEnt *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

void updateInterestWork(void *obj, InterestWork *iw, unsigned int *h)
{
    float pos[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float hit[20] __attribute__((aligned(16)));
    InterestEnt *tbl;
    int n;
    PathInfo *path;
    InterestEnt *sel;
    int id;
    int kind;
    char *w;
    register float pri asm("$f21");
    int i;

    tbl = dldBase(h);
    {
        int off = *h & 0x3FFFF;
        int *t = off != 0 ? *(int **)((char *)h - off) : 0;
        n = t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
    }
    sel = 0;
    w = getSCRDataCtrlWork(obj);
    id = -1;
    path = getPathInfo(w);
    pri = RO_00181714.f;
    __asm__ __volatile__("");
    kind = 0;
    if (iw->cur != 0) {
        pri = iw->cur->pri;
        if (iw->kind == 0 && getPathDataAddr(w, iw->id) == 0) {
            iw->cur = 0;
        } else if (getWayFinish(w) != 0) {
            InterestEnt *e;
            int *c;

            iw->time += gcGlobalVar.dt;
            e = iw->cur;
            if (e->time <= iw->time) {
                e->wait = e->cool;
                iw->cur = 0;
            } else if ((c = (int *)dldResolve(&e->ctrl)) != 0) {
                CharaCtrlSetScriptCtrlStatus(obj, c[1]);
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (0.0f < tbl[i].wait) {
            float f = tbl[i].wait - gcGlobalVar.dt;

            tbl[i].wait = f;
            if (f <= 0.0f)
                tbl[i].wait = -1.0f;
        }
    }
    if (iw->cur == 0) {
        int j;
        PathEnt *pe;
        InterestEnt *sa;

        j = 0;
        if (j < path->num) for (pe = path->ent; j < path->num; j++, pe++) {
            unsigned int *list = pe->list;

            if (list == 0)
                continue;
            for (i = 0; i < list[0]; i++) {
                char *pd = getInterestPointData(list, i);
                int idx = *(short *)(pd + 0x10);

                if (idx < n && idx >= 0 && pri < tbl[idx].pri && tbl[idx].wait <= 0.0f &&
                    perceptionExec(obj, w + 0x4030, tmp, pd) != 0) {
                    id = *(int *)(pe->owner + 0x1C);
                    sel = (InterestEnt *)(*(short *)(pd + 0x10) * (int)sizeof(InterestEnt) + (int)tbl);
                    pri = sel->pri;
                    *(s128 *)pos = *(s128 *)pd;
                }
            }
        }
        sa = SCRInterest_SMALLANIMAL;
        if (pri < sa->pri && sa->wait <= 0.0f) {
            char *o = getNearInterestSmallAnimal(obj, w + 0x4030);

            if (o != 0) {
                *(s128 *)tmp = *(s128 *)(o + 0x20);
                *(s128 *)pos = *(s128 *)tmp;
                tmp[1] += *(float *)(o + 0x40);
                id = -1;
                sel = SCRInterest_SMALLANIMAL;
                kind = 1;
                if (ClipCollisionDirectCallBack(hit, tmp, pos, gcGlobalVar.coll, 0, 0, 0, playerPlaneJudgeFunc, 0) != 0)
                    pos[1] = hit[17] + 0.1f;
            }
        }
    }
    if (sel != 0) {
        iw->cur = sel;
        iw->id = id;
        iw->time = 0.0f;
        iw->kind = kind;
        setAttainmentPos(w, pos);
    }
    if (iw->cur == 0) {
        _setExecBaseMoveWork(w + 0x3D10, 0);
        _sendStopKeyMoveWork(obj, w + 0x3D10, 0);
    } else {
        _setExecBaseMoveWork(w + 0x3D10, 1);
    }
}
