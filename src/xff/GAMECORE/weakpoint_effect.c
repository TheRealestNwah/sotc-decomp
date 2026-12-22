#include "gamecore/weakpoint_effect.h"

/* Blood, weak-point glow and boss death effects, the film burn and the end of the ending demo. */

static void func_0004E888(char *p);
static void func_0004E8B8(EffectSlot *slot);
static void func_0004E960(WeakPointEffect *w);
static void func_0004EAB0(WeakPointEffect *e);
static void func_0004EB18(int unused, int *a);

static const int RO_0017D230[] = { 32, 16, 8, 5 };

static inline unsigned int *findUnpack(unsigned int *p, int *size)
{
    unsigned int c;

    while (((*p >> 24) & 0x60) != 0x60)
        p++;
    c = *p;
    *size = ((RO_0017D230[(c >> 24) & 3] * ((int)(((c >> 24) & 0xF) >> 2) + 1)) >> 5) * (int)((c >> 16) & 0xFF);
    return p + 1;
}

/* walk()'s copy of the table above. The Original's sits behind strings this file only references, so it stays
 * in the Original's .rodata. */
extern const int RO_0017D2E0[];

static inline unsigned int *findUnpackDeath(unsigned int *p, int *size)
{
    unsigned int c;

    while (((*p >> 24) & 0x60) != 0x60)
        p++;
    c = *p;
    *size = ((RO_0017D2E0[(c >> 24) & 3] * ((int)(((c >> 24) & 0xF) >> 2) + 1)) >> 5) * (int)((c >> 16) & 0xFF);
    return p + 1;
}

static inline void splitWeights(void *bone, void *frac, void *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x0(%2)\n"
                         "vftoi0.xyzw vf25, vf24\n"
                         "vitof0.xyzw vf26, vf25\n"
                         "vsub.xyzw vf24, vf24, vf26\n"
                         "sqc2 vf25, 0x0(%0)\n"
                         "sqc2 vf24, 0x0(%1)\n"
                         : : "r"(bone), "r"(frac), "r"(src) : "memory");
}

static inline void unitVec(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void clearSum(void)
{
    __asm__ __volatile__("vsub.xyzw vf24, vf0, vf0\n"
                         "vsub.xyzw vf25, vf0, vf0\n");
}

static inline float sumDist(void *pos)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vsub.xyzw vf6, vf24, vf5\n"
                         "vmul.xyz vf5, vf6, vf6\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         ".word 0x4A2503BD\n"
                         "vwaitq\n"
                         "vaddq.x vf5, vf0, Q\n"
                         "qmfc2.ni $2, vf5\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(pos) : "$2");
    return r;
}

static inline void addWeighted(void *sum, void *v, void *m, float w)
{
    __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                         "lqc2 vf1, 0x0(%2)\n"
                         "lqc2 vf2, 0x10(%2)\n"
                         "lqc2 vf3, 0x20(%2)\n"
                         "lqc2 vf4, 0x30(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf26\n"
                         "vmulax.xyzw ACC, vf1, vf27x\n"
                         "vmadday.xyzw ACC, vf2, vf27y\n"
                         "vmaddaz.xyzw ACC, vf3, vf27z\n"
                         "vmaddw.xyzw vf27, vf4, vf27w\n"
                         "vmulx.xyzw vf27, vf27, vf26x\n"
                         "vadd.xyzw vf24, vf24, vf27\n"
                         : : "r"(sum), "r"(v), "r"(m), "f"(w) : "$8");
}

