/* MANAGER sprite objects (func_00098A88 .. func_000991E8): an ISys object that draws a list of sprites, and its
   script version. */
#include "port.h"
#include "manager/sprite_obj.h"

extern int sheetFsLanguageCode;
extern char *DldSysUndefSymbol;

extern void *iosMallocAlign(void *, int, int);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern int GetScriptObjWorkSize(void *);
extern void initScriptObj(void *, void *, int);
extern void flushScriptObj(void *);
extern int flushScriptObjImmediate();

extern void *spriteCreateObject(void *, int);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetScale(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteSetPriority(void *, int);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);

static void func_00099118(SpriteObj *obj);
static int func_000991E8(int a, int b, int c, int d);

static inline int *dldResolve(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
}

/*
 * Creates one sprite per definition and applies its position, UVs, colour, scale,
         rotation and blend mode. The empty asm
 * statements force the Original's order of the slot address, the `move a0,
         s1` and the two stores before the x load; the
 * pinned base and offset give its registers for the slot address.
 */
static void func_00098A88(void *heap, int unused, SpriteClass *list, SpriteDef *d)
{
    int i;
    for (i = 0; i < list->count; i++) {
        int *tbl = dldResolve(&d->sym);
        int tex = dldResolve((unsigned int *)tbl + sheetFsLanguageCode - 1)[3];
        int mode;
        void *sp;
        mode = 0;
        if (list->maxLayer < d->layer + 1)
            list->maxLayer = d->layer + 1;
        sp = spriteCreateObject(heap, tex);
        {
            register char **b REGPIN("$3") = list->sprites;
            register int o REGPIN("$2") = i << 2;
            void **slot = (void **)(o + (int)b);
            ASM_BARRIER_VOLATILE("" : : "r"(slot));
            {
                register void *a REGPIN("$4") = sp;
                ASM_BARRIER_VOLATILE("" : "+r"(a));
                *slot = sp;
                d->sprite = sp;
                ASM_BARRIER_VOLATILE("" : : );
                spriteSetPosition(a, d->x, d->y);
            }
        }
        spriteSetTextureCoordinateUV(sp, d->u0, d->v0, d->u1, d->v1);
        spriteSetColor(sp, (unsigned char)(unsigned int)d->r, (unsigned char)(unsigned int)d->g,
                       (unsigned char)(unsigned int)d->b, (unsigned char)(unsigned int)d->a);
        spriteSetScale(sp, d->sx, d->sy);
        spriteSetRotation(sp, d->rotation);
        spriteSetPriority(sp, 1);
        switch (d->blend) {
        case 0: mode = 0; break;
        case 1: mode = 1; break;
        case 2: mode = 2; break;
        case 3: mode = 3; break;
        case 4: mode = 4; break;
        case 5: mode = 5; break;
        case 6: mode = 6; break;
        }
        spriteSetBlendMode(sp, mode, d->b1, d->b2);
        d++;
    }
}

int InitSpriteObj(SpriteObj *obj, SpriteObjDef *def)
{
    void *heap = obj->heap;
    SpriteClass *s = obj->type != SPRITE_OBJ ? 0 : &obj->sprite;
    unsigned int *ref;
    unsigned int offset;
    char *module;
    SpriteDef *sprites;
    float f;

    s->draw = func_00099118;
    s->sprites = iosMallocAlign(heap, def->count * 4, 0x10);
    s->count = def->count;
    s->maxLayer = 0;
    sprites = 0;
    s->x = def->x;
    s->y = def->y;
    s->color = 0xFFFFFF;
    s->offsetX = 0;
    s->offsetY = 0;
    s->x20 = def->x14;
    s->x24 = def->x18;
    s->x2C = def->x20;
    s->x30 = def->x24;
    s->x34 = 0;
    f = def->x28;
    s->x3C = f;
    f += def->x2C;
    s->x40 = f;
    f += def->x30;
    s->x44 = f;
    s->x28 = def->x1C;
    s->x48 = def->x34;
    s->visible = 1;
    s->flushed = 0;
    ref = def->ref;
    offset = *ref & 0x3FFFF;
    module = offset ? *(char **)((char *)ref - offset) : 0;
    if (module && module != DldSysUndefSymbol)
        sprites = *(SpriteDef **)(module + 0x10);
    func_00098A88(heap, obj, s, sprites);
    return 1;
}

void *GetSpriteClass(SpriteObj *obj)
{
    if (obj->type != SPRITE_OBJ)
        return 0;
    return &obj->sprite;
}

int FlushSpriteObj(SpriteObj *obj)
{
    SpriteClass *s = obj->type == SPRITE_OBJ ? &obj->sprite : 0;

    s->visible = 0;
    if (s->flushed == 0)
        s->flushed = 1;
    return 0;
}

void DeleteScriptSpriteObj(SpriteObj *obj)
{
    SpriteClass *s = obj->type != SPRITE_OBJ ? 0 : &obj->sprite;
    char *script = obj->type != SPRITE_OBJ ? 0 : obj->script;

    s->visible = 0;
    if (s->flushed == 0)
        s->flushed = 1;
    flushScriptObj(obj);
    if (*(void (**)(SpriteObj *))(script + 0xCC) != 0)
        (*(void (**)(SpriteObj *))(script + 0xCC))(obj);
}

void *GetScriptSpriteClass(SpriteObj *obj)
{
    if (obj->type != SPRITE_OBJ)
        return 0;
    return obj->script;
}

int GetSpriteObjWorkSize(SpriteObjDef *def)
{
    return def->count * 0x87 + 0x33;
}

int GetScriptSpriteObjWorkSize(SpriteObjDef *def)
{
    int n = def->count * 0x87 + 0x43;

    return n + GetScriptObjWorkSize(def->script);
}

SpriteObj *CreateScriptSpriteObj(void *heap, int extra, SpriteObjDef *def)
{
    int *script = def->script;
    int work = def->count * 0x87;
    int scriptWork = GetScriptObjWorkSize(script);
    SpriteObj *obj;

    work += 0x43;
    work += scriptWork;
    obj = _isysCreateObj(heap, SPRITE_OBJ, 0xF0, extra + work, (int)DeleteScriptSpriteObj, 16);
    if (obj) {
        char *cls;

        isysSetObjImmediateDeleteFunc(obj, (int)func_000991E8);
        InitSpriteObj(obj, def);
        initScriptObj(obj, script, (int)obj->heap);
        cls = obj->type != SPRITE_OBJ ? 0 : obj->script;
        *(int *)(cls + 0xCC) = def->deleteFunc;
    }
    return obj;
}

void ExecScriptSpriteObj(void)
{
}

static void func_00099118(SpriteObj *obj)
{
    SpriteClass *s = 0;
    int layer;
    int i;

    if (obj->type == SPRITE_OBJ)
        s = &obj->sprite;
    if (s->visible == 0)
        return;
    for (layer = 1; layer < 4; layer++) {
        for (i = 0; i < s->count; i++) {
            char *sprite = s->sprites[i];
            if (*(unsigned char *)(sprite + 0x4C) == layer)
                spriteDrawSprite(sprite, s->color, s->x + s->offsetX, 
                                 s->y + s->offsetY, s->x20, s->x24, s->x28, s->x30, s->x48, -1);
        }
    }
}

static int func_000991E8(int a, int b, int c, int d)
{
#ifdef TARGET_PC
    ((void (*)(int))flushScriptObjImmediate)(a);
    return 0;
#else
    return flushScriptObjImmediate(a, b, c, d);
#endif
}
