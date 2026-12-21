/* Needs -fno-strict-aliasing (config/ee_cflags.json). BGM play-slot allocator: returns 0 while D_0017A930 is set, the entry's busy slot if it has one, else claims the first free slot of B_001887D0[3] (or, with none free, inlines bgmMinPriorityForceClose: fades out a state-6 slot or force-closes the lowest-priority one), standby-loads the BGM through bgmStandbyWithPri, fills the slot and refreshes the D_0017A938 minimum priority. Also holds func_0002EBE0, the BGM environment tick that calls it: with the mask set it finishes the current slot; with no slot it collects up to 64 matching entries from the area's packages and starts a random one; otherwise it updates the current slot's volume, pan and pitch and finishes it once the attribute or reverb mode changes and no slot is fading. func_0002E220 has to be defined in the same file, or reorg annuls the delay slot of the busy check before its call (bnel). */
typedef struct Entry {
    unsigned int bgm;
    unsigned int caption;
    unsigned int handle;
    int once;
    float limit;
    char p14[0xC];
    float delay;
    float vol2;
    unsigned int onPlay;
    unsigned int volCtrl;
    unsigned int onTick;
    int endMode;
    float endTime;
    float fade;
    int busy;
    unsigned int flags;
    char p48[8];
} Entry;

typedef struct Play {
    int state;
    int prio;
    int arg;
    int done;
    float start;
    int count;
    int *hnd;
    int owner;
    void *ctx;
    float f24;
    int f28;
    int f2C;
    void (*cb)(struct Play *);
    float vol;
    long long mode;
} Play;

typedef struct Pkg {
    int p0;
    unsigned int h;
    int p8;
    int area;
} Pkg;

extern int *DldSysUndefSymbol;
extern int D_0017A930;
extern int D_0017A938;
extern long long D_0017A940[];
extern Play B_001887D0[3];
extern void adpcmCloseFadeSetVol(int, float);
extern int *bgmStandbyWithPri(char *, int, int, Play *, int);

extern char gcGlobalVar[];
extern int D_0017A960;
extern int D_0017A964;
extern void *D_0017A968;
extern void *D_0017A96C;
extern Play *D_0017A970;
extern int D_0017A974;
extern int B_001887C8;
extern Pkg *B_001888A0[4];
extern long getPlayerLastAttrStatus(void);
extern int soundGetRevMode(void);
extern void *SCRGetFirstObj(void *);
extern char *GetLayoutClass(void *);
extern int GetStageAreaNumberByPos(void *);
extern int rand(void);
extern void func_00030558(Play *);
extern void *getPlayerLastParentObj(void);
extern void bgmChangeVol(int *, float, float);
extern void testGetCamPos(float *, float *);
extern void iosInverseMatrix(float *, float *);
extern void iosApplyRotMatrix(float *, float *, float *);
extern void iosGetStabXZVector(float *, float *);
extern void adpcmSetPan(int, float);
extern void adpcmSetPitch(int, float, float);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline void stopPlay(Play *p)
{
    Entry *o = (Entry *)p->owner;
    o->flags &= ~2;
    o->flags &= ~1;
    p->state = 5;
    ((Entry *)p->owner)->busy = 0;
}

static inline void minPrioClose(int prio)
{
    Play *best = 0;
    int i;

    for (i = 0; i < 3; i++) {
        Play *q = &B_001887D0[i];
        if (q->state == 6) {
            adpcmCloseFadeSetVol(*q->hnd, 100.0f);
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        Play *q = &B_001887D0[i];
        if (q->state != 0 && q->prio < prio) {
            prio = q->prio;
            best = q;
        }
    }
    if (best != 0) {
        int st = best->state;
        best->f24 = 0.0f;
        if (st != 5 && st != 6)
            stopPlay(best);
        if (best->cb != 0)
            best->cb(best);
    }
}

static inline void updateMax(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (B_001887D0[i].state == 0) {
            D_0017A938 = 0;
            return;
        }
        D_0017A938 = B_001887D0[i].prio < D_0017A938 ? B_001887D0[i].prio : D_0017A938;
    }
}

static Play *func_0002E220(Entry *e, int prio, int arg, void *ctx, int a4, void (*cb)(Play *), float vol)
{
    Play *p;
    int i;
    int *h;

    if (D_0017A930 != 0)
        return 0;
    if (e->busy != 0)
        return (Play *)e->busy;
    for (i = 0; i < 3; i++) {
        p = &B_001887D0[i];
        if (p->state == 0)
            goto found;
    }
    minPrioClose(prio);
    return 0;
found:
    h = bgmStandbyWithPri(dldResolve(&e->bgm), 0, a4, p, prio);
    p->hnd = h;
    if (h == 0)
        return 0;
    e->flags &= ~2;
    e->flags &= ~1;
    p->prio = prio;
    p->owner = (int)e;
    p->f28 = 0;
    p->f2C = 0;
    p->f24 = e->fade;
    p->cb = cb;
    p->state = 1;
    p->arg = arg;
    p->ctx = ctx;
    p->count = 0;
    p->mode = D_0017A940[(e->flags >> 4) & 7];
    p->vol = vol;
    e->busy = (int)p;
    updateMax();
    return p;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t[3];
    return 0;
}

