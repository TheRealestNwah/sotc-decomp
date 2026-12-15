typedef char *va_list;

extern unsigned char rootPtn[];
extern signed char D_00040650[];
extern int D_00040640;
extern int D_00040648;
extern unsigned char D_0004064C[];
extern int B_0004F5F8;
extern void *mallocStartAdrs;
struct Ptn2AB8;
extern struct Ptn2AB8 *gbPtn;
extern char RO_00042008[];
extern char RO_00042038[];
extern char RO_00042068[];
extern char RO_00042078[];
extern char RO_000420B8[];
extern void WaitSema(int);
/* SignalSema returns int: func_00002CF8 only matches with the result declared (the other callers ignore it). */
extern int SignalSema(int);
extern int iosCreateSema(int, int, int);
extern void LoaderSysPrintf(const char *, ...);
extern void LoaderSysFWrite(int, const char *, int);
extern void iosJumpRecoverPoint(void *, ...);
extern void func_00003D68(void);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memmove(void *, const void *, unsigned int);
extern void FlushCache(int);
extern int vsprintf(char *, const char *, va_list);
extern int strlen(const char *);

#define PTR(x) ((void *)((x) << 2))

static void func_00003D28(void *partition, int flags);

void iosCreateIopMgr(void) {}

#define REG(a) (*(volatile int *)(a))

static void func_00000FF8(int dst, int src, unsigned int size) {
    size = size >> 4;
    while (size > 0x400) {
        REG(0x1000E020) = -0x400;
        REG(0x1000E010) = 0x200;
        size -= 0x400;
        REG(0x1000D410) = src;
        src += 0x4000;
        REG(0x1000D420) = 0x400;
        REG(0x1000D480) = 0x70000000;
        REG(0x1000E020) |= 0x200;
        REG(0x1000D400) = 0x101;
        func_00003D68();
        REG(0x1000E020) = -0x400;
        REG(0x1000E010) = 0x100;
        REG(0x1000D010) = dst;
        dst += 0x4000;
        REG(0x1000D020) = 0x400;
        REG(0x1000D080) = 0x70000000;
        REG(0x1000E020) |= 0x100;
        REG(0x1000D000) = 0x100;
        func_00003D68();
    }
    REG(0x1000E020) = -0x400;
    REG(0x1000E010) = 0x200;
    REG(0x1000D410) = src;
    REG(0x1000D420) = size;
    REG(0x1000D480) = 0x70000000;
    REG(0x1000E020) |= 0x200;
    REG(0x1000D400) = 0x101;
    func_00003D68();
    REG(0x1000E020) = -0x400;
    REG(0x1000E010) = 0x100;
    REG(0x1000D010) = dst;
    REG(0x1000D020) = size;
    REG(0x1000D080) = 0x70000000;
    REG(0x1000E020) |= 0x100;
    REG(0x1000D000) = 0x100;
    func_00003D68();
    size = 0;
}

typedef struct Blk1260 {
    unsigned int size;
    int pad4[4];
    unsigned int prev : 24;
    unsigned int flag : 8;
    int pad18;
    struct Blk1260 *next;
} Blk1260;
typedef struct {
    Blk1260 *head;
    Blk1260 *tail;
} Bucket1260;

/* Size class of a free block. The large path's for (;;) around the shift loop keeps the
   loop-exit barrier inside a loop, so loop.c moves the caller's append block behind the
   c = 0xC jump as in the Original; s is pinned to $a0 for the Original's copy of sz. */
