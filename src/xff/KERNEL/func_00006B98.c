/* func_00006B98: runs the track A byte stream of a Shock_Decode node (static, called from
   Shock_Decode in Shock_Decode.c).
   Parked: 5 differing words, try_compilers -O2 -G0, all in the final 0x80 check. Without
   the $a0 pin on p it scores 17: p and c swap $a0/$a1 across the loop (global-alloc
   priority). The fields are read directly (no locals), the loop is rotated with
   goto test, and the redundant ret = 0 before it keeps the entry block so its loads
   cross-jump into the end of the callback block as in the Original. */
#ifdef NONMATCHING
typedef struct ShockNode {
    unsigned char kind;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char *a;
    unsigned short s8;
    unsigned short sA;
    unsigned short sC;
    unsigned short sE;
    short s10;
    short s12;
    unsigned char *b;
    unsigned short s18;
    unsigned short s1A;
    unsigned short s1C;
    unsigned short s1E;
    short s20;
    short s22;
    unsigned char c24;
    unsigned char c25;
    unsigned char c26;
    unsigned char c27;
} ShockNode;
int func_00006B98(ShockNode *n, void (*cb)(ShockNode *, unsigned char *)) {
    int ret = 0;
    register unsigned char *p asm("$4");
    int c;
    int x;
    unsigned char b;
    int d;
    int t;
    int e;
    unsigned short s10;

    if ((unsigned char)(n->kind & 1) == 0)
        return 0;
    if (n->a == 0) {
        n->kind &= 0xFE;
        return 0;
    }
    ret = 0;
    goto test;
    do {
        if (c == 0x80)
            goto stop;
        if (c & 0x80) {
            switch (c & 0x3F) {
            case 0x3F:
                n->s8 += (signed char)p[1] + 2;
                if (cb != 0)
                    cb(n, n->a + n->s8);
                break;
            case 1:
                n->s8 += (signed char)p[1];
                break;
            case 2:
                n->c26 = p[1];
                n->s8 += 2;
                break;
            case 3:
                if (n->c26 != 0) {
                    n->c26--;
                    n->s8 += (signed char)p[1];
                } else {
                    n->s8 += 2;
                }
                break;
            }
        } else {
            t = n->sA + (c & 0x3F);
            s10 = n->s10;
            n->sA = t;
            n->sC = s10;
            e = (t * n->b3) >> 6;
            n->sE = e;
            n->s12 = d = e - s10;
            if ((short)d <= 0) {
                n->sE = s10 + 1;
                n->s12 = 1;
            }
        }
    test:
        p = n->a + n->s8;
        c = *p;
    } while (n->s12 == 0);
    n->s10++;
    if (c & 0x40) {
        b = n->b2;
        if (b >> 7) {
            x = b >> 4;
            ret = x == 15;
            if (n->s10 % (x - 5) != 0)
                ret = 1;
        } else {
            ret = n->s10 % (9 - (b >> 4)) == 0;
        }
    }
    if (n->s10 >= n->sE) {
        n->s12 = 0;
        c = n->a[++n->s8];
        if (c == 0x80) {
        stop:
            n->kind &= 0xFE;
        }
    }
    return ret;
}
#endif
