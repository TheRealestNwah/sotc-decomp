/* SpriteMenuSetDispFlag on the layer SpriteMenuGetLayerNoByHash finds, both inlined. The object
   type is read once and shared; the empty asm keeps gcc from also sharing o + 0x90, which the
   Original computes again for the second lookup. */
typedef struct { int a; int hash; } LayerDef;
typedef struct { LayerDef *def; char pad[0x40]; } Layer;

static inline int GetLayerNo(unsigned char *o, int type, int hash)
{
    unsigned char *c = type == 0x21 ? o + 0x90 : 0;
    int no = -1;
    Layer *r = 0;
    int i;

    for (i = 0; i < *(int *)(c + 8); i++) {
        r = &(*(Layer **)(c + 4))[i];
        if (r->def->hash == hash) {
            no = i;
            break;
        }
    }
    return no;
}

static inline void SetDispFlag(unsigned char *o, int type, int i, int disp)
{
    register int ne __asm__("$3") = type ^ 0x21;
    unsigned char *c;
    register int state __asm__("$5");
    char *e;

    __asm__("" : "+r"(ne));
    c = ne ? 0 : o + 0x90;
    e = *(char **)(c + 4) + i * 0x44;
    if (disp) {
        int flags = *(int *)(e + 8);

        state = flags & 0xF;
        switch (state) {
        case 0:
        case 4:
        case 5:
            *(int *)(e + 8) = (flags & ~0xF) | 1;
            return;
        }
    } else {
        int flags = *(int *)(e + 8);

        state = flags & 0xF;
        switch (state) {
        case 1:
        case 2:
        case 3:
            *(int *)(e + 8) = (flags & ~0xF) | 4;
            break;
        }
    }
    __asm__("" : : "r"(state));
}

void SpriteMenuSetDispFlagByHash(unsigned char *o_, int hash, int disp)
{
    register unsigned char *o __asm__("$4") = o_;
    int type = o[8];
    int no = GetLayerNo(o, type, hash);

    __asm__("" : "+r"(o));
    SetDispFlag(o, type, no, disp);
}
