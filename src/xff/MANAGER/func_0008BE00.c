/* The idx < 0 path calls the direct-resource reader with the incoming rate and
   delta; the other paths use opaque copies pinned to $f3/$f2, so the two
   direct calls share only the jal, as in the Original. */
extern int DldSysUndefSymbol;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}
extern void GetAnimationClassCurrentInfoDirectResource(void *, void *, float, float);
extern void GetAnimationClassCurrentInfoWithOutsideLimit(void *, int, float, float);
extern void ResetAnimeFrameTableInfo(void *, void *, int);
extern void ExecAnimeTableInfo(void *, void *, float);

static inline char *GetObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return (char *)obj + 0x20;
    }
    return 0;
}

static void func_0008BE00(unsigned char *obj, float rate, float delta)
{
    char *w = GetObjWork(obj, 0xD);
    int idx = *(signed char *)(w + 0x366);
    char *anim = w + 0x2E0;
    int *list = *(int **)(w + 0x328);
    char *res = *(char **)(w + 0x334);
    int cnt;
    register float r asm("$f3") = rate;
    register float d asm("$f2") = delta;

    __asm__("" : "+f"(r), "+f"(d));
    if (idx < 0) {
        GetAnimationClassCurrentInfoDirectResource(anim, res, rate, delta);
    } else {
        float f = -1.0f;
        int i = idx + 1;
        if (i < list[2])
            f = ((float *)list[3])[i];
        if (f < 0.0f || (float)(*(short *)(res + 4) - 1) <= f) {
            GetAnimationClassCurrentInfoDirectResource(anim, res, r, d);
        } else {
            GetAnimationClassCurrentInfoWithOutsideLimit(anim, (int)f, r, d);
        }
    }
    if (*(int *)(anim + 0x20) != 0)
        ResetAnimeFrameTableInfo(anim + 0x30, dldElement((int *)(*(char **)(w + 0x32C) + 0xC)), 0);
    else
        ExecAnimeTableInfo(anim + 0x30, obj, *(float *)(anim + 8) * *(float *)(anim + 0x2C));
    cnt = *(int *)(w + 0x340);
    if (cnt != -1)
        *(int *)(w + 0x340) = cnt + 1;
}