/* addWeighted() that also reloads and stores the running sum. */
static inline void addWeightedStored(void *sum, void *v, void *m, float w)
{
    __asm__ __volatile__("lqc2 vf24, 0x0(%0)\n"
                         "lqc2 vf27, 0x0(%1)\n"
                         "lqc2 vf1, 0x0(%2)\n"
                         "lqc2 vf2, 0x10(%2)\n"
                         "lqc2 vf3, 0x20(%2)\n"
                         "lqc2 vf4, 0x30(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf26\n"
                         "vmulax.xyzw ACC, vf1, vf27x\n"
                         "vmadday.xyzw ACC, vf2, vf27y\n"
                         "vmaddaz.xyzw ACC, vf3, vf27z\n"
                         "vmaddw.xyzw vf27, vf4, vf27w\n"
                         "vmulx.xyzw vf27, vf27, vf26x\n"
                         "vadd.xyzw vf24, vf24, vf27\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         : : "r"(sum), "r"(v), "r"(m), "f"(w) : "$8");
}

static inline void colorToVec(void *out, unsigned int c)
{
    __asm__ __volatile__("pextlb $8, $0, %1\n"
                         "pextlh $9, $0, $8\n"
                         "qmtc2.ni $9, vf5\n"
                         "vitof0.xyzw vf4, vf5\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(c) : "$8", "$9");
}

static inline void scaledDiff(void *out, void *a, float s, void *b, float t)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf4, vf4, vf6x\n"
                         "mfc1 $9, %4\n"
                         "qmtc2.ni $9, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vsub.xyz vf6, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s), "r"(b), "f"(t) : "$8", "$9");
}

static inline void addBlood(BloodWork *work, unsigned int *q, int base, float spd)
{
    colorToVec(&work[D_0017A9F0].col, *q);
    scaledDiff(&work[D_0017A9F0].vel, &D_0017A9E0, spd * (1.0f / D_0017A9D4), &work[D_0017A9F0].col, spd * (1.0f /
        D_0017A9D4));
    work[D_0017A9F0].offset = (int)q - base;
    work[D_0017A9F0].life = (int)D_0017A9D4;
    if (++D_0017A9F0 >= D_0017A9DC)
        D_0017A9F0 = 0;
}

static inline void resetIdle(WeakPointEffect *w, int i)
{
    int k;

    w->lws = 0;
    for (k = 0; k < 4; k++) {
        if (w->slot[k].id != 0)
            return;
    }
    w->state = 0;
    w->index = i;
    w->active = 0;
    w->target = 0.0f;
    w->level = 0.0f;
    w->time = gcGlobalVar.time;
}

static inline void stopEffect(WeakPointEffect *e)
{
    int sheets[2] = { SParticleSheetData_S_WEAKNESS_CONTACT, SParticleSheetData_S_TRIGGER_CONTACT };

    if (e->contact.id != 0) {
        SetGeometryPointerGlobalState(e->contact.emitter + 0xD0, ZeroPoint, IdentityQuaternion);
        stop_particle_emitter_geometry_pointer_reference(get_particle_effect_id_from_sheet(sheets[e->kind]),
            e->contact.id);
        end_particle_emitter(get_particle_effect_id_from_sheet(sheets[e->kind]), e->contact.id, 0);
        e->contact.state = 3;
        e->contact.self = e;
    }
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
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

#define STOP(o, f) \
    SetCharacterObjDemoMotionMode((o)[2], 0, 0, f); \
    *(int *)(GetScriptCharacterClass((o)[2]) + 0x1204) = 0

#define SETUP(o, d)                                                                        \
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;                                                 \
    SetCharacterObjDemoMotionMode(o, (int)((d) + 4), *(int *)(GetLayoutClass((void *)th) + 0x134), 0.0f); \
    isysAddGroupWithLinkParam(o, m[0], 0, 0)

#define SETUPG(g, d)            \
    {                           \
        int *gg = (g);         \
        int o;                  \
        __asm__("" : "+r"(gg)); \
        o = gg[2];            \
        SETUP(o, d);            \
    }

#define SG(n, d) { int o = GameObject_##n[2]; SETUP(o, SDemoStationedMotOriData_ENDDEMO_##d); }
#define SGG(n, d) SETUPG(GameObject_##n, SDemoStationedMotOriData_ENDDEMO_##d)

void dynamicstest(void)
{
}

/* Skins every vertex of the hit character's model and spawns a blood drop at each one within range of the hit. The
 * mesh data is walked straight from its VIF packets by walk() (func_0004C4D8), a GCC nested function: the Original
 * reaches the parent's locals through the static chain in $v0. */
static int func_0004C940(BloodWork *work, Layout *layout, Model *m, void *pos, int a4, int a5, float range, float speed)
{
    unsigned int *col;
    Weight *wgt;
    Vec3 *vtx;
    Model *model = m;
    /* Skips to each UNPACK command and over its payload; returns the word past the last one. */
    auto unsigned int *walk(int *out, unsigned int *p, Mat *h) __asm__("func_0004C4D8");
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        col = 0;
        wgt = 0;
        p = findUnpack(p, sz);
        *out = *p & 0x7FFF;
        p += size;
        p = findUnpack(p, sz);
        vtx = (void *)p;
        p += size;
        if (h->u.flags & 0x30) {
            p = findUnpack(p, sz);
            p += size;
        }
        if (h->u.w.n) {
            p = findUnpack(p, sz);
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpack(p, sz);
            col = (void *)p;
            p += size;
        }
        if (model->flags & 1) {
            p = findUnpack(p, sz);
            wgt = (void *)p;
            p += size;
        }
        if (h->u.w.n >= 2 || ((int)(h->u.flags >> 5) & 1)) {
            p = findUnpack(p, sz);
            p += size;
        }
        return p;
    }
    int bone[4] __attribute__((aligned(16)));
    float frac[4] __attribute__((aligned(16)));
    int cnt;
    Mesh *mesh;
    Mat *mats;
    int base;

    base = *(int *)(*layout->res + 0x1C);
    mesh = m->mesh;
    mats = m->mat;
    for (; mesh->size != 0; mesh++) {
        Mat *mat = &mats[mesh->mat];
        unsigned int *p;
        unsigned int *end;
        float spd;

        if ((int)(mat->u.flags >> 18) & 1)
            continue;
        spd = ((int)(mat->u.flags >> 19) & 1 ? D_0017A9D8 * 0.5f : D_0017A9D8) * speed;
        p = mesh->data;
        end = (unsigned int *)((char *)p + mesh->size);
        for (;;) {
            unsigned int i;

            p = walk(&cnt, p, mat);
            for (i = 0; i < (unsigned int)cnt; i++) {
                float dist;
                int n = wgt[i].n;
                Vec4 t = { wgt[i].x, wgt[i].y, wgt[i].z, 0.0f };
                Vec4 sum;
                Vec4 v = { vtx[i].x, vtx[i].y, vtx[i].z, 1.0f };
                int j;

                unitVec(&sum);
                splitWeights(bone, frac, &t);
                clearSum();
                for (j = 0; j < n; j++)
                    addWeighted(&sum, &v, layout->mtx[bone[j]], frac[j]);
                dist = sumDist(pos);
                if (dist < range) {
                    addBlood(work, &col[i], base, spd);
                }
            }
            while ((((unsigned char *)p)[3] & 0x60) != 0x60) {
                p++;
                if (!(p < end))
                    goto next;
            }
        }
    next:;
    }
    return 0;
}

/* Clears every emitter slot and resets the effects that end up with none. */
static void func_0004CD68(void)
{
    int i, j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            EffectSlot *s = &B_0018A9B0[i].slot[j];

            if (s->id != 0) {
                s->id = 0;
                s->emitter = 0;
                s->state = 0;
            }
            resetIdle(&B_0018A9B0[i], i);
        }
    }
}

