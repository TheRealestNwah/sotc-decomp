/* The memory card manager: a thread that serves one request at a time, and the calls that send it requests.
   Needs -fno-strict-aliasing (config/ee_cflags.json). */

#include "port.h"
#include "manager/mc.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern char rootPtn[];
extern void LoaderSysPrintf(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern char *strrchr(const char *, int);
extern int iosMcGetInfo(int, int, int *);
extern int iosMcChDir(int, int, const char *);
extern int iosMcMkDir(int, int, const char *);
extern int iosMcFormat(int, int);
extern int iosMcUnformat(int, int);
extern int iosMcCreateFile(int, int, const char *);
extern int iosMcDeleteFile(int, int, const char *);
extern int iosMcGetDir(int, int, const char *, unsigned int, int, McDirEntry *, int *);
extern int iosMcReadFile(int, int, const char *, void *, int, int);
extern int iosMcWriteFile(int, int, const char *, void *, int, int);
extern void iosCreateMsgQueue(void *, void *, int);
extern int iosSendMsg(void *, void *, int);
extern void iosRecvMsg(void *, void *, int);
extern int iosCreateThread(void *, void *, int, int, int);
extern int iosCreateThreadS(void *, int, void *, int, int, int);
extern void iosStartThread(int, int);
extern void iosDeleteThread(int);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern int sheetFsGetDirectFileSize(int);
extern void sheetMgrDirectFileLoad(int, int, void *, int, int *);
extern int getVIntrCnt(void);
extern void waitVscheduler(void);

static float mcProgress = 0;
static EE_LONG *mcCurrentId = 0;
static int mcGameClear = 0;
static int mcTimeAttackNormal = 0;
static int mcTimeAttackHard = 0;
static int mcProgressStop = 0;
int mcMainNeedCluster = 0;

static McFile mcFile;
static int mcThread;
static char mcThreadStack[0x1000] __attribute__((aligned(16)));
static char mcQueue[0x20];
static char mcQueueBuffer[8];
static McStep *mcSystemSteps;
static McStep *mcSlotSteps;
static McFileEntry *mcFiles;
static int mcFileCount;
static EE_LONG mcLoadedId;
static McReq mcReq[2];
static float mcProgressTime;
static McWaitFunction mcWait;

static const char mcWriteOver[] = "mcWrite:\x1b[31m reserve size over \x1b[m\n";
static const char mcReadOver[] = "mcRead:\x1b[31m reserve size over \x1b[m\n";
static const char mcReqOver[] = "getMcReq:\x1b[31m mc req over \x1b[m\n";
static const char mcDir[] = "/BASCUS-97472nico/";
static const char mcMagic[] __attribute__((aligned(8))) = "MCSTAT046";
static const char mcFileName[] = "BASCUS-97472nico";
static const char mcPattern[] = "/BASCUS-97472nico/*";

static void func_000CCCF0(McReq *w);
static void func_000CD2B8(McReq *w);
static void func_000CDAA8(McReq *w);
static void func_000CDC38(McReq *w);
static void func_000CDD98(McReq *w);
static void func_000CF220(void);

/* A free request, or 0. */
static inline McReq *getMcReq(void)
{
    McReq *req = mcReq;
    int i;

    for (i = 0; i < 2; i++, req++) {
        if (req->busy == 0)
            return req;
    }
    LoaderSysPrintf(mcReqOver);
    return 0;
}

static inline int isDone(McReq *req)
{
    return req->busy == 0;
}

static inline void sendReq(McReq *req, int command)
{
    mcProgress = 0;
    req->busy = command;
    iosSendMsg(mcQueue, req, 1);
}

/* Waits for the request, calling the wait function each time around. */
static inline int waitReq(McReq *req)
{
    while (!isDone(req))
        mcWait();
    mcProgressStop = 1;
    return req->result;
}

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

static inline void clearSlot(McSaveSlot *s)
{
    memset(s, 0, sizeof(McSaveSlot));
    s->used = 0;
    s->index = -1;
}

/* Reads one slot header; a header without the magic is cleared. */
static inline int readSlot(int port, int slot, const char *name, int offset, McSaveSlot *s, int size)
{
    int r;

    if (offset >= size)
        return 0;
    if ((r = iosMcReadFile(port, slot, name, s, offset, sizeof(McSaveSlot))) != 0)
        return r;
    if (strcmp(mcMagic, s->magic) != 0 || strcmp(mcMagic, s->magic2) != 0)
        clearSlot(s);
    return 0;
}

static inline void clearSaveData(McSaveData *data)
{
    int i;

    data->state = 1;
    memset(&data->entry, 0, sizeof(McDirEntry));
    clearSlot(&data->system);
    for (i = 0; i < 10; i++)
        clearSlot(&data->slot[i]);
}

static inline void setMagic(McSaveSlot *s)
{
    memcpy(s->magic, mcMagic, 10);
    memcpy(s->magic2, mcMagic, 10);
}

/* Waits until the sheet manager has finished the load. */
static inline void waitLoad(int *status)
{
    while ((unsigned int)(*status - 0xDEAF) >= 2)
        waitVscheduler();
}

/* Memory card load request: looks at the card's files and free space and reads the save slot headers. */
static void func_000CCCF0(McReq *w)
{
    int info;
    int port = w->port;
    int slot = w->slot;
    int count = 0;
    int size;
    int n = 0x12;
    McDirEntry list[n];
    McSaveData *data = w->data;
    int fileSize = 0;
    int exist;
    int r;
    int i;
    int j;

    r = iosMcGetInfo(port, slot, &info);
    if (r != 0) {
        w->result = r;
        return;
    }
    r = iosMcGetDir(port, slot, mcPattern, 0, n, list, &count);
    switch (r) {
    case 6:
        exist = 0;
        break;
    /* Two separate cases: the Original's register choice counts both assignments. */
    case 0:
        exist = 1;
        break;
    case 4:
        exist = 1;
        break;
    default:
        w->result = r;
        return;
    }
    clearSaveData(data);
    if (exist) {
        int need = 2;
        int files = 0;
        McFileEntry *f;
        McDirEntry *e;

        for (f = mcFiles; f->file >= 0; f++) {
            e = findEntry(list, count, f->name, &size);
            if (e != 0) {
                files++;
                need += (size + 0x3FF) / 0x400;
            }
        }
        e = findEntry(list, count, mcFileName, &size);
        if (e != 0) {
            int bytes = size;

            files++;
            data->entry = *e;
            need += (bytes + 0x3FF) / 0x400;
            fileSize = bytes;
        }
        need += (files + 1) / 2;
        if (info < mcMainNeedCluster - need) {
            data->state = 2;
            w->result = 0;
            return;
        }
        /* An empty loop in the Original too. */
        for (j = 0; j < count; j++)
            ;
    } else {
        if (info < mcMainNeedCluster)
            data->state = 2;
        else
            data->state = 1;
        w->result = 0;
        return;
    }
    data->state = 1;
    if ((w->result = iosMcChDir(port, slot, mcDir)) != 0)
        return;
    if ((w->result = readSlot(port, slot, mcFileName, 0, &data->system, fileSize)) != 0)
        return;
    for (i = 0; i < 10; i++) {
        if ((w->result = readSlot(port, slot, mcFileName, i * 0x5800 + 0x800, &data->slot[i], fileSize)) != 0)
            return;
    }
    w->result = 0;
    if ((int)(data->system.header.flags >> 9) & 1)
        mcGameClear = 1;
    if ((int)(data->system.header.flags >> 10) & 1)
        mcTimeAttackNormal = 1;
    if ((int)(data->system.header.flags >> 11) & 1)
        mcTimeAttackHard = 1;
}

/* Memory card save request: creates the save file if needed, writes the slot, the system header and the files
   that differ from the card's. */
static void func_000CD2B8(McReq *w)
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

    r = iosMcGetDir(port, slot, mcPattern, 0, n, list, &count);
    w->result = r;
    if (r != 0) {
        if (r != 6)
            return;
        count = 0;
        if ((w->result = iosMcMkDir(port, slot, mcDir)) != 0)
            return;
    }
    mcProgress = 0.2f;
    if ((w->result = iosMcChDir(port, slot, mcDir)) != 0)
        return;
    if (findEntry(list, count, mcFileName, &size) == 0 || size != 0x37C00) {
        r = iosMcDeleteFile(port, slot, mcFileName);
        w->result = r;
        if (r != 0 && r != 6)
            return;
        if ((w->result = iosMcCreateFile(port, slot, mcFileName)) != 0)
            return;
        /* The Original fills the new file from the stack: this pointer, then whatever follows it. */
        fill = func_000CD2B8;
#ifdef TARGET_PC
        /* Here that runs off the end of the thread's stack: the rest is zeros. */
        static void *image[0x37C00 / sizeof(void *)];
        image[0] = fill;
        if ((w->result = iosMcWriteFile(port, slot, mcFileName, image, 0, 0x37C00)) != 0)
#else
        if ((w->result = iosMcWriteFile(port, slot, mcFileName, &fill, 0, 0x37C00)) != 0)
#endif
            return;
    }
    mcProgress = 0.4f;
    s = &w->data->slot[w->index];
    offset = w->index * 0x5800;
    memset(s, 0, sizeof(McSaveSlot));
    setMagic(s);
    if ((w->result = iosMcWriteFile(port, slot, mcFileName, s, offset + 0x800, sizeof(McSaveSlot))) != 0)
        return;
    file = &mcFile;
    file->port = port;
    file->slot = slot;
    start = offset + 0xC00;
    strcpy(file->name, mcFileName);
    file->reserved = 0x5400;
    file->offset = start;
    file->used = 0;
    for (step = mcSlotSteps; step->save != 0; step++) {
        if ((w->result = step->save(file)) != 0)
            return;
    }
    s->used = 1;
    s->header = *w->header;
    setMagic(s);
    if ((w->result = iosMcWriteFile(port, slot, mcFileName, s, offset + 0x800, sizeof(McSaveSlot))) != 0)
        return;
    mcProgress = 0.6f;
    sys = &w->data->system;
    memset(sys, 0, sizeof(McSaveSlot));
    setMagic(sys);
    if ((w->result = iosMcWriteFile(port, slot, mcFileName, sys, 0, sizeof(McSaveSlot))) != 0)
        return;
    head = &mcFile;
    head->port = port;
    head->slot = slot;
    strcpy(head->name, mcFileName);
    head->reserved = 0x400;
    head->offset = 0x400;
    head->used = 0;
    for (step2 = mcSystemSteps; step2->save != 0; step2++) {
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
    if ((w->result = iosMcWriteFile(port, slot, mcFileName, sys, 0, sizeof(McSaveSlot))) != 0)
        return;
    mcProgress = 0.8f;
    for (f = mcFiles; f->file >= 0; f++) {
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
    mcProgress = 1.0f;
    w->result = 0;
}

/* Memory card load request: runs each load step on the save slot's data. */
static void func_000CDAA8(McReq *w_)
{
    register McReq *w REGPIN("$19") = w_;
    McStep *s = mcSlotSteps;
    int port = w->port;
    int slot = w->slot;
    int n = 0;
    float step;
    int scaled;
    McFile *file;

    while (s->load != 0) {
        s++;
        n++;
    }
    step = 0.8f / n;
    if ((w->result = iosMcChDir(port, slot, mcDir)) != 0)
        return;
    mcProgress = 0.1f;
    scaled = w->index * 0x5800;
    mcFile.port = port;
    mcFile.slot = slot;
    {
        int offset = scaled + 0xC00;
        int reserved = 0x5400;

        strcpy(mcFile.name, mcFileName);
        mcFile.reserved = reserved;
        mcFile.used = 0;
        mcFile.offset = offset;
    }
    file = &mcFile;
    for (s = mcSlotSteps; s->load != 0; s++) {
        if ((w->result = s->load(file)) != 0)
            return;
        mcProgress += step;
    }
    w->result = 0;
    mcProgress = 1.0f;
}

/* Memory card delete request: writes an empty header over the save slot. */
static void func_000CDC38(McReq *w)
{
    int port = w->port;
    int slot = w->slot;
    int count;
    int n = 0x12;
    McDirEntry list[n];
    McSaveSlot *s;
    const char *file;
    int offset;

    w->result = iosMcGetDir(port, slot, mcPattern, 0, n, list, &count);
    if (w->result != 0)
        return;
    w->result = iosMcChDir(port, slot, mcDir);
    if (w->result != 0)
        return;
    file = mcFileName;
    {
        int idx = w->index;

        /* The slot offset is computed before the base is added. */
        s = (McSaveSlot *)(idx * sizeof(McSaveSlot));
        s = (McSaveSlot *)((char *)s + (int)w->data->slot);
        offset = idx * 0x5800 + 0x800;
    }
    memset(s, 0, sizeof(McSaveSlot));
    memcpy(s->magic, mcMagic, 10);
    memcpy(s->magic2, mcMagic, 10);
    w->result = iosMcWriteFile(port, slot, file, s, offset, sizeof(McSaveSlot));
    if (w->result != 0)
        return;
    w->result = 0;
}

/* Creates a file with its directory and returns its size. */
static void func_000CDD98(McReq *w)
{
    McDirEntry entry;
    int count;

    {
        char dir[strlen(w->name) + 1];
        char *slash;

        strcpy(dir, w->name);
        slash = strrchr(dir, '/');
        if (slash) {
            *slash = 0;
            iosMcMkDir(w->port, w->slot, dir);
        }
        w->result = iosMcCreateFile(w->port, w->slot, w->name);
        iosMcGetDir(w->port, w->slot, w->name, 0, 1, &entry, &count);
    }
    w->size = count == 1 ? entry.size : 0;
}

/* The memory card thread. */
void mcManager(void)
{
    McReq *msg;
    int info;

    for (;;) {
        McReq *req;

        iosRecvMsg(mcQueue, &msg, 1);
        req = msg;
        switch (req->busy) {
        case 1:
            msg->result = iosMcGetInfo(req->port, req->slot, &info);
            break;
        case 2:
            func_000CCCF0(req);
            break;
        case 3:
            func_000CD2B8(req);
            break;
        case 4:
            func_000CDAA8(req);
            break;
        case 5:
            func_000CDC38(req);
            break;
        case 6: {
            int port = req->port;
            int slot = req->slot;
            McFile *file;
            int size;
            McStep *s;

            if ((req->result = iosMcChDir(port, slot, mcDir)) != 0)
                break;
            file = &mcFile;
            size = 0x400;
            file->port = port;
            file->slot = slot;
            strcpy(file->name, mcFileName);
            file->reserved = size;
            file->offset = size;
            file->used = 0;
            for (s = mcSystemSteps; s->load != 0; s++) {
                if ((req->result = s->load(file)) != 0)
                    goto done;
            }
            req->result = 0;
            break;
        }
        case 7:
            req->result = iosMcFormat(req->port, req->slot);
            break;
        case 8:
            req->result = iosMcUnformat(req->port, req->slot);
            break;
        case 10:
            msg->result = iosMcGetDir(req->port, req->slot, req->name, req->size, req->length, req->list, req->count);
            break;
        case 11:
            func_000CDD98(req);
            break;
        case 12:
            req->result = iosMcDeleteFile(req->port, req->slot, req->name);
            break;
        case 14:
            req->result = iosMcWriteFile(req->port, req->slot, req->name, req->count, req->size, req->length);
            break;
        case 13:
            req->result = iosMcReadFile(req->port, req->slot, req->name, req->count, req->size, req->length);
            break;
        default:
            LoaderSysPrintf("mcManager:\x1b[31m op code error %d \x1b[m\n", msg->busy);
            break;
        }
    done:
        msg->busy = 0;
    }
}

/* Appends to the part of the save file being written. */
int mcWrite(McFile *file, void *buf, int size)
{
    int result;

    file->used += size;
    if (file->reserved < file->used) {
        LoaderSysPrintf(mcWriteOver);
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        }
#else
        __asm__ __volatile__("break 0");
#endif
    }
    result = iosMcWriteFile(file->port, file->slot, file->name, buf, file->offset, size);
    file->offset += size;
    return result;
}

/* Reads on in the part of the save file being loaded. */
int mcRead(McFile *file, void *buf, int size)
{
    int result;

    file->used += size;
    if (file->reserved < file->used)
        LoaderSysPrintf(mcReadOver);
    result = iosMcReadFile(file->port, file->slot, file->name, buf, file->offset, size);
    file->offset += size;
    return result;
}

/* Sets the function called while a request is waited for. */
void mcReqSetWaitFunc(McWaitFunction wait)
{
    mcWait = wait;
}

/* Whether a card is in the slot. */
int mcGetInfo(int port, int slot)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    sendReq(req, 1);
    return waitReq(req);
}

