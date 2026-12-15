typedef struct Blk {
    unsigned int size;
    int pad4[4];
    unsigned int prev : 24;
    unsigned int flag : 8;
    int pad18;
    struct Blk *next;
} Blk;
typedef struct {
    Blk *head;
    Blk *tail;
} Bucket;

extern unsigned char rootPtn[];
extern signed char D_00040650[];

/* Size class of a free block. The large path's for (;;) around the shift loop keeps the
   loop-exit barrier inside a loop, so loop.c moves the caller's append block behind the
   c = 0xC jump as in the Original; s is pinned to $a0 for the Original's copy of sz. */
static inline int getClass(int sz) {
    if (sz <= 0x400) {
        int c;
        if (sz <= 0x80) {
            return D_00040650[sz];
        }
        c = sz <= 0xC0 ? 8 : sz <= 0x100 ? 9 : sz <= 0x200 ? 10 : 11;
        return c;
    }
    {
        int c;
        register int s asm("$4") = sz;
        int v = s >> 10;
        if (!(v & 0xFF00)) {
            c = 0xC;
        } else {
            v = s >> 18;
            c = 0x14;
        }
        for (;;) {
            while ((v >>= 1) != 0)
                c++;
            return c;
        }
    }
}

static void func_00001260(Blk *b, Bucket *tbl, unsigned int n, void *ptn) {
    int sz = (b->size & 0xFFFFFF) << 2;
    unsigned int idx;
    int cls;
    Blk *p;

    if (ptn == rootPtn) {
        cls = getClass(sz);
    } else {
        unsigned int v = (unsigned int)sz >> 11;
        cls = 1;
        while (v != 0) {
            v = (int)v >> 1;
            cls++;
        }
    }
    idx = cls - 1;
    if (idx >= n) {
        idx = n - 1;
    }
    p = tbl[idx].head;
    if (p != 0) {
        while (1) {
            if ((unsigned int)(sz >> 2) < (p->size & 0xFFFFFF)) {
                if ((b->prev = p->prev) == 0) {
                    tbl[idx].head = b;
                } else {
                    ((Blk *)(b->prev << 2))->next = b;
                }
                b->next = p;
                p->prev = (int)b >> 2;
                return;
            }
            if (p->next == 0) {
                tbl[idx].tail = b;
                p->next = b;
                b->next = 0;
                b->prev = (int)p >> 2;
                return;
            }
            p = p->next;
        }
    }
    tbl[idx].tail = b;
    tbl[idx].head = b;
    b->next = 0;
    b->prev = 0;
}
