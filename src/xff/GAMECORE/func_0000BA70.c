extern char gcGlobalVar[];
extern long __muldi3(long, long);

static inline void setRatio(float ratio)
{
    char *g = gcGlobalVar;

    *(float *)(g + 0x1A0) = ratio;
    *(unsigned long *)(g + 0x160) = *(unsigned long *)(g + 0x148) + *(unsigned long *)(g + 0x160);
    *(unsigned long *)(g + 0x158) = ((*(unsigned long *)g << 8 >> 8) * (int)(ratio * 256.0f)) >> 8;
    *(unsigned long *)(g + 0x148) = 0;
}

static void func_0000BA70(void)
{
    char *g = gcGlobalVar;
    float target = *(float *)(g + 0x1A8);
    float old = *(float *)(g + 0x1A0);
    float d = target - old;
    float cur;
    float vel = *(float *)(g + 0x1A4);

    if (d == 0.0f) {
        *(float *)(g + 0x1A4) = 0.0f;
        return;
    }
    cur = old + vel * *(float *)(g + 0x180);
    if (d > 0.0f) {
        if (vel <= 0.0f || target < cur)
            cur = target;
    } else {
        if (vel >= 0.0f || cur < target)
            cur = target;
    }
    setRatio(cur);
}

/* Same update as setRatio, without storing the ratio back (it was just read from there). The 256.0f
   constant and the product are pinned to $f1/$f0 so the multiply and the conversion use the
   Original's FP registers. */
static inline void advanceRatio(float ratio)
{
    char *g = gcGlobalVar;
    register float k __asm__("$f1") = 256.0f;

    *(unsigned long *)(g + 0x160) = *(unsigned long *)(g + 0x148) + *(unsigned long *)(g + 0x160);
    {
        register float pr __asm__("$f0") = ratio * k;
        *(unsigned long *)(g + 0x158) = ((*(unsigned long *)g << 8 >> 8) * (int)pr) >> 8;
    }
    *(unsigned long *)(g + 0x148) = 0;
}

static void func_0000BB50(void)
{
    char *g = gcGlobalVar;

    *(unsigned long *)(g + 0x140) = *(unsigned long *)(g + 0x128) + *(unsigned long *)(g + 0x140);
    *(unsigned long *)(g + 0x138) = *(unsigned long *)g << 8 >> 8;
    *(unsigned long *)(g + 0x128) = 0;
    advanceRatio(*(float *)(g + 0x1A0));
}
