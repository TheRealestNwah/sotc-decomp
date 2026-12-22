/* Parked: 2 diffs (was 36). Rewritten with one exit, a relink helper and empty asm at the statement
   boundaries. Remaining: before the charrootdyn_getInterpPoint call the Original computes c + 0x1C0
   ahead of the mov.s to $f12; ours has the two swapped. */
#ifdef NONMATCHING
typedef float Vec4[4] __attribute__((aligned(16)));

extern char *GetCharacterClass(void);
extern void charrootdyn_getInterpPoint(float *, float *, float *, float);
extern void UnlinkSecureParentInfo(void *);
extern void LinkSecureParentInfoByDBPos(void *, void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);

static inline void relink(void *parent, void *group, void *pos)
{
    UnlinkSecureParentInfo(parent);
    LinkSecureParentInfoByDBPos(parent, group, pos);
}

int charrootdyn_memoryposition(float t, int unused, float *q, float *pos, float *v)
{
    Vec4 res;
    Vec4 neg;
    int r = 0;
    char *c = GetCharacterClass();
    char **pm = (char **)(c + 0x1C0);

    __asm__("" : "+r"(r));
    charrootdyn_getInterpPoint((float *)(c + 0x700), v, (float *)(c + 0x700), t);
    __asm__("");
    if ((*(unsigned int *)(*pm + 0x68) >> 25) & 1) {
        if (*(int *)(c + 0x106C) == 0 && t >= 1.0f) {
            float negOne = -1.0f;
            float *out = res;

            __asm__("" : "+r"(out));
            __asm__ __volatile__(
                "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni %1, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             "lqc2 vf8, 0x0(%2)\n"
                             "lqc2 vf18, 0x0(%3)\n"
                             "vmove.w vf18, vf0\n"
                             "vaddw.xyz vf12, vf0, vf0w\n"
                             "lqc2 vf11, 0x0(%4)\n"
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
                             "vmaddw.xyzw vf10, vf18, vf8w\n"
                             "sqc2 vf10, 0x0(%5)\n"
                : : "r"(v), "r"(negOne), "r"(neg), "r"(pos), "r"(q), "r"(out));
            r = 1;
            __asm__("");
            if (*(int *)(c + 0x124) != 0 && (unsigned int)(*(int *)(c + 0xF0) - 2) < 2u) {
                relink(c + 0x1020, c + 0xC0, res);
            } else {
                SetGeometryPointerGlobalState(c + 0x1020, q, res);
                *(int *)(c + 0x106C) = 1;
            }
        }
    } else {
        UnlinkSecureParentInfo(c + 0x1020);
    }
    return r;
}
#endif
