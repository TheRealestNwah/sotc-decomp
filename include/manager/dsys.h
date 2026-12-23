#ifndef MANAGER_DSYS_H
#define MANAGER_DSYS_H

/* MANAGER debug file system and mod-check temp files (src/xff/MANAGER/dsys.c). Names of fields and types are
   descriptive. */

typedef struct DsysFile {
    int descriptor;
    int type; /* device; 0 goes through the LoaderSysF* calls, others are an error */
    int mode; /* open flags */
    struct DsysFile *next;
} DsysFile;

/* One column of a mod-check CSV: the name and whichever getter it has. */
typedef struct {
    char *name;
    int (*getInt)(void *);
    float (*getFloat)(void *);
} CsvMember;

/* A table of count records at data. */
typedef struct {
    char *name;
    int x04;
    int x08;
    int count;
    char *data;
} CsvSegment;

/* A tree node owning a segment. */
typedef struct CsvNode {
    char x00[0x38];
    CsvSegment *segment;
    int x3C;
    struct CsvNode *child;
    char x44[0x10];
    struct CsvNode *next;
} CsvNode;

DsysFile *dsysExistFileOpen(int *size, const char *name);
void InitExcelAutoModFile(char *name);
int CreateCsvModChkTempFileIppatu(char *name, char *output, int n, CsvMember *m, CsvNode *root, int stride);
DsysFile *_dsysOpen(const char *name, int type, int mode);
void dsysClose(DsysFile *file);
int dsysRead(DsysFile *file, void *buffer, int size);
int dsysWrite(DsysFile *file, void *buffer, int size);
void dsysFileInit(void);
void CreateEndAutoModFile(void);

#endif
