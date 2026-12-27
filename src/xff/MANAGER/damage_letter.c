#include "port.h"
#include "vu0_ext.h"
#include "manager/damage_letter.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern DamageCharacter *GetCharacterClass(void *);
extern DamageScriptLayout *GetScriptLayoutClass(void *);
extern DamageScriptAnimation *GetScriptAnimationClass(void *);
#ifdef TARGET_PC
extern int CheckPositionInsideOfJudgeVolumeInfo(void *, void *);
#define CheckPositionInsideOfJudgeVolumeInfo(info, p) \
    ((int (*)(void *, void *))CheckPositionInsideOfJudgeVolumeInfo)(&(info), p)
#else
extern int CheckPositionInsideOfJudgeVolumeInfo(DamageJudgeVolume, void *);
#endif
extern int CheckCylinderVolume(void *, void *, void *);
extern int CheckCubeVolume(void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern int create_letter(void *, void *, int, int, int);
extern void init_letter(int, void *, void *);
extern void send_letter(int *);
extern int entry_new_letter_type(void *);
extern void open_letter_post(void *);
extern void *get_next_letter_in_post(void *);
extern void *get_letter_contents_data(void *);
extern void close_letter_post(void *);

extern int D_00139F60; /* letter type of direct damage */
extern int D_00139F64; /* letter type of area damage */
extern int D_00139F68; /* damage table type */
extern unsigned char RO_00141E40[];
extern unsigned char RO_00141E58[];
extern DamageVector IdentityQuaternion;
extern s128 ZeroPoint;

static int func_000EBC78(void *db);
static int func_000EBE78(DamageObject *obj);

/* mat = the matrix of quaternion quat and translation trans. */
static inline void quatMatrix(void *mat, void *quat, void *trans)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(mat), 14);
        vu0_store((char *)(mat) + 0x10, 15);
        vu0_store((char *)(mat) + 0x20, 16);
        vu0_load(4, (char *)(trans));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(mat) + 0x30, 4);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(mat), "r"(quat), "r"(trans));
#endif
}

/* quatMatrix with the Original's argument registers. */
static inline void quatMatrixPinned(void *quat, void *mat, void *trans)
{
    register void *m REGPIN("$4") = mat;
    register void *q REGPIN("$5") = quat;
    register void *t REGPIN("$6") = trans;

#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(q), "r"(m), "r"(t));
#endif
}

/* 0 if the definition asks for a line of sight and collision blocks it. */
static inline int visible(DamageDef *def, DamageObject *obj, void *buf, void *vec, void *p)
{
    DamageCharacter *c;

    if (def->u.flags & 0x10000) {
        c = GetCharacterClass(obj);
        if (c != 0 && ((c->tuning->flags >> 2) & 1)) {
            if (ClipCollisionDirectCallBack(buf, vec, p, c->xE38 + c->x370, 0, 0, 0, func_000EBC78, 0) != 0)
                return 0;
        }
    }
    return 1;
}

/* A macro body: GetDamageClass gets an extra move if it calls the inline function. */
#define RETURN_DAMAGE_CLASS(o) \
    switch ((o)->kind) { \
    case 9: \
        return &GetCharacterClass(o)->damage; \
    case 0xB: \
        return &GetScriptLayoutClass(o)->damage; \
    case 0xD: \
        return &GetScriptAnimationClass(o)->damage; \
    case 0x16: \
        return &(o)->damage; \
    } \
    return 0

static inline DamageClass *getDamageClass(DamageObject *o)
{
    RETURN_DAMAGE_CLASS(o);
}

static inline DamageModel *getTargetModel(DamageObject *o)
{
    DamageCharacter *c = GetCharacterClass(o);
    DamageModel *found = 0;

    if (c != 0 && c->x532 != 0)
        found = &c->model;
    if (found == 0) {
        DamageScriptLayout *layout = GetScriptLayoutClass(o);

        if (layout != 0 && layout->x2D0 != 0)
            found = &layout->model;
    }
    return found;
}

static inline int accepts(DamageObject *o, DamageDef *def)
{
    if (def->check != 0) {
        if (def->check(o) == 0)
            return 0;
    }
    return 1;
}

