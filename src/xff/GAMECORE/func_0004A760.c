typedef int s128 __attribute__((mode(TI)));
typedef union 
{
    s128 q;
    float f[4];
} Vec4;
typedef struct 
{
    char pad0[0x10];
    int f10;
    int f14;
    char pad18[0x1C - 0x18];
    int f1C;
    char pad20[0x48 - 0x20];
    int f48;
    char pad4C[0x50 - 0x4C];
    int f50;
} Def;
typedef struct 
{
    int f0;
    Def *f4;
    int f8;
    int fC;
    int f10;
    int f14[7];
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    float f44;
    int f48;
    int f4C;
    s128 f50;
    s128 f60;
    s128 *f70;
    s128 *f74;
    int f78;
    float f7C;
    int f80;
    int f84;
    char pad88[0xB0 - 0x88];
    Vec4 fB0;
    Vec4 fC0;
    s128 fD0;
    char padE0[0xF0 - 0xE0];
    Vec4 fF0;
    char pad100[0x350 - 0x100];
    float f350;
    char pad354[0x370 - 0x354];
    s128 f370;
    char pad380[0x384 - 0x380];
    int f384;
} Obj;
extern char gcGlobalVar[];
extern char rootPtn[];
extern char *GetLayoutClass(int);
extern int SCRGetFirstObj(void *);
extern void scrRun(void);
extern void *iosMallocAlign(int, int, int);
extern int meshCreate(void *, int, int, int, int);
extern float iosGetRandom(void);
extern void func_00045458(Obj *, Def *, int);
extern void func_0004A3D0(Obj *, int, int);
inline static void normalize(void *v)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                           "vmul.xyz vf7, vf5, vf5\n"
                           "vmulax.w ACC, vf0, vf7x\n"
                           "vmadday.w ACC, vf0, vf7y\n"
                           "vmaddz.w vf7, vf0, vf7z\n"
                           "vrsqrt Q, vf0w, vf7w\n"
                           "vwaitq\n"
                           "vmulq.xyz vf5, vf5, Q\n"
                           "sqc2 vf5, 0x0(%0)\n"
                           : : "r"(v) : "memory");
}

inline static void vscale4(void *out, void *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                           "qmtc2.ni %2, vf6\n"
                           "vmulx.xyzw vf5, vf5, vf6x\n"
                           "sqc2 vf5, 0x0(%0)\n"
                           : : "r"(out), "r"(v), "r"(s) : "memory");
}

inline static void vadd4(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                           "lqc2 vf6, 0x0(%2)\n"
                           "vadd.xyzw vf7, vf5, vf6\n"
                           "sqc2 vf7, 0x0(%0)\n"
                           : : "r"(out), "r"(a), "r"(b) : "memory");
}

#ifdef NONMATCHING /* 6 diffs, same word count. The mesh loop is an if (n > 0) do-while with j = 0 inside the guard, which puts j = 0 in the blez delay slot like the Original. Storing f350 just before the step load and writing the mesh handles as o->f14[j] fix the f350/step order and the $s3/$s4 swap. An empty volatile asm at the top of the final loop stops gcc strength-reducing A - 1 into its own register, so it is recomputed at the top like the Original (22 to 7). Left: the Original computes the rootPtn upper half before the n > 0 guard (a rootPtn local is far worse, 131). */
static void func_0004A760(Obj *o, int heap, Def *d, int lev)
{
    Vec4 step;
    int i;
    s128 *t;
    float r;
    float h;
    while ((o->f8 = SCRGetFirstObj(gcGlobalVar + 0x2B0)) == 0)
    {
        scrRun();
    }

    o->f0 = heap;
    {
        int c = d->f14;
        o->f80 = 0;
        o->f84 = c;
    }
    o->f70 = iosMallocAlign(heap, o->f84 * 16, 16);
    t = iosMallocAlign(heap, o->f84 * 16, 16);
    o->f384 = 0;
    o->f74 = t;
    o->f7C = 0.5f;
    do {
        o->f4C = 0;
        *(int *)&o->f4 = (int)d;
        o->fC = d->f10;
        o->f50 = *(*((s128 **) (GetLayoutClass(o->f8) + 0x134)));
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&o->f60) : "memory");
        if (lev < d->f1C) {
            int n = d->f50;
            int *p;
            o->f10 = 1;
            if (n > 0) {
                p = o->f14;
                do {
                    n--;
                    *(p++) = 0;
                } while (n != 0);
            }
            o->f34 = d->f48;
        } else {
            int rest = o->f84 * 2;
            int k = 0;
            int n = d->f50;
            int j;
            o->f10 = 0;
            if (n > 0) {
            j = 0;
            do {
                int m;
                if (j == (n - 1)) {
                    m = meshCreate(rootPtn, 2, rest / 2, 1, 0);
                } else {
                    rest -= 58;
                    m = meshCreate(rootPtn, 2, 30, 1, 0);
                }
                if (m) {
                    func_0004A3D0(o, m, k);
                }
                o->f14[j] = m;
                k += 29;
            } while (++j < n);
            }
            o->f34 = 0;
        }
        func_00045458(o, d, lev);
        o->f370 = o->fD0;
        *((float *) (((char *) o) + 0x374)) = *((float *) (((char *) o) + 0xB4));
        o->fF0.f[0] = (2.0f * iosGetRandom()) - 1.0f;
        o->fF0.f[1] = (2.0f * iosGetRandom()) - 1.0f;
        o->fF0.f[2] = (2.0f * iosGetRandom()) - 1.0f;
        normalize(&o->fF0);
        r = 2.0f * iosGetRandom();
        o->f38 = 1;
        o->f44 = 10.0f;
        o->f3C = 0;
        o->fF0.f[3] = r - 1.0f;
        o->f40 = 0;
        o->f48 = 0;
        o->f350 = 1.0f;
        step.q = o->fC0.q;
        {
            Vec4 *A = (Vec4 *)o->f70;
            Vec4 *B = (Vec4 *)o->f74;
            Vec4 *P;
            vscale4(&step, &step, -o->f7C);
            h = 0.5f;
            A->q = o->fB0.q;
            A->f[3] = h;
            i = 1;
            goto check;
            loop:
            __asm__ __volatile__("");
            P = A - 1;
            vadd4(A, P, &step);
            A->f[3] = h;
            i++;
            check:
            (B++)->q = (A++)->q;
            if (i < o->f84) goto loop;
        }
    } while (0);
}
#endif
