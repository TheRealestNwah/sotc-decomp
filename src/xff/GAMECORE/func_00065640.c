/* Fills one layer of the memory card menu from the save slots: parts flagged 0x10 show whether a slot is enabled, 0x40 its numbers (hours, status, loop) and the rest its progress bar and icon. Parts of slots without a usable status are drawn at half alpha. */
typedef struct {
    char pad00[0xC];
    int used;
    char pad10[8];
    signed char enabled;
    char pad19[0x13];
    int status;
    int hours;
    int loop;
    char pad38[4];
    int rate;
    long time[11];
} Slot;

typedef struct {
    char pad000[0x28];
    int color;
    char pad02C[0xE4];
    Slot slot[10];
} CardWork;

typedef struct {
    int pad0;
    int hash;
    int pad8;
    int value;
    int flags;
    int id;
} PartsParam;

typedef struct {
    PartsParam *param;
    char pad04[0x10];
    float alpha;
    unsigned int low : 30;
    unsigned int mode : 2;
} Parts;

typedef struct {
    int pad0;
    Parts *parts;
    unsigned int kind : 4;
    unsigned int num : 10;
    unsigned int rest : 18;
    char pad0C[0x2C];
    unsigned int lo : 11;
    unsigned int color : 10;
    unsigned int hi : 11;
    char pad3C[8];
} Layer;

typedef struct {
    int pad0;
    Layer *layer;
} Sheet;

extern int MakeStrHashValue(const char *);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern void SpriteMenuSetNumPartsFormatByPartsParam(void *, Parts *, int);
extern char *D_0017AC48[10];
extern char *D_0017AC70[10];
extern char *D_0017AC98[10];
extern char *D_STR_0017ACC0[10];
extern char *D_0017ACE8[10];

static inline int slotUsed(CardWork *w, int i)
{
    return w->slot[i].used == 1;
}

static inline int clamp0(int v)
{
    if (v < 0)
        v = 0;
    return v;
}

/* Keeps the status in its own register in the third loop, as in the Original. */
static inline int copyOf(int v)
{
    int r;

    __asm__("" : "=r"(r) : "0"(v));
    return r;
}

static inline int layerNo(void *menu, char *name)
{
    if (name != 0)
        return SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(name));
    return -1;
}

static inline int slotEnabled(CardWork *w, int i)
{
    return slotUsed(w, i) ? w->slot[i].enabled : 0;
}

static inline int slotStatus(CardWork *w, int i)
{
    return slotUsed(w, i) ? w->slot[i].status : -1;
}

static void func_00065640(void *menu, Sheet *sheet, CardWork *w, char *name, int keep, float alpha)
{
    Layer *layer = &sheet->layer[layerNo(menu, name)];
    int j;

    for (j = 0; j < (int)layer->num; j++) {
        Parts *parts = &layer->parts[j];
        PartsParam *o = parts->param;
        unsigned int i;
        int st;

        if ((o->flags & 0x10) != 0) {
            int v = slotEnabled(w, o->id);

            o->value = v;
            parts->alpha = alpha;
            if (v == 0) {
                parts->alpha = alpha * 0.5f;
                if (keep == 0)
                    parts->mode = 0;
            }
        } else if ((o->flags & 0x40) != 0) {
            Slot *info = w->slot;
            int on = slotEnabled(w, o->id);

            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(D_0017AC48[i])) {
                    Slot *s;
                    int v;

                    st = slotStatus(w, o->id);
                    s = (Slot *)(o->id * 0x98 + (int)info);
                    v = clamp0(s->hours);
                    o->value = v;
                    if (v > 16)
                        o->value = 16;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, 2);
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(D_0017AC70[i])) {
                    st = slotStatus(w, o->id);

                    o->value = st;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, 0);
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(D_0017AC98[i])) {
                    Slot *s;
                    int v;

                    st = copyOf(slotStatus(w, o->id));
                    s = (Slot *)(o->id * 0x98 + (int)info);
                    v = clamp0(s->loop + 1);
                    o->value = v;
                    if (v > 99)
                        o->value = 99;
                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                    SpriteMenuSetNumPartsFormatByPartsParam(menu, parts, o->value < 2 ? 0 : 2);
                }
            }
            if (on == 0 && keep == 0)
                parts->mode = 0;
        } else {
            Slot *info = w->slot;
            int on = slotEnabled(w, o->id);

            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(D_STR_0017ACC0[i])) {
                    Slot *s = (Slot *)(o->id * 0x98 + (int)info);
                    float r = (float)s->rate;
                    int st = slotStatus(w, o->id);

                    parts->alpha = r * alpha;
                    if (st == -1)
                        parts->alpha *= 0.5f;
                }
            }
            for (i = 0; i < 10; i++) {
                if (o->hash == MakeStrHashValue(D_0017ACE8[i])) {
                    int st = slotStatus(w, o->id);

                    parts->alpha = alpha;
                    if (st == -1)
                        parts->alpha = alpha * 0.5f;
                }
            }
            if (on == 0 && keep == 0)
                parts->mode = 0;
        }
    }
    {
        int color = w->color;
        Layer *l = &sheet->layer[layerNo(menu, name)];

        l->color = color;
    }
}