/* Sphere test for SendDamageLetter's letters. */
static int func_000E9E50(DamageSphereArea *w, DamageClass *dmg, DamageModel *tgt, DamageObject *obj)
{
    DamageQuad vec __attribute__((aligned(16)));
    union { DamageVec f; DamageQuad l; } pos;
    DamageMatrix mat;
    char buf[0x50];
    DamageVec *p;
    DamageVec *out;
    int idx;
    float r;

    p = &pos.f;
    out = p;
    pos.f.x = w->pos[0];
    pos.f.y = w->pos[1];
    pos.f.z = w->pos[2];
    pos.f.w = 1.0f;
    vec = pos.l;
    idx = dmg->node;
    if (idx >= 0) {
        if (dmg->useOffset != 0)
            vu0_apply(out, &tgt->matrices[idx], &dmg->offset);
        else
            p = &tgt->matrices[idx].m[3];
    } else {
        if (dmg->useOffset != 0) {
            quatMatrix(&mat, tgt->quat, tgt->pos);
            vu0_apply(out, &mat, &dmg->offset);
        } else
            p = tgt->pos;
    }
    r = w->radius + dmg->radius;
    return vu0_distSq(&vec, p) < r * r && visible(w->def, obj, buf, &vec, p);
}

/* Receiver callback of SendDamageLetter: tests the hit, then asks the definition's filter. */
static int func_000EA0B8(DamageObject *obj, DamageSphereArea *w)
{
    DamageClass *dmg = getDamageClass(obj);

    if (obj != w->sender && dmg != 0) {
        DamageModel *model = getTargetModel(obj);

        if (model != 0 && func_000E9E50(w, dmg, model, obj) != 0 && accepts(obj, w->def))
            return 1;
    }
    return 0;
}

/* Cylinder test: XZ distance rejection, then CheckCylinderVolume oriented by the sender's quaternion. */
static int func_000EA218(DamageCylinderArea *w, DamageClass *dmg, DamageModel *tgt, DamageObject *obj)
{
    DamageQuad vec __attribute__((aligned(16)));
    union { DamageVec f; DamageQuad l; } pos;
    DamageMatrix mat;
    DamageQuad qv __attribute__((aligned(16)));
    union { DamageVec f; DamageQuad l; } tmp;
    char buf[0x50];
    DamageVec *p;
    DamageVec *out;
    int idx;
    float r, ex, ey, m;
    int ok;
    DamageVec *q;
    void *vp;

    ok = 0;
    p = &pos.f;
    out = p;
    pos.f.x = w->pos[0];
    pos.f.y = w->pos[1];
    pos.f.z = w->pos[2];
    pos.f.w = 1.0f;
    vec = pos.l;
    idx = dmg->node;
    if (idx >= 0) {
        if (dmg->useOffset != 0)
            vu0_apply(out, &tgt->matrices[idx], &dmg->offset);
        else
            p = &tgt->matrices[idx].m[3];
    } else {
        if (dmg->useOffset != 0) {
            quatMatrix(&mat, tgt->quat, tgt->pos);
            vu0_apply(out, &mat, &dmg->offset);
        } else
            p = tgt->pos;
    }
    q = p;
    r = dmg->radius;
    ex = w->size[0] + r;
    ey = w->size[1] + r;
    if (ey <= ex)
        m = ex;
    else
        m = ey;
    vp = &vec;
    if (vu0_distSqXZ(vp, q) < m * m) {
        {
            /* Pinned: quat[0] goes to $f2 ahead of quat[1] in the Original. */
            register float qx REGPIN("$f2") = w->quat[0];

            tmp.f.x = qx;
            tmp.f.y = w->quat[1];
        }
        tmp.f.z = w->quat[2];
        tmp.f.w = w->quat[3];
        qv = tmp.l;
        tmp.f.x = ex;
        tmp.f.y = -ey;
        tmp.f.z = ey;
        tmp.f.w = 0;
        quatMatrixPinned(&qv, &mat, vp);
        ok = 0;
        if (CheckCylinderVolume(&mat, p, &tmp.f))
            ok = visible(w->def, obj, buf, &vec, p) != 0;
    }
    return ok;
}

/* Receiver callback of SendDamageCylinderLetter. */
static int func_000EA590(DamageObject *obj, DamageCylinderArea *w)
{
    DamageClass *dmg = getDamageClass(obj);

    if (obj != w->sender && dmg != 0) {
        DamageModel *model = getTargetModel(obj);

        if (model != 0 && func_000EA218(w, dmg, model, obj) != 0 && accepts(obj, w->def))
            return 1;
    }
    return 0;
}

/* Judge volume test: the hit point against the sender's volume (CheckPositionInsideOfJudgeVolumeInfo), then the line
 * of sight. Needs -fno-strict-aliasing, which also lets the volume and the line-of-sight buffer share a stack slot. */
