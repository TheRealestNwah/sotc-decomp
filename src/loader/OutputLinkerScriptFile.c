/* Parked attempt: about 17 instructions differ, all in the inlined section-name
   lookup (IsListed). The Original tests D_00131CD0[0] with its own zero index
   register, then reloads each entry through %lo with a separate byte offset; gcc
   here reuses the first loaded entry, so the function is 4 words short. */
#ifdef NONMATCHING
struct Symbol {
    int name;
    int value;
    int size;
    int other;
};

struct Section {
    int addr;
    char unk4[0x1C];
};

struct ElfInfo {
    char unk0[0x1C];
    int numExports;
    int *exports;
    char unk24[4];
    struct Symbol *symbols;
    char *symStrtab;
    struct Section *sections;
    char unk34[0xC];
    int numSections;
    int *names;
    char *strtab;
};

extern int LoaderSysFOpen(const char *path, int flags, int mode);
extern int LoaderSysFClose(int fd);
extern int LoaderSysFWrite(int fd, const void *buf, int size);
extern int sprintf(char *buf, const char *format, ...);
extern int strcmp(const char *a, const char *b);
extern unsigned int strlen(const char *s);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern int D_0013A180;
extern int D_00139E40;
extern char D_0013A348[];
extern char D_00139E48[];
extern char D_001362C0[];
extern char D_001362E8[];
extern char D_001362F8[];
extern char D_00136308[];
extern char *D_00131CD0[];

static inline void BufWrite(int fd, const char *s)
{
    if (D_0013A180 == fd) {
        if (D_00139E40 + strlen(s) >= 0x1000 && D_00139E40 != 0) {
            LoaderSysFWrite(D_0013A180, D_0013A348, D_00139E40);
            D_00139E40 = 0;
        }
        if (strlen(s) >= 0x1000) {
            LoaderSysFWrite(D_0013A180, s, strlen(s));
        } else {
            strncpy(D_0013A348 + D_00139E40, s, strlen(s));
            D_00139E40 += strlen(s);
        }
    }
}

static inline int IsListed(const char *name)
{
    int i;

    for (i = 0; *(char **)((char *)D_00131CD0 + i) != 0; i += 4) {
        if (strcmp(*(char **)((char *)D_00131CD0 + i), name) == 0) {
            return 1;
        }
    }
    return 0;
}

int OutputLinkerScriptFile(struct ElfInfo *info, const char *path, int (*print)(const char *format, ...))
{
    char buf[0x400];
    int fd;
    int i;
    int j;
    struct Symbol *sym;

    if (print) {
        print(D_001362C0);
    }
    fd = LoaderSysFOpen(path, 0x602, 0);
    D_0013A180 = fd;
    for (j = 0; j < info->numExports; j++) {
        sprintf(buf, D_001362E8, info->symStrtab + info->symbols[info->exports[j]].name,
                info->symbols[info->exports[j]].value);
        BufWrite(fd, buf);
    }
    BufWrite(fd, D_001362F8);
    for (i = 1; i < info->numSections; i++) {
        if (IsListed(info->strtab + info->names[i])) {
            sprintf(buf, D_00136308, info->strtab + info->names[i], info->sections[i].addr,
                    info->strtab + info->names[i]);
            BufWrite(fd, buf);
        }
    }
    BufWrite(fd, D_00139E48);
    if (D_0013A180 == fd && D_00139E40 != 0) {
        LoaderSysFWrite(fd, D_0013A348, D_00139E40);
        D_00139E40 = 0;
    }
    LoaderSysFClose(fd);
    return 1;
}
#endif
