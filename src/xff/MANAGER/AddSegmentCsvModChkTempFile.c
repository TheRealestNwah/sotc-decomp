typedef struct DsysFile {
    int descriptor;
    int type;
    int unknown08;
    struct DsysFile *next;
} DsysFile;
typedef struct {
    char *name;
    int (*getInt)(void *);
    float (*getFloat)(void *);
} CsvMember;
typedef struct {
    char *name;
    int unk4;
    int unk8;
    int count;
    char *data;
} CsvSegment;
extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern int iosSPrintf(char *, const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern int LoaderSysFWrite(int, void *, int);
extern char *strcat(char *, const char *);
extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);
extern char RO_001416D0[]; /* error text, shared with dsysWrite */

/* dsysWrite of a whole string */
static inline int fileWrite(DsysFile *f, char *buf)
{
    int ret = -1;
    int wlen = strlen(buf);
    if (f->type == 0)
        ret = LoaderSysFWrite(f->descriptor, buf, wlen);
    else
        iosJumpRecoverPoint(RO_001416D0);
    return ret;
}

/* The nested helpers matter: gcc then allocates each rootPtn address on its own. */
static inline void *heapAlloc(void *h, int n)
{
    return iosMallocAlign(h, n, 0x10);
}

static inline void bufAlloc(char **p, int n)
{
    if (*p != 0)
        __asm__ __volatile__("break 0");
    else
        *p = heapAlloc(rootPtn, n);
}

static inline void bufFree(char **p)
{
    if (*p != 0) {
        iosFree(*p);
        *p = 0;
    }
}

/* Writes the MEMBER line, built in two passes: measure, then format into a buffer. */
int WriteMemberCsvModChkTempFile(DsysFile *f, int n, CsvMember *m)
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
int AddSegmentCsvModChkTempFile(DsysFile *f, int stride, CsvSegment *seg, int n, CsvMember *m)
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
