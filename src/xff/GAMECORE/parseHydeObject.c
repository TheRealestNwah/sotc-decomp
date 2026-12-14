/* Parked: 21 differing words, same size (178 words). Sets the hide flags of layout object id
   (and, recursively, its linked children) when it is in the handle table tbl: mask 7 sets
   b4, otherwise bits 0-2 of mask select b5, b7 and b6; the cloth switch follows b4/b7.
   The mask bit is tested against a separate `one` variable that stays live into case 2 (from
   the permuter, 31 -> 21). Remaining: tbl and the bit-field shift swap $fp/$s7, findHyde's
   result lands in $v1 (Original $v0), and the mask 7 cloth test keeps the byte truncation
   of `a` where the Original tests g & 0x10 directly (plain int/long forms are far worse). */
#ifdef NONMATCHING
extern int *DldSysUndefSymbol;
extern char *GetLayoutClass(int);
extern void *GetTwoWayLinkNext(void *);
extern int GetTwoWayLinkData(void *);
extern void SetClothAccessSwitch_SystemSetting(int, int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int findHyde(int id, unsigned int *tbl, int n)
{
    while (n-- != 0) {
        char *p = dldResolve(tbl);
        tbl += 2;
        if (p != 0 && *(int *)(p + 8) == id)
            return 1;
    }
    return 0;
}

typedef struct {
    unsigned long pad : 4;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
} HydeFlags;
#define HF(lay) ((HydeFlags *)(*(char **)((lay) + 0x144) + 0x260))

void parseHydeObject(int id, unsigned int *tbl, int n, int on, unsigned int mask)
{
    char *lay = GetLayoutClass(id);
    int i;
    unsigned int one;

    if (lay == 0)
        return;
    if (findHyde(id, tbl, n) && *(char **)(lay + 0x144) != 0) {
        if (mask == 7) {
            HF(lay)->b4 = on;
            __asm__ __volatile__("" ::: "memory");
            if (*(int *)(lay + 0x180) != 0) {
                unsigned long g = *(unsigned long *)(*(char **)(lay + 0x144) + 0x260);
                char a = g & 0x10;
                if (a || !(g & 0x80))
                    SetClothAccessSwitch_SystemSetting(*(int *)(lay + 0x178), on == 0);
            }
        } else {
            for (i = 0; i < 3; i++) {
                if ((mask >> i) & (one = 1)) {
                    switch (i) {
                    case 0:
                        HF(lay)->b5 = on;
                        break;
                    case 1:
                        HF(lay)->b7 = on;
                        __asm__ __volatile__("" ::: "memory");
                        if (*(int *)(lay + 0x180) != 0) {
                            unsigned long g = *(unsigned long *)(*(char **)(lay + 0x144) + 0x260);
                            if (g & 0x80)
                                SetClothAccessSwitch_SystemSetting(*(int *)(lay + 0x178), on == 0);
                            else if (!(g & 0x10))
                                SetClothAccessSwitch_SystemSetting(*(int *)(lay + 0x178), on == 0);
                        }
                        break;
                    case 2:
                        HF(lay)->b6 = on;
                        if (one) {
                        }
                        break;
                    }
                }
            }
        }
    }
next:
    for (lay = GetTwoWayLinkNext(lay + 0x10C); lay != 0; lay = GetTwoWayLinkNext(lay))
        parseHydeObject(GetTwoWayLinkData(lay), tbl, n, on, mask);
}
#endif
