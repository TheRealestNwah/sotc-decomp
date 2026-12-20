/* Build the list of up to seven visible nodes shared by fallenLeafMain and
   arrowWaterMain (-fno-strict-aliasing). The Original rebuilds the mask,
   object table address and 0.05f in each iteration; the empty asm operands
   keep them in the loop. Volatile asm after each entry load keeps it ahead
   of the constant that follows, and idx * 4 is pinned to $a0. */
typedef int s128 __attribute__((mode(TI)));
extern int DldSysUndefSymbol;
extern char gcGlobalVar[];
extern void *SCRGetFirstObj(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, void *, int);

static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldResolveB(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int m;
    int off;
    char *t;
    __asm__ __volatile__("" : "+r"(v));
    m = 0x3FFFF;
    __asm__ __volatile__("" : "+r"(m));
    off = v & m;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static void func_00053058(char *obj, char *work, char *scale)
{
    char *p;
    char *list;
    int count = 0;
    int n = 0;
    char *e;
    char *out;
    char *base;
    int i;

    p = dldResolve((unsigned int *)(*(char **)(obj + 0x1C) + 0x1C));
    list = dldResolve((unsigned int *)(p + 0xC));
    base = work + 0x10;
    if (list != 0)
        count = dldCount((unsigned int *)(p + 0xC));
    if (count > 0) {
        __asm__("" : "+r"(n));
        __asm__ volatile("");
        out = (char *)(n * 0x20 + (unsigned int)base);
        e = list;
        for (i = count; i != 0; i--, e += 0x14) {
            char *node = dldResolveB((unsigned int *)e);
            char *objs;
            void *first;
            s128 pos[2];
            float k;
            int idx;

            idx = *(int *)(e + 4);
            __asm__ __volatile__("" : "+r"(idx));
            objs = gcGlobalVar + 0x2A8;
            __asm__ __volatile__("" : "+r"(objs));
            { register int a0 asm("$4") = idx * 4; first = SCRGetFirstObj((char *)(a0 + (int)objs)); }

            if (first != 0 && node != 0 && n < 7) {
                GetMotionNodeQuaternionPos(&pos[1], &pos[0], first, *(void **)(node + 8), 1);
                if (*(int *)(e + 0x10) == 0) {
                    float sc = *(float *)(scale + 0x24);

                    k = 0.05f;
                    __asm__ __volatile__("" : "+f"(k) : "f"(((float *)pos)[1]));
                    if (!(((float *)pos)[1] <= sc + k))
                        continue;
                }
                n++;
                *(s128 *)out = pos[0];
                *(float *)(out + 0x10) = *(float *)(e + 8);
                *(float *)(out + 0x14) = *(float *)(e + 0xC);
                out += 0x20;
            }
        }
    }
    *(int *)work = n;
}