static int func_000EA6F0(DamageVolumeArea *w, DamageClass *dmg, DamageModel *tgt, DamageObject *obj)
{
    DamageVec pos;
    DamageMatrix mat;
    DamageVec *p;
    DamageVec *out;
    int idx;
    int ok;
    int in;

    p = &pos;
    out = p;
    idx = dmg->node;
    if (idx >= 0) {
        if (dmg->useOffset != 0)
            vu0_apply(out, &tgt->matrices[idx], &dmg->offset);
        else
            p = &tgt->matrices[idx].m[3];
    } else {
        if (dmg->useOffset != 0) {
            quatMatrix(&mat, tgt->quat, tgt->pos);
            vu0_apply(out, &mat, &dmg->offset);
        } else
            p = tgt->pos;
    }
    {
        DamageJudgeVolume info = {
            { w->pos[0], w->pos[1], w->pos[2], 1.0f },
            { w->quat[0], w->quat[1], w->quat[2], w->quat[3] },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { w->scale[0], w->scale[1], w->scale[2], 1.0f },
            w->type, w->ext[0], w->ext[1], 0
        };

        ok = 0;
        in = CheckPositionInsideOfJudgeVolumeInfo(info, p);
    }
    if (in) {
        char buf[0x50];

        ok = visible(w->def, obj, buf, w->pos, p) != 0;
    }
    return ok;
}

/* Receiver callback of SendVolumeShapeDamageLetter. */
static int func_000EA9F8(DamageObject *obj, DamageVolumeArea *w)
{
    DamageClass *dmg = getDamageClass(obj);

    if (obj != w->sender && dmg != 0) {
        /* Unlike the other receivers, takes the character class without testing x532. */
        DamageModel *model = &GetCharacterClass(obj)->model;

        if (model == 0) {
            DamageScriptLayout *layout = GetScriptLayoutClass(obj);

            if (layout != 0 && layout->x2D0 != 0)
                model = &layout->model;
        }

        if (model != 0 && func_000EA6F0(w, dmg, model, obj) != 0 && accepts(obj, w->def))
            return 1;
    }
    return 0;
}

/* Box test: XZ distance rejection, then CheckCubeVolume oriented by the sender's quaternion. */
static int func_000EAB40(DamageBoxArea *w, DamageClass *dmg, DamageModel *tgt, DamageObject *obj)
{
    DamageQuad vec __attribute__((aligned(16)));
    union { DamageVec f; DamageQuad l; } pos;
    DamageMatrix mat;
    DamageQuad qv __attribute__((aligned(16)));
    union { DamageVec f; DamageQuad l; } tmp;
    char buf[0x50];
    DamageVec *p;
    DamageVec *out;
    int idx;
    float r, ex, ey, ez, m;
    int ok;
    DamageVec *q;
    void *vp;

    ok = 0;
    p = &pos.f;
    out = p;
    pos.f.x = w->pos[0];
    pos.f.y = w->pos[1];
    pos.f.z = w->pos[2];
    pos.f.w = 1.0f;
    vec = pos.l;
    idx = dmg->node;
    if (idx >= 0) {
        if (dmg->useOffset != 0)
            vu0_apply(out, &tgt->matrices[idx], &dmg->offset);
        else
            p = &tgt->matrices[idx].m[3];
    } else {
        if (dmg->useOffset != 0) {
            quatMatrix(&mat, tgt->quat, tgt->pos);
            vu0_apply(out, &mat, &dmg->offset);
        } else
            p = tgt->pos;
    }
    q = p;
    r = dmg->radius;
    ex = w->size[0] + r;
    ey = w->size[1] + r;
    ez = w->size[2] + r;
    if (ey < ex) {
        m = ez;
        if (ez < ex)
            m = ex;
    } else {
        m = ey;
        if (!(ez < ey))
            m = ez;
    }
    vp = &vec;
    if (vu0_distSqXZ(vp, q) < m * m) {
        tmp.f.x = w->quat[0];
        tmp.f.y = w->quat[1];
        tmp.f.z = w->quat[2];
        tmp.f.w = w->quat[3];
        qv = tmp.l;
        tmp.f.x = ex;
        tmp.f.y = ey;
        tmp.f.z = ez;
        tmp.f.w = 0;
        quatMatrixPinned(&qv, &mat, vp);
        ok = 0;
        if (CheckCubeVolume(&mat, p, &tmp.f))
            ok = visible(w->def, obj, buf, &vec, p) != 0;
    }
    return ok;
}

