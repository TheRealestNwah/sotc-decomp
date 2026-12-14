extern void *DldSysUndefSymbol;
extern int strcmp(const char *, const char *);
typedef struct { const char *name; char rest[112]; } AnimationDefinition;
typedef union {
    struct {
        int f0;
        int f4;
        float f8;
        float fC;
        char pad10[8];
        int f18;
        float f1C;
        int f20;
        int f24;
        float f28;
        float f2C;
        char table[1];
    } s;
    char alias;
} AnimationClass;
typedef struct {
    int pad;
    short frames;
} AnimResource;
extern void ResetAnimeFrameTableInfo(void *, int, int);
extern void *_isysCreateObj(void *, int, int, int, int, int);

extern void *iosMallocAlign(int, int, int);
extern int SearchLayoutObjDefByName(void *, char *);
extern int SearchScriptLayoutObjDefByName(void *, char *);
extern int SearchLwsOrientObjDefByName(void *, char *);
extern int get_particle_effect_id_by_name(void *, char *);
extern int is_loop_particle(int);
extern int GetDamageDefByName(void *, char *);
extern int SearchJudgeVolumeByName(void *, char *);
extern int get_wind_effect_data(void *, char *);
extern int is_eternal_wind(int);
extern int get_camera_lws_animation_parameter_by_name(void *, char *);
extern int is_loop_camera_lws_animation(int);
extern int GetCollisionDetectEffectWaterOnlyDefByName(void *, char *);
extern int GetAttributeRelationEffectDefByName(char **, void *, char *);
extern int GetAnimationEffectDefByName(void *, char *);
extern int get_camera_region_resource_id_by_name(void *, char *);

typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; int count; char *data; } DldTable;

static inline DldTable *dldTable(int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(DldTable **)((char *)h - off) : 0;
}

static inline int dldCount(int *h)
{
    DldTable *t = dldTable(h);
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}

static inline char *dldData(int *h)
{
    DldTable *t = dldTable(h);
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data : 0;
}

