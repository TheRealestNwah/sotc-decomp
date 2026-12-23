/* The MANAGER VU1 microprogram manager: uploads a microprogram set when the display list layer does not have
 * it yet. */
#define NB_LAYERS 32
#define NO_MICRO_CODE 13

extern int B_00149928[]; /* the set each layer has */
extern void *MicroCode[];
extern int iosDlGetLayer(void);
extern void iosDlChainTailCurrent(const void *);

/* A DMA ret tag with a VIF FLUSHA. */
static const unsigned int RO_001407C0[4] __attribute__((aligned(16))) = {0x60000000, 0, 0x13000000, 0};

void *getMicroCodeAddress(int id) { return MicroCode[id]; }

void transMicroCode(int id)
{
    int layer = iosDlGetLayer();

    iosDlChainTailCurrent(RO_001407C0);
    if (B_00149928[layer] != id) {
        iosDlChainTailCurrent(MicroCode[id]);
        B_00149928[layer] = id;
    }
}

void transMicroCodeWithFlush(int id)
{
    int layer = iosDlGetLayer();

    iosDlChainTailCurrent(RO_001407C0);
    if (B_00149928[layer] != id) {
        iosDlChainTailCurrent(MicroCode[id]);
        B_00149928[layer] = id;
    }
}

void resetMicroCodeManager(void)
{
    int i;

    for (i = 0; i < NB_LAYERS; i++)
        B_00149928[i] = NO_MICRO_CODE;
}