/* Sets up the weak-point light animation and boots the emitters that are not running yet. */
static void func_0004CE30(WeakPointEffect *e, void *param)
{
    int sheets[2][4] = {
        { SParticleSheetData_S_WEAKNESS_BASE, SParticleSheetData_S_WEAKNESS_PARTICLE,
          SParticleSheetData_S_WEAKNESS_FLARE, SParticleSheetData_S_WEAKNESS },
        { SParticleSheetData_S_TRIGGER_BASE, SParticleSheetData_S_TRIGGER_PARTICLE,
          SParticleSheetData_S_TRIGGER_FLARE, SParticleSheetData_S_TRIGGER },
    };
    int i;
    EffectSlot *em;

    if (e->lws == 0) {
        AnimCls *cls;
        LightHdr *hdr;
        int j;
        e->lws = _SCRSetupLWS(ScriptAnimationObjDef_BOSS_WEAKNESS_LIGHT, param, ZeroPoint, IdentityQuaternion, 0);
        cls = GetScriptAnimationClass(e->lws);
        hdr = cls->hdr;
        for (j = 0; j < (cls->hdr)->n; j++) {
            if (cls->ents[j].id == 0) {
                { int off = j * 12; switch (*(int *)(hdr->types + off)) {
                case 0x1B:
                case 0x1C:
                case 0x21:
                case 0x22:
                case 0x23: {
                    int *l = cls->ents[j].ptr;
                    if (l != 0) {
                        SetGameLightUserParam(l, e);
                        SetGameLightUserFunc(l, func_0004E888);
                    }
                    break;
                }
                }}
            }
        }
        _SCRStartLWS(e->lws, -1, 5, 0);
    }
    for (i = 0; i < 4; i++) {
        int miss;
        em = &e->slot[i];
        if (em->id != 0)
            continue;
        if (e->kind == 0)
            miss = !chkBossWeakTexExist(e->index);
        else
            miss = !chkBossTrigTexExist(e->index);
        if (i == 0 && miss == 0)
            continue;
        em->id = boot_particle_emitter(get_particle_effect_id_from_sheet(sheets[e->kind][i]), param, func_0004E8B8, em);
        em->emitter = get_particle_emitter_from_emitter_id(em->id);
        em->state = 1;
    }
}

/* Ends the four emitters; flag detaches them from their geometry pointers first. */
static void func_0004D0C8(WeakPointEffect *e, int flag)
{
    int sheets[2][4] = {
        { SParticleSheetData_S_WEAKNESS_BASE, SParticleSheetData_S_WEAKNESS_PARTICLE,
            SParticleSheetData_S_WEAKNESS_FLARE,
          SParticleSheetData_S_WEAKNESS },
        { SParticleSheetData_S_TRIGGER_BASE, SParticleSheetData_S_TRIGGER_PARTICLE, SParticleSheetData_S_TRIGGER_FLARE,
          SParticleSheetData_S_TRIGGER },
    };
    EffectSlot *s = e->slot;
    int i;

    for (i = 0; i < 4; i++, s++) {
        if (s->id != 0) {
            if (flag) {
                SetGeometryPointerGlobalState(s->emitter + 0xD0, ZeroPoint, IdentityQuaternion);
                stop_particle_emitter_geometry_pointer_reference(
                    get_particle_effect_id_from_sheet(sheets[e->kind][i]), s->id);
            }
            end_particle_emitter(get_particle_effect_id_from_sheet(sheets[e->kind][i]), s->id, 0);
            s->state = 3;
            s->self = e;
        }
    }
}

/* Eases level toward target, feeds 1 - level to the live emitters and returns 1 once there. The level store goes
 * through a union so it may alias the slot loads that follow. */
