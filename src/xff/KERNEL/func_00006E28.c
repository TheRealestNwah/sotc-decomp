/* Runs the track B byte stream of a Shock_Decode node (static, called from Shock_Decode). */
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
static int func_00006E28(ShockNode *n, void (*cb)(ShockNode *, unsigned char *)) {
    int ret = 0;
    int cnt = 0;
    int sum = 0;
    unsigned char *p;
    int c;
    int d;
    int t;
    int e;
    unsigned short s20;
    unsigned short pos;

    if ((n->kind & 0x10) == 0)
        return 0;
    if (n->b == 0) {
        n->kind &= 0xEF;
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
                    cb(n, p);
                break;
            case 0:
                n->s18 += (signed char)p[1];
                break;
            case 1:
                n->c27 = p[1];
                n->s18 += 2;
                break;
            case 2:
                if (n->c27 != 0) {
                    n->c27--;
                    n->s18 += (signed char)p[1];
                } else {
                    n->s18 += 2;
                }
                break;
            }
        } else {
            t = n->s1A + (c & 0x3F);
            s20 = n->s20;
            n->c25 = p[1];
            n->s1C = s20;
            n->s1A = t;
            e = (t * n->b3) >> 6;
            n->s1E = e;
            n->s22 = d = e - s20;
            if ((short)d <= 0) {
                n->s18 += 2;
                cnt++;
                n->s22 = 0;
                sum += n->c25;
            } else if (cnt != 0) {
                n->c25 = sum / cnt;
                sum = 0;
                n->s18 -= 2;
                n->s1E = s20 + 1;
                n->s22 = 1;
                n->s1A = t - (c & 0x3F);
                cnt = 0;
            }
        }
    test:
        pos = n->s18;
        p = n->b + pos;
        c = *p;
    } while (n->s22 == 0);
    n->s20++;
    ret = (n->c24 * (n->s1E - n->s20) + n->c25 * (n->s20 - n->s1C)) / n->s22 * n->b2 / 255;
    if (n->s20 >= n->s1E) {
        n->c24 = n->c25;
        n->s18 = pos + 2;
        n->s22 = 0;
        c = n->b[n->s18];
        if (c == 0x80) {
        stop:
            n->kind &= 0xEF;
        }
    }
    return ret;
}
