#ifdef NONMATCHING
/* Parked: 12 diffs, same size. out is pinned to s5 and the inner index to s4 like the Original.
   max is loaded before the count clamp. The inner skip test computes attr & 4 through an opaque
   copy before testing (attr & 3) == 1, which gives the Original's beql/bnel pair, and p += 2 comes
   before i++ so i++ fills the loop branch's delay slot. Remaining: the Original loads out first in
   the prologue (max into $a0, item in the beq delay slot), the two masks land in swapped registers
   (v0 = attr & 4 in the Original), and the max reload uses v1/v0 instead of v0/v1. A permuter run
   found nothing that keeps the register pins. */
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void GetCollisionDBNext3Direct(void *out, void *surface);
extern void MakeCollisionEdgePointer(void *out, void *surface, int index);

static int func_0007C828(char *obj, int *db)
{
    int count = 0;
    int nb = db[1];
    int n = db[0];
    register char *out __asm__("$21") = *(char **)(obj + 0x24);
    int max;
    int *item;
    int next[6];

    max = *(short *)(obj + 0x10);
    if (nb < n)
        n = nb;
    n--;
    item = (int *)db[3];
    for (; n != -1; n--, item += 2) {
        unsigned long attr;
        int *p;
        register int i __asm__("$20");
        int k;

        if (item[0] == 0)
            continue;
        attr = *GetCollisionDBAttributeAdr(item);
        if ((attr & 3) != 1 && (attr & 4) == 0)
            continue;
        GetCollisionDBNext3Direct(next, item);
        p = next;
        for (i = 0, k = 2; k != -1; k--, p += 2, i++) {
            if (p[0] == 0)
                continue;
            attr = *GetCollisionDBAttributeAdr(p);
            {
                unsigned long a4 = attr & 4;
                __asm__("" : "+r"(a4));
                if ((attr & 3) == 1)
                    continue;
                if (a4 != 0)
                    continue;
            }
            MakeCollisionEdgePointer(out, item, i);
            out += 0x14;
            count++;
            if (count >= max)
                return count;
        }
    }
    return count;
}
#endif
