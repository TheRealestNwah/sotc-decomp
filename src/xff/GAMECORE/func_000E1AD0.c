/* The double branch on one float flag and the dead return 0 come from an ABS macro compared against zero. */
#define ABS(x) (((x) < 0.0f) ? -(x) : (x))

static int func_000E1AD0(float *a, int **b)
{
    if ((*b)[1] != 2) {
        if (ABS(a[2]) > 0.0f)
            return 1;
        if (ABS(a[4]) > 0.0f)
            return 1;
    }
    return 0;
}
