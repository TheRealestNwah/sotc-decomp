/* The seamless stage's common layout: stage load/unload for its segments and the player's inspire level. */

#include "dld.h"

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

extern unsigned int *SeamlessCommonLayout_player;
extern char rootPtn[];
extern int D_00179FFC;

extern void stagemanager_unloadstage(int);
extern int stagemanager_getStageNumberWithStageDataStrptr(void *);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern void *stagemanager_createsubthread(void *, void *, int);
extern void _gameWorkSet(int, int);

static void changeInspireLevelThread(int level);

void deleteSeamlessCommonLayout(char *s)
{
    int i = ((DldModule *)s)->count;
    Segment *p = (Segment *)((DldModule *)s)->data;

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
    int n = ((DldModule *)p)->count;
    Entry *e = (Entry *)((DldModule *)p)->data;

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
    return stagemanager_createsubthread((void *)changeInspireLevelThread, (void *)level, 0);
}

/* Sub-thread: loads the player's stage for the level and unloads the previous one. */
static void changeInspireLevelThread(int level)
{
    unsigned int *layout = SeamlessCommonLayout_player;
    int stage;

    stage = stagemanager_getStageNumberWithStageDataStrptr((int *)dldResolve(layout) + level);
    stagemanager_loadstagecore(rootPtn, stage, 0x2D, 1);
    stagemanager_unloadstagecore(layout[1]);
    layout[1] = stage;
    _gameWorkSet(7, level);
}
