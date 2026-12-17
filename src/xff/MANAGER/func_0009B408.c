/* Parked: 103 diffs (was 117; an empty asm after a = s[0], found by tools/sweep.py). Returns the surface vertex for a collision-tree node: for a direct entry (a != -1) it transforms the source vertex by the node matrix into the layout surface record when not yet built. Otherwise it sums the referenced vertices (each built on demand) into the shared record with VU0 and marks both modified. Remaining: the Original hoists the -1 constant before the register saves, and the lp/s registers are swapped in the list walk. */
#ifdef NONMATCHING
extern void EntryModifiedManager(void *, int);

#define XFORM(src, mt, out)                                                    \
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"                               \
                         "lqc2 vf14, 0x0(%1)\n"                              \
                         "lqc2 vf15, 0x10(%1)\n"                             \
                         "lqc2 vf16, 0x20(%1)\n"                             \
                         "lqc2 vf17, 0x30(%1)\n"                             \
                         "vmulax.xyzw ACC, vf14, vf8x\n"                     \
                         "vmadday.xyzw ACC, vf15, vf8y\n"                    \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"                    \
                         "vmaddw.xyzw vf10, vf17, vf8w\n"                    \
                         "sqc2 vf10, 0x0(%2)\n"                              \
                         : : "r"(src), "r"(mt), "r"(out) : "memory")

char *func_0009B408(char *obj, int idx)
{
    char *cls;
    char *grp;
    char *m0;
    char *base;
    char *ent;
    char *ent0;
    char *tab;
    char *recs;
    int a, b, b_;
    char *ret;
    char *dst;
    char *r;
    char *e;
    char *t;
    char *mt;
    int *lp;
    int *s;
    int n;

    cls = obj + 0x154;
    grp = *(char **)(*(char **)(obj + 0x184) + 0x20);
    ent = *(char **)(cls + 0x20) + 0x28;
    base = *(char **)(cls + 8);
    m0 = *(char **)(grp + 0x18) + idx * 64;
    ent0 = *(char **)(*(char **)(cls + 0x20) + 0x24);
    tab = *(char **)(grp + 8);
    a = *(int *)m0;
    recs = *(char **)(grp + 0x14);
    b = *(int *)(m0 + 4);
    if (a != -1) {
        e = (char *)(a * 96 + (int)ent0);
        t = *(char **)(tab + a * 144 + 4);
        mt = (char *)(a * 64 + (int)base);
        dst = *(char **)(e + 0x14) + b * 16;
        ret = dst;
        if (*(unsigned char *)(*(int *)(e + 8) + b) == 0) {
            XFORM(b * 16 + t, mt, dst);
            EntryModifiedManager(e, b);
            ret = dst;
        }
    } else {
        ret = *(char **)(ent + 0x14) + b * 16;
        if (*(unsigned char *)(*(int *)(ent + 8) + b) == 0) {
            lp = *(int **)(recs + b * 4);
            s = lp + 1;
            a = s[0];
            __asm__ volatile("");
            b_ = s[1];
            e = (char *)(a * 96 + (int)ent0);
            t = *(char **)(tab + a * 144 + 4);
            mt = (char *)(a * 64 + (int)base);
            dst = *(char **)(e + 0x14) + b_ * 16;
            r = dst;
            if (*(unsigned char *)(*(int *)(e + 8) + b_) == 0) {
                XFORM(b_ * 16 + t, mt, dst);
                EntryModifiedManager(e, b_);
            }
            __asm__ __volatile__("lqc2 vf31, 0x0(%0)\n" : : "r"(r) : "memory");
            n = *lp - 2;
            s += 2;
            while (n != -1) {
                a = s[0];
                __asm__ __volatile__("vmove.xyzw vf29, vf31\n" : : : "memory");
                b_ = s[1];
                e = (char *)(a * 96 + (int)ent0);
                t = *(char **)(tab + a * 144 + 4);
                mt = (char *)(a * 64 + (int)base);
                dst = *(char **)(e + 0x14) + b_ * 16;
                r = dst;
                if (*(unsigned char *)(*(int *)(e + 8) + b_) == 0) {
                    XFORM(b_ * 16 + t, mt, dst);
                    EntryModifiedManager(e, b_);
                }
                __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                                     "vadd.xyzw vf31, vf29, vf30\n"
                                     : : "r"(r) : "memory");
                n--;
                s += 2;
            }
            __asm__ __volatile__("sqc2 vf31, 0x0(%0)\n" : : "r"(ret) : "memory");
            EntryModifiedManager(ent, b);
        }
    }
    return ret;
}
#endif
