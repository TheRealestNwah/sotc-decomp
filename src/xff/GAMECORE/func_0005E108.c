typedef struct {
    int unk0;
    int rows;
    int cols;
    char pad0C[0x1C];
    float *params;
} ClothDesc;

typedef struct {
    ClothDesc *desc;
    int unk4;
    int unk8;
    char *rowTab;
} ClothObj;

#define mulMat4(dst, vec, mat)                                             __asm__ __volatile__("lqc2 vf8, 0x0(%1)
"                                                  "lqc2 vf14, 0x0(%2)
"                                                 "lqc2 vf15, 0x10(%2)
"                                                "lqc2 vf16, 0x20(%2)
"                                                "lqc2 vf17, 0x30(%2)
"                                                "vmulax.xyzw ACC, vf14, vf8x
"                                        "vmadday.xyzw ACC, vf15, vf8y
"                                       "vmaddaz.xyzw ACC, vf16, vf8z
"                                       "vmaddw.xyzw vf10, vf17, vf8w
"                                       "sqc2 vf10, 0x0(%0)
"                                                 : : "r"(dst), "r"(vec), "r"(mat) : "memory")

#ifdef NONMATCHING /* 2 diffs, same word count. tmp is reached through macros (COLLIDE, mulMat4)
   so it is addressed as $sp like the Original; an inline parameter copied it into $t1. The delta
   pointer comes out of an empty asm whose output is tied to delta, once per row inside the column
   guard: gcc hoists sp+0x10 out of the row loop ($t9) and copies it per row ($t1) like the Original.
   Remaining: the hoisted -1 for the inner loop ($t5) is set after that copy instead of before it.
   while (x-- != 0) loops give the Original addiu/beq -1 shape; $8 and $2 are pinned in the asm like the Original. */
static inline void constrain(float *p, float *prev, float f3, float f4, float *delta)
{
    float q;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(q) : "r"(p), "r"(prev), "r"(delta) : "$2", "memory");
    if (q < f4) {
        float s = f3 * q;

        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "lqc2 vf5, 0x0(%2)\n"
                             "mfc1 $8, %3\n"
                             "qmtc2.ni $8, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "vadd.xyz vf7, vf7, vf5\n"
                             "sqc2 vf7, 0x0(%0)\n"
                             : : "r"(p), "r"(prev), "r"(delta), "f"(s) : "$8", "memory");
    }
}

#define COLLIDE(p, col)                                                                              do {                                                                                                 mulMat4(tmp, p, (col) + 0x40);                                                                   if (*(float *)((col) + 0x84) < tmp[2] && tmp[2] < 0.0f) {                                            float d;                                                                                         __asm__ __volatile__("lqc2 vf7, 0x0(%1)
"                                                                           "vmul.xy vf7, vf7, vf7
"                                                                       "vaddy.x vf7, vf7, vf7y
"                                                                      "qmfc2.ni $2, vf7
"                                                                            "mtc1 $2, %0
"                                                                                 : "=f"(d) : "r"(tmp) : "$2");                                               if (d < *(float *)((col) + 0x80)) {                                                                  float s = *(float *)((col) + 0x80) / d;                                                          __asm__("sqrt.s %0, %1" : "=f"(s) : "f"(s));                                                     __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"                                                                           "mfc1 $8, %1
"                                                                                 "qmtc2.ni $8, vf6
"                                                                            "vmulx.xy vf5, vf5, vf6x
"                                                                     "sqc2 vf5, 0x0(%0)
"                                                                           : : "r"(tmp), "f"(s) : "$8", "memory");                                     mulMat4(p, tmp, col);                                                                        }                                                                                            }                                                                                            } while (0)

static void func_0005E108(ClothObj *cloth, int unused, char *world)
{
    ClothDesc *desc = cloth->desc;
    char *row = cloth->rowTab;
    int r = desc->rows;
    float *params = desc->params;
    int cols = desc->cols;
    float f3 = params[1];
    float f4 = params[2];
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    while (r-- != 0) {
        float *prev = *(float **)(row + 0x10);
        int c = cols - 1;

        if (c-- != 0) {
            float *dp;

            __asm__("" : "=r"(dp) : "0"(delta));
            do {
                float *p = prev + 4;
                char *col;
                int k = *(int *)(world + 0x120);

                col = world;
                while (k-- != 0) {
                    COLLIDE(p, col);
                    col += 0x90;
                }
                constrain(p, prev, f3, f4, dp);
                prev = p;
            } while (c-- != 0);
        }
        row += 0x18;
    }
}
#endif
