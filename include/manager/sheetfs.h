#ifndef MANAGER_SHEETFS_H
#define MANAGER_SHEETFS_H

typedef struct {
    signed char type;
    char pad[3];
    short id;
    short pad2;
    int value[2];
} SheetEntry;
typedef struct {
    int pad;
    int count;
    SheetEntry *entries;
} Sheet;
typedef struct {
    char c[6];
} Tag6;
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

typedef struct {
    int a, b, seg;
} StageTex;

void sheetFsLoadSegmentIndex(char *name, int unused, int idx, void (*cb)(int, int));
void sheetFsLoadMap(char *name, int dataType, int blockType, int idx, int e, void (*cb)(int, int));
void sheetFsLoadStageTex(int idx, void (*cb)(int, int));
void sheetFsLoadAdpcmInt(int a, int i, int off, int buf, int size);
int sheetFsGetDirectFileSize(int i);
SpecialFile *sheetFsSrhSpecialFs(const char *name);
void sheetFsSetSpecialFs(int fs, int mode);
void sheetFsLoadDirectFile(int file, int offset, void *destination, int size);
void sheetFsInit(void);
int sheetFsGetStageTexSegIndex(int x, int y);

#endif /* MANAGER_SHEETFS_H */
