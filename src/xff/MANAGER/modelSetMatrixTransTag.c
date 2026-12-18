#ifdef NONMATCHING /* 32 diffs (was 38), full length (74 words). The loop computes both unpack values, then stores one through if/else with an empty asm on the usetops side, which keeps the branch where gcc would emit movz (38 -> 35). The tail stores sit in a do/while (0), found by the permuter (35 -> 32). Remaining: the Original computes the next block pointer before the branch, and register numbering in the loop setup. */
typedef struct {
    unsigned long tag;
    unsigned int stcycl;
    unsigned int unpack;
} DmaTag;

void modelSetMatrixTransTag(void *unused, DmaTag *p, int count, int usetops)
{
    int n = count >= 0x40 ? 0x3F : count;
    int blocks = (count >> 6) + 1;
    int rest = count - n;
    DmaTag *q = p;
    int i;
    int addr;

    if (usetops) {
        q->tag = (blocks +  (unsigned long)count * 4 ) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C000000;
    } else {
        q->tag = (blocks + (unsigned long)count * 4) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C008000;
    }
    q = (DmaTag *)((char *)p + (n << 6) + 0x10);
    addr = 0xFC;
    for (i = 1; i < blocks; i++) {
        n = rest >= 0x40 ? 0x3F : rest;
        {
            unsigned int a = addr | (n << 18) | 0x6C000000;
            unsigned int b = (n << 18) | 0x6C008000;
            addr += 0xFC;
            rest -= n;
             if (usetops) { q->unpack = a; __asm__(""); } else q->unpack = b; 
        }
        ((unsigned int *)q)[2] = 0;
        ((unsigned int *)q)[1] = 0;
         ((unsigned int *)q)[0] = 0;
        q = (DmaTag *)((char *)q + (n << 6) + 0x10); 
    }
     do {
        ((unsigned int *)q)[3] = 0;
        ((unsigned int *)q)[0] = 0;
        ((unsigned int *)q)[1] = 0x14000006;
    } while (0); 
    ((unsigned int *)q)[2] = 0;
}
#endif
