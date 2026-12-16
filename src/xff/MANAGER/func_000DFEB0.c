/* Parked: 14 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 338 without). Sheet file setup: each loop has its own counter (the map loop's outer counter spills to sp+0x18), buf is a local, and l = 0 is set before nSpec is read. Left: &B_00151800 and l take s2/s1 the wrong way round, and one addu has its operands swapped. The "stagetexseg_def" string is a static in sheetfs.c's group, so a match must live with that data. */
#ifdef NONMATCHING
typedef struct Ptn Ptn;

typedef struct {
    int offset;
    int size;
} FileEntry;

typedef struct {
    char *name;
    int count;
    short *map;
    int nTab;
    int nLang;
    FileEntry *tab;
    FileEntry *langTab;
} SegEntry;

typedef struct {
    char *name;
    int n0;
    int n1;
    int n2;
    FileEntry *tab[6];
} MapEntry;

typedef struct {
    int count;
    MapEntry *entries;
} MapList;

typedef struct {
    char *name;
    int count;
    void *data;
} NameEntry;

typedef struct {
    int count;
    FileEntry *entries;
} FileList;

typedef struct {
    char *name;
    int size;
    void *data;
} SpecialFile;

typedef struct {
    int count;
    SpecialFile *entries;
} SpecialFiles;

extern Ptn rootPtn;
extern int B_001517C8[2];
extern int B_001517D0[2];
extern int B_001517D8;
extern char *B_001517DC;
extern SegEntry *B_001517E0;
extern MapList B_001517E8;
extern NameEntry *B_001517C0;
extern FileList B_001517F0;
extern FileList B_001517F8;
extern SpecialFiles B_00151800;
extern int B_001517BC;
extern void *B_001517B8;

extern void iosCdStStart(int);
extern void iosCdStStop(void);
extern void iosCdStRead(void *, int);
extern void *iosMallocAlign(Ptn *, int, int);
extern char *strchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);
extern void *memset(void *, int, unsigned int);

static const char RO_001419E0[] = "stagetexseg_def";