static int func_0004D260(WeakPointEffect *e)
{
    int sheets[2][4] = {
        { SParticleSheetData_S_WEAKNESS_BASE, SParticleSheetData_S_WEAKNESS_PARTICLE,
            SParticleSheetData_S_WEAKNESS_FLARE,
          SParticleSheetData_S_WEAKNESS },
        { SParticleSheetData_S_TRIGGER_BASE, SParticleSheetData_S_TRIGGER_PARTICLE, SParticleSheetData_S_TRIGGER_FLARE,
          SParticleSheetData_S_TRIGGER },
    };
    EffectSlot *s = e->slot;
    int i;
    register int done asm("$20") = 0;
    float d;
    float dt;

    dt = gcGlobalVar.frame * 30.0f;

    ((FloatOrInt *)&e->level)->f = e->level + (e->target - e->level) * D_0017ABA4 * dt;
    for (i = 0; i < 4; i++, s++) {
        if (s->id != 0) {
            set_npe_blend_ratio_particle_emitter(sheets[e->kind][i], s->id, 1.0f - e->level);
            s->state = 2;
        }
    }
    d = e->level - e->target;
    if (d < 0.0f ? -0.01f < d : d < 0.01f) {
        e->level = e->target;
        done = 1;
    }
    return done;
}

/* Finds the vertex of the skinned model nearest to pos, within 50 units, and starts the boss death effect on it with
 * the two numbers packed in its group data. Returns whether there was one. walk() (func_0004D440) is a nested
 * function handing its results over in these locals. The empty asm delays the loads through m, so hit is cleared
 * first. */
static int func_0004D8B0(Layout *layout, Model *m, void *pos, int a3, int a4)
{
    Weight *wgt;
    void *b;
    char *grp;
    Vec3 *vtx;
    Model *model;
    auto unsigned int *walk(int *out, unsigned int *p, Mat *h) __asm__("func_0004D440");
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        wgt = 0;
        b = grp = 0;
        p = findUnpackDeath(p, sz);
        *out = *p & 0x7FFF;
        p += size;
        p = findUnpackDeath(p, sz);
        vtx = (void *)p;
        p += size;
        if (h->u.flags & 0x30) {
            p = findUnpackDeath(p, sz);
            p += size;
        }
        if (h->u.w.n) {
            p = findUnpackDeath(p, sz);
            grp = (void *)p;
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpackDeath(p, sz);
            b = (void *)p;
            p += size;
        }
        if (model->flags & 1) {
            p = findUnpackDeath(p, sz);
            wgt = (void *)p;
            p += size;
        }
        if (h->u.w.n >= 2 || ((int)(h->u.flags >> 5) & 1)) {
            p = findUnpackDeath(p, sz);
            p += size;
        }
        return p;
    }
    int bone[4] __attribute__((aligned(16)));
    float frac[4] __attribute__((aligned(16)));
    int cnt;
    Mat *mats;
    unsigned int *hit;
    float best;
    Mesh *mesh;

    __asm__("" : "+r"(m));
    model = m;
    hit = 0;
    best = 50.0f;
    mesh = m->mesh;
    mats = m->mat;

    for (; mesh->size != 0; mesh++) {
        Mat *mat = &mats[mesh->mat];
        unsigned int *p = mesh->data;
        unsigned int *end = (unsigned int *)((char *)p + mesh->size);

        if ((int)(mat->u.flags >> 17) & 1) {
            for (;;) {
                unsigned int i;

                p = walk(&cnt, p, mat);
                for (i = 0; i < (unsigned int)cnt; i++) {
                    float dist;
                    int j;
                    int n = wgt[i].n;
                    Vec4 t = { wgt[i].x, wgt[i].y, wgt[i].z, 0.0f };
                    Vec4 sum;
                    Vec4 v = { vtx[i].x, vtx[i].y, vtx[i].z, 1.0f };

                    unitVec(&sum);
                    splitWeights(bone, frac, &t);
                    clearSum();
                    for (j = 0; j < n; j++)
                        addWeightedStored(&sum, &v, layout->mtx[bone[j]], frac[j]);
                    dist = sumDist(pos);
                    if (dist < best) {
                        best = dist;
                        hit = (unsigned int *)(grp + i * mat->u.w.n * 4);
                    }
                }
                while ((((unsigned char *)p)[3] & 0x60) != 0x60) {
                    p++;
                    if (!(p < end))
                        goto next;
                }
            }
        }
    next:;
    }
    if (hit != 0) {
        setBossDeathEffect(*hit & 0xFFFF, *hit >> 16, 0.05f);
        return 1;
    }
    return 0;
}

