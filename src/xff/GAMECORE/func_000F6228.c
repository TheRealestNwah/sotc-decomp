extern char B_001A57E8[];

typedef struct { char *obj; char pad[0x20]; } Item;
static inline Item *findSlot(char *tab, int key)
{
    Item *it = (Item *)tab;
    int i;

    for (i = 0; i < *(int *)(tab + 0x90); i++) {
        if (key == *(int *)(it[i].obj + 0x1C))
            return &it[i];
    }
    return 0;
}

static inline char *getSlot(char *a, int i, unsigned n)
{
    if (i < 0x14 && (unsigned)i < n)
        return a + 0x100 + i * 0x20;
    return 0;
}

static int func_000F6228(char *a)
{
    unsigned n = *(unsigned *)(a + 0x380);
    int i = 0;
    int key;

    if (n != 0) {
        do {
            key = *(int *)(getSlot(a, i, n) + 0x1C);
            if (key >= 0) {
                if (findSlot(B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, key) == 0)
                    return 0;
            }
            i++;
        } while ((unsigned)i < (n = *(unsigned *)(a + 0x380)));
    }
    {
        int k = *(int *)(a + 0x420);
        if (k >= 0) {
            if (findSlot(B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, k) == 0)
                return 0;
        }
    }
    {
        int k = *(int *)(a + 0x84);
        if (k >= 0) {
            if (findSlot(B_001A57E8 + *(int *)(a + 0x3C50) * 0x98, k) == 0)
                return 0;
        }
    }
    return 1;
}
