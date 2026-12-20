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
    void *blood;
    int nparts;
    char pad58[0x5C - 0x58];
    int *slots;
    char pad60[0x64 - 0x60];
    float maxtime;
    float sumtime;
    char pad6C[0xD0 - 0x6C];
    float fade[6];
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
extern int backStageGobjCheckEntry(unsigned char *, int);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void texScaleClutAlpha(int, float);
extern void initFadeParam(float *, float);
extern void *effect_blood_init(void *, int, float, float, float, float, float, float);
extern void effectClearDamageWork(void *);
extern void init_weakpoint_effect(void);
extern void BossSprStatusBegin(void);
extern void func_0003C778(BossWork *, int);
extern void bosslifebar_resethp(float, float);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *dldResolveM(unsigned int *h)
{
    unsigned int v;
    register unsigned int m asm("$3");
    int off;
    int *t;
    m = 0x3FFFF;
    __asm__ __volatile__("" : "+r"(m));
    v = *h;
    off = v & m;
    t = off != 0 ? *(int **)((char *)h - off) : 0;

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

    /* hard and entry occupy separate stack slots across the calls below. */
    __asm__("" : : "m"(hard));
    __asm__ __volatile__("");
    *(BossTmpl *)w = B_0018A570;
    MotSpdCtrl_Init(B_0018A660, 0);
    w->save = backStageGetBossSaveArea();
    {
        register int mode asm("$8") = hard;
        __asm__("" : "+r"(mode));
        hi = mode != 0;
    }
    entry = backStageGobjCheckEntry(*(unsigned char **)(GetLayoutClass(th) + 0x1A4), 1);
    {
        char *ch = GetCharacterClass(th);
        register unsigned int *ptr asm("$4");

        __asm__("" : : "m"(entry));
        ptr = *(unsigned int **)(ch + 0x3F4);
        __asm__ __volatile__("" : "+r"(ptr));
        r = dldResolveM(ptr);
    }
    w->def = r;
    /* Keep the resolved definition in a2, separate from the t0 mode reload. */
    __asm__("" : : "r"(r) : "$8");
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
        /* Keep both reloads live through the life calculation. */
        __asm__("" : : "r"(h), "r"(e));
        initFadeParam(w->fade, 1.0f);
    }
    {
        /* Keep the six float loads in argument order after the count load. */
        register float hp2 asm("$f12") = w->hp[2];
        register float hp3 asm("$f13") = w->hp[3];
        register float hp4 asm("$f14") = w->hp[4];
        register float hp5 asm("$f15") = w->hp[5];
        register float hp6 asm("$f16") = w->hp[6];
        register float hp7 asm("$f17") = w->hp[7];

        w->blood = effect_blood_init((void *)part, *(int *)((char *)w->hp + 0x20), hp2, hp3, hp4, hp5, hp6, hp7);
    }
    /* The caller passes the character even though the callee ignores it. */
    effectClearDamageWork(th);
    init_weakpoint_effect();
    BossSprStatusBegin();
    {
        int j;
        for (j = 0; j < w->nslot; j++)
            w->slots[j] = 0;
    }
    func_0003C778(w, entry);
    bosslifebar_resethp(w->life, w->rest);
    w->f48 = 0;
    w->fEC = 0;
    return w;
}
