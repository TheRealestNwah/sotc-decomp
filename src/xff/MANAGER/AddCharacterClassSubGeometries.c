/* Adds every live sub-geometry (node+0x44 >= 0) of a character class whose dld resource matches target. The call arguments are locals assigned before the geom+0x28 lookup, in a fixed order. */
extern int DldSysUndefSymbol;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}
extern int func_00048F90(void *, void *, void *, void *, void *, void *, void *, void *, float, float, float, void *, void *, void *, void *, void *);

void AddCharacterClassSubGeometries(void *a0, void *a1, void *a2, char *cls, void *t0, char *target, float scale)
{
    int n = *(int *)(cls + 0x3FC);
    char *arr;
    int count = 0;
    int i;
    int k;
    char *e;
    char *node;
    float inv;

    e = *(char **)(cls + 0x30C);
    arr = e;
    k = n;
    while (k-- != 0) {
        if (*(int *)(e + 0x44) != -2)
            count++;
        e += 0x80;
    }
    if (count == 0)
        return;
    inv = 1.0f;
    e = arr;
    if (*(int *)(cls + 0x418) != 0)
        inv = 1.0f / (float)count;
    for (i = 0; i < n; i++, e += 0x80) {
        char *geom;
        int *ref;

        if (*(int *)(e + 0x44) < 0)
            continue;
        ref = (int *)(e + 4);
        geom = *(char **)ref;
        if (dldElement((int *)(geom + 8)) != target)
            continue;
        {
            void *flag = (void *)(*(int *)(target + 0xC) & 1);
            void *p304 = (void *)(*(int **)(cls + 0x304))[i];
            float f54;
            void *d;
            void *g358;
            char *cls90;
            char *n60;
            char *n70;

            node = (char *)(i * 0x80 + *(int *)(cls + 0x30C));
            g358 = *(void **)(cls + 0x358);
            cls90 = cls + 0x90;
            n60 = node + 0x60;
            n70 = node + 0x70;
            f54 = *(float *)(node + 0x54);
            d = geom != 0 ? dldElement((int *)(geom + 0x28)) : 0;
            func_00048F90(a0, a1, a2, ref, g358, cls90, t0, geom,
                          scale, inv, f54, d, n60, n70, p304, flag);
        }
    }
}
