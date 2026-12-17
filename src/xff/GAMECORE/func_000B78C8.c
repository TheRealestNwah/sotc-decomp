#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
extern Vec4 YUnitVector, YUnitVectorInv;
extern void *isysGetThisSubThread(void);
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern Vec4 *GetCollisionDBPlane(void *);

static inline void normalizeXYZ(void *output, const void *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}

static inline void vecSub(Vec4 *out, const void *a, const void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatRotateVector(void *out, void *quat, Vec4 *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

#define F(o) (*(float *)(w + (o)))
#define I(o) (*(int *)(w + (o)))
#define Q(o) (*(s128 *)(w + (o)))

/* Parked attempt, 6 diffs (was 8): the Original loads the constant 1 for the 0x244 store into $a0
   before the lq of 0x1C0 ($v0); ours swaps them, and all 24 orders of the four stores after
   quatRotateVector stay at 6 or worse. The 0x1E0 pointer is pinned to $v1 (8 -> 6). The empty asm after the 0x1F0 copy stops
   the 0x24C load from being hoisted, and the "memory" barrier after the 0x1E4 store makes
   the 0x134 pointer reload before 0x1E8, as in the Original. Permuter (-j4, 30 min) found
   nothing better. */
void func_000B78C8(char *w)
{
    void *th;
    char *cc;
    char *lay;
    float h;
    float hh;
    Vec4 d;

    th = isysGetThisSubThread();
    cc = GetCharacterClass(th);
    lay = GetLayoutClass(th);
    h = F(0x24C) - F(0x1A4) - F(0x60) + *(float *)(*(char **)(w + 0x64) + 8);
    if (I(0x248) != 0 && h <= (*(float **)(lay + 0x134))[1]) {
        quatRotateVector(w + 0x1C0, w + 0x1B0, &YUnitVector);
        I(0x244) = 1;
        Q(0x1D0) = Q(0x1C0);
        hh = F(0x24C);
        Q(0x1F0) = YUnitVectorInv.q;
        __asm__ __volatile__("");
        { register float *lp __asm__("$3") = *(float **)(lay + 0x134); F(0x1E0) = lp[0]; }
        F(0x1E4) = hh;
        __asm__ __volatile__("" ::: "memory");
        F(0x1E8) = (*(float **)(lay + 0x134))[2];
        return;
    }
    if (I(0x244) != 0) {
        vecSub(&d, cc + 0x1000, *(char **)(lay + 0x134));
        quatRotateVector(w + 0x1C0, w + 0x1B0, &d);
        normalizeXYZ(w + 0x1D0, w + 0x1C0);
        Q(0x1F0) = GetCollisionDBPlane(cc + 0xFF8)->q;
        Q(0x1E0) = *(s128 *)(cc + 0x1000);
    }
}
#endif
