/* Matched: func_000BED28 (536 words), func_000BF880 (152), func_000BFAE0 (166)
   and func_000BFD78 (493), in Original order; one file so the tables, the
   0.0f constant and the two jump tables land where the Original has them.
   Needs -fno-strict-aliasing.

   func_000BED28 and func_000BFD78 draw the player and boss life bars: 11
   table-driven sprites each. The two index lists and the vertex buffer share
   one stack slot (union u). The second sign of the final compare is laid out
   with gotos, and the empty asm keeps gcc from turning it into a conditional
   move. In func_000BED28 the table address goes through `base` early, which
   is what puts rate in $f22.

   func_000BF880 is a GNU C nested function of func_000BFAE0: each call passes
   the static chain (sp) in v0, func_000BF880 stores it at sp+0, and gcc emits
   it before its parent as in the Original. In the nested body the three store
   blocks (animating, full, hidden) are the same statements in the same order,
   fed by the scale/c/rot variables; states 1 and 3 share one copy through
   goto. The sprite values are updated in place (+=, -=) and then read back
   into the variables, which keeps the Original's mov.s copies. */
typedef struct {
    float f[18];
    unsigned long pad : 49;
    unsigned long a : 2;
    unsigned long b : 2;
    unsigned long rest : 11;
} Spr;

typedef struct {
    char pad0[0x24];
    float sx;
    float sy;
    float u;
    float v;
    float w;
    float h;
} Tex;

typedef struct {
    Tex *tex;
    int pad4[3];
    float fade;
    int pad14[2];
} Parts;

typedef struct {
    int pad0;
    Parts *parts;
    int pad8;
    float alpha;
    char pad10[0x20];
    int f30;
} Layout;

typedef struct {
    int idx;
    int f4;
    int kind;
    void (*draw)(Spr *, float *, int, float, float);
    int f10;
    unsigned int mode;
    int f18;
} Ent;

typedef struct {
    float cur;
    float from;
    float pos;
    float speed;
} Gauge;

extern char rootPtn[];
extern float D_0017B064;
extern Gauge D_0017B050;
extern Gauge D_0017B030;
extern float B_0019CD44;
extern struct { char pad[0x14]; float f14; char pad18[0x1C]; float f34; } B_0019CCD0;
extern float getPlayerMaxHp(void);
extern float iosGetSinf(float);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void SpriteMenuSetSpriteObjectParam(void *, void *);
extern void spriteSetFade(void *, float);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetTextureCoordinateSTFromUV(void *, float, float, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);
extern void spriteDrawSpriteUV2(Spr *, float *, int, float, float);
extern void spriteDrawSpriteST2(Spr *, float *, int, float, float);
extern int getDrawScreenHeight(void);


typedef struct { Ent e[11]; } Tbl;
typedef struct { int a[3]; } L3;
typedef struct { int a[2]; } L2;

static inline float sign(float v)
{
    if (v < 0.0f)
        return -1.0f;
    if (0.0f < v)
        return 1.0f;
    return 0.0f;
}

#define tbl t_.e
#define vv u.vf

