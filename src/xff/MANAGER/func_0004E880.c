/* 10 diffs (was 28), same length (184 words). An empty asm after the kind-1 ok = 1 (found by tools/sweep.py) gives the Original's movn from a register holding 1 and fixes the layout after it. Applies a character-class "additional motion" table: chara+0x750 points at a dld list (16-byte entries); each entry resolves a run of 0x30-byte condition records (func_0004C898 must accept every record up to the one whose first word is 1), optionally gated by a bit of cls2+0x1C0|0x1C8 chosen by the entry at e+4 (kind 2 forces false, kind 1 and any other kind force true), and when the result is positive requests RequestCharacterClassAdditionMotionChange(chara, resolved e+8). The dld decode uses func_00081D08's DldTable helpers. Left: the loop count and the 0x3FFFF mask swap $s3/$s4 (pins on n or i 53-58, a count-down loop 23), and the first record test is beq instead of beql. */
extern int DldSysUndefSymbol;

typedef struct DldType {
    char pad[0xC];
    int size;
} DldType;

typedef struct DldTable {
    char pad[8];
    DldType *type;
    int count;
    char *data;
} DldTable;

static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}

static inline char *dldElement(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

extern int func_0004C898(void *, void *, void *, void *);
extern void RequestCharacterClassAdditionMotionChange(void *, void *);

#ifdef NONMATCHING
static void func_0004E880(void *a0, char *chara, char *cls2, int flag)
{
    char *tbl = *(char **)(chara + 0x750);
    char *e;
    unsigned long mask;
    int n;
    int i;

    if (tbl == 0)
        return;
    n = dldCount((unsigned int *)(tbl + 4));
    e = dldElement((unsigned int *)(tbl + 4));
    mask = *(unsigned long *)(cls2 + 0x1C0) | *(unsigned long *)(cls2 + 0x1C8);
    for (i = 0; i < n; i++, e += 0x10) {
        char *sub = dldElement((unsigned int *)e);
        int ok;

        while (*(int *)sub != 1) {
            char *a3 = sub;
            sub += 0x30;
            if (func_0004C898(a0, chara, cls2, a3) == 0) {
                ok = 0;
                goto next;
            }
        }
        ok = 1;
    next:
        if (flag != 0) {
            char *p = dldElement((unsigned int *)(e + 4));

            if (p != 0) {
                unsigned long m = mask & (1UL << *(int *)(p + 4));

                switch (*(int *)(p + 8)) {
                case 1:
                default:
                    if (m != 0)
                        ok = 1;
                    __asm__ volatile("");
                    break;
                case 2:
                    if (m != 0)
                        ok = 0;
                    break;
                }
            }
        }
        if (ok > 0)
            RequestCharacterClassAdditionMotionChange(chara, dldElement((unsigned int *)(e + 8)));
    }
}
#endif