static void func_000DFEB0(void)
{
    int size;
    int nMap;
    int len;
    int nSpec;
    int strSize;
    int dataSize;
    int i;
    int j;
    int k;
    int l;

    iosCdStStart(0);
    iosCdStRead(B_001517C8, 8);
    iosCdStRead(B_001517D0, 8);
    iosCdStRead(&B_001517D8, 4);
    iosCdStRead(&size, 4);
    B_001517DC = iosMallocAlign(&rootPtn, size, 0x10);
    iosCdStRead(B_001517DC, size);
    B_001517E0 = iosMallocAlign(&rootPtn, B_001517D8 * sizeof(SegEntry), 0x10);
    for (i = 0; i < B_001517D8; i++) {
        SegEntry *e = &B_001517E0[i];
        char *p = B_001517DC;
        for (j = 0; j < i; j++) {
            p = strchr(p, 0) + 1;
        }
        e->name = p;
        iosCdStRead(&e->count, 4);
        e->map = iosMallocAlign(&rootPtn, e->count * 2, 4);
        iosCdStRead(e->map, e->count * 2);
        iosCdStRead(&e->nTab, 4);
        iosCdStRead(&e->nLang, 4);
        e->tab = e->nTab != 0 ? iosMallocAlign(&rootPtn, e->nTab * 8, 4) : 0;
        for (j = 0; j < e->nTab; j++) {
            iosCdStRead(&e->tab[j], 8);
        }
        e->langTab = e->nLang != 0 ? iosMallocAlign(&rootPtn, e->nLang * 8, 4) : 0;
        for (j = 0; j < e->nLang; j++) {
            iosCdStRead(&e->langTab[j], 8);
        }
    }
    iosCdStRead(&nMap, 4);
    B_001517E8.count = nMap;
    B_001517E8.entries = iosMallocAlign(&rootPtn, nMap * sizeof(MapEntry), 0x10);
    B_001517C0 = iosMallocAlign(&rootPtn, nMap * sizeof(NameEntry), 0x10);
    for (k = 0; k < nMap; k++) {
        MapEntry *m = &B_001517E8.entries[k];
        NameEntry *n;
        iosCdStRead(&len, 4);
        m->name = iosMallocAlign(&rootPtn, len, 4);
        iosCdStRead(m->name, len);
        iosCdStRead(&m->n0, 4);
        iosCdStRead(&m->n1, 4);
        iosCdStRead(&m->n2, 4);
        m->tab[0] = iosMallocAlign(&rootPtn, m->n0 * 8, 0x10);
        m->tab[1] = iosMallocAlign(&rootPtn, m->n0 * 8, 0x10);
        m->tab[2] = iosMallocAlign(&rootPtn, m->n1 * 8, 0x10);
        m->tab[3] = iosMallocAlign(&rootPtn, m->n1 * 8, 0x10);
        m->tab[4] = iosMallocAlign(&rootPtn, m->n2 * 8, 0x10);
        m->tab[5] = iosMallocAlign(&rootPtn, m->n2 * 8, 0x10);
        for (i = 0; i < m->n0; i++) {
            iosCdStRead(&m->tab[0][i], 8);
        }
        for (i = 0; i < m->n0; i++) {
            iosCdStRead(&m->tab[1][i], 8);
        }
        for (i = 0; i < m->n1; i++) {
            iosCdStRead(&m->tab[2][i], 8);
        }
        for (i = 0; i < m->n1; i++) {
            iosCdStRead(&m->tab[3][i], 8);
        }
        for (i = 0; i < m->n2; i++) {
            iosCdStRead(&m->tab[4][i], 8);
        }
        for (i = 0; i < m->n2; i++) {
            iosCdStRead(&m->tab[5][i], 8);
        }
        n = &B_001517C0[k];
        n->name = m->name;
        iosCdStRead(&n->count, 4);
        n->data = iosMallocAlign(&rootPtn, n->count * 0xC, 0x10);
        iosCdStRead(n->data, n->count * 0xC);
    }
    iosCdStRead(&B_001517F0.count, 4);
    B_001517F0.entries = iosMallocAlign(&rootPtn, B_001517F0.count * 8, 0x10);
    for (j = 0; j < B_001517F0.count; j++) {
        iosCdStRead(&B_001517F0.entries[j], 8);
    }
    iosCdStRead(&B_001517F8.count, 4);
    B_001517F8.entries = iosMallocAlign(&rootPtn, B_001517F8.count * 8, 0x10);
    for (j = 0; j < B_001517F8.count; j++) {
        iosCdStRead(&B_001517F8.entries[j], 8);
    }
    l = 0;
    iosCdStRead(&nSpec, 4);
    B_00151800.count = nSpec;
    if (nSpec != 0) {
        char *s;
        char *buf;
        B_00151800.entries = iosMallocAlign(&rootPtn, nSpec * sizeof(SpecialFile), 0x10);
        iosCdStRead(&strSize, 4);
        buf = iosMallocAlign(&rootPtn, strSize, 0x10);
        iosCdStRead(buf, strSize);
        s = buf;
        for (; l < nSpec; l++) {
            B_00151800.entries[l].name = s;
            s += strlen(s) + 1;
        }
        for (l = 0; l < nSpec; l++) {
            SpecialFile *f = &B_00151800.entries[l];
            iosCdStRead(&f->size, 4);
            iosCdStRead(&dataSize, 4);
            f->data = iosMallocAlign(&rootPtn, dataSize, 4);
            iosCdStRead(f->data, dataSize);
        }
    }
    iosCdStStop();
    for (l = 0; l < B_001517D8; l++) {
        SegEntry *e = &B_001517E0[l];
        if (strcmp(e->name, RO_001419E0) == 0) {
            B_001517BC = e->count;
            B_001517B8 = iosMallocAlign(&rootPtn, B_001517BC * 8, 0x10);
            memset(B_001517B8, 0, B_001517BC * 8);
            break;
        }
    }
}
#endif
