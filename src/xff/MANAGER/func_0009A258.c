/* Parked: 46 diffs. Same shape as func_0009A508, with int surface lists and a count-1 loop: cb1 takes the surface pointer, the VU0 loads read p1[] through separate asm inputs, the plane test is split by sign, and the cb2 arguments are stored only when cb2 is set. The entry pointer is read through a copy (e2) and the "not yet built" test goes through a flag, as the permuter found. Remaining: one extra saved register (frame 0x80 against 0x70) and the loop count is tested before its decrement. */
#ifdef NONMATCHING
extern void *getLayoutClassCollisionIndepSurfBoundary(int, int, int);
extern void func_000999E0(int *, int *, int, int, int);
extern void EntryModifiedManager(void *, int);
extern int CheckCollisionFinderExistData(int, int, int);
extern void EntryCollisionFinder(int, int, int);

void func_0009A258(int *ctx_, int *list, int idx)
{
    register int *ctx __asm__("$17") = ctx_;
    int n;
    int *p;
    int layout;
    int key;
    int *pos;
    float rad;
    char *cls;
    register char *ent __asm__("$19");
    char *rec;
    register float *dst __asm__("$16");
    int fresh;
    char *e2;
    float f1, f0;
    int p1[4];
    int p2[4];
    int *v0p, *v1p, *v2p;
    char *s;
    int packed;
    int (*cb1)(char *, int, int);
    int (*cb2)(int *, int);

    layout = ctx[2];
    pos = (int *)ctx[8];
    rad = *(float *)((char *)ctx + 0x18);
    {
        int *cnt = (int *)(list[1] + idx * 8);
        n = cnt[0] - 1;
        p = (int *)(list[0] + cnt[1] * 4);
    }
    if (n != -1) do {
        {
            key = *p;
            s = (char *)getLayoutClassCollisionIndepSurfBoundary(layout, 0, key);
            f0 = *(float *)(s + 0xC) + rad;
            f0 = f0 * f0;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                             : "=f"(f1) : "r"(s), "r"(pos) : "$2", "memory");
            if (f1 < f0) {
                cb1 = (int (*)(char *, int, int))ctx[10];
                if (cb1 == 0 || cb1(s, ctx[3], ctx[12]) != 0) {
                    cls = (char *)layout;
                    ent = (char *)*(int *)(*(int *)(cls + 0x174) + 0x24) + 0x30;
                    e2 = ent;
                    rec = (char *)*(int *)(e2 + 0x14);
                    dst = (float *)(rec + key * 16);
                    fresh = *(unsigned char *)(*(int *)(e2 + 8) + key) == 0;
                    if (fresh) {
                        func_000999E0(p1, p2, layout, 0, key);
                        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(p1[0]) : "memory");
                        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
                             :  : "r"(p1[1]) : "memory");
                        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf29, vf18\n"
                         "vmove.xyzw vf30, vf31\n"
                         "vopmula.xyz ACC, vf29, vf30\n"
                         "vopmsub.xyz vf31, vf30, vf29\n"
                         "vsub.w vf31, vf31, vf31\n"
                         "vmove.xyzw vf29, vf31\n"
                         "vmul.xyz vf7, vf29, vf29\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf29, vf29, Q\n"
                         "vmove.xyzw vf31, vf29\n"
                         "sqc2 vf31, 0x0(%1)\n"
                             :  : "r"(p1[2]), "r"(dst) : "memory");
                        __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsubw.xyzw vf6, vf0, vf0w\n"
                         "vsubx.w vf4, vf6, vf5x\n"
                         "sqc2 vf4, 0x0(%0)\n"
                             :  : "r"(dst), "r"(p1[0]) : "memory");
                                                EntryModifiedManager(e2, key);
                    }
                    {register float *q __asm__("$2") = dst;
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                             : "=f"(f1) : "r"(q), "r"(pos) : "memory");}
                    f0 = 0.0f;
                    if (f1 < f0 ? -f1 < rad : f1 < rad) {
                        cb2 = (int (*)(int *, int))ctx[11];
                        packed = key | 0x80000000;
                        if (cb2 != 0) {
                            p1[0] = ctx[1];
                            p1[1] = packed;
                            if (cb2(p1, ctx[12]) == 0)
                                goto next;
                        }
                        if (CheckCollisionFinderExistData(ctx[0], ctx[13], key) == 0)
                            EntryCollisionFinder(ctx[0], ctx[1], packed);
                    }
                }
            }
        next:
            p++;
        }
        } while (--n != -1);
}
#endif
