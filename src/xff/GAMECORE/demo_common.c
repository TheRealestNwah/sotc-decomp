#include "port.h"
#include "gamecore/demo_common.h"

typedef struct {
    char pad0[0x14];
    char *layout;
    char *stage;
    char *data;
    int stageNo;
    int unk24;
    float unk28;
    char pad2C[0x14];
    float unk40;
    char pad44[0xC];
    char unk50[1];
} Work;

/* The partition from iosCreatePartition is stored at
   layout +0x2D4 and used for the allocation, and gcGlobalVar goes through a block-local pointer so only its %hi is
   hoisted. The segment-load result buffer and the source's +0x40 word are read through int/float unions, so their
   int loads stay behind the float stores like the Original; the new +0x3C value has its own local, apart from the
   loop-long step. Case 0's state = 1 goes through a $v0 pin, as in the Original. */
typedef struct {
    int state;
    int ready1;
    int go;
    int ready3;
    int done;
    char pad14[0x1C - 0x14];
    char *res;
    int seg2;
    float t;
    float len;
    int seg;
    float next;
    float t34;
    float t38;
    float pos;
    float acc;
    int count;
    char *src;
    int v4C;
    int sum;
} DemoW;

extern int DldSysUndefSymbol;
extern char SH_StageDataDEFAULT[];
extern char rootPtn[];
extern char gcGlobalVar[];
extern short *getAnimObjResource(char *);
extern char *GetScriptLayoutClass(void *);
extern int stagemanager_getStageNumberWithStageDataStrptr(char *);
extern int sheetMgrLoadSegmentIndex(char *, int, int *);
extern void scrRun(void);
extern int isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern void SetScriptLayoutObjLetterProcMode(int, int);
extern char *_SCRMallocAlign(char *, int, int);
extern void *memset(void *, int, unsigned int);
extern int sheetMgrUnloadSegmentIndex(char *, int, int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void ischedStop(void);
extern void ischedRestart(void);
extern void DelayThread(int);

static float getDemoTotalFrames(char *p, int *count);
static void loadDemoStage(Work *w, void *arg);

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[3] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *DldGetPtr(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (void *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

static float getDemoTotalFrames(char *p, int *count)
{
    float total = 0.0f;
    int n = dldCount((unsigned int *)(p + 4));
    char *e = dldResolve((unsigned int *)(p + 4));

    *count = n;
    while (n--) {
        char *r = dldResolve((unsigned int *)(e + 4));

        e += 0x30;
        total += getAnimObjResource(r + 4)[2];
    }
    return total * (1.0f / 30.0f);
}

static void loadDemoStage(Work *w, void *arg)
{
    int st;
    int no;
    float f;

    w->layout = GetScriptLayoutClass(arg);
    w->stage = DldGetPtr((unsigned int *)*(char **)(w->layout + 0x2DC));
    no = stagemanager_getStageNumberWithStageDataStrptr(w->stage + 0xC);
    sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, no, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
    w->stageNo = no;
    w->data = DldGetPtr((unsigned int *)(w->stage + 8));
    f = getDemoTotalFrames(w->data, w->unk50);
    w->unk24 = 0;
    w->unk28 = f;
    w->unk40 = f;
}

void demo_common(void)
{
    union { int i[2]; float f[2]; } sp;
    int s2 = isysGetThisSubThread();
    char *s0, *s1;
    DemoW *w;
    int k;
    float step;

    s0 = (char *)iosCreatePartition(rootPtn, 0x87);
    *(char **)(GetScriptLayoutClass(s2) + 0x2D4) = s0;
    SetScriptLayoutObjLetterProcMode(s2, 1);
    s1 = GetScriptLayoutClass(s2);
    w = (DemoW *)_SCRMallocAlign(s0, 0x54, 0x10);
    *(DemoW **)(s1 + 0x2D8) = w;
    memset(w, 0, 0x54);
    while (w->ready1 == 0)
        scrRun();
    ((void (*)(int *, int))loadDemoStage)((int *)w, s2);
    w->go = 1;
    while (w->ready3 == 0)
        scrRun();
    k = 0;
    w->state = 0;
    while (w->done == 0) {
        char *src = w->src;
        float prev = w->pos;
        float cur = *(float *)(src + 0x3C);
        w->pos = cur;
        cur = cur - prev;
        step = cur / 30.0f;
        w->v4C = ((union { int i; float f; } *)(src + 0x40))->i;
        switch (w->state) {
        case 0:
            w->seg = stagemanager_getStageNumberWithStageDataStrptr(w->res + 0x10);
            if (w->seg > 0) {
                sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, w->seg, sp.i);
                { register int one REGPIN("$2") = 1; w->state = one; }
            } else {
                w->state = 6;
            }
            break;
        case 1:
            if ((unsigned)(sp.i[0] + 0xFFFF2151) < 2) {
                float v = getDemoTotalFrames(resourceData((unsigned int *)(w->res + 8)), &sp.i[1]);
                w->next = v;
                w->sum += sp.i[1];
                w->acc = w->acc + v;
                w->count += 1;
                w->state = 2;
            } else if (w->len <= w->t + 1.0f) {
                PauseGame(1);
                if ((unsigned)(sp.i[0] + 0xFFFF2151) >= 2) {
                    do {
                        ischedStop();
                        DelayThread(1000000);
                        ischedRestart();
                    } while ((unsigned)(sp.i[0] + 0xFFFF2151) >= 2);
                }
                ReleaseGame(1);
            }
            break;
        case 2:
            break;
        case 3:
            k = 0;
            w->state = 4;
            break;
        case 4:
            if (k++ >= 3)
                w->state = 5;
            break;
        case 5:
            sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, w->seg, 0);
            w->seg = 0;
            w->state = 0;
            break;
        default:
            break;
        }
        w->t += step;
        w->t34 += step;
        { char *gc = gcGlobalVar; w->t38 += *(float *)(gc + 0x180); }
        if (w->len <= w->t) {
            if (w->state == 2 || w->state == 6) {
                if (w->state == 2) {
                    char *p = resourceData((unsigned int *)(w->res + 8));
                    int t = w->seg2;
                    w->seg2 = w->seg;
                    w->seg = t;
                    w->res = p;
                    w->t -= w->len;
                    w->len = w->next;
                    w->state = 3;
                } else {
                    w->done = 1;
                }
            }
        }
        scrRun();
    }
}