/* Records a hit position with its strength, keeping at most ten, sorted by strength. */
void effectSetDamageWork(void *obj, float v)
{
    char *p = GetDamageClass(obj) + 0x10;
    int i, j;
    float tmp[16];

    CopyGeometryPointer(B_0018A970, p);
    if (B_0018A6C0.count < 10) {
        ((DamageWorkAlias *)&B_0018A6C0)->s.val[B_0018A6C0.count] = v;
        CopyGeometryPointer(B_0018A6C0.pos[B_0018A6C0.count], p);
        B_0018A6C0.count++;
    } else if (B_0018A6C0.val[0] <= v) {
        B_0018A6C0.val[0] = v;
        CopyGeometryPointer(B_0018A6C0.pos[0], p);
    }
    for (i = 0; i < B_0018A6C0.count; i++) {
        for (j = i; j < B_0018A6C0.count; j++) {
            if (B_0018A6C0.val[j] < B_0018A6C0.val[i]) {
                int t = B_0018A6C0.val[i];
                B_0018A6C0.val[i] = B_0018A6C0.val[j];
                B_0018A6C0.val[j] = t;
                CopyGeometryPointer(tmp, B_0018A6C0.pos[i]);
                CopyGeometryPointer(B_0018A6C0.pos[i], B_0018A6C0.pos[j]);
                CopyGeometryPointer(B_0018A6C0.pos[j], tmp);
            }
        }
    }
}

/* Script thread: scrolls the film burn palette over a paused game, then fades back in. speed is read into a
 * local so it loads before the store to p. The fadeIn cast keeps the Original's argument setup order. */
static void func_0004DD98(void *arg)
{
    void *obj = _SCRSetupLWSIgnorePause(ScriptAnimationObjDef_FILM_BURN_TEST, 0, ZeroPoint, IdentityQuaternion, arg);
    float t = 0.0f;
    char *mop = texSearchMopByName(RO_0017D2F0);
    char *tex = *(char **)(mop + 0x20);
    char *clut = *(char **)(tex + 0xC);
    char *p = tex + 0x20;

    *(int *)(p + 0x44) = 0xFF;
    *(int *)(p + 0x48) = 1;
    *(int *)(p + 0x50) = 1;
    *(int *)(p + 0x40) = 0;
    *(short *)(clut + 8) = 0;
    *(short *)(clut + 0xA) = 0;
    texClutReset(mop);
    PauseGame(1);
    sePlaySystemSound(SeList_film_burn);
    _SCRStartLWSIgnorePause(obj, -1, 3, 0);
    while (1) {
        float a, b, speed;
        fsEffectSetParam(FsEffect_FILM_BURN);
        a = (int)(t * 30.0f);
        speed = gcGlobalVar.speed;
        *(int *)(p + 0x4C) = 0x10;
        t += speed;
        b = (int)(t * 30.0f);
        if (texClutScrollOne(mop, tex, p, clut, (int)(b - a), 1)) {
            *(int *)(p + 0x4C) = 0;
            fadeOut(0, 0, 1.0f);
            break;
        }
        *(int *)(p + 0x4C) = 0;
        scrRun();
    }
    while (fadeCheck()) {
        fsEffectSetParam(FsEffect_FILM_BURN);
        scrRun();
    }
    scrRunM(0x5A);
    ((void (*)(float, int, int))fadeIn)(0.39999998f, 1, 0);
    ReleaseGame(1);
}

/* Allocates n blood drops and records the effect's parameters. */
BloodWork *effect_blood_init(void *heap, int n, float x, float y, float z, float a, float b, float c)
{
    BloodWork *buf = iosMallocAlign(heap, n * sizeof(BloodWork), 0x10);
    int i;

    D_0017A9DC = n;
    D_0017A9E0.x = x;
    D_0017A9E0.y = y;
    D_0017A9E0.z = z;
    D_0017A9D8 = c;
    D_0017A9D0 = a;
    D_0017A9D4 = b;
    for (i = 0; i < n; i++)
        buf[i].offset = 0;
    CopyGeometryPointer(B_0018A970, InitialGeometryPointer);
    return buf;
}

/* Frees the drops. */
void effect_blood_free(void *allocation)
{
    iosFree(allocation);
}

/* Fades each live drop's colour and writes it into the vertex colour. */
void effect_blood_frame(BloodWork *w, int base)
{
    int i;

    for (i = 0; i < D_0017A9DC; i++) {
        BloodWork *p = &w[i];
        char *o = (char *)p->offset;
        if (o != 0) {
            int c;
            __asm__ __volatile__("lqc2 $vf24, 0x0(%1)\n"
                                 "lqc2 $vf25, 0x0(%2)\n"
                                 "vadd.xyz $vf24, $vf24, $vf25\n"
                                 "vmax.xyz $vf24, $vf24, $vf0\n"
                                 "pceqw $8, $0, $0\n"
                                 "psrlw $9, $8, 24\n"
                                 "qmtc2.ni $9, $vf23\n"
                                 "vitof0.xyz $vf23, $vf23\n"
                                 "vmini.xyz $vf24, $vf24, $vf23\n"
                                 "sqc2 $vf24, 0x0(%1)\n"
                                 "vftoi0.xyzw $vf26, $vf24\n"
                                 "qmfc2.ni $8, $vf26\n"
                                 "ppach $10, $0, $8\n"
                                 "ppacb %0, $0, $10\n"
                                 : "=r"(c) : "r"(&p->col), "r"(&p->vel) : "$8", "$9", "$10", "memory");
            *(int *)(o + base) = c;
            if (--p->life <= 0)
                p->offset = 0;
        }
    }
}

