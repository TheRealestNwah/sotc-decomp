#ifdef NONMATCHING /* 11 diffs, same size. An empty volatile asm between the two tests schedules the first load and mtc1 like the Original (13 -> 11). Remaining: the Original reloads 0.0f before the second test and lays it out as bc1f/bc1t with a dead return-1 branch and bc1fl, and fills the first beq's slot with the return value (beql). A $f1 clobber only moves the hoisted zero to $f2 (14). The goto shape puts both returns in the Original's order */
static int func_000E1AD0(float *a, int **b)
{
    if ((*b)[1] != 2) {
        if (a[2] < 0.0f || a[2] > 0.0f)
            goto one;
        __asm__ volatile("");
        if (a[4] < 0.0f || a[4] > 0.0f)
            goto one;
    }
    return 0;
one:
    return 1;
}
#endif
