/* Matrix variant of AddCharacterClassSubGeometries. Counts the non -2 nodes with a down-counter over a pointer loaded straight from cls+0x30C (the array base is kept as a copy), then calls func_0004A5F8 for each live node whose dld resource equals target, with the per-node arguments read back through cls->nodes[i]. */
extern int DldSysUndefSymbol;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}
extern int func_0004A5F8(void *, void *, void *, void *, void *, void *, void *, void *, float, float, float, void *, void *, int);

void AddCharacterClassSubGeometriesOfMatrix(void *a0, void *a1, char *cls, void *fp, void *t0, void *t1, char *target, float scale)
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
        node = *(char **)(cls + 0x30C) + i * 0x80;
        func_0004A5F8(a0, a1, fp, cls + 0x90, t0, t1, ref, node + 0x60,
                      inv, *(float *)(node + 0x54), scale,
                      node + 0x70, (void *)(*(int **)(cls + 0x304))[i],
                      *(int *)(target + 0xC) & 1);
    }
}
