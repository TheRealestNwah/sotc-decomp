typedef struct Slot {
    int i0;
    int i4;
    int i8;
    int iC;
    int i10;
    char pad14[0x3C];
    short s50;
    short s52;
    int i54;
    struct Slot *next;
    int pad5C;
} Slot;

typedef struct {
    Slot *first;
    Slot *last;
    int count;
} List;

extern const float RO_001800A0;

/* The -1 for the first fill loop is set up between the c + 4 and c + 8 bases, so it is declared there; the
   RO_001800A0 load schedules above the header stores because the read-only static is const. */
static void func_000B53E0(char *c, int a1, int a2)
{
    List *list = (List *)(c + 0x244);
    int *b = (int *)(c + 0x238);
    int off;
    int n;
    int *p;
    Slot *s;
    int i;
    int k;
    float f;
    char *b4 = c + 4;
    int m = -1;
    char *b8 = c + 8, *bC = c + 0xC, *b10 = c + 0x10;

    *(int *)list = 0;
    list->last = 0;
    list->count = 0;
    *(int *)(c + 0x238) = 0;
    b[1] = 0;
    b[2] = 0;
    *(int *)c = 0;
    p = (int *)(c + 0x14);
    off = 0;
    n = 9;
    f = RO_001800A0;
    do {
        *(int *)(b4 + off) = m;
        *(int *)(b8 + off) = m;
        *(float *)(bC + off) = f;
        *(int *)(b10 + off) = 0;
        n--;
        off += 0x1C;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p += 7;
    } while (n >= 0);
    *(int *)(c + 0x9D4) = a2;
    *(int *)(c + 0x9D0) = a1;
    if (a1 > 0) {
        {register int m1 __asm__("$4") = -1;
        s = (Slot *)(c + 0x250);
        k = a1;
        do {
            if (s != 0) {
                Slot *t = (Slot *)list->count;

                if (t != 0)
                    t->next = s;
                else
                    list->last = s;
                s->next = 0;
                list->count = (int)s;
                *(int *)list = *(int *)list + 1;
            }
            k--;
            s->i0 = 0;
            s->i4 = 0;
            s->i8 = 0;
            s->iC = m1;
            s->i10 = 0;
            s->i54 = 0;
            s->s50 = m1;
            s->s52 = m1;
            s++;
        } while (k != 0);}
    }
    i = a1;
    if (i < 0x14) {
        Slot *s2 = (Slot *)((char *)(i * 0x60 + (int)c) + 0x250);
        do {
            i++;
            s2->i0 = 0;
            s2->i4 = 0;
            s2->i8 = 0;
            s2->iC = -1;
            s2->i10 = 0;
            s2->i54 = 0;
            s2->s50 = -1;
            s2->s52 = -1;
            s2++;
        } while (i < 0x14);
    }
}