/* Receiver callback of SendDamageBoxLetter. */
static int func_000EAED8(DamageObject *obj, DamageBoxArea *w)
{
    DamageClass *dmg = getDamageClass(obj);

    if (obj != w->sender && dmg != 0) {
        DamageModel *model = getTargetModel(obj);

        if (model != 0 && func_000EAB40(w, dmg, model, obj) != 0 && accepts(obj, w->def))
            return 1;
    }
    return 0;
}

/* Takes an area hit: keeps its geometry, adds the definition's damage and starts the lock. */
static void func_000EB038(DamageObject *o, DamageHit *s)
{
    DamageClass *d = getDamageClass(o);
    float t, last;

    if (d->state >= 2) return;
    if (d->state < 0) return;
    if (d->lockPriority < 0 || d->lockPriority < s->def->u.priority) {
        CopyGeometryPointer(&d->geom, &s->geom);
        d->state = 1;
        d->def = s->def;
        last = d->lastDamage;
        t = s->def->table[D_00139F68].damage;
        d->lastDamage = t;
        d->damage += t - last;
        d->lockPriority = s->def->u.priority;
        d->lockTime = s->def->lockFrames * 0.033333333f;
    }
}

static inline void setHead(DamageLetterHead *h, void (*f)(void), void *d, unsigned int n)
{
    h->func = f;
    memcpy(h->data, d, n);
}

static inline void copyBody(void *d, const void *s, unsigned int n)
{
    memcpy(d, s, n);
}

void SendDamageLetter(void *sender, int dest, DamageDef *def, DamageVector *pos)
{
    DamageSphereArea hd;
    union { DamageSphereArea h; DamageVector v; } u;
    DamageMsg msg;
    DamageLetterHead *head;
    void *body;
    int letter;

    head = 0;
    body = 0;
    letter = create_letter(&head, &body, D_00139F64, 0, dest);
    u.h.sender = sender;
    u.h.pos[0] = pos->f.x;
    u.h.pos[1] = pos->f.y;
    u.h.pos[2] = pos->f.z;
    u.h.radius = pos->f.w;
    u.h.def = def;
    hd = u.h;
    msg.type = 0;
    memset(&msg.hit, 0, sizeof(msg.hit));
    u.v.q = pos->q;
    msg.hit.sender = sender;
    msg.hit.def = def;
    u.v.f.w = 1.0f;
    SetGeometryPointerGlobalState((char *)&msg.hit.geom, (char *)&IdentityQuaternion, (char *)&u.v);
    setHead(head, (void (*)(void))func_000EA0B8, &hd, sizeof(hd));
    copyBody(body, &msg, sizeof(msg));
    init_letter(letter, &head, &body);
    send_letter(&letter);
}

void SendDamageCylinderLetter(void *sender, int dest, DamageDef *def, float *pos, float *quat, float *size)
{
    DamageCylinderArea hd;
    DamageCylinderArea u;
    DamageMsg msg;
    DamageLetterHead *head;
    void *body;
    int letter;

    head = 0;
    body = 0;
    letter = create_letter(&head, &body, D_00139F64, 0, dest);
    u.sender = sender;
    {
        /* Pinned: the float register numbering of the pos loads. */
        register float x REGPIN("$f7");
        register float yy REGPIN("$f1");
        register float zz REGPIN("$f0");

        x = pos[0];
        yy = pos[1];
        zz = pos[2];
        u.pos[0] = x;
        u.pos[1] = yy;
        u.pos[2] = zz;
    }
    u.quat[0] = quat[0];
    u.quat[1] = quat[1];
    u.quat[2] = quat[2];
    u.quat[3] = quat[3];
    u.size[0] = size[0];
    u.size[1] = size[1];
    u.def = def;
    hd = u;
    msg.type = 0;
    memset(&msg.hit, 0, sizeof(msg.hit));
    msg.hit.sender = sender;
    msg.hit.def = def;
    SetGeometryPointerGlobalState((char *)&msg.hit.geom, (char *)quat, (char *)pos);
    setHead(head, (void (*)(void))func_000EA590, &hd, sizeof(hd));
    copyBody(body, &msg, sizeof(msg));
    init_letter(letter, &head, &body);
    send_letter(&letter);
}