/* Spawns blood on the hit character if the hit was of the bleeding kind. */
void effect_blood_set(void *obj, void *target, float scale)
{
    char *c = GetCharacterClass(obj);
    float pos[4] __attribute__((aligned(16)));

    if (*(int *)GetDamageClass(obj) == 3) {
        int **m;

        GetGeometryPointerPosition(pos, B_0018A970);
        m = *(int ***)(c + 0x144);
        func_0004C940(target, (Layout *)c, (Model *)*(int *)((char *)m[0] + 0x20), pos, *(int *)((char *)m[3] + 0x104),
                   *(short *)(c + 0x1B4), D_0017A9D0, scale);
    }
}

/* Creates the blood parameter menu once. */
void createBossBloodParamMenu(void)
{
    if (D_0017AB70[12] == 0)
        createParamMenu(D_0017AB70, 0);
}

/* Size of the work for n drops. */
int getEffectBloodWorkSize(int n)
{
    return (n * 0x30) + 0x33;
}

/* ee-as mis-encodes the lui of the next indexed lwc1 (#5935) unless the text is realigned here. */
__asm__(".align 3");

/* Glow level of weak point i. */
float getWeakPointEffectIntensity(int i)
{
    return B_0018A9C4[i].v;
}

/* Glow level of trigger point index (the effects after the three weak points). */
float getTriggerPointEffectIntensity(int index)
{
    index += 3;
    return B_0018A9C4[index].v;
}

/* Starts or retargets the glow on a weak or trigger point. */
void boot_weakpoint_effect(WeakHit *hit, float a, float b, float c)
{
    WeakPointEffect *e = &B_0018A9B0[hit->slot];

    if (D_0017ABB0 == 0)
        return;
    if (e->active == 0) {
        if (a == 0.0f)
            return;
        e->kind = hit->kind;
        e->active = 1;
        e->index = hit->slot;
        func_0004CE30(e, hit->param);
        gcCreateScriptObj(func_0004E960, e, rootPtn, 0x1000, 0, 8, RO_0017D2C8);
        e->time = gcGlobalVar.time;
        e->target = a;
        e->b = b;
        e->c = c;
    } else {
        e->target = a;
        e->time = gcGlobalVar.time;
    }
}

/* Boots the contact emitter of a weak or trigger point. */
void boot_weakpoint_hit_effect(WeakHit *hit)
{
    SheetList sheets;
    SheetList init;
    void *param = hit->param;
    WeakPointEffect *e;
    EffectSlot *em;
    int kind;

    if (D_0017ABB0 == 0)
        return;
    kind = hit->kind;
    e = &B_0018A9B0[hit->slot];
    e->kind = kind;
    init.values[0] = SParticleSheetData_S_WEAKNESS_CONTACT;
    init.values[1] = SParticleSheetData_S_TRIGGER_CONTACT;
    em = &e->contact;
    sheets = init;
    if (em->id == 0) {
        em->id = boot_particle_emitter(get_particle_effect_id_from_sheet(sheets.values[kind]), param,
                                       func_0004EAB0, e);
        em->emitter = get_particle_emitter_from_emitter_id(em->id);
        em->state = 1;
    }
}

/* Ends every weak-point effect and enables the system. */
void init_weakpoint_effect(void)
{
    WeakPointEffect *e = B_0018A9B0;
    int i;

    for (i = 7; i >= 0; i--, e++) {
        func_0004D0C8(e, 1);
        stopEffect(e);
    }
    func_0004CD68();
    D_0017ABB0 = 1;
}

/* Sends every effect to level 0 and state 2. */
void fadeout_weakpoint_effect(void)
{
    WeakPointEffect *p;
    int i;
    if (D_0017ABB0 == 0) return;
    p = B_0018A9B0;
    for (i = 0; i < 8; i++, p++) {
        p->target = 0.0f;
        p->state = 2;
    }
}

/* Puts fading or ended effects back in state 0. */
void cancel_fadeout_weakpoint_effect(void)
{
    int i;
    char *p;
    if (D_0017ABB0 == 0) return;
    p = (char *)B_0018A9B0;
    for (i = 7; i >= 0; i--) {
        if ((unsigned)(*(int *)(p + 4) - 2) < 2) *(int *)(p + 4) = 0;
        p += 0x78;
    }
}

/* Ends every effect and disables the system. */
void end_weakpoint_effect(void)
{
    WeakPointEffect *e;
    int i;

    if (D_0017ABB0 != 0) {
        for (i = 0; i < 8; i++) {
            e = &B_0018A9B0[i];
            func_0004D0C8(e, 1);
            stopEffect(e);
        }
        D_0017ABB0 = 0;
    }
}

/* Starts the boss death effect at the recorded hit. */
void effect_death(void *o)
{
    Vec4 pos;
    char *m;
    char *l = GetLayoutClass(o);
    GetGeometryPointerPosition(&pos, B_0018A970);
    m = *(char **)(l + 0x144);
    if (func_0004D8B0((Layout *)l, (Model *)*(int *)(*(char **)m + 0x20), &pos, *(int *)(*(char **)(m + 0xC) +
        0x104), *(short *)(l + 0x1B4))) {
        fsEffectCreateSetScriptSheetSeg(rootPtn, o, bossStatGetActiveBoss() + 0x40);
        o = 0;
    }
}

