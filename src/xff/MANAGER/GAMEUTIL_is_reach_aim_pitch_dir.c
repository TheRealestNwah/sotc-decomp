/* The inline helper is GAMEUTIL_is_pitch_dir_sandwich's body (compound-literal vectors, t[3]); the three pointer locals fix the order the addresses are set up in. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
static inline void outer(V4 *dst, V4 *a, V4 *b)
{
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf05, vf06\n"
                         "vopmsub.xyz vf07, vf06, vf05\n"
                         "vsub.w vf07, vf07, vf07\n"
                         "sqc2 vf07, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline int sandwich(float *pa, float *pb, float *pc)
{
    V4 a = (V4){pa[1], 0.0f, pa[2], 0.0f};
    V4 b = (V4){pb[1], 0.0f, pb[2], 0.0f};
    V4 c = (V4){pc[1], 0.0f, pc[2], 0.0f};
    V4 t[3];
    V4 *qa = &a;
    V4 *qb = &b;
    V4 *qc = &c;
    outer(&t[0], qb, qa);
    outer(&t[1], qb, qc);
    if (t[0].y * t[1].y > 0.0f) {
        V4 *qc2;
        qc2 = qc;
        outer(&t[2], qa, qc2);
        if (t[1].y * t[2].y > 0.0f) return 1;
    }
    return 0;
}

int GAMEUTIL_is_reach_aim_pitch_dir(s128 *out, float *cur, float *next, float *aim)
{
    if (sandwich(aim, cur, next) == 1) {
        if (out) *out = *(s128 *)aim;
        return 1;
    }
    if (out) *out = *(s128 *)next;
    return 0;
}
