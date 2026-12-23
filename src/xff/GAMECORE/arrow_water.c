/* The water splashes of arrows: ending one and the size of its work. */

typedef struct {
    int used;
    int unk4;
    int arg;
    int unkC;
    int unk10;
} Arrow;

extern Arrow B_0018AD70[];
extern int DldSysUndefSymbol;

void EndArrowWater(int arg)
{
    int i;
    for (i = 0; i < 25; i++) {
        if (B_0018AD70[i].arg == arg) {
            B_0018AD70[i].used = 0;
            B_0018AD70[i].arg = 0;
            B_0018AD70[i].unkC = 0;
            B_0018AD70[i].unk10 = 1;
            return;
        }
    }
}

int getArrowWaterSize(char *a)
{
    unsigned int *h = (unsigned int *)(a + 0x1C);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol)
                  ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
                  : 0;
    return (*(int *)(p + 8) << 6) + 0xDF0;
}
