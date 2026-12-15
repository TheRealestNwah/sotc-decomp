/* Collision surface callback: tests each surface against the query sphere and calls the two context callbacks. The first callback takes three arguments, and the plane is built like GetCollisionDBPlane's (computePlane, one asm per instruction, two returns). */
extern void *getLayoutClassCollisionIndepSurfBoundary(int, int, int);
extern void func_000999E0(int *, int *, int, int, int);
extern void EntryModifiedManager(void *, int);
extern int CheckCollisionFinderExistData(int, int, int);
extern void EntryCollisionFinder(int, int, int);
static inline void computePlane(float *out, int *v)
{
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[0]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n""vsub.xyzw vf31, vf29, vf30\n""vmove.xyzw vf18, vf31\n""vmove.xyzw vf29, vf30\n" : : "r"(v[1]) : "memory");
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(v[2]) : "memory");
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30");
    __asm__ __volatile__("vmove.xyzw vf29, vf18");
    __asm__ __volatile__("vmove.xyzw vf30, vf31");
    __asm__ __volatile__("vopmula.xyz ACC, vf29, vf30");
    __asm__ __volatile__("vopmsub.xyz vf31, vf30, vf29");
    __asm__ __volatile__("vsub.w vf31, vf31, vf31");
    __asm__ __volatile__("vmove.xyzw vf29, vf31");
    __asm__ __volatile__("vmul.xyz vf7, vf29, vf29");
    __asm__ __volatile__("vmulax.w ACC, vf0, vf7x");
    __asm__ __volatile__("vmadday.w ACC, vf0, vf7y");
    __asm__ __volatile__("vmaddz.w vf7, vf0, vf7z");
    __asm__ __volatile__("vrsqrt Q, vf0w, vf7w");
    __asm__ __volatile__("vwaitq");
    __asm__ __volatile__("vmulq.xyz vf29, vf29, Q");
    __asm__ __volatile__("vmove.xyzw vf31, vf29");
    __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n""lqc2 vf5, 0x0(%1)\n""vmul.xyz vf5, vf4, vf5\n""vaddy.x vf5, vf5, vf5y\n""vaddz.x vf5, vf5, vf5z\n""vsubw.xyzw vf6, vf0, vf0w\n""vsubx.w vf4, vf6, vf5x\n""sqc2 vf4, 0x0(%0)\n" : : "r"(out), "r"(v[0]) : "memory");
}

static inline float *getPlane(int layout, int key, int *v, int *aux)
{
    char *ent = (char *)*(int *)(*(int *)((char *)layout + 0x174) + 0x24) + 0x30;
    float *dst = (float *)(*(char **)(ent + 0x14) + key * 16);
    if (*(unsigned char *)(*(int *)(ent + 8) + key) != 0) return dst;
    func_000999E0(v, aux, layout, 0, key);
    computePlane(dst, v);
    EntryModifiedManager(ent, key);
    return dst;
}

static void func_0009A7C0(int *ctx, int *list, int idx)
{
    int n;
    unsigned short *p;
    int layout, key;
    int *pos;
    float rad;
    float *dst;
    float f1, f0;
    char *s;
    int packed;
    int (*cb1)(char *, int, int);
    int (*cb2)(int *, int);
    int v[4];
    int aux[4];
    unsigned short *e;

    layout = ctx[2];
    pos = (int *)ctx[8];
    rad = *(float *)((char *)ctx + 0x18);
    e = (unsigned short *)(list[1] + idx * 4);
    p = (unsigned short *)(list[0] + e[1] * 2);
    n = e[0];
    while (n-- != 0) {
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
                dst = getPlane(layout, key, v, aux);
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
                         : "=f"(f1) : "r"(dst), "r"(pos) : "memory");
                if ((f1 < 0.0f ? -f1 : f1) < rad) {
                    cb2 = (int (*)(int *, int))ctx[11];
                    packed = key | 0x80000000;
                    if (cb2 != 0) {
                        int u = ctx[12];
                        v[0] = ctx[1];
                        v[1] = packed;
                        if (cb2(v, u) == 0) goto next;
                    }
                    if (CheckCollisionFinderExistData(ctx[0], ctx[13], key) == 0)
                        EntryCollisionFinder(ctx[0], ctx[1], packed);
                }
            }
        }
next:
        p++;
    }
}
