typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 q;
    int i10;
    short s14;
    short s16;
    short s18;
    short s1A;
    int i1C;
} Entry;

extern int func_000FAC10(char *, char *, void *);
extern s128 *getPointDataByAreaIdx(char *, int, int);
extern int func_000F4F18(char *);
extern int func_000FA720(char *, int, int, int, int);

#define W(type, o) (*(type *)(w + (o)))

static inline int addPassage(char *w, int a1, int a2, s128 *src, int t0)
{
    int ok = 0;
    int n = W(int, 0x380);

    if ((unsigned)n < 0x13) {
        Entry *e;
        if (n < 0x14)
            e = (Entry *)(w + (n << 5) + 0x100);
        else
            e = 0;
        e->q = *src;
        e->s14 = a1;
        e->i1C = a2;
        e->i10 = 0;
        e->s16 = t0;
        e->s18 = 0;
        e->s1A = 1;
        ok = 1;
        W(int, 0x380)++;
    }
    return ok;
}

static inline Entry *getPassage(char *w, int i)
{
    if (i < 0x14 && (unsigned)i < (unsigned)W(int, 0x380))
        return (Entry *)(w + (i << 5) + 0x100);
    return 0;
}

static int func_000F46B8(char *w)
{
    int fresh = 0;
    int found = 0;
    int tried = 0;
    int miss = 0;
    int moved = 0;
    int flag = 0;
    s128 *p;
    int a, b;

    if (W(int, 0x400) != 0)
        return W(int, 0x404);
    W(int, 0x400) = 1;
    W(int, 0x380) = 0;
    if (W(int, 0x384) != 0)
        fresh = func_000FAC10(w, w, w + 0x70) == 0;
    if (W(int, 0x80) != -1 && W(int, 0x84) != -1) {
        p = getPointDataByAreaIdx(w, W(int, 0x80), W(int, 0x84));
        if (W(int, 0x3C50) == 1)
            { unsigned int t = *(unsigned short *)((char *)p + 0x1E); flag = t & 1; }
        miss = func_000FAC10(w, w, p) == 0;
        a = W(int, 0x41C);
        if (W(int, 0x41C) != -1) {
            b = W(int, 0x420);
            if (b != -1) {
                s128 *q = getPointDataByAreaIdx(w, a, b);
                if (q != 0 && addPassage(w, a, b, q, -1))
                    getPassage(w, W(int, 0x380) - 1)->i10 = 1;
                tried = 1;
                found = func_000F4F18(w) != 0;
            }
        }
    }
    if (tried && !found) {
        W(int, 0x380) = 0;
        W(int, 0x404) = 0;
        return 0;
    }
    if (found)
        moved = func_000FA720(w, W(int, 0x41C), W(int, 0x420), W(int, 0x80), W(int, 0x84));
    if (moved == 0) {
        if (fresh && !flag) {
            W(int, 0x380) = 0;
            addPassage(w, W(int, 0x80), W(int, 0x84), (s128 *)(w + 0x70), -1);
            W(int, 0x40) = -1;
            W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
            W(int, 0x404) = 1;
            return 1;
        }
        if (miss) {
            a = W(int, 0x80);
            b = W(int, 0x84);
            W(int, 0x380) = 0;
            {
            s128 *q = getPointDataByAreaIdx(w, a, b);
            if (q != 0 && addPassage(w, a, b, q, -1))
                getPassage(w, W(int, 0x380) - 1)->i10 = 1;
            }
            W(int, 0x40) = -1;
            W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
            addPassage(w, W(int, 0x80), W(int, 0x84), (s128 *)(w + 0x70), -1);
            W(int, 0x404) = 1;
            return 1;
        }
    }
    if (found) {
        W(int, 0x40) = -1;
        W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
        W(int, 0x404) = 1;
        return 1;
    }
fail0:
    W(int, 0x380) = 0;
    W(int, 0x404) = 0;
    return 0;
}
