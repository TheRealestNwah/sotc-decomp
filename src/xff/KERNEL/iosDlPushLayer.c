typedef struct {
    char pad0[0x14];
    volatile int max;
    char pad18[4];
    int layer;
} PathState;

extern int D_00040B00;
extern PathState B_00065018;
extern int B_00065048[];
extern char RO_00042FB8[];
extern char RO_00042FA0[];
extern void LoaderSysPrintf(const char *, ...);

void iosDlPushLayer(int layer)
{
    int l;
    int i;
    int n;
    int v;

    /* Separate copy: the printf below takes layer from $a0, the rest uses $s0. */
    __asm__("" : "=r"(l) : "0"(layer));
    i = D_00040B00;
    v = B_00065018.layer;
    B_00065048[i] = v;
    n = i + 1;
    D_00040B00 = n;
    if (n >= 0x100)
        LoaderSysPrintf(RO_00042FB8, ((volatile PathState *)&B_00065018)->layer, layer);
    if (l < 0)
        LoaderSysPrintf(RO_00042FA0);
    else if (l >= B_00065018.max)
        l = B_00065018.max - 1;
    B_00065018.layer = l;
}