/* Reads the card's state and save slot headers. */
int mcGetMainDataInfo(int port, int slot, McSaveData *data)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->data = data;
    mcProgressTime = 0.1f;
    mcProgressStop = 0;
    iosStartThread(iosCreateThreadS(func_000CF220, 0, rootPtn, 0x1000, 0x2F, 0), 0);
    sendReq(req, 2);
    return waitReq(req);
}

/* Saves the game to a slot. */
int mcSaveGameData(int port, int slot, int index, McHeader *header, McSaveData *data)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->index = index;
    req->header = header;
    req->data = data;
    sendReq(req, 3);
    if (waitReq(req) == 0)
        mcCurrentId = 0;
    return req->result;
}

/* Loads the game from a slot. */
int mcLoadGameData(int port, int slot, int index, McSaveData *data)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->index = index;
    sendReq(req, 4);
    waitReq(req);
    if (req->result == 0) {
        mcLoadedId = data->slot[index].header.id;
        mcCurrentId = &mcLoadedId;
    }
    return req->result;
}

/* Clears a save slot. */
int mcDeleteGameData(int port, int slot, int index, McSaveData *data)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->index = index;
    req->data = data;
    sendReq(req, 5);
    return waitReq(req);
}

/* Loads the options from the save file. */
int mcLoadOptionData(int port, int slot)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    sendReq(req, 6);
    waitReq(req);
    return req->result;
}

