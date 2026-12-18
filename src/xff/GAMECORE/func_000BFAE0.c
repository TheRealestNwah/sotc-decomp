/* Matched: func_000BFAE0 (166 words) and its nested func_000BF880 (152 words).
   func_000BF880 is a GNU C nested function of this one: each call passes the
   static chain (sp) in v0, func_000BF880 stores it at sp+0, and gcc emits it
   before its parent as in the Original. In the nested body the three store
   blocks (animating, full, hidden) are the same statements in the same order,
   fed by the scale/c/rot variables; states 1 and 3 share one copy through
   goto. The sprite values are updated in place (+=, -=) and then read back
   into the variables, which keeps the Original's mov.s copies. */
typedef struct {
    int name;
    int flag;
    int h;
    char pad[0x10];
} Weapon;

typedef struct {
    char pad[0x10];
    Weapon *list;
} WeaponList;

typedef struct {
    int active;
    float x;
    float y;
    float scale;
    float size;
    float rot;
    int visible;
    float alpha;
} WeaponSprite;

typedef struct {
    int a;
    int b;
    union {
        void *p;
        float f;
    } u;
} Item;

typedef struct {
    Item **items;
    int n;
} SprList;

extern int DldSysUndefSymbol;
extern char gcGlobalVar[];
extern WeaponList SH_WeaponListDEFAULT;
extern WeaponSprite B_0019CD48[9];
extern int D_0017B044;
extern int D_0017B048;
extern int _omakeSelectFlagChk(int);
extern void playerWeaponChangeIconMax(int);
extern const float RO_001803B4;

#define GC_TIME (((struct { char pad[0x178]; float f; } *)gcGlobalVar)->f)

static inline int *dldTable(int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int dldElem(int *h)
{
    int *t = dldTable(h);
    return t != 0 && t != (int *)DldSysUndefSymbol ? t[4] + ((*(unsigned *)h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void setRGBA(unsigned char *o, int r, int g, int b, int a)
{
    o[4] = r;
    o[5] = g;
    o[6] = b;
    o[7] = a;
}

static void func_000BFAE0(SprList *spr)
{
    int idx;
    Weapon *list;
    int cur;
    int next;
    int prev;
    int i;
    float t;

    void func_000BF880(unsigned char *obj, int idx, int unused, int val, float t)
    {
        float x = B_0019CD48[idx].x;
        float y = B_0019CD48[idx].y;
        float dt = *(float *)(gcGlobalVar + 0x180) * 3.0f;
        float zero = RO_001803B4;
        int c;
        float scale, rot;

        if (B_0019CD48[idx].active == 1) {
            B_0019CD48[idx].scale += dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size += dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot += dt;
            rot = B_0019CD48[idx].rot;
            if (1.0f <= rot) {
                B_0019CD48[idx].active = 2;
                playerWeaponChangeIconMax(c);
                goto done;
            }
        } else if (B_0019CD48[idx].active == 3) {
            B_0019CD48[idx].scale -= dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size -= dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot -= dt;
            rot = B_0019CD48[idx].rot;
            if (rot <= zero) {
                B_0019CD48[idx].active = 0;
                goto done;
            }
        } else
            goto done;
        *(float *)(obj + 0x30) = x;
        *(float *)(obj + 0x34) = y;
        *(float *)(obj + 0x40) = scale;
        *(float *)(obj + 0x44) = scale;
        setRGBA(obj, c, c, c, 0x80);
        *(float *)(obj + 8) = rot;
        *(obj + 0x4C) = val;
    done:
        if (B_0019CD48[idx].active == 2) {
            c = 0x80;
            rot = 1.0f;
            scale = 1.0f;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        } else if (B_0019CD48[idx].active == 0) {
            scale = 0.5f;
            rot = RO_001803B4;
            c = 0;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        }
    }

    cur = D_0017B044 + 1;
    list = (DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0)->list;
    for (i = 0; i < spr->n; i++)
        spr->items[i]->u.p = 0;
    spr->items[0]->u.f = 1.0f;
    if ((unsigned)(cur - 1) >= 9)
        return;

    next = cur;
    for (;;) {
        next++;
        if (next >= 10)
            next = 1;
        if (next == cur)
            break;
        if (_omakeSelectFlagChk(list[next].flag))
            break;
    }
    if (next == cur)
        next = -1;

    prev = cur;
    for (;;) {
        prev--;
        if (prev <= 0)
            prev = 9;
        if (prev == cur || prev == next)
            break;
        if (_omakeSelectFlagChk(list[prev].flag))
            break;
    }
    if (prev == cur || prev == next)
        prev = -1;

    for (i = 1; i < 10; i++) {
        int *o = (int *)dldElem(&list[i].h);
        void *p;
        idx = i - 1;
        p = (void *)o[0x14];
        t = GC_TIME - B_0019CD48[idx].alpha;
        if (t > 1.0f)
            t = 1.0f;
        if (i == cur)
            func_000BF880((unsigned char *)p, idx, 1, 3, t);
        else if (i == prev)
            func_000BF880((unsigned char *)p, idx, 0, i == D_0017B048 ? 2 : 1, t);
        else if (i == next)
            func_000BF880((unsigned char *)p, idx, 2, i == D_0017B048 ? 2 : 1, t);
        else
            func_000BF880((unsigned char *)p, idx, 3, 1, t);
    }
}
