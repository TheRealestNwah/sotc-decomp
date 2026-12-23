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
    int (*save)(void *);
    int (*load)(void *);
} McStep;

typedef struct {
    int file;
    char *name;
} McFileEntry;

typedef struct {
    char name[0x20];
    int port;
    int slot;
    int reserved;
    int offset;
    int used;
} McFile;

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
extern McStep *B_0014DB38;
extern McStep *B_0014DB3C;
extern McFile B_0014CAD0;
extern const char RO_00140D30[];
extern const long long RO_00140D48[];
extern const char RO_00140D58[];
extern const char RO_00140D70[];
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern int strcmp(const char *, const char *);
extern char *strcpy(char *, const char *);
extern int iosMcChDir(int, int, const char *);
extern int iosMcMkDir(int, int, const char *);
extern int iosMcCreateFile(int, int, const char *);
extern int iosMcDeleteFile(int, int, const char *);
extern int iosMcGetDir(int, int, const char *, unsigned int, int, McDirEntry *, int *);
extern int iosMcReadFile(int, int, const char *, void *, int, int);
extern int iosMcWriteFile(int, int, const char *, void *, int, int);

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

extern char rootPtn[];
extern float D_00137708;
extern int mcGetGameClearFlag(void);
extern void mcGetCompleteTimeAttack(int *, int *);
extern int sheetFsGetDirectFileSize(int);
extern void sheetMgrDirectFileLoad(int, int, void *, int, int *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void waitVscheduler(void);

static inline void setMagic(McSaveSlot *s)
{
    memcpy(s->magic, RO_00140D48, 10);
    memcpy(s->magic2, RO_00140D48, 10);
}

/* Waits until the sheet manager has finished the load. */
static inline void waitLoad(int *status)
{
    while ((unsigned int)(*status - 0xDEAF) >= 2)
        waitVscheduler();
}

/* Memory card save request: creates the save file if needed, writes the slot, the system header and the files
   that differ from the card's. */
static void func_000CD2B8(McWork *w)
{
    int count;
    int size;
    void *fill;
    int port = w->port;
    int slot = w->slot;
    int n = 0x12;
    McDirEntry list[n];
    McSaveSlot *s;
    McSaveSlot *sys;
    McFile *file;
    McFile *head;
    McStep *step;
    McStep *step2;
    McFileEntry *f;
    int offset;
    int start;
    int r;

    r = iosMcGetDir(port, slot, RO_00140D70, 0, n, list, &count);
    w->result = r;
    if (r != 0) {
        if (r != 6)
            return;
        count = 0;
        if ((w->result = iosMcMkDir(port, slot, RO_00140D30)) != 0)
            return;
    }
    D_00137708 = 0.2f;
    if ((w->result = iosMcChDir(port, slot, RO_00140D30)) != 0)
        return;
    if (findEntry(list, count, RO_00140D58, &size) == 0 || size != 0x37C00) {
        r = iosMcDeleteFile(port, slot, RO_00140D58);
        w->result = r;
        if (r != 0 && r != 6)
            return;
        if ((w->result = iosMcCreateFile(port, slot, RO_00140D58)) != 0)
            return;
        /* The Original fills the new file from the stack: this pointer, then whatever follows it. */
        fill = func_000CD2B8;
        if ((w->result = iosMcWriteFile(port, slot, RO_00140D58, &fill, 0, 0x37C00)) != 0)
            return;
    }
    D_00137708 = 0.4f;
    s = &w->data->slot[w->index];
    offset = w->index * 0x5800;
    memset(s, 0, sizeof(McSaveSlot));
    setMagic(s);
    if ((w->result = iosMcWriteFile(port, slot, RO_00140D58, s, offset + 0x800, sizeof(McSaveSlot))) != 0)
        return;
    file = &B_0014CAD0;
    file->port = port;
    file->slot = slot;
    start = offset + 0xC00;
    strcpy(file->name, RO_00140D58);
    file->reserved = 0x5400;
    file->offset = start;
    file->used = 0;
    for (step = B_0014DB3C; step->save != 0; step++) {
        if ((w->result = step->save(file)) != 0)
            return;
    }
    s->used = 1;
    s->header = *w->header;
    setMagic(s);
    if ((w->result = iosMcWriteFile(port, slot, RO_00140D58, s, offset + 0x800, sizeof(McSaveSlot))) != 0)
        return;
    D_00137708 = 0.6f;
    sys = &w->data->system;
    memset(sys, 0, sizeof(McSaveSlot));
    setMagic(sys);
    if ((w->result = iosMcWriteFile(port, slot, RO_00140D58, sys, 0, sizeof(McSaveSlot))) != 0)
        return;
    head = &B_0014CAD0;
    head->port = port;
    head->slot = slot;
    strcpy(head->name, RO_00140D58);
    head->reserved = 0x400;
    head->offset = 0x400;
    head->used = 0;
    for (step2 = B_0014DB38; step2->save != 0; step2++) {
        if ((w->result = step2->save(head)) != 0)
            return;
    }
    if (mcGetGameClearFlag() != 0 || w->header->clearCount > 0)
        w->header->flags |= 0x200;
    {
        int normal;
        int hard;

        mcGetCompleteTimeAttack(&normal, &hard);
        if (normal != 0)
            w->header->flags |= 0x400;
        if (hard != 0)
            w->header->flags |= 0x800;
    }
    sys->used = 1;
    sys->index = w->index;
    sys->header = *w->header;
    setMagic(sys);
    if ((w->result = iosMcWriteFile(port, slot, RO_00140D58, sys, 0, sizeof(McSaveSlot))) != 0)
        return;
    D_00137708 = 0.8f;
    for (f = B_0014DB40; f->file >= 0; f++) {
        const char *name = f->name;
        int status;
        int length = sheetFsGetDirectFileSize(f->file);
        void *buf = iosMallocAlign(rootPtn, length, 0x10);
        int changed;
        void *old;

        sheetMgrDirectFileLoad(f->file, 0, buf, length, &status);
        changed = 0;
        if (findEntry(list, count, name, &size) != 0 && size == length) {
            old = iosMallocAlign(rootPtn, length, 0x10);
            w->result = iosMcReadFile(port, slot, name, old, 0, length);
        } else {
            changed = 1;
            goto skip;
        }
        waitLoad(&status);
        if (w->result != 0 || memcmp(old, buf, length) != 0)
            changed = 1;
        iosFree(old);
    skip:
        waitLoad(&status);
        if (changed) {
            r = iosMcDeleteFile(port, slot, name);
            w->result = r;
            if (r == 0 || r == 6) {
                if ((w->result = iosMcCreateFile(port, slot, name)) == 0)
                    w->result = iosMcWriteFile(port, slot, name, buf, 0, length);
            }
        }
        iosFree(buf);
        if (w->result != 0)
            return;
    }
    D_00137708 = 1.0f;
    w->result = 0;
}