static inline void *firstObj(void)
{
    if (D_0017A960 == 0) {
        D_0017A960 = 1;
        D_0017A968 = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    }
    return D_0017A968;
}

static inline void *secondObj(void)
{
    if (D_0017A964 == 0) {
        D_0017A964 = 1;
        D_0017A96C = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    }
    return D_0017A96C;
}

static inline void finish(Play *p)
{
    int st = p->state;
    if (st != 5 && st != 6)
        stopPlay(p);
    if (p->cb != 0)
        p->cb(p);
}

#define FINISH_UNLESS_FADING()                                         \
    do {                                                               \
        int i = 0;                                                     \
        while (1) {                                                    \
            if (*(long long *)&B_001887D0[i] == 0x100000006LL)         \
                return;                                                \
            if (++i >= 3)                                              \
                break;                                                 \
        }                                                              \
        finish(D_0017A970);                                            \
    } while (0)

#define NOW (*(float *)(gcGlobalVar + 0x178))

static void func_0002EBE0(void)
{
    long attr = getPlayerLastAttrStatus();
    long kind = attr & (0xC000L << 43);
    long any = attr & (0xD000L << 20);
    int rev = soundGetRevMode();
    int mute = rev & 2;
    union {
        Entry *list[64];
        struct {
            float pos[4];
            float m[16];
            float v[4];
        } c;
    } u __attribute__((aligned(16)));

    if (D_0017A974 != 0) {
        Play *p = D_0017A970;
        if (p != 0)
            finish(p);
    } else if (D_0017A970 == 0) {
        if (mute == 0) {
            int cnt = 0;
            int area;
            int odd = rev & 1;
            void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B0);
            if (obj != 0)
                area = GetStageAreaNumberByPos(*(void **)(GetLayoutClass(obj) + 0x134));
            else
                area = 0;
            __asm__("" : : "r"(obj));
            if (obj != 0) {
                int i;
                for (i = 0; i < 4; i++) {
                    Pkg *pk = B_001888A0[i];
                    if (pk != 0 && pk->area == area) {
                        int n = dldCount(&pk->h);
                        int j;
                        Entry *e;
                        Entry *base;
                        base = (Entry *)dldResolve(&B_001888A0[i]->h);
                        for (e = base, j = n; j-- > 0 && cnt < 64; e++) {
                            unsigned int f = e->flags;
                            if (any == 0 ? kind == D_0017A940[(f >> 4) & 7] : ((f >> 4) & 7) == 7) {
                                if (odd) {
                                    if (((f >> 2) & 3) < 2)
                                        u.list[cnt++] = e;
                                } else if (((f >> 2) & 3) == 0 || ((f >> 2) & 3) == 2) {
                                    u.list[cnt++] = e;
                                }
                            }
                        }
                    }
                }
            }
            if (cnt != 0) {
                Entry *e = u.list[rand() % cnt];
                float vol = ((unsigned char *)((int)((attr & (0xC000L << 45)) >> B_001887C8) + (int)e))[0x45];
                if (e->busy == 0)
                    D_0017A970 = func_0002E220(e, 1, 0, 0, 0, func_00030558, vol);
            }
        }
    } else {
        Entry *o = (Entry *)D_0017A970->owner;
        float vol = ((unsigned char *)((int)((attr & (0xC000L << 45)) >> B_001887C8) + (int)o))[0x45];
        void *obj = getPlayerLastParentObj();

        if (D_0017A970->vol != vol && obj != firstObj() && obj != secondObj()) {
            D_0017A970->vol = vol;
            bgmChangeVol(D_0017A970->hnd, vol, ((Entry *)D_0017A970->owner)->vol2);
        }
        testGetCamPos(u.c.pos, u.c.m);
        iosInverseMatrix(u.c.m, u.c.m);
        iosApplyRotMatrix(u.c.v, u.c.m, u.c.pos);
        iosGetStabXZVector(u.c.v, u.c.v);
        adpcmSetPan(*D_0017A970->hnd, u.c.v[0] * 0.5f);
        if (mute != 0) {
            if (D_0017A970->state == 4 && NOW - D_0017A970->start > 1.0f) {
                int i = 0;
                while (1) {
                    if (*(long long *)&B_001887D0[i] == 0x100000006LL)
                        return;
                    if (++i >= 3)
                        break;
                }
                finish(D_0017A970);
            }
        } else if (kind != D_0017A970->mode && any == 0) {
            if (D_0017A970->state == 4) {
                char *g = gcGlobalVar;
                if (*(float *)(g + 0x178) - D_0017A970->start > 1.0f) {
                    void *p = getPlayerLastParentObj();
                    if (p != 0 && p != firstObj() && p != secondObj())
                        FINISH_UNLESS_FADING();
                }
            }
        } else if (soundGetRevMode() == 0) {
            if (((o->flags >> 2) & 3) == 1 && D_0017A970->state == 4 && NOW - D_0017A970->start > 1.0f)
                FINISH_UNLESS_FADING();
        } else if (((o->flags >> 2) & 3) == 2) {
            adpcmSetPitch(*D_0017A970->hnd, 50.0f, 2.0f);
            if (D_0017A970->state == 4 && NOW - D_0017A970->start > 1.0f)
                FINISH_UNLESS_FADING();
        } else {
            adpcmSetPitch(*D_0017A970->hnd, 100.0f, 5.0f);
        }
    }
}
