typedef int u128 __attribute__((mode(TI)));
typedef struct {
    float p[24][4] __attribute__((aligned(16)));
    u128 pos[48];
    u128 st[24];
    u128 color[24];
    int n;
} Prim;
typedef struct {
    char *ctx;
} GlState;
extern GlState D_00130480;
extern float B_00147AA0[][16];
extern int B_001482A0;
extern unsigned int D_001356B0[];
extern float D_001356C8[];
extern void func_000145C8(Prim *, Prim *, int);
extern void func_00010B10(Prim *);
inline static void Lerp(void *dst, void *a, void *b, float t)
{
    __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"
                         "lqc2 vf30, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf31\n"
                         "vsub.xyzw vf30, vf30, vf29\n"
                         "vmulx.xyzw vf30, vf30, vf31x\n"
                         "vadd.xyzw vf30, vf29, vf30\n"
                         "sqc2 vf30, 0x0(%0)\n"
                         :
                         : "r"(dst), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

inline static int Clip(void *dst, void *src)
{
    int c;
    __asm__ __volatile__("lqc2 vf27, 0x0(%2)\n"
                         "vmulax.xyzw ACC, vf11, vf27x\n"
                         "vmadday.xyzw ACC, vf12, vf27y\n"
                         "vmaddaz.xyzw ACC, vf13, vf27z\n"
                         "vmaddw.xyzw vf27, vf14, vf27w\n"
                         "vmulax.xyzw ACC, vf15, vf27x\n"
                         "vmadday.xyzw ACC, vf16, vf27y\n"
                         "vmaddaz.xyzw ACC, vf17, vf27z\n"
                         "vmaddw.xyzw vf27, vf18, vf27w\n"
                         ".word 0x4BDBD9FF\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "sqc2 vf27, 0x0(%1)\n"
                         "cfc2.ni %0, $vi18\n"
                         : "=&r"(c)
                         : "r"(dst), "r"(src));
    return c;
}

/* Clips a polygon against the six planes of the view volume, one plane at a time. */
static void func_00010EF8(Prim *in, Prim *out)
{
    Prim *buf[2];
    unsigned int plane;

    buf[0] = in;
    buf[1] = out;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x10(%0)\n"
                         "lqc2 vf13, 0x20(%0)\n"
                         "lqc2 vf14, 0x30(%0)\n"
                         "lqc2 vf15, 0x0(%1)\n"
                         "lqc2 vf16, 0x10(%1)\n"
                         "lqc2 vf17, 0x20(%1)\n"
                         "lqc2 vf18, 0x30(%1)\n"
                         :
                         : "r"(B_00147AA0[B_001482A0]), "r"(D_00130480.ctx + 0x5E0));
    for (plane = 0; plane < 6; plane++) {
        unsigned int a = D_001356B0[plane];
        int bit = 1 << a;
        unsigned int axis = a >> 1;
        unsigned int sgn = a & 1;
        unsigned int mask = (bit << 6) | bit;
        float d0;
        float d1;
        int i;
        Prim *t;

        Clip(&buf[0]->p[0], &buf[0]->pos[0]);
        d1 = buf[0]->p[0][axis] - buf[0]->p[0][3] * D_001356C8[sgn];
        if (d1 < 0.0f) {
            d1 = -d1;
        }
        buf[1]->n = 0;
        for (i = 0; i < buf[0]->n; i++) {
            int j = (i + 1) % buf[0]->n;
            int c = Clip(&buf[0]->p[j], &buf[0]->pos[j]);

            d0 = d1;
            d1 = buf[0]->p[j][axis] - buf[0]->p[j][3] * D_001356C8[sgn];
            if (d1 < 0.0f) {
                d1 = -d1;
            }
            c &= mask;
            if (c == 0) {
                func_000145C8(buf[1], buf[0], i);
            } else if (c == 1 << D_001356B0[plane]) {
                Prim *o;
                Prim *s;
                int n;
                float f;

                func_000145C8(buf[1], buf[0], i);
                o = buf[1];
                s = buf[0];
                n = o->n;
                f = d0 / (d0 + d1);
                Lerp(&o->pos[n], &s->pos[i], &s->pos[j], f);
                Lerp(&o->st[n], &s->st[i], &s->st[j], f);
                Lerp(&o->color[n], &s->color[i], &s->color[j], f);
                o->n = n + 1;
            } else if (c == (1 << D_001356B0[plane]) << 6) {
                Prim *o = buf[1];
                Prim *s = buf[0];
                int n = o->n;
                float f = d1 / (d0 + d1);

                Lerp(&o->pos[n], &s->pos[j], &s->pos[i], f);
                Lerp(&o->st[n], &s->st[j], &s->st[i], f);
                Lerp(&o->color[n], &s->color[j], &s->color[i], f);
                o->n = n + 1;
            }
        }
        t = buf[0];
        buf[0] = buf[1];
        buf[1] = t;
        t->n = 0;
    }
    func_00010B10(buf[0]);
}
