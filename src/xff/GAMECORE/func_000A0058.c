#ifdef NONMATCHING
/* 4 diffs with -fno-strict-aliasing (config/ee_cflags.json; 18 without), same length (97 words). Ground-probe ray (func_000A0058 + func_000A0198 tail): updates w+0x7A0 and returns whether the actor is above ground. The ray result must be its own local after L, and the ClipCollisionDirectCallBack/plane check must go through an inline helper, or gcc caches the sp+0x50 address in a saved register (0xD0 frame). Remaining: gcc moves the to.y load above the from/to quadword stores (float vs TImode aliasing) and loads w->0x20 earlier, and tests the plane with bc1f instead of bc1fl. */
typedef int s128 __attribute__((mode(TI)));

typedef struct { char pad[0x40]; s128 pos; } Geo;
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) V8;

extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern void *memset(void *, int, unsigned int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(), int);
extern char *GetGeometryPointerCollisionDB(void *);
extern float *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern char gcGlobalVar[];

static inline int probe(Geo *g, void *from, void *to, s128 *res)
{
    int hit;
    if (ClipCollisionDirectCallBack(g, from, to, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)) {
        if (0.70710665f < GetCollisionDBPlane(GetGeometryPointerCollisionDB(g))[1]) {
            hit = 1;
            *res = g->pos;
        } else
            hit = 0;
    } else
        hit = 0;
    return hit;
}

static int func_000A0058(char *w)
{
    char *l0;
    char *l1;
    int hit;
    struct {
        s128 from;
        s128 to;
        V8 res30;
        V8 a;
    } L;
    Geo g;
    int state = *(int *)(w + 0x274);

    if (state == 0xD)
        return 0;
    if (state == 0xC)
        return 0;
    if (*(int *)(w + 0x40) == 0)
        return 0;
    l0 = GetLayoutClass(isysGetThisSubThread());
    l1 = GetLayoutClass(isysGetThisSubThread());
    memset(&L.a, 0, 0x10);
    L.a.y = *(float *)(w + 0x7A0);
    L.res30 = L.a;
    L.from = L.to = **(s128 **)(l1 + 0x134);
    ((float *)&L.to)[1] -= *(float *)(*(char **)(w + 0x20) + 0xF8);
    hit = probe(&g, &L.from, &L.to, (s128 *)&L.res30);
    if (hit)
        *(float *)(w + 0x7A0) = L.res30.y;
    {
        char *a = *(char **)(w + 0x20);

        if (*(float *)(a + 0xF4) < *(float *)(*(char **)(l0 + 0x134) + 4) - L.res30.y && *(int *)(a + 0x108) != 0)
            return 0;
        return 1;
    }
}
#endif