static const Tbl RO_00180250 = { {
    { 0, 5, 1, spriteDrawSpriteST2, 1, 3, 1 },
    { 1, 4, 0, spriteDrawSpriteUV2, 1, 1, 1 },
    { 2, 4, 2, spriteDrawSpriteUV2, 1, 1, 1 },
    { 3, 5, 3, spriteDrawSpriteUV2, 0, 1, 0 },
    { 4, 5, 4, spriteDrawSpriteUV2, 0, 1, 0 },
    { 7, 5, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 6, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 5, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 10, 5, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 9, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 8, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
} };
static const L3 RO_00180388 = { { 7, 0, 10 } };
static const L2 RO_00180398 = { { 3, 4 } };


static void func_000BED28(Layout *self, float t)
{
    Tbl t_ = RO_00180250;
    float ox;
    Spr *spr;
    unsigned int i;
    union { L3 l3; L2 l2; int list[4]; float vf[4]; } u;
    float ext;
    float rate;
    float pulse;
    float k;
    int base;

    i = 0;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        Parts *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    rate = getPlayerMaxHp() / 100.0f;
    ext = (float)(int)(ox * (rate - 1.0f));
    base = (int)tbl;
    k = (0.5f - D_0017B030.pos) + (0.5f - D_0017B030.pos);
    rate = (ext + ox) / ox;
    if (k <= 0.0f) {
        pulse = 1.0f;
    } else {
        k = t * 3.1415927f * 30.0f / ((1.0f - k) * 10.0f + k * 3.0f);
        B_0019CD44 += k;
        pulse = (iosGetSinf(B_0019CD44) + 1.0f) * 0.5f * 5.0f + 1.0f;
    }
    self->f30 = 0;
    {
        u.l3 = RO_00180388;
        for (i = 0; i < 3; i++) {
            Spr *s = &spr[u.list[i]];
            Tex *o = self->parts[u.list[i]].tex;
            s->a = 0;
            s->b = 2;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180398;
        {
            float len[2] = { D_0017B030.pos, D_0017B030.cur };

            for (i = 0; i < 2; i++) {
                Spr *s = &spr[u.list[i]];
                Tex *o = self->parts[u.list[i]].tex;
                float d = o->w * (1.0f - len[i]);
                spriteSetTextureCoordinateUV(s, o->u + d, o->v, o->w - d, o->h);
            }
        }
    }
    for (i = 0; i < 11; i++) {
        Spr *s = &spr[tbl[i].idx];
        Tex *o = self->parts[tbl[i].idx].tex;

        switch (tbl[i].kind) {
        case 0:
            vv[0] = s->f[12] - o->w * 0.5f;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 1:
            vv[0] = s->f[12] - o->w * 0.5f - ext;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 2:
            vv[0] = s->f[12] - o->w * 0.5f - ext;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f - ext;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 3: {
            float w;
            w = ext + o->w * o->sx;
            w -= w * D_0017B030.pos;
            vv[0] = s->f[12] - ext + w;
            vv[1] = s->f[13] - o->h * 0.5f * o->sy;
            vv[2] = s->f[12] + o->w * o->sx;
            vv[3] = s->f[13] + o->h * 0.5f * o->sy;
            break;
        }
        case 4: {
            float w;
            w = ext + o->w * o->sx;
            w -= w * D_0017B030.cur;
            vv[0] = s->f[12] - ext + w;
            vv[1] = s->f[13] - o->h * 0.5f * o->sy;
            vv[2] = s->f[12] + o->w * o->sx;
            vv[3] = s->f[13] + o->h * 0.5f * o->sy;
            break;
        }
        }
        vv[1] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        vv[3] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        {
            Ent *e = (Ent *)((int)(i * 28) + base);
            float p;

            s->a = tbl[i].mode;
            s->b = 1;
            p = tbl[i].f18 != 0 ? pulse : 1.0f;
            e->draw(s, vv, tbl[i].mode, p, self->alpha * B_0019CCD0.f14);
        }
    }
    iosFree(spr);
    D_0017B030.pos += (D_0017B030.cur - D_0017B030.from) * D_0017B030.speed * t * 30.0f;
    {
        float a = sign(D_0017B030.cur - D_0017B030.pos);
        float d = D_0017B030.cur - D_0017B030.from;
        float b;

        if (d < 0.0f) {
            b = -1.0f;
            __asm__("");
            goto cmp;
        }
        if (!(0.0f < d))
            goto zero;
        b = 1.0f;
    cmp:
        if (a != b)
            goto set;
        return;
    zero:
        if (a == 0.0f)
            return;
    set:
        D_0017B030.speed = 0.0f;
        D_0017B030.pos = D_0017B030.cur;
        D_0017B030.from = D_0017B030.cur;
    }
}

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
static const float RO_001803B4; /* defined after its users so gcc loads it instead of folding it */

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

static const float RO_001803B4 = 0.0f;
static const Tbl RO_001803B8 = { {
    { 0, 4, 0, spriteDrawSpriteUV2, 1, 1, 0 },
    { 1, 4, 2, spriteDrawSpriteUV2, 1, 1, 0 },
    { 2, 3, 1, spriteDrawSpriteST2, 1, 3, 0 },
    { 3, 3, 3, spriteDrawSpriteUV2, 0, 1, 0 },
    { 4, 3, 4, spriteDrawSpriteUV2, 0, 1, 0 },
    { 5, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 6, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 7, 3, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 9, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 8, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 10, 3, 1, spriteDrawSpriteST2, 0, 3, 0 },
} };
static const L3 RO_001804F0 = { { 7, 2, 10 } };
static const L2 RO_00180500 = { { 4, 3 } };


static void func_000BFD78(Layout *self, float t)
{
    Tbl t_ = RO_001803B8;
    float rate;
    float ox;
    Spr *spr;
    unsigned int i;
    union { L3 l3; L2 l2; int list[4]; float vf[4]; } u;

    i = 0;
    rate = D_0017B064;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        Parts *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    self->f30 = 0;
    {
        u.l3 = RO_001804F0;
        for (i = 0; i < 3; i++) {
            Spr *s = &spr[u.list[i]];
            Tex *o = self->parts[u.list[i]].tex;
            s->a = 0;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180500;
        {
            float len[2] = { D_0017B050.cur, D_0017B050.pos };

            for (i = 0; i < 2; i++) {
                Spr *s = &spr[u.list[i]];
                Tex *o = self->parts[u.list[i]].tex;
                spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
                spriteSetTextureCoordinateUV(s, o->u, o->v, o->w * len[i], o->h);
            }
        }
    }
    if (0.0f <= B_0019CCD0.f34) {
        for (i = 0; i < 11; i++) {
            Spr *s = &spr[tbl[i].idx];
            Tex *o = self->parts[tbl[i].idx].tex;

            switch (tbl[i].kind) {
            case 0:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f + ox;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f + ox;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 1:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f + ox;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 2:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 3: {
                float w;
                w = ox + o->w * o->sx;
                vv[0] = s->f[12];
                vv[1] = s->f[13] - o->h * 0.5f * o->sy;
                w -= w * D_0017B050.pos;
                vv[2] = s->f[12] + ox + o->w * o->sx - w;
                vv[3] = s->f[13] + o->h * 0.5f * o->sy;
                break;
            }
            case 4: {
                float w;
                w = ox + o->w * o->sx;
                vv[0] = s->f[12];
                vv[1] = s->f[13] - o->h * 0.5f * o->sy;
                w -= w * D_0017B050.cur;
                vv[2] = s->f[12] + ox + o->w * o->sx - w;
                vv[3] = s->f[13] + o->h * 0.5f * o->sy;
                break;
            }
            }
            vv[1] += (float)((0x1C0 - getDrawScreenHeight()) >> 1);
            vv[3] += (float)((0x1C0 - getDrawScreenHeight()) >> 1);
            s->a = tbl[i].mode;
            s->b = 1;
            (tbl + i)->draw(s, vv, tbl[i].mode, 1.0f, self->alpha * B_0019CCD0.f34);
        }
    }
    iosFree(spr);
    D_0017B050.pos += (D_0017B050.cur - D_0017B050.from) * D_0017B050.speed * t * 30.0f;
    {
        float a = sign(D_0017B050.cur - D_0017B050.pos);
        float d = D_0017B050.cur - D_0017B050.from;
        float b;

        if (d < 0.0f) {
            b = -1.0f;
            __asm__("");
            goto cmp;
        }
        if (!(0.0f < d))
            goto zero;
        b = 1.0f;
    cmp:
        if (a != b)
            goto set;
        return;
    zero:
        if (a == 0.0f)
            return;
    set:
        D_0017B050.speed = 0.0f;
        D_0017B050.pos = D_0017B050.cur;
        D_0017B050.from = D_0017B050.cur;
    }
}
