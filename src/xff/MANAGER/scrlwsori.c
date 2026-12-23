/* MANAGER script LWS orient objects: InitAliasScriptLayoutObj ..
 * func_00092988, in Original address order. */
#include "port.h"
#include "manager/scrlwsori.h"

extern int D_00136E74;
extern int DldSysUndefSymbol;

extern int InitAliasLayoutObj(unsigned char *, int *, unsigned char *);
extern void initScriptObj(void *, void *, int);
extern char *GetScriptAnimationClass(unsigned char *);
extern void InitDamageClass(char *);
extern int IsNonISysObjTypeRes(int);
extern void delete_object_animation_camera_region(void *);
extern void isysRequestDeleteObj(void *);
extern void FlushLayoutObj(void *);
extern void SubCallDeleteFuncNonISysObjTypeRes(void *, int);
extern void flushScriptObjImmediate(void *);
extern void FlushLayoutObjImmediate(void *);
extern int GetLwsOrientWorkSize(void *);
extern int GetScriptObjWorkSize(int *);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void isysInitISYSLetterObj(void *);
extern int InitLwsOrientObj(unsigned char *, int *);
extern void InitChildGroupManagerObj(unsigned char *);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern int GetLwsOrientNodeNum(int);
extern void *iosMallocAlign(void *, int, int);
extern void *SearchLayoutObjDefByName(void *, char *);
extern void *get_particle_effect_id_by_name(void *, char *);
extern int is_loop_particle(void *);
extern void *GetDamageDefByName(void *, char *);
extern void *get_wind_effect_data(void *, char *);
extern int is_eternal_wind(void *);
extern void *getAnimationDefByName(void *, char *);
extern void *GetAnimationEffectDefByName(void *, char *);
extern void *get_camera_lws_animation_parameter_by_name(void *, char *);
extern int is_loop_camera_lws_animation(void *);
extern void *get_camera_region_resource_id_by_name(void *, char *);
extern void flushScriptObj(void *);
extern void FlushCharacterObj(void *);
extern void FlushChildGroupManagerObj(void *);
extern void iosFree(void *);
extern void isysFlushISYSLetterObj(void *);

typedef struct { int mot; int p4; int p8; } MotEntry;
typedef struct { char p0[0x1C0]; int motK; } CharClass;
typedef struct { char p0[0x10]; MotEntry *entries; } MotP;

extern CharClass *GetCharacterClass(ScrLwsOriObj *);
extern MotP *GetMotKToMotP(int);

/* One resolved LWS orient node of a definition object (type 0x17). */
typedef struct { int type; int name; int pad; } Node;
typedef struct { int loop; int type; void *ptr; } Ent;

static void func_00092820(ScrLwsOriObj *o);
static void func_00092988(void);

int InitAliasScriptLayoutObj(unsigned char *obj, int *def, unsigned char *parent)
{
    unsigned char *cls;
    unsigned char *other;
    InitAliasLayoutObj(obj, def, parent);
    initScriptObj(obj, def + 31, *(int *)obj);
    switch (obj[8]) {
    case 11: cls = obj + 0x20; break;
    case 13: cls = (unsigned char *)GetScriptAnimationClass(obj); break;
    default: cls = 0;
    }
    *(int *)(cls + 0x2D4) = 0;
    *(int *)(cls + 0x2DC) = def[40];
    switch (obj[8]) {
    case 11: other = obj + 0x20; break;
    case 13: other = (unsigned char *)GetScriptAnimationClass(obj); break;
    default: other = 0;
    }
    *(int *)(other + 0x2D0) = 0;
    InitDamageClass((char *)cls + 0x230);
    return 1;
}

static inline void deleteSubObjects(ScrLwsOriObj *o)
{
    ScrLwsOriWork *w = (o->type ^ 0x16) == 0 ? (ScrLwsOriWork *)((char *)o + 0x20) : 0;
    ScrLwsOriSubObj *s = w->subs;
    ScrLwsOriSubRes *r = w->def->res;
    int i;

    for (i = 0; i < w->def->count; i++, s++, r++) {
        if (s->obj != 0) {
            if (!IsNonISysObjTypeRes(r->type) && r->p0 != 0 && r->type < 0x2B && r->type >= 0x27) {
                delete_object_animation_camera_region(s->obj);
            }
            isysRequestDeleteObj(s->obj);
            FlushLayoutObj(s->obj);
            s->obj = 0;
        }
    }
}

