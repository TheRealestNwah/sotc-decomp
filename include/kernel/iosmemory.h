#ifndef KERNEL_IOSMEMORY_H
#define KERNEL_IOSMEMORY_H

typedef char *va_list;

typedef struct Blk1260 {
    unsigned int size;
    int pad4[4];
    unsigned int prev : 24;
    unsigned int flag : 8;
    int pad18;
    struct Blk1260 *next;
} Blk1260;

typedef struct {
    Blk1260 *head;
    Blk1260 *tail;
} Bucket1260;

typedef struct Hdr1460 {
    unsigned int size : 24;
    unsigned int p0 : 8;
    unsigned int off : 24;
    unsigned int p1 : 8;
    unsigned int next : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int b25 : 1;
    unsigned int cls : 3;
    unsigned int q : 2;
    unsigned int b31 : 1;
    unsigned int f10 : 24;
    unsigned int r0 : 8;
    unsigned int fprev : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    struct Hdr1460 *fnext;
} Hdr1460;

typedef struct {
    Hdr1460 *head;
    Hdr1460 *tail;
} Bucket1460;

typedef struct Ptn {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
} Ptn;

typedef struct Hdr1910 {
    unsigned int size : 24;
    unsigned int p0 : 8;
    unsigned int off : 24;
    unsigned int p1 : 8;
    unsigned int next : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int q : 2;
    unsigned int b31 : 1;
    unsigned int f10 : 24;
    unsigned int r0 : 8;
    unsigned int f14 : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    struct Hdr1910 *nextFree;
} Hdr1910;

typedef struct {
    Hdr1910 *head;
    Hdr1910 *tail;
} Bucket1910;

typedef struct Hdr24E0 {
    unsigned int size : 24;
    unsigned int p0 : 8;
    unsigned int off : 24;
    unsigned int p1 : 8;
    unsigned int next : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int b25 : 1;
    unsigned int cls : 3;
    unsigned int q : 2;
    unsigned int b31 : 1;
    unsigned int f10 : 24;
    unsigned int r0 : 8;
    unsigned int f14 : 24;
    unsigned int r1 : 8;
    unsigned int f18 : 24;
    unsigned int r2 : 8;
    int pad1c;
} Hdr24E0;

typedef struct Hdr2868 {
    unsigned int next : 24;
    unsigned int p0 : 8;
    unsigned int size : 24;
    unsigned int p1 : 8;
    unsigned int x8 : 24;
    unsigned int p2 : 8;
    unsigned int xC : 26;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int xC31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int ra : 24;
    unsigned int o2 : 8;
    int x1C;
    int x20;
} Hdr2868;

typedef struct Hdr2AB8 {
    unsigned int next : 24;
    unsigned int p0 : 8;
    unsigned int size : 24;
    unsigned int p1 : 8;
    unsigned int link : 24;
    unsigned int p2 : 8;
    unsigned int prev : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int b31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int ra : 24;
    unsigned int o2 : 8;
    struct Hdr2AB8 *nextFree;
    int x20;
} Hdr2AB8;

typedef struct {
    Hdr2AB8 *head;
    Hdr2AB8 *tail;
} Bucket2AB8;

typedef struct Ptn2AB8 {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
    unsigned short pad6;
    unsigned int first : 24;
    unsigned int f3 : 8;
} Ptn2AB8;

typedef struct Blk3028 {
    unsigned int size : 24;
    unsigned int o3 : 8;
    unsigned int x4;
    unsigned int next : 24;
    unsigned int p8 : 8;
    unsigned int xC : 24;
    unsigned int used : 1;
    unsigned int sub : 1;
    unsigned int align : 3;
    unsigned int own : 2;
    unsigned int b31 : 1;
    unsigned int x10 : 24;
    unsigned int o0 : 8;
    unsigned int x14 : 24;
    unsigned int o1 : 8;
    unsigned int pc : 24;
    unsigned int o2 : 8;
    struct Blk3028 *nextFree;
    int x20;
    int x24;
} Blk3028;

typedef struct Ptn3028 {
    unsigned int table : 24;
    unsigned int t3 : 8;
    unsigned short tableNum;
    unsigned short x6;
    unsigned int first : 24;
    unsigned int p8 : 8;
} Ptn3028;

typedef struct {
    Blk3028 *head;
    int x4;
} FreeTable;

typedef struct Block {
    int x0;
    int x4;
    unsigned int next;
    union {
        unsigned int flags;
        struct {
            unsigned int lo : 24;
            unsigned int free : 1;
        } f;
    };
    char pad10[0x24 - 0x10];
    int sub;
} Block;

typedef struct {
    char pad0[8];
    unsigned int next;
    unsigned int pad0C : 24;
    unsigned int flag : 1;
    unsigned int cb;
    unsigned int arg;
} GarbageNode;

typedef struct {
    char prefix[0x10];
    unsigned int callback : 24;
    unsigned int callbackFlags : 8;
    unsigned int context : 24;
    unsigned int contextFlags : 8;
} AllocationHeader;

void iosCreateIopMgr(void);
void iosWaitMalloc(void);
void iosSignalMalloc(void);
void iosMallocGarbageTickProc(int (*fn)(void *), void *arg);
void *iosMallocAlign(int ptn, int size, int align);
void *iosMallocAlignNoCheck(int a, int b, int c);
void *iosMallocInGarbagePtn(int size, int align);
void iosMallocSetExecGarbageCallback(void *allocation, int callback, int context);
int iosReallocAlign(int arg0, int arg1, int arg2, int arg3);
void iosFree(int arg0);
int iosFreeParts(int arg0, int arg1, int arg2);
void *iosCreatePartition(void *a, int size);
int iosCreatePartitionWithPc(int arg0, int arg1, int arg2);
void iosInitMallocSystem(void *start, void *end, int garbageSize);
int iosGetMallocPtn(void *arg0);
int iosGetMallocRootPtnRemainSize(void);
int iosFollowAllLink(void *a);
void iosDebugPartitionDump(void *partition, int flags);
void iosDebugPartitionFileDump(void *partition, int flags, int output);
void addMemoryDebugCallback(int arg0);
void *getMemorySafetyLockFlag(void);

#endif /* KERNEL_IOSMEMORY_H */
