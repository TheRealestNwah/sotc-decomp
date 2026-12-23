/* Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef struct {
    char created[8];
    char modified[8];
    int size;
    unsigned short attr;
    unsigned short reserve1;
    unsigned char name[32];
} McDirEntry;

typedef struct {
    long flags;
    char pad8[0x14];
    int clearCount;
    char pad20[0x50];
} McHeader;

typedef struct {
    char magic[10] __attribute__((aligned(8)));
    int used;
    int index;
    McHeader header;
    char magic2[10] __attribute__((aligned(8)));
} McSaveSlot;

typedef struct {
    int state;
    McDirEntry entry;
    int pad3C;
    McSaveSlot system;
    McSaveSlot slot[10];
} McSaveData;

typedef struct {
    int file;
    char *name;
} McFileEntry;

typedef struct {
    int type;
    int port;
    int slot;
    int padC;
    McHeader *header;
    int index;
    char pad18[0x10];
    McSaveData *data;
    int result;
} McWork;

extern McFileEntry *B_0014DB40;
extern int mcMainNeedCluster;
extern const char RO_00140D30[];
extern const long long RO_00140D48[];
extern const char RO_00140D58[];
extern const char RO_00140D70[];
extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern int iosMcGetInfo(int, int, int *);
extern int iosMcChDir(int, int, const char *);
extern int iosMcGetDir(int, int, const char *, unsigned int, int, McDirEntry *, int *);
extern int iosMcReadFile(int, int, const char *, void *, int, int);

/* Finds a file by name in the directory list; *size gets its size, or -1. */
static inline McDirEntry *findEntry(McDirEntry *list, int count, const char *name, int *size)
{
    while (count-- > 0) {
        if (strcmp(name, (char *)list->name) == 0) {
            *size = list->size;
            return list;
        }
        list++;
    }
    *size = -1;
    return 0;
}

extern int D_00137710;
extern int D_00137714;
extern int D_00137718;

static inline void clearSlot(McSaveSlot *s)
{
    memset(s, 0, sizeof(McSaveSlot));
    s->used = 0;
    s->index = -1;
}

/* Reads one slot header; a header without the magic is cleared. */
static inline int readSlot(int port, int slot, const char *name, int offset, McSaveSlot *s, int size)
{
    int r;

    if (offset >= size)
        return 0;
    if ((r = iosMcReadFile(port, slot, name, s, offset, sizeof(McSaveSlot))) != 0)
        return r;
    if (strcmp((const char *)RO_00140D48, s->magic) != 0 || strcmp((const char *)RO_00140D48, s->magic2) != 0)
        clearSlot(s);
    return 0;
}

static inline void clearSaveData(McSaveData *data)
{
    int i;

    data->state = 1;
    memset(&data->entry, 0, sizeof(McDirEntry));
    clearSlot(&data->system);
    for (i = 0; i < 10; i++)
        clearSlot(&data->slot[i]);
}

/* Memory card load request: looks at the card's files and free space and reads the save slot headers. */
static void func_000CCCF0(McWork *w)
{
    int info;
    int port = w->port;
    int slot = w->slot;
    int count = 0;
    int size;
    int n = 0x12;
    McDirEntry list[n];
    McSaveData *data = w->data;
    int fileSize = 0;
    int exist;
    int r;
    int i;
    int j;

    r = iosMcGetInfo(port, slot, &info);
    if (r != 0) {
        w->result = r;
        return;
    }
    r = iosMcGetDir(port, slot, RO_00140D70, 0, n, list, &count);
    switch (r) {
    case 6:
        exist = 0;
        break;
    /* Two separate cases: the Original's register choice counts both assignments. */
    case 0:
        exist = 1;
        break;
    case 4:
        exist = 1;
        break;
    default:
        w->result = r;
        return;
    }
    clearSaveData(data);
    if (exist) {
        int need = 2;
        int files = 0;
        McFileEntry *f;
        McDirEntry *e;

        for (f = B_0014DB40; f->file >= 0; f++) {
            e = findEntry(list, count, f->name, &size);
            if (e != 0) {
                files++;
                need += (size + 0x3FF) / 0x400;
            }
        }
        e = findEntry(list, count, RO_00140D58, &size);
        if (e != 0) {
            int bytes = size;

            files++;
            data->entry = *e;
            need += (bytes + 0x3FF) / 0x400;
            fileSize = bytes;
        }
        need += (files + 1) / 2;
        if (info < mcMainNeedCluster - need) {
            data->state = 2;
            w->result = 0;
            return;
        }
        /* An empty loop in the Original too. */
        for (j = 0; j < count; j++)
            ;
    } else {
        if (info < mcMainNeedCluster)
            data->state = 2;
        else
            data->state = 1;
        w->result = 0;
        return;
    }
    data->state = 1;
    if ((w->result = iosMcChDir(port, slot, RO_00140D30)) != 0)
        return;
    if ((w->result = readSlot(port, slot, RO_00140D58, 0, &data->system, fileSize)) != 0)
        return;
    for (i = 0; i < 10; i++) {
        if ((w->result = readSlot(port, slot, RO_00140D58, i * 0x5800 + 0x800, &data->slot[i], fileSize)) != 0)
            return;
    }
    w->result = 0;
    if ((int)(data->system.header.flags >> 9) & 1)
        D_00137710 = 1;
    if ((int)(data->system.header.flags >> 10) & 1)
        D_00137714 = 1;
    if ((int)(data->system.header.flags >> 11) & 1)
        D_00137718 = 1;
}
