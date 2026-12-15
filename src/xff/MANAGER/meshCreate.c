/* Creates a two-buffer mesh object and fills the DMA/GIF headers of both buffers. The mesh
   class lookup is GetMeshClass's body as a static inline, so the loop optimizer hoists only
   what the Original hoists (0x23, the tag and count - 1) and turns i * 4 into an induction
   variable. The mode word is built through a reused local, each flag arm does its own stores,
   and the address sums are written as integer casts to keep gcc's operand order. */
typedef struct {
    char *buf[2];
    int count;
    int nodes;
    int unk10;
    int qwc;
    int nloop;
    int pad1C[5];
    char name[1];
} MeshClass;

static inline MeshClass *GetMeshClass(unsigned char *p)
{
    if (p[0x8] != 0x23) {
        return 0;
    }
    return (MeshClass *)(p + 0x20);
}
#define MESH(o) GetMeshClass(o)

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                                                \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) |    \
     ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))

extern void func_0001FA68();
extern void func_0001FA70();
extern unsigned char *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void iosSPrintf(char *, const char *, ...);
extern void *iosMallocAlign(void *, int, int);
extern void iosUnitMatrix(void *);

unsigned char *meshCreate(void *heap, int count, int nodes, int flag, int mode)
{
    unsigned char *obj;
    MeshClass *m;
    void *h;
    int size;
    int i;
    int j;
    int ns;
    int v;
    unsigned long primBits;
    unsigned long nregBits;

    size = (nodes * 64 + 16) * count + 0xB0;
    ns = nodes << 18;
    obj = _isysCreateObj(heap, 0x23, 0x90, size * 2 + 0x66, (int)func_0001FA68, 0x10);
    isysSetObjImmediateDeleteFunc(obj, (int)func_0001FA70);
    m = MESH(obj);
    iosSPrintf(m->name, "\xA5\xDD\xA5\xEA\xA5\xB4\xA5\xF3\xA5\xE1\xA5\xC3\xA5\xB7\xA5\xE5 %d\xA1\xDF%d", count, nodes);
    h = *(void **)obj;
    m->count = count;
    m->nodes = nodes;
    m->unk10 = 0;
    m->qwc = (size >> 4) - 1;
    m->nloop = nodes * 2;
    m->buf[0] = iosMallocAlign(h, size, 16);
    m->buf[1] = iosMallocAlign(h, size, 16);
    for (i = 0; i < 2; i++) {
        char *p = MESH(obj)->buf[i];

        *(unsigned long *)(p + 0x0) = m->qwc | 0x60000000;
        *(int *)(p + 0x8) = 0x11000000;
        *(int *)(p + 0xC) = 0x01000101;
        *(int *)(p + 0x10) = 0x03000000;
        *(int *)(p + 0x14) = 0x020001A6;
        *(int *)(p + 0x18) = 0;
        *(int *)(p + 0x1C) = 0x6C0103A0;
        if (flag) {
            *(unsigned long *)(p + 0x20) = GIF_TAG(0, 1, 1, 0x7D, 0, 3);
            *(unsigned long *)(p + 0x28) = 0x412;
        } else {
            *(unsigned long *)(p + 0x20) = GIF_TAG(0, 1, 1, 0x6D, 0, 2);
            *(unsigned long *)(p + 0x28) = 0x41;
        }
        *(int *)(p + 0x30) = 0;
        *(int *)(p + 0x34) = 0;
        *(int *)(p + 0x38) = 0x10000000;
        *(int *)(p + 0x3C) = 0x6C048000;
        iosUnitMatrix(p + 0x40);
        *(int *)(p + 0x80) = 0x14000006;
        *(int *)(p + 0x84) = 0;
        *(int *)(p + 0x88) = 0x10000000;
        *(int *)(p + 0x8C) = 0x6C010000;
        if (flag) {
            primBits = (unsigned long)0x7C << 47;
            nregBits = ((unsigned long)3 << 60) | ((unsigned long)1 << 46);
            *(unsigned long *)(p + 0x90) = (unsigned long)m->nloop | 0x8000 | primBits | nregBits;
            *(unsigned long *)(p + 0x98) = 0x412;
        } else {
            primBits = (unsigned long)0x6C << 47;
            nregBits = ((unsigned long)2 << 60) | ((unsigned long)1 << 46);
            *(unsigned long *)(p + 0x90) = (unsigned long)m->nloop | 0x8000 | primBits | nregBits;
            *(unsigned long *)(p + 0x98) = 0x41;
        }
        *(int *)(p + 0xA0) = 0x03000000;
        *(int *)(p + 0xA4) = 0x020001A6;
        *(int *)(p + 0xA8) = 0x01000408;
        *(int *)(p + 0xAC) = ns | 0x6C008005;
        v = mode;
        v <<= 1;
        v |= flag;
        v <<= 1;
        *(int *)(MESH(obj)->buf[i] + (MESH(obj)->nodes << 6) + 0xB0) = v | 0x14000010;
        *(int *)(MESH(obj)->buf[i] + (MESH(obj)->nodes << 6) + 0xB4) = 0;
        *(int *)(MESH(obj)->buf[i] + (MESH(obj)->nodes << 6) + 0xB8) = 0x10000000;
        *(int *)(MESH(obj)->buf[i] + (MESH(obj)->nodes << 6) + 0xBC) = ns | 0x6C008005;
        for (j = 1; j < count - 1; j++) {
            char *q = (char *)((int)MESH(obj)->buf[i] + (MESH(obj)->nodes << 6)) + j * ((MESH(obj)->nodes << 6) + 16) + 0xB0;

            *(int *)(q + 0x0) = 0x17000000;
            *(int *)(q + 0x4) = 0;
            *(int *)(q + 0x8) = 0x10000000;
            *(int *)(q + 0xC) = ns | 0x6C008005;
        }
        *(int *)((char *)((MESH(obj)->nodes << 6) + (int)MESH(obj)->buf[i]) + (count - 1) * ((MESH(obj)->nodes << 6) + 16) + 0xB0) = 0x17000000;
        *(int *)((char *)((MESH(obj)->nodes << 6) + (int)MESH(obj)->buf[i]) + (count - 1) * ((MESH(obj)->nodes << 6) + 16) + 0xB4) = 0;
        *(int *)((char *)((MESH(obj)->nodes << 6) + (int)MESH(obj)->buf[i]) + (count - 1) * ((MESH(obj)->nodes << 6) + 16) + 0xB8) = 0;
        *(int *)((char *)((MESH(obj)->nodes << 6) + (int)MESH(obj)->buf[i]) + (count - 1) * ((MESH(obj)->nodes << 6) + 16) + 0xBC) = 0x11000000;
    }
    return obj;
}
