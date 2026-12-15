/* MANAGER mesh Source group: double-buffered mesh objects (class 0x23) whose buffers hold
   ready-made DMA/VIF/GIF packet chains, plus the matrix packets that go with them.

   meshCreate             creates a mesh object with two packet buffers and fills the DMA/GIF
                          headers of both. The class lookup is GetMeshClass's body as a static
                          inline (meshClassOf), so the loop optimizer hoists only what the
                          Original hoists (0x23, the tag and count - 1) and turns i * 4 into an
                          induction variable. The mode word is built through a reused local,
                          each flag arm does its own stores, and the address sums are written
                          as integer casts to keep gcc's operand order.
   GetMeshClass           returns the object's mesh class (object + 0x20), or 0 if it isn't one.
   meshTransMatrix        queues a packet that uploads one matrix to VU1.
   meshTransLightMatrix   queues a packet that uploads the two light matrices to VU1.
   meshDisp               locks the object and chains the current buffer into the display list.
   meshFlip               switches the current buffer.
   meshInstanceFree       frees an instance from meshCreateInstanceCopy.
   meshCreateInstanceCopy allocates an instance: two unit-matrix packets and the mesh pointer.
   meshGetWorkSize        heap size meshCreate needs for count meshes of nodes nodes.
   meshObjectFree         requests deletion of a mesh object.
   func_0001FA68          the mesh class's (empty) object function.
   func_0001FA70          the mesh class's (empty) immediate-delete function.
   CreateMeshObj          creates a bare mesh object of the given size. */
#include "common.h"

/* The mesh class, at object + 0x20. */
typedef struct {
    char *buf[2]; /* the two packet buffers */
    int count;
    int nodes;
    int cur; /* buffer meshDisp sends; meshFlip toggles it */
    int qwc;
    int nloop;
    int pad1C[5];
    char name[1];
} MeshClass;

/* One matrix uploaded to VU1 (DMA tag, VIF STCYCL/UNPACK, matrix, VIF command). */
typedef struct {
    unsigned long dmaTag;
    unsigned int vifCycle;
    unsigned int vifUnpack;
    float matrix[16];
    unsigned int command;
    unsigned int padding[3];
} MatrixPacket;

/* The two light matrices uploaded to VU1. */
typedef struct {
    unsigned long dmaTag;
    unsigned int vifCycle;
    unsigned int vifUnpack;
    float matrix[2][16];
    unsigned int command;
    unsigned int padding[3];
} LightMatrixPacket;

typedef struct {
    MatrixPacket packet[2];
    unsigned char *mesh;
    unsigned int padding[3];
} MeshInstance;

#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                                                \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) |    \
     ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))

extern unsigned char *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void isysRequestDeleteObj(void *);
extern void iosSPrintf(char *, const char *, ...);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(int);
extern void iosUnitMatrix(void *);
extern void iosCopyMatrix(void *, void *);
extern void *iosAllocPacketPtrPath1(int);
extern void iosDlLockObj(unsigned char *);
extern void iosDlChainTailCurrent(const void *);

static void func_0001FA68(void);
static void func_0001FA70(void);

static inline MeshClass *meshClassOf(unsigned char *p)
{
    if (p[0x8] != 0x23) {
        return 0;
    }
    return (MeshClass *)(p + 0x20);
}
#define MESH(o) meshClassOf(o)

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
    m->cur = 0;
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

MeshClass *GetMeshClass(unsigned char *p)
{
    if (p[0x8] != 0x23) {
        return 0;
    }
    return (MeshClass *)(p + 0x20);
}

void meshTransMatrix(void *matrix)
{
    MatrixPacket *packet = iosAllocPacketPtrPath1(0x60);

    packet->dmaTag = 0x60000005;
    packet->vifCycle = 0x01000101;
    packet->vifUnpack = 0x6C048000;
    iosCopyMatrix(packet->matrix, matrix);
    packet->command = 0x15000006;
    packet->padding[0] = 0;
    packet->padding[1] = 0;
    packet->padding[2] = 0;
    iosDlChainTailCurrent(packet);
}

void meshTransLightMatrix(void *first, void *second)
{
    LightMatrixPacket *packet = iosAllocPacketPtrPath1(0xA0);

    packet->vifCycle = 0x01000101;
    packet->vifUnpack = 0x6C0803D8;
    packet->dmaTag = 0x60000009;
    iosCopyMatrix(packet->matrix[0], first);
    iosCopyMatrix(packet->matrix[1], second);
    packet->command = 0x14000002;
    packet->padding[0] = 0;
    packet->padding[1] = 0;
    packet->padding[2] = 0;
    iosDlChainTailCurrent(packet);
}

void meshDisp(unsigned char *p)
{
    MeshClass *m;

    iosDlLockObj(p);
    m = p[8] != 0x23 ? 0 : (MeshClass *)(p + 0x20);
    iosDlChainTailCurrent(m->buf[m->cur]);
}

void meshFlip(unsigned char *p)
{
    MeshClass *m = p[8] != 0x23 ? 0 : (MeshClass *)(p + 0x20);

    m->cur = m->cur == 0;
}

void meshInstanceFree(int object)
{
    iosFree(object);
}

MeshInstance *meshCreateInstanceCopy(void *heap, unsigned char *mesh)
{
    MeshInstance *instance = iosMallocAlign(heap, sizeof(MeshInstance), 16);

    instance->mesh = mesh;
    instance->packet[0].dmaTag = 0x60000005;
    instance->packet[0].vifCycle = 0x01000101;
    instance->packet[0].vifUnpack = 0x6C048000;
    iosUnitMatrix(instance->packet[0].matrix);
    instance->packet[0].command = 0x15000006;
    instance->packet[0].padding[0] = 0;
    instance->packet[0].padding[1] = 0;
    instance->packet[0].padding[2] = 0;
    instance->packet[1] = instance->packet[0];
    return instance;
}

int meshGetWorkSize(int count, int nodes)
{
    int size = (nodes * 64 + 16) * count;

    return (size << 1) + 0x289;
}

void meshObjectFree(void *object)
{
    isysRequestDeleteObj(object);
}

static void func_0001FA68(void)
{
}

static void func_0001FA70(void)
{
}

unsigned char *CreateMeshObj(void *heap, int a, void *b)
{
    unsigned char *o = _isysCreateObj(heap, 0x23, 0x90, (int)b, (int)func_0001FA68, 0x10);
    isysSetObjImmediateDeleteFunc(o, (int)func_0001FA70);
    return o;
}
