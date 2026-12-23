#include "port.h"
#include "manager/dsys.h"
#include "manager/nicosysd.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern Ptn rootPtn;
extern DsysFile *B_001502EC; /* free list */
extern DsysFile *B_001502F0; /* open list */
extern DsysFile dsysFileList[];

extern int LoaderSysFOpen(char *, int, int);
extern int LoaderSysFClose(int);
extern int LoaderSysFRead(int, void *, int);
extern int LoaderSysFWrite(int, void *, int);
extern int LoaderSysGetstat(const char *, void *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern int iosSPrintf(char *, const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern char *strcat(char *, const char *);
extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);

typedef struct {
    char x00[8];
    int size;
    char x0C[0x34];
} LoaderStat;

/* Opens a host file into *fd. */
static int func_000DDE48(int *fd, const char *name, int mode)
{
    char path[strlen(name) + 7];

    iosSPrintf(path, "host0:%s", name);
    *fd = LoaderSysFOpen(path, mode, 0x1FF);
    if (*fd < 0)
        return -1;
    return 0;
}

/* File size */
static int func_000DDEF8(const char *name)
{
    LoaderStat st;
    char path[strlen(name) + 7];

    iosSPrintf(path, "host0:%s", name);
    LoaderSysGetstat(path, &st);
    return st.size;
}

static inline DsysFile *allocFile(void)
{
    DsysFile *file;

    file = B_001502EC;
    if (file != 0) {
        B_001502EC = file->next;
        file->next = B_001502F0;
        B_001502F0 = file;
    }
    return file;
}

/* Moves a file from the open list back to the free list. */
static inline void freeFile(DsysFile *file)
{
    DsysFile *current;
    DsysFile *previous;

    previous = 0;
    current = B_001502F0;
    if (current == 0)
        return;
    for (;;) {
        if (file == current)
            goto found;
        previous = current;
        current = current->next;
        if (current == 0)
            break;
    }
    return;
found:
    if (previous != 0)
        previous->next = current->next;
    else
        B_001502F0 = current->next;
    file->next = B_001502EC;
    B_001502EC = file;
}

/* Non-static inline: gcc emits these after every other function, which is where the Original has them, and their
   strings here. */
inline DsysFile *_dsysOpen(const char *name, int type, int mode)
{
    DsysFile *file;
    DsysFile *result;

    file = allocFile();
    if (file == 0)
        return 0;
    file->mode = mode;
    file->type = type;
    result = file;
    if (type == 0) {
        if (func_000DDE48(&result->descriptor, name, mode) < 0)
            result = 0;
    } else {
        iosJumpRecoverPoint("openDsysFile" "open dev code error\n");
    }
    if (result == 0)
        freeFile(file);
    return result;
}

/* The copy t gives the Original's registers. */
inline void dsysClose(DsysFile *file)
{
    DsysFile *current;
    DsysFile *previous;
    DsysFile *t;

    if (file->type == 0)
        LoaderSysFClose(file->descriptor);
    else
        iosJumpRecoverPoint("dsysCloseclose dev code error\n");
    previous = 0;
    current = B_001502F0;
    if (current == 0)
        return;
    t = file;
    for (;;) {
        if (t == current)
            goto found;
        previous = current;
        current = current->next;
        if (current == 0)
            break;
    }
    return;
found:
    if (previous != 0)
        previous->next = current->next;
    else
        B_001502F0 = current->next;
    file->next = B_001502EC;
    B_001502EC = file;
}

inline int dsysRead(DsysFile *file, void *buffer, int size)
{
    int ret = -1;

    if (file->type == 0)
        ret = LoaderSysFRead(file->descriptor, buffer, size);
    else
        iosJumpRecoverPoint("dsysReadread dev code error\n");
    return ret;
}

inline int dsysWrite(DsysFile *file, void *buffer, int size)
{
    int ret = -1;

    if (file->type == 0)
        ret = LoaderSysFWrite(file->descriptor, buffer, size);
    else
        iosJumpRecoverPoint("dsysWriteread dev code error\n");
    return ret;
}

/* Unused; only its string is in the Original. */
static inline void checkDsysConf(void)
{
    iosJumpRecoverPoint("checkDsysConf" "dsys flsg different loadersys\n");
}

inline void dsysFileInit(void)
{
    int i;

    B_001502F0 = 0;
    B_001502EC = 0;
    for (i = 0; i < 8; i++) {
        dsysFileList[i].next = B_001502EC;
        B_001502EC = &dsysFileList[i];
    }
}

inline void CreateEndAutoModFile(void)
{
}

static inline void makeTmpName(char *dst, char *name)
{
    iosSPrintf(dst, "%s.tmp", name);
}

/* Writes a whole string. */
static inline int fileWrite(DsysFile *f, char *buf)
{
    return dsysWrite(f, buf, strlen(buf));
}

/* The nested helpers matter: gcc then allocates each rootPtn address on its own. */
static inline void *heapAlloc(void *h, int n)
{
    return iosMallocAlign(h, n, 0x10);
}

static inline void bufAlloc(char **p, int n)
{
    if (*p != 0)
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        }
#else
        __asm__ __volatile__("break 0");
#endif
    else
        *p = heapAlloc(&rootPtn, n);
}

