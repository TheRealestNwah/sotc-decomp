/* Parked: 6 diffs, same size (237 words, includes the func_00071AB8 tail). Fills a fog
   collision work from a definition by kind: kinds 15-16 and 18-21 set the color flags and
   copy the color bytes (float to unsigned byte) and two float triples, 17 copies two quads
   and a half-scaled vector, 32 a half-scaled vector; all then set flag 0x800 unless the
   format is full-fix. Case 17 copies each quad through a temp pinned to $2 or $3, as the
   Original does. Remaining: the scheduling of the case-17 w+0x20 address and b+0x30 step
   around the flag store and the VU scale setup. func_00071AF0 (its caller, 1 diff) matches once this function has a body
   in the same file, so both can land together when this one matches. */
#ifdef NONMATCHING
extern int IsFullFixFormat(int);

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

typedef int s128 __attribute__((mode(TI)));

static int func_00071738(unsigned char *w, char *a, char *b, int pass)
{
    register int kind __asm__("$7") = *(int *)a;
    int ret = 0;
    int flags;
    int nf;
    register float *p __asm__("$4");

    switch (kind) {
    case 15:
    case 16:
        flags = *(int *)(w + 0x40);
        if (flags & 0x10)
            return 0;
        goto common;
    case 18:
    case 19:
    case 20:
    case 21:
        flags = *(int *)(w + 0x40);
    common:
        p = 0;
        __asm__("" : "+r"(kind));
        { switch (kind) {
        case 15:
            p = (float *)(b + 0x10);
            nf = flags | 0x11; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 16:
            p = (float *)(b + 0x10);
            nf = flags | 0x12; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 18:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 9))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x15; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 19:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 0xA))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x16; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 20:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 5))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x19; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 21:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 6))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x1A; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        } }
        __asm__("" : : "r"(kind));
        if (flags & 8) {
            w[0x51] = (unsigned int)p[0];
            w[0x52] = (unsigned int)p[1];
            w[0x53] = (unsigned int)p[2];
        } else {
            w[0x4E] = (unsigned int)p[0];
            w[0x4F] = (unsigned int)p[1];
            w[0x50] = (unsigned int)p[2];
            *(float *)(w + 0x58) = p[4];
            *(float *)(w + 0x5C) = p[5];
            *(float *)(w + 0x60) = p[6];
            *(float *)(w + 0x64) = p[8];
            *(float *)(w + 0x68) = p[9];
            *(float *)(w + 0x6C) = p[10];
        }
        break;
    case 32:
        *(int *)(w + 0x40) |= 0x80;
        scale4(w + 0x30, b + 0x30, 0.5f);
        break;
    case 17:
        if (*(int *)(w + 0x40) & 0x40)
            return 0;
        do { *(int *)(w + 0x40) |= 0x40; } while (0);
        {
            register s128 *q __asm__("$5") = (s128 *)(b + 0x10);
            __asm__("" : "+r"(q));
            { register s128 x __asm__("$2") = q[0];
            *(s128 *)w = x; }
            { register s128 y __asm__("$3") = q[1];
            *(s128 *)(w + 0x10) = y; }
        }
        scale4(w + 0x20, b + 0x30, 0.5f);
        break;
    default:
        goto end;
    }
    if (!IsFullFixFormat(**(int **)(a + 8)))
        *(int *)(w + 0x40) |= 0x800;
    ret = 1;
end:
    return ret;
}
#endif
