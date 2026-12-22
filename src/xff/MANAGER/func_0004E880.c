/* Applies a character class "additional motion" table: chara+0x750 points at a dld list (16-byte
   entries). Each entry resolves a run of 0x30-byte condition records (func_0004C898 must accept every
   record up to the one whose first word is 1), optionally gated by a bit of cls2+0x1C0|0x1C8 chosen
   by the entry at e+4 (kind 2 forces false, any other kind true), and when the result is positive
   requests RequestCharacterClassAdditionMotionChange(chara, resolved e+8). The dld offset mask is
   pinned as in the Original, and `live` only marks $a2 as used so the first record test gets its
   branch-likely form. */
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

static inline char *dldElementM(unsigned int *h, unsigned int mk)
{
    unsigned int off = *h & mk;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

extern int func_0004C898(void *, void *, void *, void *);
extern void RequestCharacterClassAdditionMotionChange(void *, void *);

static void func_0004E880(void *a0, char *chara, char *cls2, int flag)
{
    char *tbl = *(char **)(chara + 0x750);
    char *e;
    unsigned long mask;
    int n;
    int i;
    register unsigned int offsetMask __asm__("$19");

    if (tbl == 0)
        return;
    n = dldCount((unsigned int *)(tbl + 4));
    e = dldElement((unsigned int *)(tbl + 4));
    mask = *(unsigned long *)(cls2 + 0x1C0) | *(unsigned long *)(cls2 + 0x1C8);
    if (n > 0) {
        offsetMask = 0x3FFFF;
        i = n;
        do {
            char *sub = dldElementM((unsigned int *)e, offsetMask);
            register int live __asm__("$6");
            int ok;
            int word;

            word = *(int *)sub;
            __asm__("" : "+r"(word), "=r"(live));
            if (word != 1) {
                __asm__("" : "+r"(sub) : "r"(live));
                do {
                    char *a3 = sub;
                    sub += 0x30;
                    if (func_0004C898(a0, chara, cls2, a3) == 0) {
                        ok = 0;
                        goto next;
                    }
                } while (*(int *)sub != 1);
            }
            ok = 1;
        next:
            if (flag != 0) {
                char *p = dldElementM((unsigned int *)(e + 4), offsetMask);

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
                RequestCharacterClassAdditionMotionChange(chara, dldElementM((unsigned int *)(e + 8), offsetMask));
        } while (e += 0x10, --i);
    }
}
