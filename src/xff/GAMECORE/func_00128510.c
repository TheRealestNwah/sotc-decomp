typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 pos;
    Vec4 dir;
    Vec4 tangent;
} Node;
typedef struct {
    Node node[32];
    float len;
    int idx;
    int cur;
    signed char full;
    signed char fresh[32];
} Trail;

extern float iosFloatModulo(float, float);

static inline float distance(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void scale(Vec4 *out, Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(t), "r"(out) : "$8", "memory");
}

static inline void normalize(Vec4 *out, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out) : "memory");
}

static inline float clamp01(float x)
{
    x = x <= 1.0f ? x : 1.0f;
    return 0.0f <= x ? x : 0.0f;
}

static inline void hermite(float *w, float u)
{
    float u2 = u * u;
    float u3 = u * u2;

    w[0] = u3 + u3 - u2 * 3.0f + 1.0f;
    w[1] = -(u3 + u3 - u2 * 3.0f);
    w[2] = u3 - (u2 + u2) + u;
    w[3] = u3 - u2;
}

/* Samples a worm's trail, a ring of 32 nodes, ofs behind its head: walks back from the current node to
 * the segment that contains the distance, writes the position on the cubic Hermite curve between its
 * ends and the blended, normalised direction, and returns 1, or 0 past the end of the trail. */
static int func_00128510(Vec4 *pos, Vec4 *dir, Trail *t, Vec4 *from, float ofs)
{
    int idx = t->idx;
    int cur = t->cur;
    int i = (idx - cur + 32) % 32;
    float d = distance(&t->node[i].pos, from);
    float len = t->len;
    float rest = len - d;

    if (t->fresh[i] != 0)
        return 0;
    while (t->cur < 0x1F) {
        i = (idx - t->cur + 32) % 32;
        if (ofs < d) {
            float w[4] __attribute__((aligned(16)));
            Vec4 tmp;
            int j;
            float m = iosFloatModulo(rest + ofs, len);
            float seg = t->len;
            float u = m / seg;

            u = clamp01(u);
            hermite(w, u);
            j = (t->idx - t->cur + 0x41) % 32;
            scale(pos, &t->node[j].pos, w[0]);
            scale(&tmp, &t->node[i].pos, w[1]);
            addXYZ(pos, pos, &tmp);
            scale(&tmp, &t->node[j].tangent, w[2] * seg);
            addXYZ(pos, pos, &tmp);
            scale(&tmp, &t->node[i].tangent, w[3] * seg);
            addXYZ(pos, pos, &tmp);
            pos->f[3] = 1.0f;
            lerpXYZ(dir, &t->node[i].dir, &t->node[j].dir, u);
            normalize(dir, dir);
            return 1;
        }
        t->cur++;
        d += len;
    }
    return 0;
}
