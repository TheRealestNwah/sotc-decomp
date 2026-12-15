typedef struct Hdr {
    unsigned int size : 24;
    unsigned int p0 : 8;
    unsigned int off : 24;
    unsigned int p1 : 8;
    unsigned int next : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int q : 2;
    unsigned int b31 : 1;
    unsigned int f10 : 24;
    unsigned int r0 : 8;
    unsigned int f14 : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    struct Hdr *nextFree;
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
extern void func_00001260(Hdr *, Bucket *, unsigned int, void *);
extern void func_00000FF8(void *, void *, int);
extern void *memmove(void *, const void *, unsigned int);
extern void FlushCache(int);

static inline int getClass(void *ptn, int sz) {
    int t;
    int c;

    asm("" : "+r"(sz));
    t = sz;
    if (ptn == rootPtn) {
        if (sz <= 0x400) {
            if (sz <= 0x80) {
                return D_00040650[sz];
            }
            return sz <= 0xC0 ? 8 : sz <= 0x100 ? 9 : sz <= 0x200 ? 10 : 11;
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
            return c;
        }
    } else {
        c = 1;
        asm("" : "=r"(sz) : "r"(t));
        sz = (unsigned int)t >> 11;
        while (sz != 0) {
            sz >>= 1;
            c++;
        }
        return c;
    }
}

static inline void unlinkFree(Hdr *h, Bucket *tbl, Ptn *ptn) {
    int sz = h->size << 2;
    int cls;
    Bucket *b;
    Hdr *pf;
    Hdr *nf;

    cls = getClass(ptn, sz);
    b = &tbl[cls - 1];
    pf = (Hdr *)(h->f14 << 2);
    nf = h->nextFree;

    if (pf != 0) {
        pf->nextFree = nf;
    } else {
        b->head = nf;
    }
    if (nf != 0) {
        nf->f14 = h->f14;
    } else {
        b->tail = pf;
    }
}

/* Merges free block h with the used block nx after it, moves nx's data down into h and
   splits the tail off as a new free block; returns the new data pointer. getClass keeps
   one size variable modified in place and an entry-block copy read only on the non-root
   path; the two empty asms keep that shape (the Original's own construct is unknown). */
static void *func_00001910(Hdr *h, Hdr *nx, Ptn *ptn) {
    Bucket *tbl;
    char *end;
    char *dst;
    char *src;
    Hdr *nb;
    Hdr *n2;
    int len;
    int m;
    int big;
    int rest;
    int x;
    unsigned int pid;

    tbl = (Bucket *)(ptn->table << 2);
    {
        int sz = h->size << 2;
        int cls;
        unsigned int idx;
        Bucket *b;
        Hdr *pf;
        Hdr *nf;

        cls = getClass(ptn, sz);
        idx = cls - 1;
        b = &tbl[idx];
        dst = (char *)h + 0x24;
        pf = (Hdr *)(h->f14 << 2);
        nf = h->nextFree;
        if (pf != 0) {
            pf->nextFree = nf;
        } else {
            b->head = nf;
        }
        if (nf != 0) {
            nf->f14 = h->f14;
        } else {
            b->tail = pf;
        }
    }
    {
        char *d = (char *)nx + 0x20;
        end = d + (nx->size << 2);
    }
    h->size = (end - (char *)h - 0x20) >> 2;
    if ((h->next = nx->next) != 0) {
        ((Hdr *)(nx->next << 2))->prev = nx->prev;
    }
    h->used = nx->used;
    h->align = nx->align;
    h->off = nx->off;
    src = (char *)nx + 0x24;
    h->sub = nx->sub;
    h->f10 = nx->f10;
    h->f14 = nx->f14;
    h->f18 = nx->f18;
    x = nx->r2 << 18 | nx->r1 << 10 | nx->r0 << 2 | nx->q;
    h->q = x;
    h->r0 = x >> 2;
    h->r1 = x >> 10;
    h->r2 = x >> 18;
    m = (1 << (nx->align + 2)) - 1;
    len = nx->off << 2;
    big = len & ~15;
    rest = len & 15;
    dst = (char *)(((int)dst + m) & ~m);
    src = (char *)(((int)src + m) & ~m);
    if (((int)dst & 15) || ((int)src & 15)) {
        memmove(dst, src, len);
    } else {
        FlushCache(0);
        if (big) {
            func_00000FF8(dst, src, big);
        }
        if (rest) {
            memmove(dst + big, src + big, rest);
        }
    }
    nb = (Hdr *)(dst + len);
    ((Hdr **)dst)[-1] = h;
    if ((char *)nb + 0x20 < end) {
        int num;
        char *e;
        n2 = (Hdr *)(h->next << 2);
        num = ptn->tableNum;
        nb->prev = (int)h >> 2;
        nb->next = h->next;
        h->next = (int)nb >> 2;
        e = end;
        if (n2 != 0) {
            if (n2->used) {
                n2->prev = (int)nb >> 2;
            } else {
                unlinkFree(n2, tbl, ptn);
                if ((nb->next = n2->next) != 0) {
                    ((Hdr *)(n2->next << 2))->prev = (int)nb >> 2;
                }
                {
                    char *d = (char *)n2 + 0x20;
                    e = d + (n2->size << 2);
                }
            }
        }
        pid = h->p2 << 16 | h->p1 << 8 | h->p0;
        nb->p0 = pid;
        nb->p1 = pid >> 8;
        nb->p2 = pid >> 16;
        nb->size = (e - (char *)nb - 0x20) >> 2;
        nb->used = 0;
        func_00001260(nb, tbl, num, ptn);
        h->size = ((char *)nb - (char *)h - 0x20) >> 2;
    }
    return dst;
}
