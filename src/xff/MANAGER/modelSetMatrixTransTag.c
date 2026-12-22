/* Lays the DMA and VIF tags over a packet of matrices: blocks of up to 0x3F matrices (4 quadwords
 * each) with one unpack in front of every block, then the code that starts the microprogram. */
typedef struct {
    unsigned long tag;
    unsigned int stcycl;
    unsigned int unpack;
} DmaTag;

void modelSetMatrixTransTag(void *unused, DmaTag *p, int count, int usetops)
{
    int blocks = (count >> 6) + 1;
    int n;
    int rest;
    DmaTag *q = p;
    int i;

    n = count;
    if (n >= 0x40)
        n = 0x3F;
    rest = count - n;
    if (usetops) {
        q->tag = (blocks + (unsigned long)count * 4) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C000000;
    } else {
        q->tag = (blocks + (unsigned long)count * 4) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C008000;
    }
    q = (DmaTag *)((char *)p + (n << 6) + 0x10);
    for (i = 1; i < blocks; i++) {
        n = rest;
        if (n >= 0x40)
            n = 0x3F;
        rest -= n;
        if (usetops) {
            q->unpack = i * 0xFC | (n << 18) | 0x6C000000;
            ((unsigned int *)q)[2] = 0;
            ((unsigned int *)q)[1] = 0;
            ((unsigned int *)q)[0] = 0;
        } else {
            q->unpack = (n << 18) | 0x6C008000;
            ((unsigned int *)q)[2] = 0;
            ((unsigned int *)q)[1] = 0;
            ((unsigned int *)q)[0] = 0;
        }
        q = (DmaTag *)((char *)q + (n << 6) + 0x10);
    }
    ((unsigned int *)q)[0] = 0;
    ((unsigned int *)q)[1] = 0x14000006;
    ((unsigned int *)q)[2] = 0;
    ((unsigned int *)q)[3] = 0;
}
