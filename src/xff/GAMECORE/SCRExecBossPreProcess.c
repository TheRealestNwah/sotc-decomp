typedef struct {
    long long q[30];
} BossTmpl;

typedef struct {
    char pad0[0x1C];
    float time;
    unsigned int lws;
    char pad24[0x28 - 0x24];
    unsigned long long flag;
    char pad30[0x3C - 0x30];
    float alpha;
    float timer;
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
extern unsigned char B_0018A660[];
typedef struct {
    char pad[0x180];
    float dt;
    char pad184[0x1AC - 0x184];
    int f1AC;
    char pad1B0[0x2B0 - 0x1B0];
    char objs[4];
} GcGlobal;
extern GcGlobal gcGlobalVar;

typedef struct {
    float total;
    float dmg;
} BossSlot;

typedef struct {
    char pad[0x24];
    BossSlot slot[1];
} BossSave;
extern int BossStatus_EEL;
extern float *ScrParam_bloodSDamage;
extern float *ScrParam_bloodMDamage;
extern int ScriptAnimationObjDef_BOSS_BLOOD;
extern int ScriptAnimationObjDef_BOSS_BLOOD_BOW;
extern int ScriptAnimationObjDef_BOSS_BLOOD_M;
extern int ScriptAnimationObjDef_BOSS_BLOOD_N;
extern int ScriptAnimationObjDef_BOSS_BLOOD_S;
extern int ScriptAnimationObjDef_EEL_BLOOD_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_M_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_M_OUT;
extern int ScriptAnimationObjDef_EEL_BLOOD_OUT;
extern int ScriptAnimationObjDef_EEL_BLOOD_S_IN;
extern int ScriptAnimationObjDef_EEL_BLOOD_S_OUT;
extern int ScriptAnimationObjDef_P_CRITICAL_CAM_VIB_TRIGGER;
extern int SeList_boss_blow_off;
extern void *isysGetThisSubThread(void);
extern void *SCRGetFirstObj(void *);
extern int *GetAnimationClass(void *);
extern char *GetCharacterClass(void *);
extern int *GetDamageClass(void *);
extern char *GetLayoutClass(void *);
extern void GetGeometryPointerPosition(float *, void *);
extern void GetGeometryPointerSurfaceAttribute(unsigned long long *, void *);
extern void MotSpdCtrl_SetParam(void *, int);
extern void MotSpdCtrl_Start(void *, void *);
extern void MotSpdCtrl_Update(void *, void *);
extern void SCRCharaDead(void *);
extern void SCRGetRoot(float *, void *);
extern int _SCRPlayLWSWithTargetAttackedPoint(int, void *);
extern int bossStatGetActiveBoss(void);
extern int bosslifebar_display(void);
extern void bosslifebar_sethp(float);
extern void checkDeadMotionLoadByScriptDataSystem(void *);
extern void effectSetDamageWork(float, void *);
extern void effect_blood_frame(int, int);
extern void effect_blood_set(void *, int, float);
extern void end_weakpoint_effect(void);
extern void func_0003C3B8(void *);
extern void func_0003D0D8(float *, BossWork *, float *);
extern void func_0003D650(void *, BossWork *, BossPart *, float *);
extern void func_0003F278(int, int);
extern float getTriggerPointEffectIntensity(int);
extern float getWeakPointEffectIntensity(int);
extern void seDelayPlay3DTest(int, float *, int);
extern void texScaleClutAlpha(int, float);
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

void SCRExecBossPreProcess(BossWork *w)
{
    float root[4] __attribute__((aligned(16)));
    float root2[4] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    unsigned long long attr[2];
    unsigned long long attr2[2];
    void *th;
    void *tgt;
    int i;
    int n;

    th = isysGetThisSubThread();
    tgt = SCRGetFirstObj(gcGlobalVar.objs);
    MotSpdCtrl_SetParam(B_0018A660, *GetAnimationClass(th) != 0 ? *GetAnimationClass(th) + 0xBC : 0);
    MotSpdCtrl_Update(B_0018A660, th);
    {
        int j;
        int m = w->nparts;
        for (j = 0; j < m; j++)
            ((BossSave *)w->save)->slot[j].dmg = 0.0f;
    }
    {
        char *c = GetCharacterClass(th) + 0x1C0;
        *(int *)((char *)w + 0x14) = *(int *)c;
        *(float *)((char *)w + 0x18) = *(float *)(c + 8);
        *(float *)((char *)w + 0x1C) = *(float *)(c + 0xC);
    }
    if (tgt == 0)
        return;
    SCRGetRoot(root, th);
    SCRGetRoot(root2, tgt);
    func_0003D0D8(local, w, root2);
    *(float *)((char *)w + 0x20) += gcGlobalVar.dt;
    if (gcGlobalVar.f1AC == 0)
        effect_blood_frame(w->blood, *(int *)(**(char ***)(GetLayoutClass(th) + 0x144) + 0x1C));
    if (*GetDamageClass(th) == 3) {
        GetGeometryPointerSurfaceAttribute(attr, GetDamageClass(th) + 4);
        if (attr[0] & 8) {
            int j;
            int m;
            int kind;
            unsigned long long hit;
            register float dmg asm("$f21");

            GetGeometryPointerSurfaceAttribute(attr2, GetDamageClass(th) + 4);
            m = w->nparts;
            hit = attr2[0] & 0x3F0;
            kind = GetDamageClass(th)[0x18];
            for (j = 0; j < m; j++) {
                BossSave *sv = (BossSave *)w->save;
                BossPart *pp;
                float *tp;
                pp = &w->parts[j];
                sv->slot[j].dmg = 0.0f;
                tp = &sv->slot[j].total;
                if (hit == *(int *)pp) {
                    float rest = w->rest;
                    func_0003D650(th, w, pp, tp);
                    {
                    register float now asm("$f1") = w->rest;
                    if (now < rest && kind != 1)
                        MotSpdCtrl_Start(B_0018A660, th);
                    }
                    goto found;
                }
            }
            j = -1;
        found:
            if (j >= 0) {
                dmg = ((BossSave *)w->save)->slot[j].dmg;
                if (GetDamageClass(th)[0x18] != 3) {
                    if (dmg > 0.0f) {
                        register float t asm("$f20") = w->parts[j].time;
                        effectSetDamageWork(dmg, th);
                        t = dmg / t;
                        __asm__("" : "+f"(t));
                        effect_blood_set(th, w->blood, t);
                        GetGeometryPointerPosition(pos, GetDamageClass(th) + 4);
                        if (BossStatus_EEL == bossStatGetActiveBoss()) {
                            int h;
                            if (dmg <= ScrParam_bloodSDamage[1]) {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_S_IN, th);
                                func_0003F278(h, ScriptAnimationObjDef_EEL_BLOOD_S_OUT);
                            } else if (dmg <= ScrParam_bloodMDamage[1]) {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_M_IN, th);
                                func_0003F278(h, ScriptAnimationObjDef_EEL_BLOOD_M_OUT);
                            } else {
                                h = _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_EEL_BLOOD_IN, th);
                                func_0003F278(h, ScriptAnimationObjDef_EEL_BLOOD_OUT);
                            }
                        } else if (dldResolve((unsigned int *)((char *)&w->parts[j] + 0x20)) != 0) {
                            _SCRPlayLWSWithTargetAttackedPoint((int)dldResolve((unsigned int *)((char *)&w->parts[j] + 0x20)), th);
                        } else if (GetDamageClass(th)[0x18] == 1) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_BOW, th);
                        } else if (dmg <= ScrParam_bloodSDamage[1]) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_S, th);
                        } else if (dmg <= ScrParam_bloodMDamage[1]) {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_M, th);
                        } else {
                            _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD, th);
                        }
                        seDelayPlay3DTest(SeList_boss_blow_off, pos, 0x3C);
                    } else {
                        _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_BOSS_BLOOD_N, th);
                    }
                }
                if ((GetDamageClass(th)[0x18] == 0 || GetDamageClass(th)[0x18] == 5)
                    && (w->parts[j].flag & 0xC0000000000000ULL) && dmg > 0.0f)
                    _SCRPlayLWSWithTargetAttackedPoint(ScriptAnimationObjDef_P_CRITICAL_CAM_VIB_TRIGGER, th);
            }
        }
    }
    bosslifebar_sethp(w->rest / w->life);
    n = w->nparts;
    for (i = 0; i < n; i++) {
        BossPart *p = &w->parts[i];
        unsigned long long f = p->flag;
        float *s = &((BossSave *)w->save)->slot[i].total;
        int k;
        unsigned int *tp;

        if (f & 0xC0000000000000ULL) {
            float in = getWeakPointEffectIntensity((int)(((long long)f >> 54) - 1));
            if (p->time - *s > 0.0f) {
                p->alpha = in;
            } else {
                if (p->timer < 0.0f) {
                    p->timer = 0.0f;
                    func_0003C3B8(th);
                }
                if (p->timer < 1.0f) {
                    float v;
                    float a = p->alpha + (2.0f - p->alpha) / (1.0f - p->timer) * gcGlobalVar.dt;
                    p->alpha = a;
                    if (a >= 2.0f)
                        v = 2.0f;
                    else
                        v = a;
                    p->alpha = v;
                } else if (p->timer < 2.0f) {
                    p->alpha = 2.0f;
                } else if (p->timer < 3.0f) {
                    float v;
                    float a = p->alpha + (0.0f - p->alpha) / (3.0f - p->timer) * gcGlobalVar.dt;
                    p->alpha = a;
                    if (a <= 0.0f)
                        v = 0.0f;
                    else
                        v = a;
                    p->alpha = v;
                } else {
                    p->alpha = 0.0f;
                }
                p->timer += gcGlobalVar.dt;
            }
            for (k = 0; k < 4; k++) {
                char *b = dldBase(&p->tex[k]);
                if (b != 0)
                    texScaleClutAlpha(*(int *)(b + 0xC), p->alpha);
            }
        } else {
            int kind;
            float in;
            int k2;
            if (f == 0xD80000000ULL || f == 0xE00000000ULL || f == 0xE80000000ULL || f == 0xF00000000ULL
                || f == 0xF80000000ULL) {
                kind = 0;
                switch ((long long)f) {
                case 0xD80000000ULL: kind = 0; break;
                case 0xE00000000ULL: kind = 1; break;
                case 0xE80000000ULL: kind = 2; break;
                case 0xF00000000ULL: kind = 3; break;
                case 0xF80000000ULL: kind = 4; break;
                }
                in = getTriggerPointEffectIntensity(kind);
                for (tp = p->tex, k2 = 0; k2 < 4; k2++, tp++) {
                    char *b = dldBase(tp);
                    if (b != 0)
                        texScaleClutAlpha(*(int *)(b + 0xC), in);
                }
            }
        }
    }    if (w->rest <= 0.0f || bosslifebar_display() == 0) {
        if (w->fEC == 0) {
            checkDeadMotionLoadByScriptDataSystem(th);
            w->fEC = 1;
        }
        SCRCharaDead(th);
        end_weakpoint_effect();
    }
}