/* Whether the ground under an object has given collision attributes. */

extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);

int IsColStatus(void *o, unsigned long mask, unsigned long val)
{
    if (o != 0) {
        char *l = GetLayoutClass(o);
        char *c = GetCharacterClass(o);
        if (*(int *)(l + 0x124) != 0 && (*(unsigned long *)(c + 0x690) & mask) == val)
            return 1;
    }
    return 0;
}

int IsColStatusCUP(void *o, long m1, long m2)
{
    if (o != 0) {
        char *lc = GetLayoutClass(o);
        char *cc = GetCharacterClass(o);
        if (*(int *)(lc + 0x124) != 0 && (*(long *)(cc + 0x690) & m1 & m2) != 0) return 1;
    }
    return 0;
}
