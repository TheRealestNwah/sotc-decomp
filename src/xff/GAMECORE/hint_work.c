/* The hint work and the script conditions on hint playback. */
#include "script_ctrl_work.h"

struct HintEntry {
    unsigned int ref;
    int cond2;
    float firstTime;
    float nextTime;
    int cond;
    int func;
    int unk18;
};

struct HintWork {
    struct HintEntry *table;
    int count;
    int stage;
    float timer;
    int flag;
};

extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern char *GetCharacterClass(void *);
extern int _gameIWorkChk(int);
extern void _gameIWorkSet(int, int);
extern int execCondition(void *, void *);
extern void execSCRBaseFunc(void *, void *);
extern int DldSysUndefSymbol;
extern char gcGlobalVar[];

void updateHintWork(void *obj)
{
    struct HintWork *hint = (struct HintWork *)(getSCRDataCtrlWork(obj)->hint);
    struct HintEntry *e;
    unsigned int v;
    int off;
    char *t;
    char *p;

    if (hint->table == 0)
        return;
    hint->flag = 0;
    if (_gameIWorkChk(14) == -1)
        return;
    if (_gameIWorkChk(14) >= hint->count)
        return;
    if (getSCRDataCtrlWork(obj)->deathControlMode == *(int *)(GetCharacterClass(obj) + 0x750))
        return;

    e = &hint->table[_gameIWorkChk(14)];
    v = e->ref;
    off = v & 0x3FFFF;
    t = off != 0 ? *(char **)((char *)e - off) : 0;
    p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;

    if (p != 0 && execCondition(obj, e) == 0)
        return;

    if (execCondition(obj, &e->cond) != 0) {
        execSCRBaseFunc(obj, &e->func);
        _gameIWorkSet(14, _gameIWorkChk(14) + 1);
        hint->stage = 0;
        hint->timer = 0.0f;
        return;
    }

    hint->timer += *(float *)(gcGlobalVar + 0x190);
    if ((hint->stage == 0 && e->firstTime <= hint->timer) || (hint->stage > 0 && e->nextTime <= hint->timer)) {
        if (execCondition(obj, &e->cond2) != 0) {
            hint->flag = 1;
            hint->timer = 0.0f;
            hint->stage++;
        }
    }
}

static inline int dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[4] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

void createHintWork(void *actor, unsigned int *h)
{
    int *w = (int *)(getSCRDataCtrlWork(actor)->hint);

    w[0] = dldData(h);
    w[1] = dldCount(h);
    w[2] = 0;
    w[3] = 0;
}

int startHintWork(void)
{
    if (_gameIWorkChk(14) == -1) {
        _gameIWorkSet(14, 0);
    }
}

int SCRConditionHintPlayFunc(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    int *hint = (int *)(getSCRDataCtrlWork(a)->hint);
unsigned int v = *h;
int voff = v & 0x3FFFF;
char *t = voff != 0 ? *(char **)((char *)h - voff) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;

    if (hint[0] != 0 && _gameIWorkChk(14) != -1 && _gameIWorkChk(14) < hint[1] &&
            p == (char *)hint[0] + _gameIWorkChk(14) * 28 && hint[4] != 0)
        return 1;
    return 0;
}

int SCRConditionHintOverPlayCount(void *actor, int count)
{
    return *(int *)((char *)getSCRDataCtrlWork(actor) + 0x40E8) >= count;
}

int SCRConditionHintEqualPlayCount(void *actor, int count)
{
    return count == *(int *)((char *)getSCRDataCtrlWork(actor) + 0x40E8);
}
