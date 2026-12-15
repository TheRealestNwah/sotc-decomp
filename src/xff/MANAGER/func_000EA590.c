/* func_000EA590: shaped like its matched sibling func_000EA0B8 (a signed char * class pointer, s2 = *(int *)(q+0x2D0) ? q+0x70 : s2, and a hookok static inline). */
typedef struct Obj {
    char pad0[8];
    unsigned char kind;
} Obj;

typedef struct Ops {
    int pad0;
    int (*check)(Obj *);
} Ops;

typedef struct Ctx {
    Obj *self;
    char pad4[0x24];
    Ops *ops;
} Ctx;

extern char *GetCharacterClass(Obj *);
extern char *GetScriptLayoutClass(Obj *);
extern char *GetScriptAnimationClass(Obj *);
extern int func_000EA218(Ctx *, char *, char *, Obj *);

static inline int hookok(Ctx *t, Obj *obj) { if (t->ops->check != 0) { if (t->ops->check(obj) == 0) return 0; } return 1; }
static int func_000EA590(Obj *obj, Ctx *ctx)
{
    char *res;
    char *cls;
    signed char *p;
    char *q;

    switch (obj->kind) {
    case 9:
        res = GetCharacterClass(obj) + 0x200;
        break;
    case 0xB:
        res = GetScriptLayoutClass(obj) + 0x230;
        break;
    case 0xD:
        res = GetScriptAnimationClass(obj) + 0x230;
        break;
    case 0x16:
        res = (char *)obj + 0x290;
        break;
    default:
        res = 0;
        break;
    }
    if (obj != ctx->self && res != 0) {
        p = (signed char *)GetCharacterClass(obj);
        cls = 0;
        if (p != 0 && p[0x532] != 0)
            cls = (char *)p;
        if (cls == 0) {
            q = GetScriptLayoutClass(obj);
            if (q != 0)
                cls = *(int *)(q + 0x2D0) ? q + 0x70 : cls;
        }
        if (cls != 0 && func_000EA218(ctx, res, cls, obj) != 0) {
            if (hookok(ctx, obj))
                return 1;
        }
    }
    return 0;
}