/* Formats the card, with a progress estimate of 17 seconds. */
int mcFormat(int port, int slot)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    mcProgressStop = 0;
    mcProgressTime = 17.0f;
    iosStartThread(iosCreateThreadS(func_000CF220, 0, rootPtn, 0x1000, 0x2F, 0), 0);
    sendReq(req, 7);
    return waitReq(req);
}

/* Unformats the card. */
int mcUnformat(int port, int slot)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    sendReq(req, 8);
    return waitReq(req);
}

/* How far the request is, 0 to 1. */
float mcGetProcessPer(void)
{
    return mcProgress;
}

/* Creates a file and returns its size. */
int mcDirectFileCreate(int port, int slot, const char *name, int *size)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->name = name;
    sendReq(req, 11);
    waitReq(req);
    *size = req->size;
    return req->result;
}

/* Deletes a file. */
int mcDirectFileDelete(int port, int slot, const char *name)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->name = name;
    sendReq(req, 12);
    return waitReq(req);
}

/* Writes part of a file. */
int mcDirectFileWrite(int port, int slot, const char *name, int offset, void *buf, int length)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->name = name;
    req->size = offset;
    req->count = buf;
    req->length = length;
    sendReq(req, 14);
    return waitReq(req);
}

/* Reads part of a file. */
int mcDirectFileRead(int port, int slot, const char *name, int offset, void *buf, int length)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->name = name;
    req->size = offset;
    req->count = buf;
    req->length = length;
    sendReq(req, 13);
    return waitReq(req);
}

