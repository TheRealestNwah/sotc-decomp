/* GAMEUTIL_is_pitch_dir_inside_of_region's compound-literal V4s give the temporary-and-copy layout;
 * the empty asm on qa and the qc2 copy before the third outer() fix the v0/v1 choice in the struct copies. */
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

int GAMEUTIL_is_pitch_dir_sandwich(float *pa, float *pb, float *pc)
{
    V4 a = (V4){pa[1], 0.0f, pa[2], 0.0f};
    V4 b = (V4){pb[1], 0.0f, pb[2], 0.0f};
    V4 c = (V4){pc[1], 0.0f, pc[2], 0.0f};
    V4 t[3];
    register V4 *qa __asm__("$9") = &a;
    register V4 *qc __asm__("$8") = &c;
    __asm__("" : "+r"(qa), "+r"(qc));
    outer(&t[0], &b, qa);
    outer(&t[1], &b, qc);
    if (t[0].y * t[1].y > 0.0f) {
        V4 *qc2;
        __asm__("" : "+r"(qa));
        qc2 = qc;
        outer(&t[2], qa, qc2);
        if (t[1].y * t[2].y > 0.0f) return 1;
    }
    return 0;
}
