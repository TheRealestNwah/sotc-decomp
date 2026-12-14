/* Static particle update callback (create_particle_texture_and_get_id .. ClipCollisionDirectForParticle group). Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef union GWork {
    struct {
        char pad0[0xA8];
        union GWork *next;
    } s;
} GWork;

typedef struct GWorkList {
    int num;
    GWork *head;
    GWork *tail;
} GWorkList;

typedef struct {
    Vec4 v;
    float s;
    float a;
    float b;
    float c;
    float d;
} Step;

extern float *D_001370D8;
extern GWorkList B_001499B0;
extern float B_00149A8C;
extern float iosGetRandom(void);
extern float func_000C6688(float);
extern int func_000C1FF0(char *, char *, char *, char *, char *, char *, Step *);
extern void func_000C1638(char *, char *);

#define F(b, o) (*(float *)((b) + (o)))
#define I(b, o) (*(int *)((b) + (o)))
#define Q(b, o) (((Vec4 *)((b) + (o)))->q)
#define DT (*D_001370D8)

static inline int particleGWorkRemove(GWorkList *list, GWork *work)
{
    GWork *prev;
    GWork *cur;
    GWork *head;

    head = list->head;
    if (head != 0) {
        cur = head;
        prev = 0;
        do {
            if (cur == work) {
                if (prev != 0) {
                    prev->s.next = work->s.next;
                }
                if (list->head == work) {
                    list->head = work->s.next;
                }
                if (list->tail == work) {
                    list->tail = prev;
                }
                list->num--;
                return 1;
            }
            prev = cur;
            cur = cur->s.next;
        } while (cur != 0);
    }
    return 0;
}

static inline void particleGWorkAppend(GWorkList *list, GWork *work)
{
    if (work == 0) {
        return;
    }
    if (list->tail != 0) {
        list->tail->s.next = work;
    } else {
        list->head = work;
    }
    work->s.next = 0;
    list->tail = work;
    list->num++;
}

static inline void xformXYZW(void *v, void *m)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void scaleXYZ(void *out, void *a, float factor)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(factor) : "memory");
}

static inline int isFar(char *ctx)
{
    int n = I(ctx, 0x120) < 2;
    return n == 0;
}

static int func_000C17C8(char *p, char *e, char *ctx, char *res, char *prm, char *mtx)
{
    Step l;
    Step *s;
    float k;

    F(p, 0x44) += DT;
    if (F(p, 0x40) < F(p, 0x44)) {
        F(p, 0x40) = 0.0f;
        __asm__("");
        if (p != 0 && particleGWorkRemove((GWorkList *)(e + 0x124), (GWork *)p))
            particleGWorkAppend(&B_001499B0, (GWork *)p);
        return 1;
    }
    if (I(res, 0) == 2 || I(res, 0) == 3) {
        xformXYZW(p, mtx + 0x10);
        xformXYZW(p + 0x10, mtx + 0x10);
        xformXYZW(p + 0x20, mtx + 0x10);
        if (I(res, 0xC) == 2)
            xformXYZW(p + 0x30, mtx + 0x10);
    }
    s = &l;
    if (F(prm, 0x40) <= 0.0f) {
        s->v.q = Q(p, 0x20);
        s->s = F(prm, 0x3C);
    } else if (F(p, 0x44) < F(prm, 0x40)) {
        scaleXYZ(s, p + 0x20, F(prm, 0x38));
        s->s = F(prm, 0x3C);
    } else {
        scaleXYZ(s, p + 0x20, F(prm, 0x44));
        s->s = F(prm, 0x48);
    }
    if (F(prm, 0x6C) <= 0.0f || F(p, 0x44) < F(prm, 0x6C)) {
        s->a = F(prm, 0x64);
        s->b = F(prm, 0x68);
    } else {
        s->a = F(prm, 0x70);
        s->b = F(prm, 0x74);
    }
    if (F(prm, 0xEC) <= 0.0f || F(p, 0x44) < F(prm, 0xEC)) {
        s->c = F(p, 0xA0) * F(prm, 0xE4);
        s->d = F(prm, 0xE8);
    } else {
        s->c = F(p, 0xA0) * F(prm, 0xF0);
        s->d = F(prm, 0xF4);
    }
    F(p, 0x4C) += F(p, 0x50) * DT;
    if (F(p, 0x4C) < 0.0f)
        F(p, 0x4C) = 0.0f;
    F(p, 0x50) += l.a * DT;
    F(p, 0x50) *= func_000C6688(l.b);
    if (func_000C1FF0(p, e, ctx, res, prm, mtx, &l) == 1)
        return 1;
    F(p, 0x10) += l.v.f[0] * DT;
    F(p, 0x14) += (l.v.f[1] - F(p, 0x8C)) * DT;
    F(p, 0x18) += l.v.f[2] * DT;
    k = func_000C6688(l.s);
    if (k != 1.0f)
        scaleXYZ(p + 0x10, p + 0x10, k);
    F(p, 0x68) += F(p, 0x6C) * DT;
    if (F(p, 0x68) < 0.0f)
        F(p, 0x68) = 0.0f;
    if (F(p, 0x68) > 1.0f)
        F(p, 0x68) = 1.0f;
    F(p, 0x6C) += F(prm, 0x88) * DT;
    F(p, 0x6C) *= func_000C6688(F(prm, 0x8C));
    F(p, 0x70) += F(p, 0x74) * DT;
    if (F(p, 0x70) < 0.0f)
        F(p, 0x70) = 0.0f;
    if (F(p, 0x70) > 1.0f)
        F(p, 0x70) = 1.0f;
    F(p, 0x74) += F(prm, 0xA0) * DT;
    F(p, 0x74) *= func_000C6688(F(prm, 0xA4));
    F(p, 0x78) += F(p, 0x7C) * DT;
    if (F(p, 0x78) < 0.0f)
        F(p, 0x78) = 0.0f;
    if (F(p, 0x78) > 1.0f)
        F(p, 0x78) = 1.0f;
    F(p, 0x7C) += F(prm, 0xB8) * DT;
    F(p, 0x7C) *= func_000C6688(F(prm, 0xBC));
    if (isFar(ctx) == 1 && F(p, 0x44) >= F(ctx, 0xA0)) {
        F(p, 0x90) += F(p, 0x94) * DT;
        if (F(ctx, 0x124) <= F(p, 0x90)) {
            if (I(ctx, 0x8C) == 1)
                F(p, 0x90) -= F(ctx, 0x124);
            else
                F(p, 0x90) = F(ctx, 0x124) - 0.01f;
        } else if (F(p, 0x90) < 0.0f) {
            if (I(ctx, 0x8C) == 1)
                F(p, 0x90) += F(ctx, 0x124);
            else
                F(p, 0x90) = 0.0f;
        }
        if (I(ctx, 0x88) == 0 || 0.0f <= F(p, 0x94))
            F(p, 0x94) += F(ctx, 0x98) * DT;
        else
            F(p, 0x94) -= F(ctx, 0x98) * DT;
        F(p, 0x94) *= func_000C6688(F(ctx, 0x9C));
    }
    if (I(res, 0xC) == 0) {
        __asm__ __volatile__("break 0");
    } else if (I(res, 0xC) == 1 || I(res, 0xC) == 4) {
        F(p, 0x98) += F(p, 0x9C) * DT;
        F(p, 0x9C) += l.c * DT;
        F(p, 0x9C) *= func_000C6688(l.d);
        if (I(res, 0xC) == 4 && I(res, 0x174) != 0 && 0.0f < DT) {
            F(p, 0x30) = F(prm, 0x14C) + F(prm, 0x150) * iosGetRandom();
            F(p, 0x34) = F(prm, 0x14C) + F(prm, 0x150) * iosGetRandom();
            F(p, 0x3C) = 0.0f;
            F(p, 0x38) = 0.0f;
        }
    } else if (I(res, 0xC) == 2) {
        F(p, 0x98) += F(p, 0x9C) * DT;
        if (F(p, 0x98) < 0.001f)
            F(p, 0x98) = 0.001f;
        F(p, 0x9C) += F(prm, 0x108) * DT;
        F(p, 0x9C) *= func_000C6688(F(prm, 0x10C));
    }
    func_000C1638(p, ctx);
    if (I(ctx, 0xC8) != 1) {
        if (I(ctx, 0xC8) == 0)
            return 0;
        if (I(ctx, 0xC8) == 2)
            F(p, 4) += B_00149A8C;
    }
    return 0;
}
