/* Selecting an omake flag clears every flag in the same exclusive class (the
   lists D_0017A038 / D_0017A040 / D_0017A048 from the RO_0017CB00 pointer
   table, null terminated, template: findCls in _omakeSelectFlagCls.c) and then
   sets the new bit in B_00184782. The bit helpers take the array as a
   parameter: inlining substitutes the constant address into the indexed add,
   so neither gcse nor loop hoists it and each site gets its own indexed la. */
extern unsigned char D_0017A038[];
extern unsigned char D_0017A040[];
extern unsigned char D_0017A048[];
extern unsigned char B_00184782[];

static inline unsigned char *findCls(int i)
{
    unsigned char *tbl[4] = { D_0017A038, D_0017A040, D_0017A048, 0 };
    unsigned char **p = tbl;
    unsigned char *list;
    int j;

    for (list = *p; list != 0; list = *++p) {
        for (j = 0; list[j] != 0; j++) {
            if (i == list[j])
                return list;
        }
    }
    return 0;
}

static inline void bitClr(unsigned char *a, int i)
{
    a[i / 8] &= ~(1 << (i & 7));
}

static inline void bitSet(unsigned char *a, int i)
{
    a[i / 8] |= 1 << (i & 7);
}

void _omakeSelectFlagSet(int n)
{
    unsigned char *found = findCls(n);
    int j;

    if (found != 0) {
        for (j = 0; found[j] != 0; j++)
            bitClr(B_00184782, found[j]);
    }
    bitSet(B_00184782, n);
}