static inline int getClass1260(int sz) {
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

static void func_00001260(Blk1260 *b, Bucket1260 *tbl, unsigned int n, void *ptn) {
    int sz = (b->size & 0xFFFFFF) << 2;
    unsigned int idx;
    int cls;
    Blk1260 *p;

    if (ptn == rootPtn) {
        cls = getClass1260(sz);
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
                    ((Blk1260 *)(b->prev << 2))->next = b;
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

typedef struct Hdr1460 {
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
    struct Hdr1460 *fnext;
} Hdr1460;

typedef struct {
    Hdr1460 *head;
    Hdr1460 *tail;
} Bucket1460;

typedef struct Ptn {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
} Ptn;

static inline int getClass1460(void *ptn, int sz) {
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
        sz = sz / 1024 >> 1;
        c = 1;
        while (sz != 0) {
            sz >>= 1;
            c++;
        }
    }
    return c;
}

/* Allocates a block of size bytes aligned to align from the partition's size-class
   lists, splitting off the tail as a new free block. The size rounding pins -4 to $v1,
   where the Original reuses the 0xFFFFFF mask's register, and size + 3 to $a1. */
static void *func_00001460(Ptn *ptn, unsigned int size, int align, void *ra) {
    Bucket1460 *tbl;
    Bucket1460 *bk;
    Hdr1460 *b;
    Hdr1460 *nb;
    Hdr1460 *fp;
    Hdr1460 *fn;
    char *data;
    char *end;
    unsigned int idx;
    unsigned int words;
    int i;
    unsigned int l;
    int x;

    if (align < 4)
        align = 4;
    tbl = PTR(ptn->table);
    if (size < 4)
        size = 4;
    {
        register unsigned int t asm("$5") = size + 3;
        register int m asm("$3") = ~3;
        size = t & m;
    }

    idx = getClass1460(ptn, size) - 1;
    words = (int)size >> 2;
    bk = &tbl[idx];
    for (; idx < ptn->tableNum; idx++, bk++) {
        b = bk->head;
        while (b != 0) {
            if (b->size >= words) {
                unsigned int a = align - 1;
                char *p = (char *)(b + 1);
                data = p + 4;
                end = p + (b->size << 2);
                data = (char *)((int)(data + a) & ~a);
                nb = (Hdr1460 *)(data + size);
                if ((char *)nb <= end) {
                    ((Hdr1460 **)data)[-1] = b;
                    goto found;
                }
            }
            b = b->fnext;
        }
    }
    return 0;
found:
    fp = PTR(b->fprev);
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
    b->used = 1;
    b->b25 = 0;
    b->off = words;
    i = 0;
    while (align >> (i + 3)) {
        i++;
    }
    b->cls = i;
    if ((char *)nb + 0x20 < end) {
        nb->prev = (int)b >> 2;
        nb->next = b->next;
        b->next = (int)nb >> 2;
        if (nb->next != 0) {
            ((Hdr1460 *)PTR(nb->next))->prev = (int)nb >> 2;
        }
        l = b->p2 << 16 | b->p1 << 8 | b->p0;
        nb->p0 = l;
        nb->p1 = l >> 8;
        nb->p2 = l >> 16;
        nb->size = (end - (char *)nb - 0x20) >> 2;
        nb->used = 0;
        func_00001260(nb, tbl, ptn->tableNum, ptn);
        b->size = ((char *)nb - (char *)b - 0x20) >> 2;
    }
    if (ptn == (Ptn *)rootPtn) {
        D_00040640 -= b->size;
    }
    b->f18 = (int)ra >> 2;
    x = 0;
    b->q = x;
    b->r0 = x >> 2;
    b->r1 = x >> 10;
    b->r2 = x >> 18;
    return data;
}

typedef struct Hdr1910 {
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
    struct Hdr1910 *nextFree;
} Hdr1910;

typedef struct {
    Hdr1910 *head;
    Hdr1910 *tail;
} Bucket1910;

static inline int getClass1910(void *ptn, int sz) {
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

static inline void unlinkFree(Hdr1910 *h, Bucket1910 *tbl, Ptn *ptn) {
    int sz = h->size << 2;
    int cls;
    Bucket1910 *b;
    Hdr1910 *pf;
    Hdr1910 *nf;

    cls = getClass1910(ptn, sz);
    b = &tbl[cls - 1];
    pf = (Hdr1910 *)(h->f14 << 2);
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
   splits the tail off as a new free block; returns the new data pointer. getClass1910 keeps
   one size variable modified in place and an entry-block copy read only on the non-root
   path; the two empty asms keep that shape (the Original's own construct is unknown). */
static void *func_00001910(Hdr1910 *h, Hdr1910 *nx, Ptn *ptn) {
    Bucket1910 *tbl;
    char *end;
    char *dst;
    char *src;
    Hdr1910 *nb;
    Hdr1910 *n2;
    int len;
    int m;
    int big;
    int rest;
    int x;
    unsigned int pid;

    tbl = (Bucket1910 *)(ptn->table << 2);
    {
        int sz = h->size << 2;
        int cls;
        unsigned int idx;
        Bucket1910 *b;
        Hdr1910 *pf;
        Hdr1910 *nf;

        cls = getClass1910(ptn, sz);
        idx = cls - 1;
        b = &tbl[idx];
        dst = (char *)h + 0x24;
        pf = (Hdr1910 *)(h->f14 << 2);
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
        ((Hdr1910 *)(nx->next << 2))->prev = nx->prev;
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
    nb = (Hdr1910 *)(dst + len);
    ((Hdr1910 **)dst)[-1] = h;
    if ((char *)nb + 0x20 < end) {
        int num;
        char *e;
        n2 = (Hdr1910 *)(h->next << 2);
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
                    ((Hdr1910 *)(n2->next << 2))->prev = (int)nb >> 2;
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

static inline int getClass2050(void *ptn, int sz) {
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

static inline void unlink(Hdr1460 *b, Bucket1460 *tbl, Ptn *ptn) {
    int sz = b->size << 2;
    int c;
    unsigned int idx;
    Bucket1460 *bk;
    Hdr1460 *fp;
    Hdr1460 *fn;

    c = getClass2050(ptn, sz);
    idx = c - 1;
    fp = PTR(b->fprev);
    bk = (Bucket1460 *)(idx * 8 + (int)tbl);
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
   lists) and reinserts it through func_00001260. getClass2050 reassigns its size parameter
   on the non-root path, which keeps the signed /1024 and the Original's copy. */
static void func_00002050(char *ptr) {
    Hdr1460 *h = ((Hdr1460 **)ptr)[-1];
    Ptn *ptn = PTR(h->p2 << 16 | h->p1 << 8 | h->p0);
    Hdr1460 *next = PTR(h->next);
    Hdr1460 *prev = PTR(h->prev);
    Bucket1460 *tbl = PTR(ptn->table);

    if (ptn == (Ptn *)rootPtn) {
        D_00040640 += h->size;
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
            ((Hdr1460 *)PTR(next->next))->prev = next->prev;
        }
        unlink(next, tbl, ptn);
    }
    h->used = 0;
    func_00001260(h, tbl, ptn->tableNum, ptn);
}

typedef struct Hdr24E0 {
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
    unsigned int f14 : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    int pad1c;
} Hdr24E0;

static void *func_000024E0(char *ptr, char *p, int n) {
    Hdr24E0 *h = ((Hdr24E0 **)ptr)[-1];
    int keep;
    void *ret;
    int off;
    unsigned int size;
    Hdr24E0 *b;
    char *data;
    unsigned int next;
    int newsz;
    unsigned int ptn;
    int x;
    int i;

    keep = n;
    if (n < 4) {
        n = 4;
    }
    off = h->off << 2;
    size = h->size;
    if (keep == 0) {
        b = (Hdr24E0 *)p;
        p += 0x24;
    } else {
        b = (Hdr24E0 *)(p - 0x24);
    }
    data = (char *)h + 0x20;
    if ((char *)b < (char *)h + 0x24) {
        return 0;
    }
    if (p >= data + (h->size << 2)) {
        return 0;
    }
    next = h->next;
    b->prev = (int)h >> 2;
    h->next = (int)b >> 2;
    b->next = next;
    if (next != 0) {
        ((Hdr24E0 *)(next << 2))->prev = (int)b >> 2;
    }
    newsz = ((char *)b - (char *)(h + 1)) >> 2;
    ptn = (unsigned)h->p2 << 16 | h->p1 << 8 | h->p0;
    b->p0 = ptn;
    b->p1 = ptn >> 8;
    b->p2 = ptn >> 16;
    b->size = (data + (h->size << 2) - (char *)b - 0x20) >> 2;
    h->size = newsz;
    if ((unsigned char *)((h->p2 << 16 | h->p1 << 8 | h->p0) << 2) == rootPtn) {
        D_00040640 += size;
        D_00040640 -= (*(unsigned int *)b & 0xFFFFFF) + (*(unsigned int *)h & 0xFFFFFF);
    }
    x = h->r2 << 18 | h->r1 << 10 | h->r0 << 2 | h->q;
    b->q = x;
    b->r0 = x >> 2;
    b->r1 = x >> 10;
    b->r2 = x >> 18;
    ((Hdr24E0 **)p)[-1] = b;
    if (keep != 0) {
        ret = p;
        i = 0;
        while (n >> (i + 3)) {
            i++;
        }
        b->cls = i;
        b->f10 = h->f10;
        b->f14 = h->f14;
        b->off = (ptr + off - p) >> 2;
        h->used = 0;
        b->used = 1;
        func_00002050(ptr);
    } else {
        ret = ptr;
        h->used = 1;
        b->used = 0;
        h->off = ((char *)b - (char *)ret) >> 2;
        func_00002050(p);
    }
    return ret;
}

typedef struct Hdr2868 {
    unsigned int next : 24;
    unsigned int p0 : 8;
    unsigned int size : 24;
    unsigned int p1 : 8;
    unsigned int x8 : 24;
    unsigned int p2 : 8;
    unsigned int xC : 26;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int xC31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int ra : 24;
    unsigned int o2 : 8;
    int x1C;
    int x20;
} Hdr2868;

static void *func_00002868(void *ptn, void *ptr, int size, int align) {
    register void *ra __asm__("$31");
    void *t = ra;
    Hdr2868 *h;
    Hdr2868 *nh;
    void *n;
    unsigned int avail;
    unsigned int old;
    int i;
    int own;

    if (align < 4)
        align = 4;
    size = (size + 3) & ~3;
    if (ptr != 0) {
        char *d;
        int m;
        h = ((Hdr2868 **)ptr)[-1];
        d = (char *)(h + 1);
        old = h->size << 2;
        m = align - 1;
        avail = (h->next << 2) - 4;
        avail -= (char *)(((int)d + m) & ~m) - d;
        if (ptn == (void *)(((h->p2 << 16) | (h->p1 << 8) | h->p0) << 2) && (1 << (h->align + 2)) >= align &&
            avail >= size) {
            h->size = size >> 2;
            for (i = 0; (align >> (i + 3)) != 0; i++)
                ;
            h->align = i;
            h->ra = (int)t >> 2;
            return ptr;
        }
        n = func_00001460(ptn, size, align, t);
        memcpy(n, ptr, size < old ? size : old);
        nh = ((Hdr2868 **)n)[-1];
        own = (h->o2 << 18) | (h->o1 << 10) | (h->o0 << 2) | h->own;
        nh->own = own;
        nh->o0 = own >> 2;
        nh->o1 = own >> 10;
        nh->o2 = own >> 18;
        func_00002050(ptr);
    } else {
        n = func_00001460(ptn, size, align, ra);
    }
    return n;
}

typedef struct Hdr2AB8 {
    unsigned int next : 24;
    unsigned int p0 : 8;
    unsigned int size : 24;
    unsigned int p1 : 8;
    unsigned int link : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int b31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int ra : 24;
    unsigned int o2 : 8;
    struct Hdr2AB8 *nextFree;
    int x20;
} Hdr2AB8;

typedef struct {
    Hdr2AB8 *head;
    Hdr2AB8 *tail;
} Bucket2AB8;

typedef struct Ptn2AB8 {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
    unsigned short pad6;
    unsigned int first : 24;
    unsigned int f3 : 8;
} Ptn2AB8;

static inline int getClass2AB8(void *ptn, int sz) {
    int c;

    if (ptn == rootPtn) {
        if (sz <= 0x400) {
            if (sz <= 0x80) {
                return D_00040650[sz];
            }
            if (sz > 0xC0) {
                if (sz > 0x100) {
                    c = (sz <= 0x200) ? 10 : 11;
                } else {
                    c = 9;
                }
            } else {
                c = 8;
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
        sz = sz / 1024 >> 1;
        c = 1;
        while (sz != 0) {
            sz >>= 1;
            c++;
        }
    }
    return c;
}

static Ptn2AB8 *func_00002AB8(Ptn2AB8 *parent, unsigned int size, int ra) {
    Ptn2AB8 *p;
    Bucket2AB8 *tbl;
    Hdr2AB8 *h;
    int sz;
    int cls;
    unsigned int l;

    size = (size + 3) & ~3;
    cls = getClass2AB8(0, size + 4);
    sz = size + 4;
    p = func_00001460(parent, cls * 8 + 0x30 + size, 4, ra);
    if (p == 0) {
        return 0;
    }
    {
        ((Hdr2AB8 **)p)[-1]->sub = 1;
        tbl = (Bucket2AB8 *)(p + 1);
        h = (Hdr2AB8 *)&tbl[cls];
        memset(tbl, 0, cls * 8);
        p->tableNum = cls;
        p->table = (int)tbl >> 2;
        l = (int)p >> 2;
        h->p0 = l;
        h->p2 = l >> 16;
        h->p1 = l >> 8;
        h->next = sz >> 2;
        h->used = 0;
        h->prev = 0;
        h->link = 0;
        p->first = (int)h >> 2;
        func_00001260(h, tbl, cls, p);
    }
    return p;
}

static void func_00002CF8(Ptn2AB8 *ptn, char *start, char *end, int garbageSize) {
    Bucket2AB8 *tbl;
    Hdr2AB8 *h;
    int cls;
    int sz;
    unsigned int l;
    Ptn2AB8 *r;
    char *p;
    register int ra __asm__("$31");
    int t;

    start = (char *)(((int)start + 3) & ~3);
    end = (char *)((int)end & ~3);
    sz = end - start;
    cls = getClass2AB8(ptn, sz);
    tbl = (Bucket2AB8 *)start;
    h = (Hdr2AB8 *)&tbl[cls];
    p = (char *)h + 0x20;
    if (end < p) {
        iosJumpRecoverPoint(RO_000420B8);
    }
    sz = end - p;
    D_00040640 = sz >> 2;
    memset(tbl, 0, cls * 8);
    ptn->table = (int)tbl >> 2;
    ptn->tableNum = cls;
    l = (int)ptn >> 2;
    h->p0 = l;
    h->p2 = l >> 16;
    h->p1 = l >> 8;
    h->next = sz >> 2;
    h->used = 0;
    h->prev = 0;
    h->link = 0;
    ptn->first = (int)h >> 2;
    func_00001260(h, tbl, cls, ptn);
    t = ra;
    WaitSema(B_0004F5F8);
    r = func_00002AB8(ptn, garbageSize, t);
    SignalSema(B_0004F5F8);
    gbPtn = r;
}

#define va_start(ap, last)                                                                                             \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))

static int func_00002F80(int fd, const char *fmt, ...) {
    char buf[256];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    if (fd < 0) {
        LoaderSysPrintf("%s", buf);
    } else {
        LoaderSysFWrite(fd, buf, strlen(buf));
    }
    return strlen(buf);
}

typedef struct Blk3028 {
    unsigned int size : 24;
    unsigned int o3 : 8;
    unsigned int x4;
    unsigned int next : 24;
    unsigned int p8 : 8;
    unsigned int xC : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int b31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int pc : 24;
    unsigned int o2 : 8;
    struct Blk3028 *nextFree;
    int x20;
    int x24;
} Blk3028;

typedef struct Ptn3028 {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
    unsigned short x6;
    unsigned int first : 24;
    unsigned int p8 : 8;
} Ptn3028;

typedef struct {
    Blk3028 *head;
    int x4;
} FreeTable;

static void func_00003028(Ptn3028 *ptn, int depth, int flag, int fd) {
    char indent[depth + 1];
    FreeTable *t;
    Blk3028 *b;
    Blk3028 *p;
    Blk3028 *q;
    int i;
    int n;
    char *name;
    unsigned int u;

    if (depth != 0) {
        memset(indent, ' ', depth);
    }
    indent[depth] = 0;
    func_00002F80(fd, "%s|-Partition %p\n", indent, ptn);
    func_00002F80(fd, "\ttableNum %d\n", ptn->tableNum);
    t = PTR(ptn->table);
    for (i = 0; i < ptn->tableNum; i++, t++) {
        n = 0;
        b = t->head;
        while (b != 0) {
            func_00002F80(fd, "\t\t%3d:size %d\n", n, (char *)PTR(b->size));
            n++;
            b = b->nextFree;
        }
        func_00002F80(fd, "\t\t%d:FreeNum %d\n", i, n);
    }
    /* Dead in the Original too; its strings sit here in .rodata. */
    if (0) {
        func_00002F80(fd, "illegal Partition Address\n");
        func_00002F80(fd, "%s freeHashTable %5.5d\n", indent, 0);
        func_00002F80(fd, "%s  freeInfo %p  next %p prev %p\n", indent, 0, 0, 0);
    }
    p = PTR(ptn->first);
    q = 0;
    while (p != 0 && (unsigned int)q < (unsigned int)p) {
        q = p;
        if (p->next != 0 && (char *)p + 0x20 + (int)PTR(p->size) != PTR(p->next)) {
            func_00002F80(fd, "XX");
        }
        if (p->used) {
            u = (p->o2 << 18) | p->own;
            u |= (p->o0 << 2) | (p->o1 << 10);
            if (u != 0) {
                name = (char *)u;
            } else {
                name = "";
            }
            func_00002F80(fd, "%s|-USE  %p - %p (%p) size %8.8x pc=%8.8x %s\n", indent, p,
                          (char *)p + 0x20 + (int)PTR(p->size), PTR(p->xC), PTR(p->size), PTR(p->pc), name);
            if (p->sub && ((void *)&p->x24 == (void *)gbPtn || flag == 0)) {
                func_00003028((Ptn3028 *)&p->x24, depth + 1, flag, fd);
            }
        } else {
            func_00002F80(fd, "%s|-FREE %p - %p (%p) size %8.8x\n", indent, p, (char *)p + 0x20 + (int)PTR(p->size),
                          PTR(p->xC), PTR(p->size));
        }
        p = PTR(p->next);
    }
}

typedef struct Block {
    int x0;
    int x4;
    unsigned int next;
    union {
        unsigned int flags;
        struct {
            unsigned int lo : 24;
            unsigned int free : 1;
        } f;
    };
    char pad10[0x24 - 0x10];
    int sub;
} Block;

#define NEXT(b) ((Block *)(((b)->next & 0xFFFFFF) << 2))

static void func_00003330(Block *head, Block *parent, int *count) {
    Block *p, *start, *next;

    p = NEXT(head);
    start = p;
    while (p != 0) {
        if (p < start || (Block *)0x2000000 < p) {
            register int z __asm__("$5") = 0;
            if (parent != 0) {
                func_00003028(parent, z, 0, -1);
                LoaderSysPrintf(
                    "\033["
                    "34m\242\254\244\263\244\263\244\336\244\307\245\341\245\342\245\352\245\352\245\363\245\257\245"
                    "\250\245\351\241\274\310\257\300\270\245\321\241\274\245\306\245\243\245\267\245\347\245\363\244"
                    "\316\277\306\245\321\241\274\245\306\245\243\245\267\245\347\245\363\033[0m\n");
            }
            func_00003028(head, 0, 1, -1);
            LoaderSysPrintf("\033["
                            "34m\242\254\244\263\244\263\244\336\244\307\245\341\245\342\245\352\245\352\245\363\245"
                            "\257\245\250\245\351\241\274\244\316\270\253\244\304\244\253\244\303\244\277\245\321\241"
                            "\274\245\306\245\243\245\267\245\347\245\363\033[0m\n");
            LoaderSysPrintf("\n\033["
                            "31m\245\341\245\342\245\352\245\301\245\247\245\303\245\257\275\350\315\375\244\307\245"
                            "\341\245\342\245\352\245\352\245\363\245\257\244\316\307\313\302\273\244\254\244\337\244"
                            "\304\244\253\244\352\244\336\244\267\244\277\241\243\033[0m\n");
        }
        (*count)++;
        start = p;
        if ((p->flags & 0x3000000) == 0x3000000)
            func_00003330((Block *)&p->sub, head, count);
        next = NEXT(p);
        if (next != 0) {
            if (next < p || (Block *)0x2000000 < next) {
                LoaderSysPrintf(
                    "\033[34malloc %p -> next_alloc %p "
                    "\245\352\245\363\245\257\244\254\262\365\244\354\244\306\244\244\244\336\244\271\033[0m\n",
                    p, next);
                __asm__ __volatile__("break 0");
                func_00003028(&rootPtn, 0, 0, -1);
                __asm__ __volatile__("break 0");
            }
            if (next != 0 && !p->f.free && !next->f.free) {
                LoaderSysPrintf("\033[34m info %p %p "
                                "\244\317\317\242\302\263\244\267\244\277\266\365\244\255\266\365\264\326\244\254\275"
                                "\320\315\350\244\306\244\267\244\336\244\303\244\306\244\244\244\336\244\271\033[0m\n",
                                p, next);
                func_00003028(head, 0, 1, -1);
            }
        }
        p = next;
    }
}

void iosWaitMalloc(void) { WaitSema(B_0004F5F8); }

void iosSignalMalloc(void) { SignalSema(B_0004F5F8); }

typedef struct {
    char pad0[8];
    unsigned int next;
    unsigned int pad0C : 24;
    unsigned int flag : 1;
    unsigned int cb;
    unsigned int arg;
} GarbageNode;

/* The $3 pin keeps gbPtn out of a saved register for the first node load. */
void iosMallocGarbageTickProc(int (*fn)(void *), void *arg) {
    GarbageNode *n;
    GarbageNode *next;

    WaitSema(B_0004F5F8);
    {
        register GarbageNode *g __asm__("$3") = (GarbageNode *)gbPtn;
        n = (GarbageNode *)((g->next & 0xFFFFFF) << 2);
    }
    while (n != 0 && fn(arg)) {
        next = (GarbageNode *)((n->next & 0xFFFFFF) << 2);
        if (!(n->flag & 1) && next != 0 && (next->flag & 1)) {
            unsigned int cb = next->cb & 0xFFFFFF;
            if (cb != 0xFFFFFF) {
                void (*f)(void *, void *) = (void (*)(void *, void *))(cb << 2);
                void *a = (void *)((next->arg & 0xFFFFFF) << 2);
                void *r = func_00001910(n, next, (Ptn *)gbPtn);
                if (f)
                    f(a, r);
                next = (GarbageNode *)((n->next & 0xFFFFFF) << 2);
            }
        }
        n = next;
    }
    SignalSema(B_0004F5F8);
}

void *iosMallocAlign(int ptn, int size, int align) {
    void *r;
    register void *ra __asm__("$31");
    void *t = ra;
    WaitSema(B_0004F5F8);
    r = func_00001460(ptn, size, align, t);
    if (r == 0) {
        LoaderSysPrintf(RO_00042008, ptn, size, t);
        func_00003D28(ptn, 1);
        LoaderSysPrintf(RO_00042038, rootPtn, (int)gbPtn);
    }
    SignalSema(B_0004F5F8);
    if (r == 0) {
        LoaderSysPrintf(RO_00042068, D_00040648);
        if (D_00040648) {
            ((void (*)(void))D_00040648)();
        }
        iosJumpRecoverPoint(RO_00042078, ptn, size, t);
    }
    return r;
}

void *iosMallocAlignNoCheck(int a, int b, int c) {
    void *r;
    register void *ra __asm__("$31");
    void *t = ra;
    WaitSema(B_0004F5F8);
    r = func_00001460(a, b, c, t);
    SignalSema(B_0004F5F8);
    return r;
}

void *iosMallocInGarbagePtn(int size, int align) {
    void *r;
    register void *ra __asm__("$31");
    void *t = ra;
    WaitSema(B_0004F5F8);
    r = func_00001460((Ptn *)gbPtn, size, align < 16 ? 16 : align, t);
    if (r != 0) {
        ((int **)r)[-1][4] |= 0xFFFFFF;
    }
    SignalSema(B_0004F5F8);
    return r;
}

typedef struct {
    char prefix[0x10];
    unsigned int callback : 24;
    unsigned int callbackFlags : 8;
    unsigned int context : 24;
    unsigned int contextFlags : 8;
} AllocationHeader;

void iosMallocSetExecGarbageCallback(void *allocation, int callback, int context) {
    AllocationHeader *header;
    WaitSema(B_0004F5F8);
    header = ((AllocationHeader **)allocation)[-1];
    header->callback = callback >> 2;
    header->context = context >> 2;
    SignalSema(B_0004F5F8);
}

int iosReallocAlign(int arg0, int arg1, int arg2, int arg3) {
    int temp_s1;

    WaitSema(B_0004F5F8);
    temp_s1 = func_00002868(arg0, arg1, arg2, arg3);
    SignalSema(B_0004F5F8);
    return temp_s1;
}

void iosFree(int arg0) {
    WaitSema(B_0004F5F8);
    func_00002050(arg0);
    SignalSema(B_0004F5F8);
}

int iosFreeParts(int arg0, int arg1, int arg2) {
    int temp_s1;

    WaitSema(B_0004F5F8);
    temp_s1 = func_000024E0(arg0, arg1, arg2);
    SignalSema(B_0004F5F8);
    return temp_s1;
}

void *iosCreatePartition(void *a, int size) {
    void *r;
    register void *ra __asm__("$31");
    void *t = ra;
    WaitSema(B_0004F5F8);
    r = func_00002AB8(a, size, t);
    SignalSema(B_0004F5F8);
    return r;
}

int iosCreatePartitionWithPc(int arg0, int arg1, int arg2) {
    int temp_s1;

    WaitSema(B_0004F5F8);
    temp_s1 = func_00002AB8(arg0, arg1, arg2);
    SignalSema(B_0004F5F8);
    return temp_s1;
}

void iosInitMallocSystem(void *start, void *end, int garbageSize) {
    B_0004F5F8 = iosCreateSema(1, 1, 0);
    mallocStartAdrs = start;
    func_00002CF8(rootPtn, start, end, garbageSize);
}

int iosGetMallocPtn(void *arg0) {
    void *temp_v1;

    temp_v1 = (*(void **)((char *)(arg0) + -4));
    return (((*(unsigned char *)((char *)(temp_v1) + 0xB)) << 0x10) |
            ((*(unsigned char *)((char *)(temp_v1) + 7)) << 8) | (*(unsigned char *)((char *)(temp_v1) + 3))) *
           4;
}

int iosGetMallocRootPtnRemainSize(void) { return D_00040640 * 4; }

int iosFollowAllLink(void *a) {
    int n = 0;
    WaitSema(B_0004F5F8);
    func_00003330(a, 0, &n);
    SignalSema(B_0004F5F8);
    return n;
}

void iosDebugPartitionDump(void *partition, int flags) {
    WaitSema(B_0004F5F8);
    func_00003028(partition, 0, flags, -1);
    SignalSema(B_0004F5F8);
}

void iosDebugPartitionFileDump(void *partition, int flags, int output) {
    WaitSema(B_0004F5F8);
    func_00003028(partition, 0, flags, output);
    SignalSema(B_0004F5F8);
}

static void func_00003D28(void *partition, int flags) { func_00003028(partition, 0, flags, -1); }

void addMemoryDebugCallback(int arg0) { D_00040648 = arg0; }

void *getMemorySafetyLockFlag(void) { return D_0004064C; }
