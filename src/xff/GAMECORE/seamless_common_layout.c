/* The seamless stage's common layout: stage load/unload for its segments and the player's inspire level. */

typedef struct {
    int unk0;
    int stage;
    int unk8;
} Segment;

typedef struct Entry {
    int unk0;
    int result;
    int (*func)(struct Entry *);
} Entry;

extern int *DldSysUndefSymbol;
extern unsigned int *SeamlessCommonLayout_player;
extern char rootPtn[];
extern int D_00179FFC;

extern void stagemanager_unloadstage(int);
extern int stagemanager_getStageNumberWithStageDataStrptr(void *);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern void *stagemanager_createsubthread(void *, void *, int);
extern void _gameWorkSet(int, int);

static void func_000128E0(int level);

void deleteSeamlessCommonLayout(char *s)
{
    int i = *(int *)(s + 0xC);
    Segment *p = *(Segment **)(s + 0x10);

    while (--i != -1) {
        if (p->stage >= 0) {
            stagemanager_unloadstage(p->stage);
            p->stage = -1;
        }
        p++;
    }
}

void initSeamlessCommonLayout(char *p)
{
    int n = *(int *)(p + 0xC);
    Entry *e = *(Entry **)(p + 0x10);

    while (n--) {
        e->result = e->func(e);
        e++;
    }
}

void SetDefaultStageLoad(int stage)
{
    D_00179FFC = stage;
}

void *st_changePlayerInspireLevel(int level)
{
    return stagemanager_createsubthread((void *)func_000128E0, (void *)level, 0);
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

/* Sub-thread: loads the player's stage for the level and unloads the previous one. */
static void func_000128E0(int level)
{
    unsigned int *layout = SeamlessCommonLayout_player;
    int stage;

    stage = stagemanager_getStageNumberWithStageDataStrptr((int *)dldResolve(layout) + level);
    stagemanager_loadstagecore(rootPtn, stage, 0x2D, 1);
    stagemanager_unloadstagecore(layout[1]);
    layout[1] = stage;
    _gameWorkSet(7, level);
}
