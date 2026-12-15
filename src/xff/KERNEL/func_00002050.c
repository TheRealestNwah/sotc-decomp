typedef struct Hdr {
    unsigned int size : 24;
    unsigned int p0 : 8;
    unsigned int off : 24;
    unsigned int p1 : 8;
    unsigned int next : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int b25 : 1;
    unsigned int cls : 3;
    unsigned int q : 2;
    unsigned int b31 : 1;
    unsigned int f10 : 24;
    unsigned int r0 : 8;
    unsigned int fprev : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    struct Hdr *fnext;
} Hdr;

typedef struct {
    Hdr *head;
    Hdr *tail;
} Bucket;

typedef struct Ptn {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
} Ptn;

extern unsigned char rootPtn[];
extern signed char D_00040650[];
extern int D_00040640[];
extern void func_00001260(Hdr *, Bucket *, unsigned int, Ptn *);

#define PTR(x) ((void *)((x) << 2))

static inline int getClass(void *ptn, int sz) {
    int c;

    if (ptn == rootPtn) {
        if (sz <= 0x400) {
            if (sz <= 0x80) {
                return D_00040650[sz];
            }
            {
                int c;
                c = sz <= 0xC0 ? 8 : sz <= 0x100 ? 9 : sz <= 0x200 ? 10 : 11;
                return c;
            }
        } else {
            sz /= 1024;
            c = 0xC;
            if (sz & 0xFF00) {
                sz >>= 8;
                c = 0x14;
            }
            while ((sz >>= 1) != 0) {
                c++;
            }
        }
    } else {
        sz = (unsigned int)sz >> 11;
        c = 1;
        while (sz != 0) {
            sz >>= 1;
            c++;
        }
    }
    return c;
}

static inline void unlink(Hdr *b, Bucket *tbl, Ptn *ptn) {
    int sz = b->size << 2;
    int c;
    unsigned int idx;
    Bucket *bk;
    Hdr *fp;
    Hdr *fn;

    c = getClass(ptn, sz);
    idx = c - 1;
    fp = PTR(b->fprev);
    bk = (Bucket *)(idx * 8 + (int)tbl);
    fn = b->fnext;
    if (fp != 0) {
        fp->fnext = fn;
    } else {
        bk->head = fn;
    }
    if (fn != 0) {
        fn->fprev = b->fprev;
    } else {
        bk->tail = fp;
    }
}

/* Frees a block: merges it with free neighbours (unlinking them from their size-class
   lists) and reinserts it through func_00001260. getClass reassigns its size parameter
   on the non-root path, which keeps the signed /1024 and the Original's copy. */
static void func_00002050(char *ptr) {
    Hdr *h = ((Hdr **)ptr)[-1];
    Ptn *ptn = PTR(h->p2 << 16 | h->p1 << 8 | h->p0);
    Hdr *next = PTR(h->next);
    Hdr *prev = PTR(h->prev);
    Bucket *tbl = PTR(ptn->table);

    if (ptn == (Ptn *)rootPtn) {
        D_00040640[0] += h->size;
    }
    if (prev != 0 && !prev->used) {
        prev->next = h->next;
        if (next != 0) {
            next->prev = h->prev;
        }
        unlink(prev, tbl, ptn);
        prev->size = ((char *)h + (h->size << 2) - (char *)prev) >> 2;
        h = prev;
    }
    if (next != 0 && !next->used) {
        h->next = next->next;
        h->size = ((char *)next + (next->size << 2) - (char *)h) >> 2;
        if (next->next != 0) {
            ((Hdr *)PTR(next->next))->prev = next->prev;
        }
        unlink(next, tbl, ptn);
    }
    h->used = 0;
    func_00001260(h, tbl, ptn->tableNum, ptn);
}
