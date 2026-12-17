#ifdef NONMATCHING /* Parked: 6 diffs. Allocates the boss work from the B_0018A570 template, resolves the boss definition (parts table chosen by hard mode), sums part times, fades part textures, sets life/rest from the save area and resets the slots. Needs -fno-strict-aliasing. Remaining: the Original keeps hard and entry as register spills at sp0/sp4 (part in s7, th in fp); the empty asm \"m\" operands only approximate that, so the spill stores and the template address load are scheduled differently (sp0 reload lands in v0 not t0). hard/entry are pinned to a1/a2 across initFadeParam, and effect_blood_init takes its int argument last. */
typedef struct {
    long long q[30];
} BossTmpl;

typedef struct {
    char pad0[0x1C];
    float time;
    char pad20[0x28 - 0x20];
    unsigned long long flag;
    char pad30[0x44 - 0x30];
    unsigned int tex[4];
    char pad54[0x58 - 0x54];
} BossPart;

typedef struct {
    char *def;
    float *hp;
    int nslot;
    char *slotdef;
    BossPart *parts;
    char pad14[0x40 - 0x14];
    float life;
    float rest;
    int f48;
    char pad4C[0x50 - 0x4C];
    int blood;
    int nparts;
    char pad58[0x5C - 0x58];
    int *slots;
    char pad60[0x64 - 0x60];
    float maxtime;
    float sumtime;
    char pad6C[0xD0 - 0x6C];
    char fade[0xE8 - 0xD0];
    char *save;
    int fEC;
} BossWork;

extern int DldSysUndefSymbol;
extern BossTmpl B_0018A570;
extern unsigned char B_0018A660[];
extern int getGameHardMode(void);
extern void *iosMallocAlign(int, int, int);
extern void MotSpdCtrl_Init(void *, int);
extern char *backStageGetBossSaveArea(void);
extern int backStageGobjCheckEntry(int, int);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void texScaleClutAlpha(int, float);
extern void initFadeParam(void *, int, int, float);
extern int effect_blood_init(int, float, float, float, float, float, float, int);
extern void effectClearDamageWork(void *);
extern void init_weakpoint_effect(void);
extern void BossSprStatusBegin(void);
extern void func_0003C740(BossWork *, int);
extern void bosslifebar_resethp(float, float);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int dldCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[3] : 0;
}

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] : 0;
}

BossWork *SCRCharaInitBossWork(int part, void *th)
{
    int hard = getGameHardMode();
    BossWork *w = iosMallocAlign(part, 0xF0, 0x10);
    int entry;
    int hi;
    int off;
    char *r;
    int i;

    __asm__("" : : "m"(hard));
    __asm__ __volatile__("");
    *(BossTmpl *)w = B_0018A570;
    MotSpdCtrl_Init(B_0018A660, 0);
    w->save = backStageGetBossSaveArea();
    hi = hard != 0;
    entry = backStageGobjCheckEntry(*(int *)(GetLayoutClass(th) + 0x1A4), 1);
    __asm__("" : : "m"(entry));
    r = dldResolve(*(unsigned int **)(GetCharacterClass(th) + 0x3F4));
    w->def = r;
    w->slotdef = dldResolve((unsigned int *)(r + 8));
    w->nslot = dldCount((unsigned int *)(r + 8));
    w->hp = (float *)dldResolve((unsigned int *)(r + 0xC));
    w->parts = (BossPart *)dldResolve((unsigned int *)r + hi);
    w->nparts = dldCount((unsigned int *)r + hi);
    w->slots = iosMallocAlign(part, w->nslot * 4, 4);
    w->maxtime = 0.0f;
    w->sumtime = 0.0f;
    for (i = 0; i < w->nparts; i++) {
        BossPart *p = &w->parts[i];
        if (w->maxtime < p->time)
            w->maxtime = p->time;
        w->sumtime += p->time;
        if (p->flag == 0) {
            int k;
            for (k = 0; k < 4; k++) {
                char *b = dldBase(&p->tex[k]);
                if (b != 0)
                    texScaleClutAlpha(*(int *)(b + 0xC), 0.0f);
            }
        }
    }
    {
        register int h asm("$5") = hard;
        register int e asm("$6");
        off = h ? 4 : 0;
        w->life = *(float *)((char *)w->hp + off);
        e = entry;
        if (e) {
            float sum = 0.0f;
            int j;
            for (j = 0; j < w->nparts; j++)
                sum += *(float *)(w->save + 0x24 + j * 8);
            w->rest = w->life - sum;
        } else
            w->rest = w->life;
        initFadeParam(w->fade, h, e, 1.0f);
    }
    w->blood = effect_blood_init(part, w->hp[2], w->hp[3], w->hp[4], w->hp[5], w->hp[6], w->hp[7], *(int *)((char *)w->hp + 0x20));
    effectClearDamageWork(th);
    init_weakpoint_effect();
    BossSprStatusBegin();
    {
        int j;
        for (j = 0; j < w->nslot; j++)
            w->slots[j] = 0;
    }
    func_0003C740(w, entry);
    bosslifebar_resethp(w->life, w->rest);
    w->f48 = 0;
    w->fEC = 0;
    return w;
}
#endif
