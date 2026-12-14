extern char rootPtn[], gcGlobalVar[], SH_StageDataDEFAULT[];
extern void *DldSysUndefSymbol;
extern int isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptLayoutClass(int);
extern void SetScriptLayoutObjLetterProcMode(int, int);
extern char *_SCRMallocAlign(char *, int, int);
extern void *memset(void *, int, unsigned int);
extern void scrRun(void);
extern int stagemanager_getStageNumberWithStageDataStrptr(char *);
extern int sheetMgrLoadSegmentIndex(char *, int, int *);
extern int sheetMgrUnloadSegmentIndex(char *, int, int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void ischedStop(void);
extern void ischedRestart(void);
extern void DelayThread(int);
extern void func_000D3F00(int *, int);
extern float func_000D3D60(char *, int *);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

#ifdef NONMATCHING /* 2 diffs (was 254), same size (272 words). The partition from iosCreatePartition is stored at
   layout +0x2D4 and used for the allocation, and gcGlobalVar goes through a block-local pointer so only its %hi is
   hoisted. The segment-load result buffer and the source's +0x40 word are read through int/float unions, so their
   int loads stay behind the float stores like the Original; the new +0x3C value has its own local, apart from the
   loop-long step. Remaining: case 0 builds the constant 1 for the state store in $v1, not $v0. */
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
    func_000D3F00((int *)w, s2);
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
                w->state = 1;
            } else {
                w->state = 6;
            }
            break;
        case 1:
            if ((unsigned)(sp.i[0] + 0xFFFF2151) < 2) {
                float v = func_000D3D60(resourceData((unsigned int *)(w->res + 8)), &sp.i[1]);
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
#endif
