typedef struct {
    int a;
    int b;
    int c;
    int d;
} Filter;

typedef struct {
    char pad0[0x30];
    Filter filter;
    char pad40[0xC4 - 0x40];
} PcmChannel;

typedef struct {
    PcmChannel ch[2];
    char pad188[0x1D4 - 0x188];
} PcmInput;

extern int DIntr(void);
extern int EIntr(void);
extern PcmInput B_000E251C[];
extern void func_0002E728(PcmChannel *in, int ch, int arg1, int arg2, float f0, float f1);

void Sg2ExPcmInputSetAutoFilterDirect(unsigned int port, int ch, int arg1, int arg2, float f0, float f1)
{
    PcmInput *in;
    int intr;

    if (port >= 4) {
        return;
    }
    in = &B_000E251C[port];
    intr = DIntr();
    (in->ch + ch)->filter.a = 0;
    /* The nested assignment gives the Original's order of the two address adds. */
    in->ch[ch].filter.d = (in->ch[ch].filter.b = -1) + 1;
    func_0002E728(in->ch, ch, arg1, arg2 != -1000 ? arg2 : 0, f0, f1);
    if (intr) {
        EIntr();
    }
}
