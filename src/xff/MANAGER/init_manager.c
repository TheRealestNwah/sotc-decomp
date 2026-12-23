/* Sets up the managers and the memory partitions they allocate from. */
typedef struct Ptn Ptn;

typedef struct {
    const char *name;
    int size;
    Ptn *ptn;
} PartitionConf;

typedef struct {
    char pad0[0xC];
    int num;
    PartitionConf *parts;
} ManagerConf;

extern Ptn rootPtn;
extern Ptn *D_00130340; /* the fast partition */
extern ManagerConf *D_00130344;

extern int strcmp(const char *, const char *);
extern Ptn *iosCreatePartition(Ptn *, int);
extern void *iosMallocAlign(Ptn *, int, int);
extern void *iosMallocAlignNoCheck(Ptn *, int, int);
extern void dsysInit(void);
extern void InitBinarySize(void);
extern void sheetMgrInit(void);
extern void initSoundManager(void);
extern void adpcmMgrInit(void);
extern void init_camera_context_manager(void);
extern void init_wind_manager(void);
extern void init_particle_manager(void);
extern void InitDamageLetter(void);

void initmanager(void)
{
    dsysInit();
    InitBinarySize();
    sheetMgrInit();
    initSoundManager();
    adpcmMgrInit();
    D_00130340 = iosCreatePartition(&rootPtn, 0x19999);
    init_camera_context_manager();
    init_wind_manager();
    init_particle_manager();
    InitDamageLetter();
}

Ptn *get_fast_get_malloc_partition(void)
{
    return D_00130340;
}

/* The allocators take their caller's name, but don't use it. */
void *malloc_from_src_partition(Ptn *ptn, int size, const char *label, int fallback)
{
    void *p = 0;

    if (ptn != 0)
        p = iosMallocAlignNoCheck(ptn, size, 16);
    if (p == 0 && fallback == 1)
        p = iosMallocAlign(&rootPtn, size, 16);
    return p;
}

void *malloc_from_root_partition(int size, const char *label)
{
    void *p = iosMallocAlign(&rootPtn, size, 16);

    size = 0;
    return p;
}

void *malloc_from_fast_get_partition(int size, const char *label, int fallback)
{
    void *p = 0;

    if (D_00130340 != 0)
        p = iosMallocAlignNoCheck(D_00130340, size, 0x10);
    if (p == 0 && fallback == 1)
        p = iosMallocAlign(&rootPtn, size, 0x10);
    return p;
}

void entrymanager(void)
{
}

/* Creates the partitions of a stage; the first entry stands for the root partition. */
void initmanagerPartitionConf(ManagerConf *conf)
{
    PartitionConf *p = conf->parts;
    int i;

    D_00130344 = conf;
    p->ptn = &rootPtn;
    p++;
    for (i = 1; i < conf->num; i++, p++)
        p->ptn = iosCreatePartition(&rootPtn, p->size);
}

Ptn *getPartitionByName(const char *name)
{
    if (D_00130344) {
        int i = 1;
        PartitionConf *p = D_00130344->parts;

        p++;
        for (; i < D_00130344->num; i++, p++)
            if (strcmp(p->name, name) == 0)
                return p->ptn;
    }
    return &rootPtn;
}
