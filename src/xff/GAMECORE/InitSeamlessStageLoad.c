/* InitSeamlessStageLoad: Parked attempt, 47 diffs, same size. Remaining: the Original keeps the header copy (0x5C-0xEC) in source order and loads h = arg->hdr before the state = 0 store; gcc hoists the float loads above int stores. Small register swap in the second clearChip. */
#ifdef NONMATCHING
typedef struct { unsigned int lo : 4; unsigned int hi : 28; } ChipFlags;
typedef struct { int data[2]; ChipFlags flags[2]; int f10; int pad14; } ChipRow;
typedef struct {
    char pad0[4];
    int nx;
    int ny;
    int cw;
    int ch;
    float sx;
    float sy;
    int dx;
    int dy;
    float ox;
    float oy;
    char pad2C[0x18];
    unsigned int h44;
    unsigned int h48;
} StageHdr;
typedef struct { char pad0[0x10]; StageHdr *hdr; } StageArg;
typedef struct {
    int state;
    int pad4;
    int chips;
    int arg;
    int hdr;
    int a14;
    int a18;
    int a1C;
    int a20;
    int a24;
    int nx;
    int ny;
    int cw;
    int ch;
    int dx;
    int dy;
    float ox;
    float oy;
    int width;
    int height;
    float wx;
    float wy;
    int count;
} StageMap;

extern StageMap D_0017A340;
extern int *DldSysUndefSymbol;
extern char rootPtn[];
extern char RO_0017CCB8[];
extern void func_000220C0(void);
extern void func_00022EF8(StageHdr *);
extern int iosMallocAlign(void *, int, int);
extern void iosFree(int);
extern void *memset(void *, int, int);
extern void gcCreateScriptObj(void (*)(void), int, void *, int, int, int, char *);

static inline int *dldLookup(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t[4];
    return 0;
}

static inline int dldSize(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t[3];
    return 0;
}

static inline void clearChip(int x, int y, int v)
{
    StageMap *m = &D_0017A340;

    if (((ChipRow *)m->chips)[x].data[y] != 0)
        iosFree(((ChipRow *)m->chips)[x].data[y]);
    ((ChipRow *)m->chips)[x].data[y] = 0;
    ((ChipRow *)m->chips)[x].flags[y].lo = v;
    ((ChipRow *)m->chips)[x].flags[y].hi = 0;
}

void InitSeamlessStageLoad(StageArg *arg)
{
    StageMap *m = &D_0017A340;
    StageHdr *h = arg->hdr;
    int i;

    m->state = 0;
    if (h->cw == 0 || h->ch == 0)
        return;
    m->arg = (int)arg;
    m->hdr = (int)h;
    m->nx = h->nx;
    m->ny = h->ny;
    m->cw = h->cw;
    m->ch = h->ch;
    m->wx = h->sx * (float)h->nx;
    m->wy = h->sy * (float)h->ny;
    m->dx = h->dx;
    m->dy = h->dy;
    m->ox = h->ox;
    m->oy = h->oy;
    m->width = h->cw * h->dx;
    m->a24 = 0;
    m->height = h->ch * h->dy;
    m->count = m->width * m->height;
    D_0017A340.a14 = dldData(&h->h44);
    D_0017A340.a18 = dldSize(&h->h44);
    D_0017A340.a1C = dldData(&h->h48);
    D_0017A340.a20 = dldSize(&h->h48);
    D_0017A340.chips = iosMallocAlign(rootPtn, D_0017A340.count * 0x18, 0x10);
    memset((void *)D_0017A340.chips, 0, D_0017A340.count * 0x18);
    for (i = 0; i < D_0017A340.count; i++) {
        clearChip(i, 0, 0);
        clearChip(i, 1, 0);
        ((ChipRow *)D_0017A340.chips)[i].f10 = 0;
    }
    D_0017A340.state = 1;
    func_00022EF8(h);
    if (D_0017A340.chips != 0)
        gcCreateScriptObj(func_000220C0, 0, rootPtn, 0x2000, 0, 1, RO_0017CCB8);
}

#endif
