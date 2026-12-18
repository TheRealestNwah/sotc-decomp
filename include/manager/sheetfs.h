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
typedef struct {
    char *name;
    char pad4[4];
    short *map;
    char padC[8];
    int *tab;
    int *langTab;
} SegEntry;
typedef struct {
    char *name;
    char pad4[0xC];
    int *tab[6];
} MapEntry;
typedef struct {
    int count;
    MapEntry *entries;
} MapList;
typedef struct {
    int offset;
    int size;
} FileEntry;
typedef struct { const char *name; char unknown[8]; } SpecialFile;
typedef struct { int count; SpecialFile *entries; } SpecialFiles;

void sheetFsLoadSegmentIndex(char *name, int unused, int idx, void (*cb)(int, int));
void sheetFsLoadMap(char *name, int dataType, int blockType, int idx, int e, void (*cb)(int, int));
void sheetFsLoadStageTex(int idx, void (*cb)(int, int));
void sheetFsLoadAdpcmInt(int a, int i, int off, int buf, int size);
int sheetFsGetDirectFileSize(int i);
SpecialFile *sheetFsSrhSpecialFs(const char *name);
void sheetFsSetSpecialFs(int fs, int mode);

#endif /* MANAGER_SHEETFS_H */