static inline void bufFree(char **p)
{
    if (*p != 0) {
        iosFree(*p);
        *p = 0;
    }
}

DsysFile *dsysExistFileOpen(int *size, const char *name)
{
    DsysFile *result;

    result = _dsysOpen(name, 0, 1);
    if (size != 0) {
        if (result != 0)
            *size = func_000DDEF8(name);
        else
            *size = 0;
    }
    return result;
}

void InitExcelAutoModFile(char *name)
{
    char path[0xD0];

    iosSPrintf(path, "%s.mod", name);
    dsysClose(_dsysOpen(path, 0, 0x602));
}

static DsysFile *OpenCsvModChkTempFile(char *name, char *output, int n, CsvMember *m)
{
    char path[0xD0];

    makeTmpName(path, name);
    return _dsysOpen(path, 0, 0x602);
}

/* Writes the MEMBER line, built in two passes: measure, then format into a buffer. */
static int WriteMemberCsvModChkTempFile(DsysFile *f, int n, CsvMember *m)
{
    char tmp[0x80];
    int pass;
    char *buf = 0;
    int len = 0;
    int i;
    int ret;

    for (pass = 0; pass < 2; pass++) {
        if (pass == 1) {
            bufAlloc(&buf, len);
            strcpy(buf, "");
        }
        for (i = -1; i < n; i++) {
            if (i == -1)
                strcpy(tmp, "MEMBER:");
            else if (i != n - 1)
                iosSPrintf(tmp, "%s,", m[i].name);
            else
                iosSPrintf(tmp, "%s\n", m[i].name);
            if (pass == 0)
                len += strlen(tmp) + 2;
            else
                strcat(buf, tmp);
        }
    }
    ret = fileWrite(f, buf) >= 0;
    bufFree(&buf);
    return ret;
}

/* Writes one CSV segment: a SEGMENT line, then a VALUE line per record, built in two passes. */
static int AddSegmentCsvModChkTempFile(DsysFile *f, int stride, CsvSegment *seg, int n, CsvMember *m)
{
    char tmp[0x40];
    char *buf = 0;
    char *data;
    char *base;
    int len;
    int pass;
    int i;
    int j;
    int ret;

    bufAlloc(&buf, 0x80);
    iosSPrintf(buf, "SEGMENT:%s\n", seg->name);
    ret = fileWrite(f, buf) >= 0;
    bufFree(&buf);
    if (!ret)
        return 0;
    for (j = 0, base = seg->data; j < seg->count; j++) {
        data = base + j * stride;
        len = 0;
        for (pass = 0; pass < 2; pass++) {
            if (pass == 1) {
                bufAlloc(&buf, len);
                strcpy(buf, "");
            }
            for (i = -1; i < n; i++) {
                if (i == -1)
                    strcpy(tmp, "VALUE:");
                else if (i != n - 1) {
                    if (m[i].getInt != 0)
                        iosSPrintf(tmp, "%d,", m[i].getInt(data));
                    else
                        iosSPrintf(tmp, "%f,", m[i].getFloat(data));
                } else {
                    if (m[i].getInt != 0)
                        iosSPrintf(tmp, "%d\n", m[i].getInt(data));
                    else
                        iosSPrintf(tmp, "%f\n", m[i].getFloat(data));
                }
                if (pass == 0)
                    len += strlen(tmp) + 2;
                else
                    strcat(buf, tmp);
            }
            if (pass == 1) {
                ret = fileWrite(f, buf) >= 0;
                bufFree(&buf);
                if (!ret)
                    return 0;
            }
        }
    }
    bufFree(&buf);
    return 1;
}

/* Closes the temp file and asks the host to run csvmodchk on it. */
static int CloseCsvModChkTempFile(DsysFile **pfile, char *input, char *name, char *output)
{
    int res[4];
    NicoPacket pkt;
    char cmd[0xD0];
    char path[0xD0];
    int len;

    dsysClose(*pfile);
    *pfile = 0;
    makeTmpName(path, name);
    iosSPrintf(cmd, "csvmodchk %s -i %s -e %s.mod", input, path, output);
    len = strlen(cmd) + 1;
    nicosysdSendDataStart(&pkt, 0x3EA, &rootPtn, len);
    nicosysdSendDataWrite(&pkt, cmd, len);
    nicosysdExec(&pkt, res, nicosysdEchoReadCallBack);
    return 1;
}

/* Builds a temp file from root's segment and its children's, then checks it. */
int CreateCsvModChkTempFileIppatu(char *name, char *output_, int n, CsvMember *m, CsvNode *root, int stride)
{
    register char *output REGPIN("$23") = output_; /* $s7; $s6 takes the hoisted address */
    DsysFile *file;
    CsvNode *node;

    file = OpenCsvModChkTempFile(name, output, n, m);
    if (file == 0)
        return 0;
    if (WriteMemberCsvModChkTempFile(file, n, m) == 0) {
        dsysClose(file);
        return 0;
    }
    for (node = root->child; node != 0; node = node->next) {
        if (AddSegmentCsvModChkTempFile(file, stride, node->segment, n, m) == 0) {
            dsysClose(file);
            return 0;
        }
    }
    CloseCsvModChkTempFile(&file, root->segment->name, name, output);
    return 1;
}