static inline char *dldElement(int *h)
{
    DldTable *t = dldTable(h);
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

typedef struct { int type; char *name; int pad8; } Src;
typedef struct { int type; int ref; unsigned char loop; unsigned char b9; unsigned short sA; } Ent;
typedef struct { int pad0; char *name; char pad8[4]; } Attr;

static void func_0003FF78(void);

static inline char *resourceModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline int resourceCount(unsigned int *reference)
{
    char *module = resourceModule(reference);
    if (module && module != DldSysUndefSymbol)
        return *(int *)(module + 0xC);
    return 0;
}

static inline AnimationDefinition *resourceEntries(unsigned int *reference)
{
    char *module = resourceModule(reference);
    if (module && module != DldSysUndefSymbol)
        return *(AnimationDefinition **)(module + 0x10);
    return 0;
}

static inline AnimationDefinition *findDefinition(AnimationDefinition *entry, int count, const char *name)
{
    int remaining;
    for (remaining = count - 1; remaining != -1; --remaining, ++entry) {
        if (strcmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}

int SetAnimationClassLastInfoDirectResource(AnimationClass *anim, AnimResource *res)
{
    float last = res->frames - 1;

    anim->s.f0 = 0;
    anim->s.f4 = 0;
    anim->s.f8 = last;
    anim->s.fC = last;
    anim->s.f18 = 0;
    anim->s.f1C = 1.0f;
    anim->s.f20 = 0;
    anim->s.f24 = 0;
    anim->s.f28 = 1.0f;
    anim->s.f2C = 1.0f;
    ResetAnimeFrameTableInfo(anim->s.table, 0, 0);
    return 1;
}

/* Fills an AnimationDef object from its resource: one entry per source,
 * resolving each source name to a definition by type. Needs
 * -fno-strict-aliasing (config/ee_cflags.json): the Original reloads cls[1]
 * after the stores into the object. */
static void func_0003F860(char **cls, unsigned char *obj, int arg2)
{
    char *w;
    char *def;
    Src *list;
    Src *src;
    Ent *e;
    int n;
    char *res;
    int r;
    int t;
    char *name;
    char *attrName;

    w = 0;
    if (obj[8] == 0x12)
        w = (char *)obj + 0x1C;
    def = *(char **)(cls[0] + 0x20);
    list = *(Src **)(def + 0x10);
    *(int *)(w + 0) = *(int *)(def + 0x14);
    *(Ent **)(w + 0x18) = iosMallocAlign(*(int *)obj, *(int *)(def + 0x14) * 12, 4);
    *(short *)(w + 4) = *(short *)(cls[1] + 0x1C);
    *(short *)(w + 6) = *(short *)(cls[1] + 0x20);
    {
        char *c1 = cls[1];

        *(char **)(w + 0x14) = c1;
        *(int *)(w + 8) = dldCount((int *)(c1 + 0x18));
    }
    *(char **)(w + 0xC) = dldData((int *)(*(char **)(w + 0x14) + 0x18));
    *(char **)(w + 0x10) = dldElement((int *)(*(char **)(w + 0x14) + 0x18));
    e = *(Ent **)(w + 0x18);
    src = list;
    n = *(int *)(def + 0x14);
    res = cls[1];
    while (--n != -1) {
        t = src->type;
        r = 0;
        name = src->name;
        e->type = t;
        e->loop = 0;
        e->b9 = 0;
        e->sA = 0;
        switch (t) {
        case 1:
        case 5:
            r = SearchLayoutObjDefByName(res + 0x28, name);
            if (r != 0)
                break;
            r = SearchScriptLayoutObjDefByName(res + 0x2C, name);
            if (r != 0) {
                r |= 0x40000000;
                break;
            }
            r = SearchLwsOrientObjDefByName(res + 0x30, name);
            if (r != 0)
                r |= 0x80000000;
            break;
        case 2:
        case 45:
            r = get_particle_effect_id_by_name(res + 0x38, name);
            if (r != 0 && is_loop_particle(r) == 1)
                e->loop = 1;
            break;
        case 3:
        case 10:
        case 13:
        case 43:
            r = GetDamageDefByName(res + 0x3C, name);
            break;
        case 44:
        case 46:
            r = SearchJudgeVolumeByName(res + 0x5C, name) + 1;
            break;
        case 4:
        case 47:
        case 48:
            r = get_wind_effect_data(res + 0x40, name);
            if (r != 0 && is_eternal_wind(r))
                e->loop = 1;
            break;
        case 7:
            r = get_camera_lws_animation_parameter_by_name(res + 0x44, name);
            if (r != 0 && is_loop_camera_lws_animation(r))
                e->loop = 1;
            break;
        case 9: {
            int *h = (int *)(res + 0x24);
            int cnt = dldCount(h);
            char **p = (char **)dldData(h);
            while (cnt-- != 0) {
                if (strcmp(*p, name) == 0) {
                    r = (int)p;
                    goto done;
                }
                p = (char **)((char *)p + 0x74);
            }
            r = 0;
            break;
        }
        case 6:
            r = 1;
            break;
        case 29:
            r = GetCollisionDetectEffectWaterOnlyDefByName(res + 0x50, name);
            if (r != 0) {
                *((unsigned char *)e + 0xA) = 1;
                break;
            }
        case 11:
            r = GetAttributeRelationEffectDefByName(&attrName, res + 0x54, name);
            if (r != 0) {
                int i = 0;
                int k = *(int *)(def + 0x14);
                Src *a = list;
                while (--k != -1) {
                    if (strcmp(a->name, attrName) == 0) {
                        *(int *)&e->loop = (*(int *)&e->loop & 0x1FFFF) | (i << 17);
                        break;
                    }
                    i++;
                    a++;
                }
                *(int *)&e->loop |= 0x10000;
                break;
            }
        case 30:
        case 31:
            r = GetAnimationEffectDefByName(res + 0x4C, name);
            break;
        case 12:
            r = GetAnimationEffectDefByName(res + 0x58, name);
            if (r != 0)
                e->loop = 1;
            break;
        case 39:
        case 40:
        case 41:
        case 42:
            r = get_camera_region_resource_id_by_name(res + 0x48, name);
            if (r != 0)
                e->loop = 1;
            break;
        }
    done:
        e->ref = r;
        e++;
        src++;
    }
}

int GetAnimationDefObjLeaveType(int arg0)
{
    return arg0 != 3;
}

char *GetAnimationDefClass(unsigned char *p)
{
    if (p[0x8] != 0x12) {
        return 0;
    }
    return (char *)p + 0x1C;
}

AnimationDefinition *getAnimationDefByName(unsigned int *reference, const char *name)
{
    int count = resourceCount(reference);
    AnimationDefinition *entry = resourceEntries(reference);
    return findDefinition(entry, count, name);
}

void *CreateAnimationDefObj(void *grp, int size, int **res)
{
    void *o = _isysCreateObj(grp, 0x12, 0x38, *(int *)(*(char **)((char *)*res + 0x20) + 0x14) * 12 + size + 0x43, (int)func_0003FF78, 0x10);

    func_0003F860((char **)res, o, (int)grp);
    return o;
}

static void func_0003FF78(void)
{
}

void InitAnimationDefObj(int arg0, int arg1, int arg2)
{
    func_0003F860((char **)arg2, (unsigned char *)arg0, arg1);
}
