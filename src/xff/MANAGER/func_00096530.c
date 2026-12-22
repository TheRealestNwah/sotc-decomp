/* parked: func_00096530 2 diffs, entrySyncAnim 12 (reg alloc), sheetMgrNopSegmentIndex 37 (lui hoist) */
#ifdef NONMATCHING
/* Parked: 2 diffs (was 18: $8 reserved across the outer loop, the second reference read non-volatile, the sentinel address and mask hoisted by hand; left: ori t4 before addiu t5 in the loop setup). Earlier notes at 18 (was 31): Sums the sizes of the dld table: 0x77 per outer entry, 0x4F per inner entry, 0x4B per inner entry with a non-negative +0x14 field, plus 0x40. The inner loop resolves both +0x68/+0x6C references and discards the results; touchRef pins the reference to $v1, the offset and address to $v0 and the result to $v1, and feeds it to an empty asm, which reproduces the Original's inner loop exactly. The outer pointer is a copy of the table pointer (a2 -> a3) and valid is pinned to $t2. Remaining: total, the outer count, the 0x3FFFF mask and the DldSysUndefSymbol address sit one t-register lower than the Original's t1/t3/t4/t5, and beq+nop instead of beql on the DldSysUndefSymbol test. */
extern void *DldSysUndefSymbol;

static inline char *refModule(unsigned int *reference)
{
    unsigned int offset = *(volatile unsigned int *)reference & 0x3FFFF;

    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline void touchRef(unsigned int *reference)
{
    register unsigned int *r __asm__("$3") = reference;
    register unsigned int off __asm__("$2") = *(volatile unsigned int *)r & 0x3FFFF;
    register char *m __asm__("$3");

    if (off) {
        register char **ad __asm__("$2") = (char **)((char *)r - off);
        m = *ad;
    } else {
        m = 0;
    }
    __asm__ __volatile__("" :: "r"(m));
}

static inline char *moduleData(unsigned int *reference)
{
    char *module = refModule(reference);

    if (module && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10);
    return 0;
}

static inline char *refModule3(unsigned int *reference, unsigned int mask)
{
    unsigned int offset = *(volatile unsigned int *)reference & mask;

    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline char *refModule4(unsigned int *reference, unsigned int mask)
{
    unsigned int offset = *(unsigned int *)reference & mask;

    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline char *moduleData2(unsigned int *reference, void **undef, unsigned int mask)
{
    char *module = refModule3(reference, mask);

    if (module && module != *undef) {
        __asm__("");
        return *(char **)(module + 0x10);
    }
    return 0;
}

static inline int moduleCount(unsigned int *reference)
{
    char *module = refModule(reference);

    if (module && module != DldSysUndefSymbol)
        return *(int *)(module + 0xC);
    return 0;
}

static inline char *refModule2(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline int moduleCount2(unsigned int *reference, void **undef, unsigned int mask)
{
    char *module = refModule4(reference, mask);

    if (module && module != *undef)
        return *(int *)(module + 0xC);
    return 0;
}

static int func_00096530(char *self)
{
    unsigned int *ref = *(unsigned int **)(self + 8);
    unsigned int *data = (unsigned int *)moduleData(ref);
    unsigned int *outer;
    int count = moduleCount(ref);
    int total = count * 0x77;

    if (count > 0) {
        int i;
        register int spare __asm__("$8");
        void **undef;
        unsigned int mask;

        __asm__("" : "=r"(spare));
        outer = data;
        i = count;
        undef = &DldSysUndefSymbol;
        mask = 0x3FFFF;
        do {
            char *e = moduleData2(outer, undef, mask);
            register int valid asm("$10") = 0;
            int n = moduleCount2(outer, undef, mask);

            total += n * 0x4F;
            if (n > 0) {
                int j = n;
                do {
                    *(int *)(e + 0xC) = 0;
                    if (*(int *)(e + 0x14) >= 0) {
                        touchRef((unsigned int *)(e + 0x68));
                         touchRef((unsigned int *)(e + 0x6C)); 
                        valid++;
                    }
                    e += 0x80;
                } while (--j);
            }
            total += valid * 0x4B;
            outer += 6;
        } while (--i);
        __asm__("" : : "r"(spare));
    }
    return total + 0x40;
}
#endif