void SendDamageBoxLetter(void *sender, int dest, DamageDef *def, float *pos, float *quat, float *size)
{
    DamageBoxArea hd;
    DamageBoxArea u;
    DamageMsg msg;
    DamageLetterHead *head;
    void *body;
    int letter;

    head = 0;
    body = 0;
    letter = create_letter(&head, &body, D_00139F64, 0, dest);
    u.sender = sender;
    {
        /* Pinned: the float register numbering of the pos loads. */
        register float x REGPIN("$f6");
        register float yy REGPIN("$f1");
        register float zz REGPIN("$f0");

        x = pos[0];
        yy = pos[1];
        zz = pos[2];
        u.pos[0] = x;
        u.pos[1] = yy;
        u.pos[2] = zz;
    }
    u.quat[0] = quat[0];
    u.quat[1] = quat[1];
    u.quat[2] = quat[2];
    u.quat[3] = quat[3];
    u.size[0] = size[0];
    u.size[1] = size[1];
    u.size[2] = size[2];
    u.def = def;
    hd = u;
    msg.type = 0;
    memset(&msg.hit, 0, sizeof(msg.hit));
    msg.hit.sender = sender;
    msg.hit.def = def;
    SetGeometryPointerGlobalState((char *)&msg.hit.geom, (char *)quat, (char *)pos);
    setHead(head, (void (*)(void))func_000EAED8, &hd, sizeof(hd));
    copyBody(body, &msg, sizeof(msg));
    init_letter(letter, &head, &body);
    send_letter(&letter);
}

void SendDirectDamageLetter(void *sender, int dest, void *geom, int power, float damage)
{
    DirectDamageMsg msg;
    DamageLetterHead *head;
    void *body;
    int letter;

    head = 0;
    body = 0;
    letter = create_letter(&head, &body, D_00139F60, dest, 0);
    msg.type = 1;
    memset(&msg.hit, 0, sizeof(msg.hit));
    msg.hit.sender = sender;
    msg.hit.damage = damage;
    msg.hit.power = power;
    CopyGeometryPointer(&msg.hit.geom, geom);
    setHead(head, (void (*)(void))func_000EBE78, 0, 0);
    copyBody(body, &msg, sizeof(msg));
    init_letter(letter, &head, &body);
    send_letter(&letter);
}

void SendVolumeShapeDamageLetter(void *sender, int dest, DamageDef *def, int type, float *pos, float *quat,
                                 float *size, float *range)
{
    DamageVolumeArea hd;
    DamageVolumeArea u;
    DamageMsg msg;
    DamageLetterHead *head;
    void *body;
    int letter;

    head = 0;
    body = 0;
    letter = create_letter(&head, &body, D_00139F64, 0, dest);
    u.sender = sender;
    {
        /* Pinned as in SendDamageBoxLetter, for the float register numbering. */
        register float x REGPIN("$f2") = pos[0];

        u.pos[0] = x;
    }
    u.pos[1] = pos[1];
    u.pos[2] = pos[2];
    u.quat[0] = quat[0];
    u.quat[1] = quat[1];
    u.quat[2] = quat[2];
    u.quat[3] = quat[3];
    u.scale[0] = size[0];
    u.scale[1] = size[1];
    u.scale[2] = size[2];
    u.ext[0] = range[1];
    u.ext[1] = range[0];
    u.def = def;
    u.type = type;
    /* Makes the store to sender go first, as in the Original. */
    ASM_BARRIER("" : "+m"(u.sender));
    hd = u;
    msg.type = 0;
    memset(&msg.hit, 0, sizeof(msg.hit));
    msg.hit.sender = sender;
    msg.hit.def = def;
    SetGeometryPointerGlobalState((char *)&msg.hit.geom, (char *)quat, (char *)pos);
    setHead(head, (void (*)(void))func_000EA9F8, &hd, sizeof(hd));
    copyBody(body, &msg, sizeof(msg));
    init_letter(letter, &head, &body);
    send_letter(&letter);
}

void CheckLetter(DamageObject *obj, void (*cb)(DamageObject *, void *))
{
    void *post = obj->post;
    void *l;

    open_letter_post(post);
    while ((l = get_next_letter_in_post(post)) != 0)
        cb(obj, get_letter_contents_data(l));
    close_letter_post(post);
}

DamageClass *GetDamageClass(DamageObject *obj)
{
    RETURN_DAMAGE_CLASS(obj);
}

