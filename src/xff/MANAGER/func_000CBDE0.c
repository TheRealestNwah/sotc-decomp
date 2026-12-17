#ifdef NONMATCHING /* 6 diffs (was 16; empty asms after the first goto zero and after one = 1, found by tools/sweep.py) (was 44; diff pinned to $s0 gives 20 -> 16): both 0.0f returns share one exit (goto zero), and the constant 1 is a local made opaque by a volatile empty asm, so it lives in a saved register across the call like the Original. Left: the saved registers are numbered differently (Original s0 diff, s1 obj, s2 pos, s3 one, s4 lenSq; ours puts one in s0). */
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(void *, void *, void *);

static float func_000CBDE0(float *lenSq, void *diff_, void *pos, char *obj)
{
    register void *diff asm("$16") = diff_;
    int type;
    int one;
    float d;

    if (*(void **)(obj + 0x100) == 0)
        goto zero;
        __asm__ volatile("");
    if (*(int *)(*(char **)(obj + 4) + 4) == 0)
        return 1.0f;
    one = 1;
    __asm__ volatile("");
    __asm__ __volatile__("" : "+r"(one));
    if (ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(0, *(void **)(obj + 0x100), pos) != one)
        goto zero;
    type = *(int *)(*(char **)(obj + 4) + 4);
    if (type != 4 && type != one) {
        __asm__ __volatile__(
            "lqc2 vf5, 0x0(%1)\n"
            "lqc2 vf6, 0x0(%2)\n"
            "vsub.xyz vf5, vf5, vf6\n"
            "sqc2 vf5, 0x0(%0)\n"
            : : "r"(diff), "r"(pos), "r"(obj + 0xB0) : "memory");
        __asm__ __volatile__(
            "lqc2 vf7, 0x0(%1)\n"
            "vmul.xyz vf7, vf7, vf7\n"
            "vaddy.x vf7, vf7, vf7y\n"
            "vaddz.x vf7, vf7, vf7z\n"
            "qmfc2 $2, vf7\n"
            "mtc1 $2, %0\n"
            : "=f"(d) : "r"(diff) : "$2");
        *lenSq = d;
    }
    return 1.0f;
zero:
    return 0.0f;
}
#endif
