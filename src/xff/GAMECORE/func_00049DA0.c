/* Advances the animation cursors along the key list. With +0x8C clear, moves the fractional cursors (+0x9C and
 * +0x94) on by one step, clamped to the key count, and returns the next key. Otherwise walks the keys from n,
 * turning each key's offset from +0xB0 into the local frame, until one lies behind (y < 0): *p gets how far. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))

extern char XUnitVector[];
extern char YUnitVector[];
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

static inline void subtract(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

/* The out and quat pointers are read-write operands, which gives the Original's copies of them. */
static inline void rotate(void *out, void *quat, void *v)
{
    void *outEnd;
    void *quatEnd;

    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : "=&r"(outEnd), "=&r"(quatEnd) : "r"(v), "0"(out), "1"(quat) : "memory");
}

static int func_00049DA0(char *o, float *p, int n)
{
    Vec v[1];
    s128 quat[1];
    s128 *keys = *(s128 **)(o + 0x70);
    char *origin;
    int count;

    GetDifferencialQuaternionWithNoRegularize(quat, YUnitVector, o + 0xC0, XUnitVector);
    if (I(o, 0x8C) == 0) {
        float step = F(o, 0x344) / F(o, 0x7C);
        float cursor = F(o, 0x9C);

        F(o, 0x9C) = cursor + step;
        n = 1;
        if (cursor - (float)(int)cursor == 0.0f)
            n = 0;
        n += (int)F(o, 0x9C);
        count = I(o, 0x84);
        if (count < n)
            n = count;
        F(o, 0x94) += step;
        if ((float)I(o, 0x84) < F(o, 0x9C))
            F(o, 0x9C) = (float)I(o, 0x84);
        if ((float)I(o, 0x84) < F(o, 0x94))
            F(o, 0x94) = (float)I(o, 0x84);
        return n;
    }
    *(int *)p = 0;
    origin = o + 0xB0;
    goto test;
    do {
        float step;

        subtract(v, keys + n, origin);
        v->w = 1.0f;
        rotate(v, quat, v);
        step = v->y / F(o, 0x7C);
        F(o, 0x9C) = (float)n + step;
        F(o, 0x94) = (float)I(o, 0x90) + step;
        if (v->y < 0.0f) {
            *p = -v->y;
            goto out;
        }
        if (I(o, 0x88) != 0)
            I(o, 0x90)++;
        if (I(o, 0x90) == I(o, 0x84))
            I(o, 0x90) = I(o, 0x84) - 1;
        n++;
    test:;
    } while (n < (count = I(o, 0x84)));
    I(o, 0x8C) = 0;
out:
    return n;
}
