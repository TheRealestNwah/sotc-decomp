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
        sz = sz / 1024 >> 1;
        c = 1;
        while (sz != 0) {
            sz >>= 1;
            c++;
        }
    }
    return c;
}

#ifdef NONMATCHING
/* Parked: 4 differing words, try_compilers -O2 -G0 -fno-strict-aliasing. Allocates a
   block of size bytes aligned to align from the partition's size-class lists, splitting
   off the tail as a new free block. The loop, unlink, split and tail match; left is the
   prologue schedule at 0x54-0x6C, where the Original rounds size up after the align
   movn and ours before it. */
static void *func_00001460(Ptn *ptn, unsigned int size, int align, void *ra) {
    Bucket *tbl;
    Bucket *bk;
    Hdr *b;
    Hdr *nb;
    Hdr *fp;
    Hdr *fn;
    char *data;
    char *end;
    unsigned int idx;
    unsigned int words;
    int i;
    unsigned int l;
    int x;

    if (align < 4) {
        align = 4;
    }
    tbl = PTR(ptn->table);
    if (size < 4) {
        size = 4;
    }
    size = (size + 3) & ~3;
    idx = getClass(ptn, size) - 1;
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
                nb = (Hdr *)(data + size);
                if ((char *)nb <= end) {
                    ((Hdr **)data)[-1] = b;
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
            ((Hdr *)PTR(nb->next))->prev = (int)nb >> 2;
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
        D_00040640[0] -= b->size;
    }
    b->f18 = (int)ra >> 2;
    x = 0;
    b->q = x;
    b->r0 = x >> 2;
    b->r1 = x >> 10;
    b->r2 = x >> 18;
    return data;
}
#endif