/* Lists a directory. */
int mcReqGetDir(int port, int slot, const char *name, int mode, int max, McDirEntry *list, int *count)
{
    McReq *req = getMcReq();

    req->port = port;
    req->slot = slot;
    req->name = name;
    req->size = mode;
    req->length = max;
    req->list = list;
    req->count = count;
    sendReq(req, 10);
    return waitReq(req);
}

/* The slot of the save loaded last, or else the last one written to the card, or -1. */
int mcGetLastSaveGameDataIndex(McSaveData *data)
{
    int i;
    int result;

    if (mcCurrentId != 0) {
        for (i = 0; i < 10; i++) {
            McSaveSlot *s = &data->slot[i];

            if (s->used == 1 && *mcCurrentId == s->header.id)
                goto found;
        }
    }
    result = data->system.used != 0 ? data->system.index : -1;
    goto done;
found:
    return i;
done:
    return result;
}

/* The save file has a cleared game. */
int mcGetGameClearFlag(void)
{
    return mcGameClear;
}

/* Marks the game as cleared for the next save. */
void mcSetGameClearFlag(void)
{
    mcGameClear = 1;
}

/* Whether the normal and hard time attacks are completed. */
void mcGetCompleteTimeAttack(int *normal, int *hard)
{
    *normal = mcTimeAttackNormal;
    *hard = mcTimeAttackHard;
}