/* Forgets the recorded hits. */
void effectClearDamageWork(void)
{
    B_0018A968 = 0;
}

/* Returns the recorded hits and their number. */
int effectGetDamageWork(void **out)
{
    *out = &B_0018A6C0;
    return *(int *)((char *)&B_0018A6C0 + 0x2A8);
}

/* Addresses of the blood and glow parameters. */
void *getBloodEffectEnableFlag(void)
{
    return D_0017A9F4;
}

static char *func_0004E7F8(void)
{
    return (char *)&D_0017A9E0;
}

static char *func_0004E808(void)
{
    return D_0017A9E4;
}

static char *func_0004E818(void)
{
    return D_0017A9E8;
}

static char *func_0004E828(void)
{
    return (char *)&D_0017A9D0;
}

static char *func_0004E838(void)
{
    return (char *)&D_0017A9D4;
}

static char *func_0004E848(void)
{
    return (char *)&D_0017A9D8;
}

void *getWeakGlowSpeed(void)
{
    return &D_0017ABA4;
}

void *getWeakGlowTime(void)
{
    return &D_0017ABA8;
}

void *getTrigGlowTime(void)
{
    return &D_0017ABAC;
}

/* Game light callback: scales the light by the effect's level. */
static void func_0004E888(char *p)
{
    char *q = *(char **)(p + 0x50);
    *(float *)(p + 0x28) *= *(float *)(q + 0x70);
    *(float *)(p + 0x24) *= *(float *)(q + 0x74) * *(float *)(q + 0x14);
}

/* Emitter end callback: frees the slot and, once all four are free, the light and the effect. */
static void func_0004E8B8(EffectSlot *slot)
{
    WeakPointEffect *w = (WeakPointEffect *)slot->self;
    int keep;
    int i;

    if (slot->id != 0) {
        slot->id = 0;
        slot->emitter = 0;
        slot->state = 0;
    }
    keep = w->index;
    if (w->lws != 0) {
        isysRequestDeleteObj(w->lws);
        w->lws = 0;
    }
    for (i = 0; i < 4; i++) {
        if (w->slot[i].id != 0)
            return;
    }
    w->index = keep;
    w->state = 0;
    w->active = 0;
    w->target = 0.0f;
    w->level = 0.0f;
    w->time = ((FloatOrInt *)&gcGlobalVar.time)->f;
}

/* Script thread of one glow: fade in, hold for the kind's glow time, fade out. The do/while(0) holds the setup
 * in order. */
static void func_0004E960(WeakPointEffect *w)
{
    float limit;

    do {
        if (w->kind == 0)
            limit = D_0017ABA8;
        else
            limit = D_0017ABAC;
        w->state = 0;
    } while (0);
    w->time = gcGlobalVar.time;
    while (w->active) {
        switch (w->state) {
        case 0:
            if (func_0004D260(w)) {
                w->time = gcGlobalVar.time;
                w->state = 1;
            }
            break;
        case 1:
            func_0004D260(w);
            if (limit < gcGlobalVar.time - w->time) {
                w->target = 0.0f;
                w->state = 2;
            }
            break;
        case 2:
            if (func_0004D260(w)) {
                func_0004D0C8(w, 0);
                w->state = 3;
            }
            break;
        }
        scrRun();
    }
}

/* Contact emitter end callback: frees the slot. */
static void func_0004EAB0(WeakPointEffect *e)
{
    EffectSlot *s = &e->contact;

    if (s->id) {
        s->id = 0;
        s->emitter = 0;
        s->state = 0;
    }
}

/* Starts the film burn thread. */
void *StartFilmBurn(void)
{
    return gcCreateScriptObj(func_0004DD98, 0, rootPtn, 0x2000, 0, 8, RO_0017D300);
}

/* Delete callback of demo_end: fades out, releases the demo's characters and ends the ending demo. */
static void func_0004EB18(int unused, int *a)
{
    endingflowEndAdpcmSeq(a[3]);
    PauseGame(1);
    ((void (*)(float, int, int))fadeOut)(0.4f, 1, 0);
    setNowLoadingMessageDisplayFlag(1);
    ReleaseGame(1);
    STOP(GameObject_GIRL_END, 0);
    STOP(GameObject_DORMIN_MORPH, 0);
    STOP(GameObject_SMOKE_MAN, 0);
    STOP(GameObject_SMOKE_MAN_B, 0);
    STOP(GameObject_SMOKE_MAN_C, 0);
    STOP(GameObject_SMOKE_MAN_D, 0);
    STOP(GameObject_SMOKE_MAN_E, 0);
    STOP(GameObject_SHARMAN, 0);
    STOP(GameObject_GUARD_A, 0);
    STOP(GameObject_GUARD_B, 0);
    STOP(GameObject_GUARD_C, 0);
    STOP(GameObject_GUARD_D, 0);
    STOP(GameObject_GUARD_E, 0);
    STOP(GameObject_HORSE_B, 0);
    STOP(GameObject_HORSE_C, 0);
    STOP(GameObject_HORSE_D, 0);
    STOP(GameObject_HORSE_E, 0);
    STOP(GameObject_HORSE_F, 0);
    STOP(GameObject_HORSE_G, 0);
    STOP(GameObject_PLAYER_A_DEMO, 10.0f);
    STOP(GameObject_PLAYER_A_DEMO_BLACK, 10.0f);
    isysRequestDeleteObj((void *)a[1]);
    FinishDemoCameraOrient(a[0]);
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    demoManEnd(GameObject_DEMO_END_STARTER[2]);
    endingflowDemoEnd();
}