/* The empty asm keeps s->res in its own register, tested before the copy to
   the call argument as in the Original. */
static inline void deleteNonISys(ScrLwsOriObj *o)
{
    ScrLwsOriWork *w = o->type == 0x16 ? &o->work : 0;
    ScrLwsOriSubObj *s = w->subs;
    ScrLwsOriSubRes *r = w->def->res;
    MotEntry *m = GetMotKToMotP(GetCharacterClass(o)->motK)->entries;
    int i;

    for (i = 0; i < w->def->count; i++, s++, m++) {
        int t = r->type;
        r++;
        if (IsNonISysObjTypeRes(t)) {
            void *res = s->res;
            ASM_BARRIER("" : "+r"(res));
            if (res != 0)
                SubCallDeleteFuncNonISysObjTypeRes(res, m->mot);
        }
    }
}

/* Immediate-delete function of a script LWS orient object. The copy q for the
   last call keeps o in the registers the Original uses through both loops. */
static void func_000920F0(ScrLwsOriObj *o)
{
    ScrLwsOriObj *q;
    deleteNonISys(o);
    q = o;
    deleteSubObjects(o);
    flushScriptObjImmediate(o);
    FlushLayoutObjImmediate(q);
}

unsigned char *CreateScriptLwsOri(void *heap, int extra, int *def)
{
    int *script = def + 77;
    int orientWork = GetLwsOrientWorkSize(def);
    int scriptWork = GetScriptObjWorkSize(script);
    unsigned char *obj = _isysCreateObj(heap, 22, 0x1250, extra + (orientWork + scriptWork), (int)func_00092820, 16);
    if (obj) {
        unsigned char *cls;
        int *buffer;
        int *cb;
        isysSetObjImmediateDeleteFunc(obj, (int)func_000920F0);
        isysInitISYSLetterObj(obj);
        InitLwsOrientObj(obj, def);
        initScriptObj(obj, script, *(int *)obj);
        InitChildGroupManagerObj(obj);
        cls = obj[8] != 22 ? 0 : obj + 0x20;
        buffer = (int *)(cls + 0x1204);
        cb = (int *)(cls + 0x120C);
        buffer[1] = 0;
        buffer[0] = 0;
        *(int *)(cls + 0x1214) = 0;
        cb[0] = 0;
        cb[1] = 0;
        isysAddGroupWithLinkParam(obj, (void *)def[72], 0, 0);
    }
    return obj;
}

/* Resolves each LWS orient node of a definition object to its resource. */
static void func_00092388(int **res, unsigned char *o, void *grp)
{
    char *cls;
    char *lws;
    Node *node;
    Node *nodes;
    char *r2;
    int n;
    int *h;
    int off;
    char *t;
    char *d;
    Ent *e;
    Ent *ents;
    unsigned int i;
    void *p;
    char *name;
    int type;

    cls = 0;
    if (o[8] == 0x17)
        cls = (char *)o + 0x20;
    lws = *(char **)((char *)res[0] + 0x20);
    r2 = (char *)res[2];
    nodes = *(Node **)(lws + 0x10);
    n = GetLwsOrientNodeNum((int)lws);
    h = (int *)(r2 + 0x10);
    node = nodes;
    off = *h & 0x3FFFF;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    d = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
    ents = iosMallocAlign(*(void **)o, n * 12, 0x10);
    *(Ent **)(cls + 0x54) = ents;
    e = ents;
    if (d == 0)
        return;
    for (i = 0; i < n; i++, node++, e++) {
        name = (char *)node->name;
        p = 0;
        e->loop = 0;
        type = node->type;
        e->type = type;
        switch (type) {
        case 1:
        case 5:
            p = SearchLayoutObjDefByName(d + 8, name);
            break;
        case 2:
        case 45:
            p = get_particle_effect_id_by_name(d + 0xC, name);
            if (p != 0 && is_loop_particle(p) == 1)
                e->loop = 1;
            break;
        case 3:
        case 10:
        case 13:
            p = GetDamageDefByName(d + 0x10, name);
            break;
        case 4:
        case 47:
        case 48:
            p = get_wind_effect_data(d + 0x14, name);
            if (p != 0 && is_eternal_wind(p))
                e->loop = 1;
            break;
        case 9:
            p = getAnimationDefByName(d + 4, name);
            break;
        case 6:
        case 38:
            p = (void *)1;
            break;
        case 11:
            p = GetAnimationEffectDefByName(d + 0x20, name);
            break;
        case 12:
            p = GetAnimationEffectDefByName(d + 0x24, name);
            break;
        case 7:
            p = get_camera_lws_animation_parameter_by_name(d + 0x18, name);
            if (p != 0 && is_loop_camera_lws_animation(p))
                e->loop = 1;
            break;
        case 39:
        case 40:
        case 41:
        case 42:
            p = get_camera_region_resource_id_by_name(d + 0x1C, name);
            if (p != 0)
                e->loop = 1;
            break;
        }
        e->ptr = p;
    }
}

