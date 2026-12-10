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

extern float RO_001800A0;

#ifdef NONMATCHING /* 20 diffs with -fno-strict-aliasing (31 before this: the first fill loop uses a -1 pinned to $a0, the second walks a slot pointer pinned to $a0 from an offset-first i * 0x60 + c; earlier 45; 52 without the flag, 75 before that), same size. The list head is cleared and incremented through list, not c + 0x244, and b[0] is cleared first: Slot is 0x60 bytes (pad after next), the RO_001800A0 load is hoisted into a local, and the first loop counts down a separate counter so a1 stays live in t5 like the Original. Left: scheduling of the header stores and loop setup, and the first loop's slot pointer and counter swap registers ($v1/$a1 in the Original, $a0/$v1 here); declaration order does not move it. */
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
    char *b4 = c + 4, *b8 = c + 8, *bC = c + 0xC, *b10 = c + 0x10;

    *(int *)list = 0;
    list->last = 0;
    list->count = 0;
    *(int *)(c + 0x238) = 0;
    b[2] = 0;
    b[1] = 0;
    *(int *)c = 0;
    p = (int *)(c + 0x14);
    off = 0;
    n = 9;
    f = RO_001800A0;
    do {
        *(int *)(b4 + off) = -1;
        *(int *)(b8 + off) = -1;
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
        s = (Slot *)(c + 0x250);
        k = a1;
        {register int m1 __asm__("$4") = -1;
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
        register Slot *s2 __asm__("$4") = (Slot *)((char *)(i * 0x60 + (int)c) + 0x250);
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
#endif