/* Marks time attacks as completed. */
void mcSetCompleteTimeAttack(int normal, int hard)
{
    if (normal != 0)
        mcTimeAttackNormal = 1;
    if (hard != 0)
        mcTimeAttackHard = 1;
}

/* Works out the space a save needs and starts the memory card thread. */
void initMcManager(McFileEntry *list, McStep *systemSteps, McStep *slotSteps)
{
    int n;
    int i;

    mcSystemSteps = systemSteps;
    mcSlotSteps = slotSteps;
    mcFiles = list;
    mcMainNeedCluster = 0xE1;
    n = 0;
    while (list->file >= 0) {
        mcMainNeedCluster += (sheetFsGetDirectFileSize(list++->file) + 0x3FF) / 0x400;
        n++;
    }
    mcFileCount = n + 1;
    mcMainNeedCluster += (n + 2) / 2;
    iosCreateMsgQueue(mcQueue, mcQueueBuffer, 1);
    mcThread = iosCreateThread(mcManager, mcThreadStack, 0x1000, 0x2F, 0);
    for (i = 1; i >= 0; i--)
        mcReq[i].busy = 0;
    iosStartThread(mcThread, 0);
}

/* Thread that raises the progress over mcProgressTime seconds, until the request is done. */
static void func_000CF220(void)
{
    int start = getVIntrCnt();
    float t = 0.0f;

    if (t < mcProgressTime) {
        while (mcProgressStop == 0) {
            unsigned int n = getVIntrCnt() - start;

            t = (float)n * 0.016666666f;
            waitVscheduler();
            mcProgress = 1.0f - (mcProgressTime - t) / mcProgressTime;
            if (!(t < mcProgressTime))
                break;
        }
    }
    mcProgress = 1.0f;
    iosDeleteThread(0);
}

/* Whether the request is done. */
int mcReqSync(McReq *req)
{
    return req->busy == 0;
}