char *GetScrLwsOriClass(unsigned char *p)
{
    if (p[0x8] != 0x16) {
        return 0;
    }
    return (char *)p + 0x20;
}

void FlushScriptLwsOri(unsigned char *o)
{
    unsigned char *c = o[8] != 0x16 ? 0 : o + 0x20;
    ScrLwsOriCallback *cb = (ScrLwsOriCallback *)(c + 0x120C);

    if (cb->func != 0)
        cb->func(cb->arg);
    flushScriptObj(o);
    FlushCharacterObj(o);
    FlushChildGroupManagerObj(o);
    if (*(void **)(c + 0x1204) != 0)
        iosFree(*(void **)(c + 0x1204));
}

void SetScrLwsOriObjReleaseCallBackFunc(unsigned char *p, int a, int b)
{
    char *c = p[8] != 0x16 ? 0 : (char *)p + 0x20;
    int *f = (int *)(c + 0x120C);

    f[0] = a;
    f[1] = b;
}

void InitScriptLwsOrientObj(unsigned char *obj, int *def)
{
    unsigned char *cls;
    int *buffer;
    int *cb;
    InitLwsOrientObj(obj, def);
    initScriptObj(obj, def + 77, *(int *)obj);
    InitChildGroupManagerObj(obj);
    cls = obj[8] != 22 ? 0 : obj + 0x20;
    cb = (int *)(cls + 0x120C);
    buffer = (int *)(cls + 0x1204);
    buffer[1] = 0;
    buffer[0] = 0;
    *(int *)(cls + 0x1214) = 0;
    cb[0] = 0;
    cb[1] = 0;
}

int GetScriptLwsOrientObjWorkSize(unsigned char *def)
{
    int work = GetLwsOrientWorkSize(def);
    return work + GetScriptObjWorkSize((int *)(def + 0x134));
}

void SetScriptLwsOrientObjDefaultScriptFunc(int arg0)
{
    D_00136E74 = arg0;
}

void *CreateScriptLwsOrientDefObj(void *grp, int size, int **res)
{
    int n = GetLwsOrientNodeNum(*(int *)((char *)*res + 0x20)) * 12 + 0x33;
    void *o = _isysCreateObj(grp, 0x17, 0x80, size + n, (int)func_00092988, 0x10);

    func_00092388(res, o, grp);
    return o;
}

char *GetScriptLwsOrientDefinfo(unsigned char *p)
{
    if (p[0x8] != 0x17) {
        return 0;
    }
    return (char *)p + 0x20;
}

/* Flush function of a script LWS orient object. */
static void func_00092820(ScrLwsOriObj *o)
{
    ScrLwsOriWork *w = o->type == 0x16 ? &o->work : 0;
    ScrLwsOriCallback *cb = &w->cb;

    if (cb->func != 0) {
        cb->func(cb->arg);
    }
    flushScriptObj(o);
    FlushCharacterObj(o);
    FlushChildGroupManagerObj(o);
    if (w->buf != 0) {
        iosFree(w->buf);
    }
    isysFlushISYSLetterObj(o);
}

void DeleteScriptLwsOrientObjSubObjects(ScrLwsOriObj *o)
{
    ScrLwsOriWork *w = o->type == 0x16 ? &o->work : 0;
    ScrLwsOriSubObj *s = w->subs;
    ScrLwsOriSubRes *r = w->def->res;
    int i;

    for (i = 0; i < w->def->count; i++, s++, r++) {
        if (s->obj != 0) {
            if (!IsNonISysObjTypeRes(r->type) && r->p0 != 0 && r->type < 0x2B && r->type >= 0x27) {
                delete_object_animation_camera_region(s->obj);
            }
            isysRequestDeleteObj(s->obj);
            FlushLayoutObj(s->obj);
            s->obj = 0;
        }
    }
}

/* Delete function of a definition object: nothing to do. */
static void func_00092988(void)
{
}
