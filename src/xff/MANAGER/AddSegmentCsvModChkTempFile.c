/* Parked: 3 of 209 words differ (was 10), with -fno-strict-aliasing (set for
 * this file in config/ee_cflags.json); same length and frame. Writes one CSV
 * segment of the mod-check temp file: a SEGMENT line, then per record a
 * VALUE line built in two passes (measure, then format into a buffer). The
 * record pointer is seg->data + j * stride (strength-reduced, which gives
 * the Original's single loop guard with the data load in its delay slot),
 * and the file write is the inline fwr. The empty-string copy e[] is
 * declared in the pass loop so gcc hoists its init to the loop preheader.
 * Remaining: the seg reload after the first iosMallocAlign uses $v0 after
 * the buf copy in the Original; ours loads it into $v1 before the copy. */
#ifdef NONMATCHING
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
extern char RO_001416D0[];

static inline int fwr(DsysFile *f, char *buf)
{
    int ret = -1;
    int wlen = strlen(buf);
    if (f->type == 0)
        ret = LoaderSysFWrite(f->descriptor, buf, wlen);
    else
        iosJumpRecoverPoint(RO_001416D0);
    return ret;
}
int AddSegmentCsvModChkTempFile(DsysFile *f, int stride, CsvSegment *seg, int n, CsvMember *m)
{
    char tmp[0x40];
    char *buf;
    char *data;
    char *base;
    int len;
    int pass;
    int i;
    int j;
    int ret;
    int wlen;

    buf = iosMallocAlign(rootPtn, 0x80, 0x10);
    iosSPrintf(buf, "SEGMENT:%s\n", seg->name);
    ret = fwr(f, buf);
    ret = ret >= 0;
    if (buf != 0) {
        iosFree(buf);
        buf = 0;
    }
    if (!ret)
        return 0;
    {
    for (j = 0, base = seg->data; j < seg->count; j++) {
        data = base + j * stride;
        len = 0;
        for (pass = 0; pass < 2; pass++) {
            char e[] = "";
            if (pass == 1) {
                if (buf != 0)
                    __asm__ __volatile__("break 0");
                else
                    buf = iosMallocAlign(rootPtn, len, 0x10);
                *buf = e[0];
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
                ret = fwr(f, buf);
                ret = ret >= 0;
                if (buf != 0) {
                    iosFree(buf);
                    buf = 0;
                }
                if (!ret)
                    return 0;
            }
        }
    }
    }
    if (buf != 0)
        iosFree(buf);
    return 1;
}
#endif
