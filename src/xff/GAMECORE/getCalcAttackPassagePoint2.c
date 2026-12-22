typedef int s128 __attribute__((mode(TI)));
typedef union { struct { float x, y, z, w; } v; float f[4]; s128 q; } Vec;
typedef struct { Vec v[5]; } Hit;

extern int setRouteLockPathWork(int, int);
extern int chkAttainExecLayout(int, void *, void *, void *);
extern int getPathColiGroup(int);
extern int ClipCollisionDirect(void *, void *, void *, int);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define V(p, o) ((Vec *)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))

inline static void vsub(void *d, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

inline static void vadd3(void *d, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

inline static void normalize3(void *v)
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

inline static void scale3(void *d, void *a, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline float sqlen(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\nvmul.xyz vf7, vf7, vf7\nvaddy.x vf7, vf7, vf7y\nvaddz.x vf7, vf7, vf7z\nqmfc2.ni $2, vf7\nmtc1 $2, %0\n" : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline float dot(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvaddw.x vf7, vf0, vf0w\nvmul.xyz vf6, vf5, vf6\nvaddax.x ACC, vf0, vf6x\nvmadday.x ACC, vf7, vf6y\nvmaddz.x vf6, vf7, vf6z\nqmfc2.ni $2, vf6\nmtc1 $2, %0\n" : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float distxz(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvsub.xyzw vf7, vf5, vf6\nvmul.xz vf7, vf7, vf7\nvaddz.x vf7, vf7, vf7z\nvsqrt Q, vf7x\nvwaitq\ncfc2 $2, $vi22\nmtc1 $2, %0\n" : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatAxis(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(q), "r"(d)
                         : "memory");
}

static inline void matVec(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(m), "r"(v)
                         : "memory");
}

/* Works out the next passage point of a bird's attack and writes it to out in the controller's space.
   The stop block in case 2 is written twice: the compiler merges the copies, and one copy doesn't match. */
int getCalcAttackPassagePoint2(void *out, char *o)
{
    Vec dir;
    Vec perp;
    Vec np;
    Vec a;
    Vec b;
    Vec s;
    Hit hit;
    Vec s2;
    char *w = P(o, 0xCC);
    int path = I(o, 4);
    char *pos = o + 0x130;
    float zero;
    float len;

    vsub(&dir, pos, P(P(o, 0x18), 0x134));
    dir.v.y = 0.0f;
    normalize3(&dir);
    len = sqlen(&dir);
    zero = 0.0f;
    __asm__("" : "+f"(zero));
    if (len == zero) {
        vsub(&dir, pos, P(P(o, 0x18), 0x138));
        dir.v.y = zero;
        normalize3(&dir);
    }
    quatAxis(&perp, o + 0xD0);
    perp.v.y = zero;
    normalize3(&perp);
    switch (I(w, 0x154)) {
    case 3: {
        vsub(&a, w + 0x160, P(P(o, 0x18), 0x134));
        vsub(&b, w + 0x160, w + 0x170);
        a.v.y = zero;
        b.v.y = zero;
        normalize3(&a);
        normalize3(&b);
        if (dot(&a, &b) < 0.049999998f) {
            I(w, 0x30) = 0;
            I(w, 0x154) = 0;
            setRouteLockPathWork(path, 0);
        }
        break;
    }
    case 1: {
        scale3(&s, &dir, -F(w, 0x194));
        s.v.y += F(w, 0x198);
        vadd3(&np, pos, &s);
        np.v.w = 1.0f;
        I(w, 0x154) = 2;
        Q(w + 0x160) = np.q;
        setRouteLockPathWork(path, 1);
        break;
    }
    case 2: {
        if (chkAttainExecLayout(I(o, 4), w + 0x160, P(o, 0x18), P(o, 0x14)) == 1 || distxz(pos, P(P(o, 0x18), 0x134)) < F(w, 0x194)) {
            I(w, 0x154) = 3;
            Q(w + 0x160) = Q(pos);
            Q(w + 0x170) = Q(P(P(o, 0x18), 0x134));
            {
                s128 rot = Q(P(P(o, 0x18), 0x13C));

                F(w, 0x190) = zero;
                Q(w + 0x180) = rot;
            }
        } else if (ClipCollisionDirect(&hit, P(P(o, 0x18), 0x134), pos, getPathColiGroup(I(o, 4))) != 0) {
            I(w, 0x154) = 3;
            Q(w + 0x160) = Q(pos);
            Q(w + 0x170) = Q(P(P(o, 0x18), 0x134));
            {
                s128 rot = Q(P(P(o, 0x18), 0x13C));

                F(w, 0x190) = zero;
                Q(w + 0x180) = rot;
            }
        } else {
            scale3(&s2, &dir, -F(w, 0x194));
            s2.v.y += F(w, 0x198);
            vadd3(&np, pos, &s2);
            np.v.w = 1.0f;
            Q(w + 0x160) = np.q;
        }
        break;
    }
    case 0:
        break;
    }
    matVec(out, o + 0x20, w + 0x160);
    return 1;
}
