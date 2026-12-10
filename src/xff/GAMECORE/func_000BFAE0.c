#ifdef NONMATCHING
/* func_000BFAE0 matches (166 words); its nested func_000BF880 is at 127 diffs,
   same length (152 words). func_000BF880 is a GNU C nested function of this
   one: each call passes the static chain (sp) in v0, func_000BF880 stores it
   at sp+0, and gcc emits it before its parent as in the Original. An earlier
   note reported 0 diffs, but try_compilers left the nested function
   (func_000BF880.0) out of its table (fixed in #4761); the body here
   was the separate func_000BF880.c draft. Differences in the nested body: the
   Original keeps B_0019CD48's hi in s4 and RO_001803B4's in s3 (ours shares
   one), holds scale/rot in f5/f4 for one store block shared by states 1 and 3
   (a goto form of that block scored 129), and saves f20/f21 only. */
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
static const float RO_001803B4[1] = { 0.0f };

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

static void func_000BFAE0(SprList *spr)
{
    int idx;
    Weapon *list;
    int cur;
    int next;
    int prev;
    int i;
    float t;

    /* Stand-in body: the real one is the Parked draft in func_000BF880.c.
       It must write memory, or gcc treats the calls as pure and reschedules
       the loads around them. */
    void func_000BF880(char *obj, int idx, int unused, int val, float t)
    {
        float x = B_0019CD48[idx].x;
        float y = B_0019CD48[idx].y;
        float dt = *(float *)(gcGlobalVar + 0x180) * 3.0f;
        float zero = RO_001803B4[0];
        int c;
        float scale, size, rot;

        if (B_0019CD48[idx].active == 1) {
            scale = B_0019CD48[idx].scale + dt * 0.5f;
            B_0019CD48[idx].scale = scale;
            B_0019CD48[idx].size = B_0019CD48[idx].size + dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            rot = B_0019CD48[idx].rot + dt;
            B_0019CD48[idx].rot = rot;
            if (1.0f <= rot) {
                B_0019CD48[idx].active = 2;
                playerWeaponChangeIconMax(c);
            } else {
                *(float *)(obj + 0x44) = scale;
                *(char *)(obj + 6) = c;
                *(char *)(obj + 7) = 0x80;
                *(float *)(obj + 8) = rot;
                *(float *)(obj + 0x30) = x;
                *(float *)(obj + 0x34) = y;
                *(float *)(obj + 0x40) = scale;
                *(char *)(obj + 4) = c;
                *(char *)(obj + 5) = c;
                *(char *)(obj + 0x4C) = val;
            }
        } else if (B_0019CD48[idx].active == 3) {
            scale = B_0019CD48[idx].scale - dt * 0.5f;
            B_0019CD48[idx].scale = scale;
            B_0019CD48[idx].size = B_0019CD48[idx].size - dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            rot = B_0019CD48[idx].rot - dt;
            B_0019CD48[idx].rot = rot;
            if (rot <= zero) {
                B_0019CD48[idx].active = 0;
            } else {
                *(float *)(obj + 0x44) = scale;
                *(char *)(obj + 6) = c;
                *(char *)(obj + 7) = 0x80;
                *(float *)(obj + 8) = rot;
                *(float *)(obj + 0x30) = x;
                *(float *)(obj + 0x34) = y;
                *(float *)(obj + 0x40) = scale;
                *(char *)(obj + 4) = c;
                *(char *)(obj + 5) = c;
                *(char *)(obj + 0x4C) = val;
            }
        }
        if (B_0019CD48[idx].active == 2) {
            *(char *)(obj + 0x4C) = val;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(char *)(obj + 7) = 0x80;
            *(float *)(obj + 8) = 1.0f;
            *(float *)(obj + 0x40) = 1.0f;
            *(float *)(obj + 0x44) = 1.0f;
            *(char *)(obj + 4) = 0x80;
            *(char *)(obj + 5) = 0x80;
            *(char *)(obj + 6) = 0x80;
        } else if (B_0019CD48[idx].active == 0) {
            *(char *)(obj + 0x4C) = val;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x44) = 0.5f;
            *(char *)(obj + 7) = 0x80;
            *(float *)(obj + 8) = zero;
            *(float *)(obj + 0x40) = zero;
            *(char *)(obj + 4) = 0;
            *(char *)(obj + 5) = 0;
            *(char *)(obj + 6) = 0;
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
            func_000BF880(p, idx, 1, 3, t);
        else if (i == prev)
            func_000BF880(p, idx, 0, i == D_0017B048 ? 2 : 1, t);
        else if (i == next)
            func_000BF880(p, idx, 2, i == D_0017B048 ? 2 : 1, t);
        else
            func_000BF880(p, idx, 3, 1, t);
    }
}
#endif