/* Letter type 1 is a direct hit, type 0 an area hit. */
int CheckDamageLetter(DamageObject *obj, DirectDamageMsg *letter)
{
    DamageClass *damage;
    DirectDamageHit *hit;

    if (letter->type != 0) {
        if (letter->type == 1) {
            hit = &letter->hit;
            damage = getDamageClass(obj);
            damage->def = 0;
            damage->directDamage = hit->damage;
            damage->directPower = hit->power;
            if (hit->sender == obj) {
                damage->state = 2;
            } else {
                damage->state = 3;
                CopyGeometryPointer(&damage->geom, &hit->geom);
            }
        }
    } else {
        func_000EB038(obj, &((DamageMsg *)letter)->hit);
    }
    return 0;
}

void InitDamageClass(DamageClass *d)
{
    d->lockPriority = -1;
    d->lockTime = 0;
    d->state = 0;
    d->directDamage = 0;
    d->directPower = -1;
    d->node = -1;
    d->damage = 0;
    d->lastDamage = 0;
    d->offset = ZeroPoint;
    d->radius = 0;
    d->useOffset = 0;
    d->judgeFunc = 0;
}

void ResetDamageClass(DamageClass *d)
{
    d->lockPriority = -1;
    d->lockTime = 0;
    d->state = 0;
    d->directDamage = 0;
    d->damage = 0;
    d->directPower = -1;
    d->lastDamage = 0;
}

int SetDamageOffsetStatus(DamageClass *d, int node, s128 *offset, float radius)
{
    d->node = node;
    if (offset != 0) {
        d->offset = *offset;
        d->useOffset = 1;
    } else {
        d->useOffset = 0;
    }
    d->radius = radius;
    return 0;
}

int SetDamageClassJudgeExternalFunc(DamageClass *d, int func)
{
    d->judgeFunc = func;
    return 1;
}

void DecreaseDamageLockTime(DamageClass *d, float dt)
{
    d->damage = 0.0f;
    d->state = 0;
    if (d->lockPriority >= 0) {
        d->lockTime -= dt;
        if (d->lockTime < d->damage) {
            d->lockTime = d->damage;
            d->directDamage = d->damage;
            d->lockPriority = -1;
            d->directPower = -1;
            d->lastDamage = d->damage;
        }
    }
}

int GetDamagerClassDamageSheetType(DamageClass *d)
{
    return d->def->table[D_00139F68].sheetType;
}

int SetDamageClassDamageTableType(int type)
{
    return D_00139F68 = type;
}

void InitDamageLetter(void)
{
    D_00139F60 = entry_new_letter_type(&RO_00141E40);
    D_00139F64 = entry_new_letter_type(&RO_00141E58);
}

/* Collision filter of the line-of-sight test: 0 for the surfaces a hit passes through. */
static int func_000EBC78(void *db)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(db);
    unsigned EE_LONG kind = attr & 0xF80000000ULL;
    unsigned EE_LONG type = attr & 0x7C000000;

    if (kind == 0x300000000ULL || kind == 0x500000000ULL || kind == 0x280000000ULL || kind == 0x200000000ULL ||
        kind == 0xB80000000ULL || kind == 0x380000000ULL || kind == 0x800000000ULL || kind == 0x100000000ULL)
        return 0;
    if (type == 0x30000000 || type == 0x34000000 || type == 0x6C000000 || type == 0x24000000 ||
        type == 0x64000000 || type == 0x68000000)
        return 0;
    return 1;
}

/* Letter type callback: calls the function a header holds on the data behind it. */
static PS2_VOID(int) func_000EBD60(void *arg, DamageLetterHead *head)
{
    /* The letter manager reads the callee's result, left in $v0. */
    PS2_IMPLICIT(return) ((PS2_VOID(int) (*)(void *, void *))head->func)(arg, head->data);
}

void _SetMultiCastLetterReceiverInfo(DamageLetterHead *head, int func, void *src, unsigned int n)
{
    head->func = (void (*)(void))func;
    memcpy(head->data, src, n);
}

/* Letter type callback: fills a 0x80-byte block with 0x7E. */
static void func_000EBDD0(void *p)
{
    memset(p, 0x7E, 0x80);
}

void _SetLetterKindVariable(void *dst, const void *src, unsigned int n)
{
    memcpy(dst, src, n);
}

int GetLetterKindVariableData(int data)
{
    return data;
}

DamageModel *getDamageEnableTargetLayoutClass(DamageObject *obj)
{
    return getTargetModel(obj);
}

/* Receiver of direct damage letters. */
static int func_000EBE78(DamageObject *obj)
{
    DamageScriptLayout *c = GetScriptLayoutClass(obj);

    if (c == 0)
        return 1;
    return c->x2D0 != 0;
}
