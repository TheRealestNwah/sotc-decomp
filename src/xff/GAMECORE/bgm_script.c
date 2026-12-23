/* Needs -fno-strict-aliasing (config/ee_cflags.json). BGM script / ADPCM package Source group:
   the time-attack menu signal, the script BGM slot allocator func_0002E220 and its entry
   walkers, the boss, sound script and environment ticks, the slot state machine, the ADPCM
   package tables and the BGM script signal bits. */

#include "gc_global.h"
#include "object_class.h"
#include "gamecore/bgm_script.h"

static void func_000304F8(Play *id);
static void func_00030558(Play *slot);
static void func_00030578(Play *slot);

static inline int *dldBase(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline void *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

/* Same lookup as dldResolve, written as a ternary: the compiler shapes it differently. */
static inline void *dldResolveT(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t[3];
    return 0;
}

static inline int dldCountT(unsigned int *h)
{
    int *t = dldBase(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline void stopPlay(Play *p)
{
    Entry *o = p->owner;
    o->flags &= ~2;
    o->flags &= ~1;
    p->state = 5;
    p->owner->busy = 0;
}

static inline void stopPlayIfOpen(Play *p)
{
    if ((unsigned)(p->state - 5) >= 2)
        stopPlay(p);
}

static inline void finish(Play *p)
{
    int st = p->state;
    if (st != 5 && st != 6)
        stopPlay(p);
    if (p->cb != 0)
        p->cb(p);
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
        best->fade = 0.0f;
        if (st != 5 && st != 6)
            stopPlay(best);
        if (best->cb != 0)
            best->cb(best);
    }
}

static inline void *firstObj(void)
{
    if (D_0017A960 == 0) {
        D_0017A960 = 1;
        D_0017A968 = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    }
    return D_0017A968;
}

static inline void *secondObj(void)
{
    if (D_0017A964 == 0) {
        D_0017A964 = 1;
        D_0017A96C = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
    }
    return D_0017A96C;
}

#define NOW gcGlobalVar.gameTime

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

int time_attack_begin(void)
{
    return scriptIntrSignal(ScrIntrDef_TIMEATTACK_MENU_START);
}

/* BGM play-slot allocator: returns 0 while D_0017A930 is set, the entry's busy slot if it has one,
   else claims the first free slot of B_001887D0[3] (or, with none free, inlines
   bgmMinPriorityForceClose: fades out a state-6 slot or force-closes the lowest-priority one),
   standby-loads the BGM through bgmStandbyWithPri, fills the slot and refreshes the D_0017A938
   minimum priority. func_0002EBE0 only matches with it defined earlier in the same file (else
   reorg annuls the delay slot of the busy check before its call (bnel)). */
static Play *func_0002E220(Entry *e, int prio, int arg, void *ctx, BgmHook a4, void (*cb)(Play *), float vol)
{
    Play *p;
    int i;
    int *h;

    if (D_0017A930 != 0)
        return 0;
    if (e->busy != 0)
        return e->busy;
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
    p->owner = e;
    p->tmr28.clear = 0;
    p->tmr2C.clear = 0;
    p->fade = e->fade;
    p->cb = cb;
    p->state = 1;
    p->arg = arg;
    p->ctx = ctx;
    p->count = 0;
    p->mode = D_0017A940[(e->flags >> 4) & 7];
    p->vol = vol;
    e->busy = p;
    updateMax();
    return p;
}

static void func_0002E510(Entry *e, int n, int prio, Play *skip, Play **pp, void *ctx, BgmHook t2, void (*t3)(Play *))
{
    Play *cur = *pp;
    int i;
    Play *busy;

    if (cur != 0 && (cur->state == 1 || prio < cur->prio))
        return;
    for (i = 0; i < n; i++, e++) {
        if (dldBase(&e->handle) == 0)
            continue;
        if (dldBase(&e->handle) == DldSysUndefSymbol)
            continue;
        if (skip != 0 && skip == e->busy)
            continue;
        if (cur != 0 && cur->owner == e) {
            if (e->once != 0)
                break;
            if (execCondition(ctx, &e->handle) == 0) {
                {
                    GcGlobalVar *g = &gcGlobalVar;
                    cur->tmr28.t += g->gameDelta;
                }
                if (!(e->limit < cur->tmr28.t))
                    break;
                if ((unsigned int)(cur->state - 5) >= 2) {
                    stopPlay(cur);
                }
                cur = 0;
            } else {
                cur->tmr28.t = 0.0f;
                break;
            }
        }
        busy = e->busy;
        if (!((e->flags >> 1) & 1)) {
            if (busy != 0)
                continue;
            if (execCondition(ctx, &e->handle) == 0)
                continue;
        }
        if (cur != 0 && (unsigned int)(cur->state - 5) >= 2) {
            stopPlay(cur);
        }
        cur = func_0002E220(e, prio, 1, ctx, t2, t3, 100.0f);
        if (cur != 0)
            break;
        if (e->once != 0)
            e->flags |= 2;
        break;
    }
    *pp = cur;
}

/* BGM entry selector: keeps the current slot while its entry stays valid (keep flag, condition, or play time under the limit), otherwise stops it and starts the first entry whose condition holds through func_0002E220, reusing a pending slot when it matches *last. */
static void func_0002E7A8(Entry *e, int n, int prio, Play **cur, Play **last, void *ctx, BgmHook a6, void (*cb)(Play *))
{
    Play *p = *cur;
    int i;

    if (p != 0 && p->state == 1)
        return;
    i = 0;
    if (n > 0) {
        do {
            Play *b;
            if (p != 0 && p->owner == e) {
                if (e->keep != 0)
                    break;
                if (execCondition(ctx, &e->cond) == 0) {
                    { GcGlobalVar *g = &gcGlobalVar; p->tmr2C.t += g->gameDelta; }
                    if (!(e->limit2 < p->tmr2C.t))
                        break;
                    stopPlayIfOpen(p);
                    p = 0;
                } else {
                    p->tmr2C.t = 0.0f;
                    break;
                }
            }
            b = e->busy;
            if (!(e->flags & 1)) {
                if (b != 0 && b != *last)
                    goto next;
                if (execCondition(ctx, &e->cond) == 0)
                    goto next;
            }
            if (p != 0)
                stopPlayIfOpen(p);
            if (b != 0 && b == *last) {
                p = b;
                p->arg = 0;
                *last = 0;
                e->flags &= ~2;
                e->flags &= ~1;
                break;
            }
            p = func_0002E220(e, prio, 0, ctx, a6, cb, 100.0f);
            if (p == 0 && e->keep != 0)
                e->flags |= 1;
            break;
        next:
            i++;
            e++;
        } while (i < n);
    }
    *cur = p;
}

/* Boss BGM tick: for the two boss BGM entries, starts and updates their play slots
   (B_001888D0) through func_0002E510 and func_0002E7A8 at priorities 4 and 3. The table is read
   through a pointer to B_001888B0, which keeps its address live for the null test and the loop. */
static void func_0002E9F8(void *obj)
{
    int i;
    Entry *s;
    int n;
    int lvl;
    Pkg **tbl;

    tbl = B_001888B0;
    if (tbl == 0) {
        D_0017A934 = 0;
        B_001888D0[1] = 0;
        B_001888D0[0] = 0;
        return;
    }
    for (i = 0; i < 2; i++) {
        Pkg *b = *tbl;

        s = dldResolve(b->h + i);
        lvl = 4 - i;
        if (s == 0)
            continue;
        if (lvl < D_0017A938)
            continue;
        n = dldCountT(b->h + i);
        func_0002E510(s, n, lvl, B_001888D0[i], &D_0017A934, obj, bossNormalHook, func_000304F8);
        func_0002E7A8(s, n, lvl, &B_001888D0[i], &D_0017A934, obj, bossNormalHook, func_000304F8);
    }
}

/* BGM environment tick: with the mask set it finishes the current slot; with no slot it collects up to 64 matching entries from the area's packages and starts a random one; otherwise it updates the current slot's volume, pan and pitch and finishes it once the attribute or reverb mode changes and no slot is fading. */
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
            void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
            if (obj != 0)
                area = GetStageAreaNumberByPos(((ObjLayout *)GetLayoutClass(obj))->worldPos);
            else
                area = 0;
            __asm__("" : : "r"(obj));
            if (obj != 0) {
                int i;
                for (i = 0; i < 4; i++) {
                    Pkg *pk = B_001888A0[i];
                    if (pk != 0 && pk->area == area) {
                        int n = dldCount(pk->h);
                        int j;
                        Entry *e;
                        Entry *base;
                        base = dldResolve(B_001888A0[i]->h);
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
        Entry *o = D_0017A970->owner;
        float vol = ((unsigned char *)((int)((attr & (0xC000L << 45)) >> B_001887C8) + (int)o))[0x45];
        void *obj = getPlayerLastParentObj();

        if (D_0017A970->vol != vol && obj != firstObj() && obj != secondObj()) {
            D_0017A970->vol = vol;
            bgmChangeVol(D_0017A970->hnd, vol, D_0017A970->owner->vol2);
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
                GcGlobalVar *g = &gcGlobalVar;
                if (g->gameTime - D_0017A970->start > 1.0f) {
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

void soundScriptTickProc(void *obj)
{
    int i;
    Entry *s;
    int n;
    int lvl;

    for (i = 0; i < 5; i++) {
        if (B_001888B8[i] == 0)
            continue;
        s = dldResolveT(&B_001888B8[i]->h[0]);
        lvl = 8;
        if (s == 0)
            continue;
        if (lvl < D_0017A938)
            continue;
        n = dldCountT(&B_001888B8[i]->h[0]);
        func_0002E510(s, n, lvl, B_001888D8[0], &D_0017A934, obj, scriptNormalHook, func_00030578);
        func_0002E7A8(s, n, lvl, &B_001888D8[0], &D_0017A934, obj, scriptNormalHook, func_00030578);
    }
}

int bgmDemoPackagePreload(Pkg *pkg)
{
    int n = dldCountT(pkg->h);
    Entry *base = dldResolveT(pkg->h);
    int ok = 1;
    Entry *e;
    int i;

    e = base;
    for (i = 0; i < n; i++, e++) {
        if (e->busy == 0) {
            ok = 0;
            func_0002E220(e, 5, 1, 0, demoNormalHook, func_000305D8, 100.0f);
        }
    }
    if (!ok)
        return 0;
    e = base;
    for (i = 0; i < n; i++, e++) {
        if (e->busy->state != 2)
            return 0;
    }
    return 1;
}

/* BGM slot state machine: steps the 3 entries of B_001887D0 through standby (1-2), delayed start with bgmPlay/bgmChangeVol plus onPlay script and caption (3), per-tick volume control from distance and conditions with end-mode checks (4), bgmStop (5) and slot release (6). getSCRDataCtrlWork takes the first object as its argument, which puts the object in a0 and the %hi of D_0017A968 in a0 (both firstObj copies) without a pin. The caption handle address and the first object share one local, which gives that pseudo obj's $a1 preference (and the beql before the caption resolve). */
static void func_0002F770(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Play *p = &B_001887D0[i];
        if (p->state == 0)
            continue;
        switch (p->state) {
        case 1:
            if (!bgmChkStandbyComplete(p->hnd))
                break;
            if (p->arg != 0) {
                p->state = 2;
                break;
            }
            goto start;
        case 2:
            if (p->arg != 0)
                break;
        start:
            p->state = 3;
            p->start = NOW;
            break;
        case 3: {
            Entry *e = p->owner;
            int go = 1;
            if (e->delay != 0.0f && NOW - p->start < e->delay)
                go = 0;
            if (!go)
                break;
            p->start = NOW;
            bgmPlay(p->hnd, 0.0f);
            bgmChangeVol(p->hnd, p->vol, p->owner->vol2);
            p->state = 4;
            if (dldResolve(&p->owner->onPlay) != 0)
                execSCRBaseFunc(p->ctx, &p->owner->onPlay);
            {
                void *obj = &p->owner->caption;
                if (dldResolve(obj) != 0) {
                    obj = firstObj();
                    if (obj != 0 && gstatKaisouMode == 0)
                        DisplayCaptionTableChild(&p->owner->caption, obj, 1);
                }
            }
            break;
        }
        case 4: {
            Entry *e = p->owner;
            VolCtrl *v = dldResolve(&e->volCtrl);
            if (v != 0) {
                float t = 0.0f;
                float m;
                int j;
                if (v->kind == 0) {
                    void *o4 = firstObj(); if (o4 != 0) {
                        t = getSCRDataCtrlWork(o4)->playerDistXZ;
                        e = p->owner;
                    } else {
                        finish(p);
                        break;
                    }
                }
                if (dldResolve(&e->onTick) != 0)
                    execSCRBaseFunc(p->ctx, &p->owner->onTick);
                if (t < v->lo)
                    m = 1.0f;
                else if (v->hi <= t)
                    m = 0.0f;
                else
                    m = 1.0f - (t - v->lo) / (v->hi - v->lo);
                for (j = 0; j < 3; j++) {
                    Cond *c = &v->cond[j];
                    if (dldBase(&c->h) != 0 && dldBase(&c->h) != DldSysUndefSymbol && execCondition(p->ctx, c))
                        m *= c->mul;
                }
                bgmChangeVol(p->hnd, m * (float)v->vol, v->f8);
                e = p->owner;
            }
            if (e->endTime != 0.0f) {
                switch (e->endMode) {
                case 2:
                    if ((float)p->count >= e->endTime)
                        finish(p);
                    break;
                case 3:
                    if (e->endTime <= NOW - p->start)
                        finish(p);
                    break;
                case 4:
                    if (p->count > 0)
                        finish(p);
                    break;
                }
            }
            break;
        }
        case 5:
            bgmStop(p->hnd, &p->done, p->fade);
            p->state = 6;
            break;
        case 6:
            if (p->done != 0) {
                p->state = 0;
                p->owner = 0;
                p->prio = 0;
                updateMax();
            }
            break;
        }
    }
}

static inline void addPackage(Pkg **tbl, int n, Pkg *p)
{
    int i;
    for (i = 0; i < n; i++) {
        if (tbl[i] == 0) {
            tbl[i] = p;
            return;
        }
    }
    __asm__ __volatile__("break 0");
}

void initAdpcmPackage(char *a)
{
    Pkg *p = *(Pkg **)(a + 0x10);

    switch (p->type) {
    case 0:
        addPackage(B_00188890, 4, p);
        break;
    case 1:
        addPackage(B_001888B0, 1, p);
        B_001888E0 = 0;
        break;
    case 2:
        addPackage(B_001888A0, 4, p);
        break;
    case 3:
        addPackage(B_001888B8, 5, p);
        break;
    }
}

static inline void removePackage(Pkg **tbl, int n, Pkg *p)
{
    int i;
    for (i = 0; i < n; i++) {
        if (tbl[i] == p) {
            tbl[i] = 0;
            return;
        }
    }
    __asm__ __volatile__("break 0");
}

void deleteAdpcmPackage(char *a)
{
    Pkg *p = *(Pkg **)(a + 0x10);

    switch (p->type) {
    case 0:
        removePackage(B_00188890, 4, p);
        break;
    case 1:
        removePackage(B_001888B0, 1, p);
        break;
    case 2:
        removePackage(B_001888A0, 4, p);
        break;
    case 3:
        removePackage(B_001888B8, 5, p);
        break;
    }
}

void bgmScriptSetStatus(int status)
{
    int i;

    D_0017A930 = status;
    if (status == 1) {
        for (i = 0; i < 3; i++) {
            Play *slot = &B_001887D0[i];

            if (slot->state != 0)
                finish(slot);
        }
    }
}

void bgmPlayerDemoEndTypeAllClose(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Play *slot = &B_001887D0[i];
        int state = slot->state;

        if (state != 0) {
            Entry *script = slot->owner;

            if (script->endMode == 4) {
                slot->fade = script->endTime;
                finish(slot);
            }
        }
    }
}

void bgmMinPriorityForceClose(int priority)
{
    minPrioClose(priority);
}

void bgmScriptTickProc(void)
{
    D_0017A960 = D_0017A964 = 0;
    func_0002F770();
    if (D_0017A938 < 3)
        func_0002EBE0();
}

void bgmScriptBossTickProc(void *obj)
{
    func_0002E9F8(obj);
}

void bgmScriptSendSoundSignal(int arg0)
{
    B_001888E0 |= 1 << arg0;
}

int bgmScriptRecvSoundSignal(int arg0)
{
    int temp_v1;

    temp_v1 = ((int) B_001888E0 >> arg0) & 1;
    if (temp_v1 != 0) {
        B_001888E0 ^= 1 << arg0;
    }
    return temp_v1;
}

void bgmDemoPackagePlay(Pkg *package)
{
    int count = dldCountT(package->h);
    Entry *track = dldResolveT(package->h);
    if (count > 0) {
        int remaining = count;
        do {
            track->busy->arg = 0;
            track++;
        } while (--remaining != 0);
    }
}

void bgmEnvTickProckMask(int arg0)
{
    D_0017A974 = arg0;
}

void initBgmScript(void)
{
    long mask = 0x1800000000000000;

    B_001887C8 = 0;
    do {
        mask >>= 1;
        B_001887C8++;
    } while (!(mask & 1));
}

static void func_000304F8(Play *id)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (B_001888D0[i] == id) {
            B_001888D0[i] = 0;
        }
    }
    if (D_0017A934 == id) {
        D_0017A934 = 0;
    }
}

void bossNormalHook(int a, int b, int c, int d, Play *e)
{
    e->count++;
}

/* Completion callbacks for the active BGM slots. */
static void func_00030558(Play *slot)
{
    if (slot == D_0017A970) {
        D_0017A970 = 0;
    }
}

static void func_00030578(Play *slot)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (B_001888D8[i] == slot) {
            B_001888D8[i] = 0;
        }
    }
    if (D_0017A934 == slot) {
        D_0017A934 = 0;
    }
}

/* BGM hook: counts a script tick. */
void scriptNormalHook(int a, int b, int c, int d, char *e)
{
    (*(int *)(e + 0x14))++;
}

/* Empty BGM hook. */
static void func_000305D8(void)
{
}

/* BGM hook: counts a demo tick. */
void demoNormalHook(int a, int b, int c, int d, char *e)
{
    (*(int *)(e + 0x14))++;
}