/* Script thread of the ending demo: plays the demo camera and motions, handling skip and the music sequence. */
void demo_end(void)
{
    SeqEnt seq[4] = { { 0, 12, AdpcmSeq_DEMO_ED1_C0 }, { 12, 0x2C, AdpcmSeq_DEMO_ED1_C12 },
                      { 0x2C, 99999, AdpcmSeq_DEMO_ED2_C17 }, { 0, 0x3E7, 0 } };
    int starter = GameObject_DEMO_END_STARTER[2];
    int th = isysGetThisSubThread();
    void *part = iosCreatePartition(rootPtn, 0x43);
    char *lc;
    int *m;
    int cam;
    char *lay;
    float f;
    int o;

    *(void **)(GetScriptLayoutClass(th) + 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    lc = GetScriptLayoutClass(th);
    m = _SCRMallocAlign(part, 0x10, 0x10);
    *(int **)(lc + 0x2D8) = m;
    m[3] = 0;
    endingflowStartAdpcmSeq(seq);
    demoManBootRequest(starter);
    while (demoManBootChk(starter) != 1)
        scrRun();
    {
        register char *g __asm__("$2") = (char *)&gcGlobalVar;
        __asm__("" : "+r"(g));
        if (*(int *)(g + 0x1AC)) {
            char *h;
            __asm__("" : "=r"(h) : "0"(g));
            do
                scrRun();
            while (*(int *)(h + 0x1AC));
        }
    }
    cam = get_main_cameraman_camera_obj();
    lay = GetLayoutClass((void *)th);
    if (*(unsigned int **)(GetScriptLayoutClass(GameObject_DEMO_END_STARTER[2]) + 0x2DC) != 0)
        f = *(float *)(resourceData(*(unsigned int **)(GetScriptLayoutClass(GameObject_DEMO_END_STARTER[2]) + 0x2DC))
            + 0x10);
    else
        f = 1.0f;
    m[0] = PlayDemoCameraOrient(cam, SDemoStationedMotOriData_ENDDEMO_CAMERA + 4, *(int *)(lay + 0x134), th,
                                GameObject_DEMO_END_STARTER[2], f);
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    SG(PLAYER_A_DEMO, PLAYER);
    SGG(PLAYER_A_DEMO_BLACK, PLAYER_BLACK);
    SGG(GIRL_END, GIRL);
    SGG(DORMIN_MORPH, DORMIN);
    SGG(SMOKE_MAN, SMOKE_MAN_A);
    SGG(SMOKE_MAN_B, SMOKE_MAN_B);
    SGG(SMOKE_MAN_C, SMOKE_MAN_C);
    SGG(SMOKE_MAN_D, SMOKE_MAN_D);
    SGG(SMOKE_MAN_E, SMOKE_MAN_E);
    SGG(SHARMAN, SHARMAN);
    SGG(GUARD_A, GUARD_A);
    SGG(GUARD_B, GUARD_B);
    SGG(GUARD_C, GUARD_C);
    SGG(GUARD_D, GUARD_D);
    SGG(GUARD_E, GUARD_E);
    SGG(HORSE_B, HORSE_B);
    SGG(HORSE_C, HORSE_C);
    SGG(HORSE_D, HORSE_D);
    SGG(HORSE_E, HORSE_E);
    SGG(HORSE_F, HORSE_F);
    SGG(HORSE_G, HORSE_G);
    m[1] = _SCRStartLwsDemoOrient(m[0], SDemoStationedMotOriData_ENDDEMO_LWS + 4, *(int *)(GetLayoutClass((void *)th)
        + 0x134), th);
    demoManStart(GameObject_DEMO_END_STARTER[2], m[0]);
    SetScriptObjDeleteCallBackFunc(th, func_0004EB18, m);
    while (!CheckDemoCameraOrientFinished(m[0])) {
        m[3] = demoscrCheckDemoFinish();
        if (m[3])
            break;
        if (demoscrCheckDemoCutSkip() && demoManChkLoadFinish(GameObject_DEMO_END_STARTER[2]))
            demoManSkip(GameObject_DEMO_END_STARTER[2], m[0]);
        endingflowTickAdpcmSeq(*(int *)(m[0] + 0x40));
        scrRun();
    }
    func_0004EB18(th, m);
    SetScriptObjDeleteCallBackFunc(th, 0, 0);
}
