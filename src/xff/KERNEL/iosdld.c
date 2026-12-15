/* Pad vibration (Shock) data, the dld module loader (XFF module objects, symbol resolution,
 * relocation, launch) and the CD module loader simulation. The helper structs are the
 * per-function views of the same module object and ELF info the Original's code reads, kept
 * separate (ModObj_<function>, ModInfo_<function>, ...) where their fields differ. */

typedef struct ShockNode {
    unsigned char kind;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char *a;
    unsigned short s8;
    unsigned short sA;
    unsigned short sC;
    unsigned short sE;
    short s10;
    short s12;
    unsigned char *b;
    unsigned short s18;
    unsigned short s1A;
    unsigned short s1C;
    unsigned short s1E;
    short s20;
    short s22;
    unsigned char c24;
    unsigned char c25;
    unsigned char c26;
    unsigned char c27;
} ShockNode;

typedef struct {
    short data[2];
} ShockPattern;

typedef struct {
    char pad0[8];
    unsigned short count;
} ShockHdr;

typedef struct {
    ShockHdr *hdr;
    int pad4;
    int pad8;
    int *list;
} ShockSet;

typedef struct {
    unsigned int count;
    ShockSet **sets;
} ShockTable;

typedef struct {
    char pad0[0x3C];
    int *pattern;
} ShockReq;

typedef struct ShockNode_Shock_Request {
    unsigned char kind;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    char *a;
    short s8;
    short sA;
    short sC;
    short pad0E;
    short s10;
    short s12;
    char *b;
    short s18;
    short s1A;
    short s1C;
    short pad1E;
    short s20;
    short s22;
    unsigned char c24;
    unsigned char pad25;
    unsigned char c26;
    unsigned char c27;
    int arg3;
    int arg4;
    struct ShockNode_Shock_Request *next;
    struct ShockNode_Shock_Request *prev;
    unsigned char port;
    char pad39[3];
    int *pattern;
} ShockNode_Shock_Request;

typedef struct {
    ShockNode_Shock_Request *head;
    ShockNode_Shock_Request *(*alloc)(void *, int);
    int pad8;
    void *ctx;
} ShockPad;

typedef union {
    unsigned short *p;
    unsigned short h[2];
} U;

typedef struct {
    U base;
    U a;
    U b;
    U c;
} ShockVoiceSet;

typedef struct {
    int max;
    void **slots;
    int count;
    int pad;
} ShockTable_Init_Shock;

typedef struct {
    unsigned char active;
    char pad[0x3F];
} ShockWork;

typedef struct {
    int max;
    ShockWork *work;
} ShockWorkPool;

typedef struct {
    unsigned int n;
    int *v;
} ShockTab;

typedef struct {
    int state;
    void (*play)(void);
    void (*stop)(void);
    void *work;
} Player;

typedef struct ShockNode_Shock_Decode {
    unsigned char active;
    char pad1[0x2F];
    struct ShockNode_Shock_Decode *prev;
    struct ShockNode_Shock_Decode *next;
} ShockNode_Shock_Decode;

typedef struct {
    ShockNode_Shock_Decode *head;
    int pad4;
    void (*done)(ShockNode_Shock_Decode *, int);
    int arg;
} Shock;

typedef struct {
    char pad0[8];
    int time;
} ShockTab_Shock_Decode;

typedef struct {
    unsigned short cur;
    unsigned short acc;
    unsigned char port;
    unsigned char val;
} ShockMotor;

typedef struct {
    unsigned char used;
    char pad1[0x3F];
} Entry;

typedef struct {
    int count;
    Entry *entries;
} Table;

typedef struct {
    int offset;
    unsigned int info;
} Rel;

typedef struct {
    int type;
    int count;
    int pad8;
    Rel *rels;
} RelSect;

typedef struct {
    char pad0[0xD];
    unsigned char flag;
    unsigned short shndx;
} Sym;

typedef struct {
    char pad0[0x1C];
    int nlist;
    int *list;
    int pad24;
    Sym *syms;
} ModInfo;

typedef struct {
    RelSect *sect;
    int idx;
} Undef;

typedef struct {
    char pad0[0x1C];
    ModInfo *info;
    char pad20[0xC];
    int flags;
    int nundef;
    Undef *undef;
} ModObj;

typedef struct {
    int name;
    char pad4[9];
    unsigned char defined;
    unsigned short section;
} Sym_func_00007968;

typedef struct {
    int hash;
    Sym_func_00007968 *sym4;
    Sym_func_00007968 *sym8;
    int unkC;
} SymEntry;

typedef struct {
    int heap;
    char pad4[8];
    unsigned char first;
    char padD[0xF];
    int numUndef;
    int undef;
    int numSyms;
    int syms;
    char *strtab;
} ModInfo_func_00007968;

typedef struct {
    unsigned int rest : 29;
    unsigned int c : 1;
    unsigned int b : 1;
    int a : 1;
} ModFlags;

typedef struct {
    int heap;
    char pad4[0x18];
    ModInfo_func_00007968 *info;
    int unk20;
    SymEntry *defs;
    int undefs;
    ModFlags flags;
} ModObj_func_00007968;

typedef struct {
    char pad0[8];
    int size;
    char padC[4];
    int type;
    int x14;
    int x18;
    char pad1C[4];
} Sect;

typedef struct {
    char pad0[0xC];
    unsigned char xC;
    char padD[3];
    int x10;
    char pad14[8];
    int x1C;
    char pad20[4];
    int x24;
    void *x28;
    char pad2C[4];
    Sect *sects;
    char pad34[8];
    char *x3C;
    int nsects;
    char pad44[0x20];
    int x64;
} ModInfo_func_00007B78;

typedef struct {
    char pad0[0x1C];
    ModInfo_func_00007B78 *info;
    int x20;
    char pad24[8];
    unsigned int flags;
} ModObj_func_00007B78;

typedef struct {
    int name;
    int value;
    int size;
    unsigned char info;
    unsigned char other;
    unsigned short shndx;
} Sym_func_00007E00;

typedef struct Link {
    int name;
    Sym_func_00007E00 *sym;
    unsigned int prev;
    struct Link *next;
} Link;

typedef struct {
    int key;
    Link *head;
    int *data;
} HEnt;

typedef struct {
    char pad0[0x1C];
    int count;
    int *idx;
    char pad24[4];
    Sym_func_00007E00 *syms;
} SymTab;

typedef struct {
    char pad0[0x1C];
    SymTab *tab;
    char pad20[8];
    Link *links;
} Module;

typedef struct {
    int name;
    int value;
    int size;
    char info;
    char other;
    unsigned short shndx;
} Sym_func_00007F80;

typedef struct {
    unsigned int offset;
    unsigned int info;
} Rel_func_00007F80;

typedef struct {
    int type;
    int count;
    int pad8;
    Rel_func_00007F80 *rels;
    char pad10[0xC];
} RelSect_func_00007F80;

typedef struct {
    char pad0[0x1C];
    int relocatable;
    char pad20[8];
    Sym_func_00007F80 *syms;
    char pad2C[0xC];
    int nsects;
    int sects;
} ModInfo_func_00007F80;

typedef struct {
    RelSect_func_00007F80 *sect;
    int idx;
} Undef_func_00007F80;

typedef struct {
    int count;
    int list;
} UndefList;

typedef struct {
    int key;
    Link *head;
    int used;
    int x0C;
} Exp;

typedef struct {
    char pad0[0x1C];
    int count;
} SymTab_func_00008108;

typedef struct {
    char pad0[0x1C];
    SymTab_func_00008108 *tab;
    char pad20[4];
    Exp *exps;
    Link *links;
    int flags;
} Module_func_00008108;

typedef struct {
    char pad0[4];
    int value;
    char pad8[5];
    unsigned char undef;
    unsigned short shndx;
} Sym_isysMoveModuleObj;

typedef struct {
    int heap;
    char pad4[8];
    unsigned char first;
    char padD[3];
    int unk10;
    char pad14[8];
    int nidx;
    int *idx;
    int nsym;
    Sym_isysMoveModuleObj *syms;
} ModInfo_isysMoveModuleObj;

typedef struct Ref {
    char pad0[4];
    Sym_isysMoveModuleObj *sym;
    int unk8;
    struct Ref *next;
} Ref;

typedef struct {
    char pad0[4];
    Ref *refs;
    Sym_isysMoveModuleObj *sym;
    char padC[4];
} Import;

typedef struct {
    char pad0[4];
    Sym_isysMoveModuleObj *sym;
    char pad8[8];
} Export;

typedef struct {
    int heap;
    char pad4[0x18];
    ModInfo_isysMoveModuleObj *info;
    int unk20;
    Import *imports;
    Export *exports;
    ModFlags flags;
} ModObj_isysMoveModuleObj;

typedef struct {
    int heap;
    char pad4[8];
    unsigned char first;
    char padD[3];
    int unk10;
    char pad14[8];
    int unk1C;
    char pad20[4];
    int unk24;
} ModInfo_isysCreateModuleObjExisted;

typedef struct {
    int heap;
    char pad4[0x18];
    ModInfo_isysCreateModuleObjExisted *info;
    int unk20;
    char pad24[8];
    ModFlags flags;
    char list[8];
    char *name;
    int unk3C;
} ModObj_isysCreateModuleObjExisted;

typedef struct {
    int heap;
    char pad4[0xC];
    int unk10;
    char pad14[8];
    int unk1C;
    char pad20[4];
    int unk24;
} ModInfo_func_000089C0;

typedef struct {
    int heap;
    char pad4[0x18];
    ModInfo_func_000089C0 *info;
    int unk20;
    char pad24[8];
    ModFlags flags;
    char list[8];
    char *name;
    int unk3C;
} ModObj_func_000089C0;

typedef struct {
    char pad0[0x3C];
    int size;
} ModObj_func_00008BB0;

typedef struct Sect_isysLaunchModule {
    int x0;
    int size;
    int x8;
    int addr;
    int x10;
    int x14;
    int x18;
} Sect_isysLaunchModule;

typedef struct Xff {
    int magic;
    char pad04[0x14 - 0x4];
    int x14;
    char pad18[0x38 - 0x18];
    int nsect;
    int sect;
} Xff;

typedef struct Module_isysLaunchModule {
    char pad00[0x1C];
    Xff *xff;
    char pad20[0x38 - 0x20];
    char *name;
    int x3C;
} Module_isysLaunchModule;

typedef struct {
    unsigned int lsn;
    int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

typedef struct {
    char pad0[0x10];
    int (*entry)(void *);
} XffHead;

typedef struct {
    char pad0[0x1C];
    XffHead *head;
} Module_IosCdvdManagerSimulation;

typedef struct {
    int name;
    char *addr;
    int size;
    int align;
    unsigned int type;
    int flags;
    int pad18;
    int offset;
} XffSect;

typedef struct {
    char pad00[0x30];
    XffSect *sects;
    char pad34[0xC];
    int nsect;
    char pad44[0x8];
    int entry;
    char pad50[0xC];
    int shoff;
} XffHdr;

typedef struct {
    int key;
    int a;
    int *sym;
} Ent;

typedef struct {
    unsigned int name;
    unsigned int value;
    unsigned int size;
    unsigned char info;
    unsigned char other;
    unsigned short shndx;
} ElfSym;

typedef struct {
    char pad[0x24];
    int count;
    ElfSym *syms;
    char *strtab;
} ModInfo_isysSearchModuleFuncNameByAddr;

typedef struct {
    char pad[0x1C];
    ModInfo_isysSearchModuleFuncNameByAddr *mod;
    char pad20[0x18];
    char *name;
} ModObj_isysSearchModuleFuncNameByAddr;

typedef struct {
    char pad0[0x24];
    int nsyms;
    Sym_func_00007F80 *syms;
    char *strtab;
} ModInfo_isysSearchModuleSymbolByGroup;

typedef struct {
    char pad0[0x1C];
    ModInfo_isysSearchModuleSymbolByGroup *info;
    char pad20[0xC];
    unsigned int flags;
} Module_isysSearchModuleSymbolByGroup;

typedef struct {
    char pad[0xC];
    unsigned char nreloc;
    char pad2[0x1C - 0xD];
    int nsym;
    int pad3;
    int nall;
} XffHeader;

typedef struct {
    int unk0;
    int count;
    int unk8;
    char *data;
    char pad10[0xC];
} RelElem;

typedef struct {
    int magic;
    char pad4[0x10];
    int size;
    char pad18[0x20];
    int nrel;
    RelElem *rel;
} RelInfo;

typedef struct {
    char pad0[0x1C];
    RelInfo *info;
} RelObj;

typedef struct Ptn Ptn;

typedef struct {
    void *buf;
    char pad4[0x14];
    int used;
    char pad1C[4];
} Entry_func_0000A350;

typedef struct {
    char pad0[0x30];
    Entry_func_0000A350 *entries;
    char pad34[0xC];
    int count;
} Table_func_0000A350;

typedef struct {
    int head;
    void *buf;
} Buffer;

typedef struct {
    char pad0[0x1C];
    Table_func_0000A350 *table;
    char pad20[0xC];
    unsigned int flags;
    Buffer sub;
} Obj;

typedef struct {
    void *ptr;
    char pad4[0x18 - 4];
    int used;
    char pad1C[0x20 - 0x1C];
} Entry_func_0000A440;

typedef struct {
    char pad0[0x30];
    Entry_func_0000A440 *entries;
    char pad34[0x40 - 0x34];
    int count;
} Table_func_0000A440;

typedef struct {
    int a;
    void *p;
} Buf;

typedef struct {
    char pad0[0x1C];
    Table_func_0000A440 *table;
    char pad20[0x2C - 0x20];
    unsigned int flags;
    Buf buf;
    char pad38[0x3C - 0x38];
    int size;
} Obj_func_0000A440;

extern void *D_000408F8;
extern ShockTable_Init_Shock B_00053F10;
extern void *B_00053F20[2];
extern ShockWorkPool B_00053F28;
extern ShockWork B_00053F30[16];
extern void RelocateCode(void *);
extern void ResolveRelocation(ModInfo *, RelSect *, int);
extern char B_00054398[];
extern void *iosMallocAlign(void *, int, int);
extern int MakeStrHashValue(char *);
extern void AddStrHashKey(void *, SymEntry *);
extern void *B_000543A0;
extern char symbolDefModuleGroup[];
extern void *iosCreatePartition(int, int);
extern void *memcpy(void *, const void *, unsigned int);
extern void RelocateElfInfoHeader(ModInfo_func_00007B78 *, void *, void *, int);
extern void LoaderSysRelocateOnlineElfInfo(ModInfo_func_00007B78 *, void *, void *, int, void *);
extern void DecodeSection(ModInfo_func_00007B78 *, void *, void *, void *);
extern void RelocateSelfSymbol(ModInfo_func_00007B78 *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *T_0000A0A0(int);
extern void *SearchStrHashKey(void *, int);
extern int DldSysUndefSymbol;
extern void DeleteStrHashKey(void *, void *);
extern void iosFree(void *);
extern char D_0000A208[];
extern char rootPtn[];
extern char needResolveModuleGroup[];
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern void iosResetCpuRapCounter(int);
extern float iosGetCpuRapCountPar1Int(void);
extern long iosGetTCount(void);
extern char executableModuleGroup[];
extern char *D_00040904;
extern int strlen(const char *);
extern char *strcpy(char *, const char *);
extern int D_00040900;
extern int iosSPrintf(char *, const char *, ...);
extern void OutputLinkerScriptFile(void *, char *, void *);
extern int printf(const char *, ...);
extern int D_STR_00040908;
extern int iosDefaultPadData;
extern char RO_00042A10[];
extern char RO_00042A18[];
extern char RO_00042A40[];
extern char RO_00042AC8[];
extern char RO_00042AE0[];
extern char RO_00042AF8[];
extern int strncmp(const char *, const char *, int);
extern char *strstr(const char *, const char *);
extern int sceCdSearchFile(CdFile *, const char *);
extern void iosJumpRecoverPoint(const char *, ...);
extern int iosLoaderGetFileSizeName(const char *);
extern void FlushCache(int);
extern void LoaderSysHookPoint(void);
extern char RO_000428E0[];
extern char RO_00042940[];
extern char RO_000429A8[];
extern char B_00054330[];
extern void iosCdInit(void);
extern void InitStrHash(void *hash, void *ptn, int size);
extern void isysInitGroup(void *group);
extern void LoaderSysGetMemoryInfo(void *info);
extern void isysCreateExceptionThread(void);
extern unsigned char RO_00042A50[];
extern unsigned char RO_00042A70[];
extern unsigned char RO_00042A78[];
extern unsigned char RO_00042A90[];
extern unsigned char RO_00042AA0[];
extern unsigned char RO_00042AC0[];
extern int iosLoadIopModule(void *, void *, int, int);
extern unsigned char RO_00042B20[];
extern int strcmp(const char *, const char *);
extern void _isysDeleteGroup(void *, void *, int);
extern int D_00040908;
extern int iosLoaderFOpen(void *, int, int);
extern int iosLoaderFRead();
extern int iosLoaderFClose(int fd);
extern char RO_00042A48[];
extern int iosFreeParts(void *, void *, int);
static int func_00006B98(ShockNode *n, void (*cb)(ShockNode *, unsigned char *));
static int func_00006E28(ShockNode *n, void (*cb)(ShockNode *, unsigned char *));
static ShockReq *func_000070F0(ShockPad *pad, int *pattern, ShockPattern p, int arg3, int arg4);
static int func_00007768(void);
static Entry *func_00007770(Table *table);
static void func_000077B8(char *p);
static int func_000077C0(const char *fmt, ...);
static void func_00007810(ModObj *obj, int mode);
static void func_00007968(ModObj_func_00007968 *obj, int heap);
static void *func_00007B78(ModInfo_func_00007B78 *info, ModObj_func_00007B78 *obj, int heap, void *a3, void *a4,
                           int a5_, void *a6, int a7);
;
static void func_00007F80(UndefList *out, int heap, ModInfo_func_00007F80 *info);
static void func_00008108(Module_func_00008108 *m);
static ModObj_isysCreateModuleObjExisted *func_00008770(void *name, int size, void *heap, int sym, int res, int link);
static int func_000089C0(ModObj_func_000089C0 *obj, char *name, ModInfo_func_000089C0 *mod);
static ModObj_func_00008BB0 *func_00008BB0(char *name, int size, void *heap);
static ModObj_isysCreateModuleObjExisted *func_00008CE0(char *name, ModInfo_isysCreateModuleObjExisted *info,
                                                        void *heap);
static void *func_0000A078(int size, int align);
static int func_0000A1A8(int buf, void *name, int size);
static void *func_0000A250(int size);
static int func_0000A298(void);
static void *func_0000A2C0(char *p);
static void func_0000A350(Obj *o);
static void func_0000A440(Obj_func_0000A440 *o);
static int func_0000A748(void *a, void *b, int c);

void endSCEDemo(void) {}

/* func_00006B98: runs the track A byte stream of a Shock_Decode node (static, called from
   Shock_Decode). The fields are read directly (no locals), the loop is rotated with goto
   test, and the redundant ret = 0 before it keeps the entry block so its loads cross-jump
   into the end of the callback block as in the Original. */
static int func_00006B98(ShockNode *n, void (*cb)(ShockNode *, unsigned char *)) {
    int ret = 0;
    unsigned char *p;
    int c;
    int x;
    unsigned char b;
    int d;
    int t;
    int e;
    unsigned short s10;

    if ((unsigned char)(n->kind & 1) == 0)
        return 0;
    if (n->a == 0) {
        n->kind &= 0xFE;
        return 0;
    }
    ret = 0;
    goto test;
    do {
        if (c == 0x80)
            goto stop;
        if (c & 0x80) {
            switch (c & 0x3F) {
            case 0x3F:
                n->s8 += (signed char)p[1] + 2;
                if (cb != 0)
                    cb(n, n->a + n->s8);
                break;
            case 1:
                n->s8 += (signed char)p[1];
                break;
            case 2:
                n->c26 = p[1];
                n->s8 += 2;
                break;
            case 3:
                if (n->c26 != 0) {
                    n->c26--;
                    n->s8 += (signed char)p[1];
                } else {
                    n->s8 += 2;
                }
                break;
            }
        } else {
            t = n->sA + (c & 0x3F);
            s10 = n->s10;
            n->sA = t;
            n->sC = s10;
            e = (t * n->b3) >> 6;
            n->sE = e;
            n->s12 = d = e - s10;
            if ((short)d <= 0) {
                n->sE = s10 + 1;
                n->s12 = 1;
            }
        }
    test:
        p = n->a + n->s8;
        c = *p;
    } while (n->s12 == 0);
    n->s10++;
    if (c & 0x40) {
        b = n->b2;
        if (b >> 7) {
            x = b >> 4;
            ret = x == 15;
            if (n->s10 % (x - 5) != 0)
                ret = 1;
        } else {
            ret = n->s10 % (9 - (b >> 4)) == 0;
        }
    }
    if (n->s10 >= n->sE) {
        n->s12 = 0;
        n->s8++;
        c = n->a[n->s8];
        if (c == 0x80) {
        stop:
            n->kind &= 0xFE;
        }
    }
    return ret;
}

/* Runs the track B byte stream of a Shock_Decode node (static, called from Shock_Decode). */
static int func_00006E28(ShockNode *n, void (*cb)(ShockNode *, unsigned char *)) {
    int ret = 0;
    int cnt = 0;
    int sum = 0;
    unsigned char *p;
    int c;
    int d;
    int t;
    int e;
    unsigned short s20;
    unsigned short pos;

    if ((n->kind & 0x10) == 0)
        return 0;
    if (n->b == 0) {
        n->kind &= 0xEF;
        return 0;
    }
    ret = 0;
    goto test;
    do {
        if (c == 0x80)
            goto stop;
        if (c & 0x80) {
            switch (c & 0x3F) {
            case 0x3F:
                n->s8 += (signed char)p[1] + 2;
                if (cb != 0)
                    cb(n, p);
                break;
            case 0:
                n->s18 += (signed char)p[1];
                break;
            case 1:
                n->c27 = p[1];
                n->s18 += 2;
                break;
            case 2:
                if (n->c27 != 0) {
                    n->c27--;
                    n->s18 += (signed char)p[1];
                } else {
                    n->s18 += 2;
                }
                break;
            }
        } else {
            t = n->s1A + (c & 0x3F);
            s20 = n->s20;
            n->c25 = p[1];
            n->s1C = s20;
            n->s1A = t;
            e = (t * n->b3) >> 6;
            n->s1E = e;
            n->s22 = d = e - s20;
            if ((short)d <= 0) {
                n->s18 += 2;
                cnt++;
                n->s22 = 0;
                sum += n->c25;
            } else if (cnt != 0) {
                n->c25 = sum / cnt;
                sum = 0;
                n->s18 -= 2;
                n->s1E = s20 + 1;
                n->s22 = 1;
                n->s1A = t - (c & 0x3F);
                cnt = 0;
            }
        }
    test:
        pos = n->s18;
        p = n->b + pos;
        c = *p;
    } while (n->s22 == 0);
    n->s20++;
    ret = (n->c24 * (n->s1E - n->s20) + n->c25 * (n->s20 - n->s1C)) / n->s22 * n->b2 / 255;
    if (n->s20 >= n->s1E) {
        n->c24 = n->c25;
        n->s18 = pos + 2;
        n->s22 = 0;
        c = n->b[n->s18];
        if (c == 0x80) {
        stop:
            n->kind &= 0xEF;
        }
    }
    return ret;
}

#define PB(x) ((unsigned char *)&(x))
static ShockReq *func_000070F0(ShockPad *pad, int *pattern, ShockPattern p, int arg3, int arg4) {
    unsigned char *pat = (unsigned char *)pattern;
    ShockSet *set;
    ShockNode_Shock_Request *n;
    register char *a asm("$5");
    char *b;
    int v;
    int m;
    int c40;

    if (D_000408F8 == 0)
        return 0;
    if (pad == 0)
        return 0;
    set = ((ShockTable *)D_000408F8)->sets[PB(p)[0]];
    if (set == 0)
        return 0;
    n = pad->alloc(pad->ctx, arg4);
    if (n == 0)
        return 0;
    n->port = PB(p)[0];
    n->arg4 = arg4;
    n->arg3 = arg3;
    {
        char *t = pat[0] != 0xFF ? (char *)set->pad4 + ((int *)set->pad4)[pat[0]] : 0;
        a = t;
    }
    b = pat[1] != 0xFF ? (char *)set->pad8 + ((int *)set->pad8)[pat[1]] : 0;
    c40 = 0x40;
    n->a = a;
    n->b = b;
    m = 0xFF;
    n->kind = 0x11;
    n->b3 = c40;
    n->c24 = 0;
    n->s8 = 0;
    n->s12 = 0;
    n->s10 = 0;
    n->sC = 0;
    n->sA = 0;
    n->c26 = 0;
    n->s18 = 0;
    n->s22 = 0;
    n->s20 = 0;
    n->s1C = 0;
    n->s1A = 0;
    n->c27 = 0;
    n->b2 = m;
    n->b1 = PB(p)[1];
    v = pat[2] * PB(p)[2] / 255;
    n->b2 = v < 0x100 ? v : 0xFF;
    v = (pat[3] * PB(p)[3]) >> 6;
    n->next = 0;
    if (v >= 0x100)
        v = 0xFF;
    n->b3 = v;
    n->prev = pad->head;
    if (pad->head != 0)
        pad->head->next = n;
    pad->head = n;
    return (ShockReq *)n;
}

void Init_ShockVoiceSet(ShockVoiceSet *s, unsigned short *base) {
    s->base.p = base;
    s->c.p = (unsigned short *)((int *)base + base[5]);
    s->a.p = (unsigned short *)((int *)base + base[1]);
    s->b.p = (unsigned short *)((int *)base + base[3]);
}

static inline void shock_table_init(ShockTable_Init_Shock *t, void **slots, int max) {
    int i;

    if (t != 0 && slots != 0) {
        t->slots = slots;
        t->max = max;
        D_000408F8 = t;
        for (i = 0; i < max; i++)
            ((ShockTable_Init_Shock *)D_000408F8)->slots[i] = 0;
        ((ShockTable_Init_Shock *)D_000408F8)->count = 0;
    }
}
static inline void shock_pool_init(ShockWorkPool *p, ShockWork *work, int max) {
    int i;

    if (p != 0 && work != 0) {
        p->max = max;
        p->work = work;
        for (i = 0; i < max; i++)
            work[i].active = 0;
    } else {
        p->max = 0;
    }
}
void Init_Shock(void) {
    shock_table_init(&B_00053F10, B_00053F20, 2);
    shock_pool_init(&B_00053F28, B_00053F30, 16);
}

int Shock_SetShockVoiceSet(unsigned int i, int v) {
    int r = -1;
    if (i < ((ShockTab *)D_000408F8)->n) {
        ((ShockTab *)D_000408F8)->v[i] = v;
        r = i;
    }
    return r;
}

void Init_Player(Player *player) {
    void (*play)(void) = func_00007770;
    void (*stop)(void) = func_000077B8;
    void *work = &B_00053F28;

    player->state = 0;
    if (play != 0) {
        player->play = play;
    } else {
        player->play = func_00007768;
    }
    player->stop = stop;
    player->work = work;
}

void Init_Controler(char *p) {
    *(short *)(p + 0x2) = 0;
    *(short *)(p + 0x0) = 0;
}

static inline ShockSet *getSet(unsigned int k) {
    ShockSet *r = 0;
    if (k < ((ShockTable *)D_000408F8)->count) {
        __asm__ __volatile__("");
        r = ((ShockTable *)D_000408F8)->sets[k];
    }
    return r;
}
static inline int *getPat(ShockSet *set, unsigned int index) {
    if (set != 0 && index < set->hdr->count)
        return &set->list[index];
    return 0;
}
ShockReq *Shock_Request(void *pad, unsigned int index, ShockPattern pattern, int arg3, int arg4) {
    ShockSet *set;
    int *p;
    ShockReq *req;

    set = getSet((unsigned char)pattern.data[0]);
    p = getPat(set, index);
    if (p == 0)
        return 0;
    req = func_000070F0(pad, p, pattern, arg3, arg4);
    if (req != 0)
        req->pattern = p;
    return req;
}

void Shock_Decode(Shock *s, unsigned char *bits_out, unsigned char *level_out) {
    ShockNode_Shock_Decode *n;
    ShockNode_Shock_Decode *next;
    ShockNode_Shock_Decode *m;
    int level = 0;
    int bits = 0;

    if (s == 0)
        return;
    for (n = s->head; n != 0; n = n->next) {
        level += func_00006E28(n, ((ShockTab_Shock_Decode *)D_000408F8)->time);
        bits |= func_00006B98(n, ((ShockTab_Shock_Decode *)D_000408F8)->time);
    }
    if (level >= 0x100)
        level = 0xFF;
    *level_out = level;
    *bits_out = bits;
    m = s->head;
    while (m != 0) {
        if (m->active == 0) {
            if (m->prev != 0)
                m->prev->next = m->next;
            else
                s->head = m->next;
            next = m->next;
            if (next != 0) {
                next->prev = m->prev;
                next = m->next;
            }
            if (s->done != 0)
                s->done(m, s->arg);
            m = next;
        } else {
            m = m->next;
        }
    }
}

void Shock_SetMotor(unsigned char port, unsigned char level, ShockMotor *m) {
    int val = level;
    int cur = m->cur;
    int d = val - cur;
    register int out __asm__("$7") = val;
    unsigned int a;
    unsigned int c;

    if (d > 0) {
        if (d > 0x28) {
            out = 0xFF;
        } else {
            if (val < 0x3D && cur < 0x3D) {
                if (cur < 0x33) {
                    out = 0xFF;
                    goto done;
                }
                d = 0x3C - val;
                d = d * d * 0xFF / 100;
            } else {
                d = d * 0xFF / 40;
            }
            {
                register int up __asm__("$3") = cur < d;
                if (up)
                    out = d;
            }
        }
    } else if (d < 0) {
        out = 0;
        if (d >= -0x1E) {
            d = d * 0xFF / 30 + 0xFF;
            out = d < cur ? d : val;
        }
    }
done:
    level = out;
    m->acc += level;
    if ((short)m->acc > 0x40A)
        m->acc = 0x40A;
    else if ((short)m->acc < 0)
        m->acc = 0;
    a = (short)m->acc;
    c = (a << 8) / 1035;
    m->port = port;
    m->val = level;
    m->acc = a * 3 >> 2;
    m->cur = c;
}

static int func_00007768(void) { return 0; }

static Entry *func_00007770(Table *table) {
    Entry *entry = table->entries;
    int i;

    for (i = 0; i < table->count; i++, entry++) {
        if (entry->used == 0) {
            return entry;
        }
    }
    return 0;
}

static void func_000077B8(char *p) { *(char *)(p + 0x0) = 0; }

static int func_000077C0(const char *fmt, ...) { return 0; }

static void func_00007810(ModObj *obj, int mode) {
    ModInfo *info;

    if (obj->flags & 0x40000000) {
        return;
    }
    info = obj->info;
    if (mode) {
        RelocateCode(info);
        if (info->nlist != 0) {
            int n = info->nlist;
            int *p = info->list;
            Sym *syms = info->syms;
            while (n--) {
                syms[*p++].flag = 0;
            }
        }
    } else if (info->nlist != 0) {
        int j = obj->nundef;
        Undef *u = obj->undef;
        while (j--) {
            Rel *r = &u->sect->rels[u->idx];
            if (info->syms[r->info >> 8].flag) {
                ResolveRelocation(info, u->sect, u->idx);
            }
            u++;
        }
        {
            Sym *syms = info->syms;
            int n = info->nlist;
            int *p = info->list;
            while (n--) {
                syms[*p++].flag = 0;
            }
        }
    }
}

static void func_00007968(ModObj_func_00007968 *obj, int heap) {
    ModInfo_func_00007968 *info;
    char *strtab;
    SymEntry *base;
    SymEntry *p;
    Sym_func_00007968 *sym;
    int *idx;
    ModInfo_func_00007968 *mi;
    Sym_func_00007968 *syms;
    int n;
    int n2;
    int i;
    int cnt;
    int k;

    info = obj->info;
    strtab = info->strtab;
    n = info->first ? info->first + 1 : 2;
    mi = info;
    cnt = mi->numSyms - mi->numUndef - n;
    if (cnt != 0) {
        base = iosMallocAlign((void *)heap, cnt * 16, 4);
        obj->defs = base;
        p = base;
        n2 = mi->first ? mi->first + 1 : 2;
        i = mi->numSyms - n2;
        sym = &((Sym_func_00007968 *)mi->syms)[n2];
        while (i-- != 0) {
            if (sym->section != 0) {
                char *name = strtab + sym->name;

                if (*name != 0) {
                    p->sym8 = sym;
                    p->hash = MakeStrHashValue(name);
                    AddStrHashKey(B_00054398, p);
                    p->sym4 = 0;
                } else {
                    p->sym8 = 0;
                    p->sym4 = 0;
                }
                p++;
            }
            sym++;
        }
        obj->flags.rest = p - base;
    } else {
        obj->defs = 0;
    }
    k = mi->numUndef;
    if (k != 0) {
        obj->undefs = (int)iosMallocAlign((void *)heap, k * 16, 4);
        p = (SymEntry *)obj->undefs;
        syms = (Sym_func_00007968 *)mi->syms;
        idx = (int *)mi->undef;
        while (k-- != 0) {
            Sym_func_00007968 *s = &syms[*idx++];

            p->hash = MakeStrHashValue(strtab + s->name);
            p->unkC = 0;
            p->sym8 = 0;
            p->sym4 = s;
            p++;
            s->defined = 1;
        }
    } else {
        obj->undefs = 0;
    }
    obj->flags.a = 1;
}

/* The 3 nops in the last loop come from the assembler's r5900 short-loop fix,
   not from source. */
static void *func_00007B78(ModInfo_func_00007B78 *info, ModObj_func_00007B78 *obj, int heap, void *a3, void *a4,
                           int a5_, void *a6, int a7) {
    register int a5 asm("$23") = a5_;
    int ok = 0;
    int total;
    int k;
    int nsym;
    register int len asm("$21");
    register int *res asm("$20");

    if (a7 != 0) {
        info->x3C = (char *)info + info->x64;
        ok = info->x1C == 0;
    }
    /* Keeps the first use of a5 reading the $s7 copy. */
    __asm__("" : "+r"(a5));
    if (ok) {
        RelocateElfInfoHeader(info, a3, a4, a5);
        len = 0;
        {
            Sect *s = info->sects + 1;
            int n = info->nsects - 2;
            total = 0;
            while (n != -1) {
                unsigned int t = s->type;
                s->x14 = 1;
                switch (t) {
                case 1:
                case 8:
                case 0x7FFFF420:
                    total += s->size + 0x33;
                    break;
                }
                n--;
                s++;
            }
        }
        k = info->xC + 1;
        if (info->xC == 0) {
            __asm__ __volatile__("");
            k = 2;
        }
        nsym = info->x24 - info->x1C - k;
        if (nsym != 0) {
            len = info->x24 << 4;
            total += len;
        }
        B_000543A0 = iosCreatePartition(a7, total + 0x3B);
        res = iosMallocAlign(B_000543A0, 8, 4);
        if (nsym != 0) {
            void *p = iosMallocAlign(B_000543A0, len, 4);
            memcpy(p, info->x28, len);
            info->x28 = p;
        }
        DecodeSection(info, func_0000A078, T_0000A0A0, a6);
        RelocateSelfSymbol(info, a5);
        RelocateCode(info);
        if (nsym != 0) {
            obj->info = info;
            obj->flags &= ~0x20000000;
            obj->x20 = info->x10;
            func_00007968(obj, heap);
            isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
        }
        {
            int n = info->nsects - 2;
            Sect *s = info->sects + 1;
            while (n != -1) {
                n--;
                s->x18 = 0;
                s++;
            }
        }
        res[0] = info->x10;
        res[1] = (int)B_000543A0;
        func_0000A2C0(info);
        return res;
    }
    LoaderSysRelocateOnlineElfInfo(info, a3, a4, a5, a6);
    return 0;
}

static inline HEnt *lookup(int name, int *v) {
    HEnt *h = SearchStrHashKey(B_00054398, name);
    if (h != 0)
        *v = h->data[1];
    return h;
}
static inline void unlinkSym(Link *l) {
    unsigned int p = l->prev;
    if (p != 0) {
        Link *nx = l->next;
        Sym_func_00007E00 *ls;
        if (p & 0x80000000)
            ((HEnt *)(p & 0x7FFFFFFF))->head = nx;
        else
            ((Link *)p)->next = nx;
        if (nx != 0)
            nx->prev = p;
        ls = l->sym;
        *(volatile int *)&l->next = 0;
        *(volatile int *)&l->prev = 0;
        ls->other = 1;
        ls->value = DldSysUndefSymbol;
    }
}
static int func_00007E00(Module *m) {
    SymTab *t = m->tab;
    int n = t->count;
    int found = 0;
    Sym_func_00007E00 *syms;
    Link *l;
    int *idx;
    int value;

    if (n == 0)
        goto end;
    idx = t->idx;
    syms = t->syms;
    l = m->links;
    while (n--) {
        Sym_func_00007E00 *s = &syms[*idx];
        if (s->value == DldSysUndefSymbol) {
            HEnt *h = lookup(l->name, &value);
            if (h != 0) {
                unlinkSym(l);
                {
                    Link *hd = h->head;
                    l->prev = (unsigned int)h | 0x80000000;
                    l->next = hd;
                    h->head = l;
                    if (hd != 0)
                        hd->prev = (unsigned int)l;
                }
                s->other = 1;
                s->value = value;
            }
            if (s->other)
                found++;
        }
        idx++;
        l++;
    }
end:
    return found;
}

static void func_00007F80(UndefList *out, int heap, ModInfo_func_00007F80 *info) {
    out->count = 0;
    out->list = 0;
    if (info->relocatable != 0) {
        Sym_func_00007F80 *syms = info->syms;
        int n = info->nsects;
        RelSect_func_00007F80 *s = (RelSect_func_00007F80 *)info->sects;
        Undef_func_00007F80 *u;

        while (n--) {
            if (s->type == 4 || s->type == 9) {
                int j = s->count;
                Rel_func_00007F80 *r = s->rels;
                while (j--) {
                    if (syms[r->info >> 8].shndx == 0) {
                        out->count++;
                    }
                    r++;
                }
            }
            s++;
        }
        out->list = (int)iosMallocAlign((void *)heap, out->count * 8, 4);
        u = (Undef_func_00007F80 *)out->list;
        {
            int n = info->nsects;
            {
                RelSect_func_00007F80 *s = (RelSect_func_00007F80 *)info->sects;
                while (n--) {
                    if (s->type == 4 || s->type == 9) {
                        int idx = 0;
                        int j = s->count;
                        Rel_func_00007F80 *r = s->rels;
                        while (j--) {
                            if (syms[r->info >> 8].shndx == 0) {
                                u->idx = idx;
                                u->sect = s;
                                u++;
                            }
                            idx++;
                            r++;
                        }
                    }
                    s++;
                }
            }
        }
    }
}

static void func_00008108(Module_func_00008108 *m) {
    int n;
    int n2;
    Exp *e;
    Link *l;

    int f = m->flags;

    if (f < 0) {
        e = m->exps;
        if (e != 0) {
            n = f & 0x1FFFFFFF;
            while (n--) {
                if (e->used) {
                    Link *l2 = e->head;
                    e->head = 0;
                    while (l2 != 0) {
                        Link *nx = l2->next;
                        Sym_func_00007E00 *s = l2->sym;
                        s->other = 1;
                        s->value = DldSysUndefSymbol;
                        *(volatile int *)&l2->prev = 0;
                        *(volatile int *)&l2->next = 0;
                        l2 = nx;
                    }
                    DeleteStrHashKey(B_00054398, e);
                }
                e++;
            }
            iosFree(m->exps);
            m->exps = 0;
        }
        l = m->links;
        if (l != 0) {
            n2 = m->tab->count;
            while (n2--) {
                unsigned int p = l->prev;
                Link *nx = l->next;
                Sym_func_00007E00 *s;
                if (p != 0) {
                    if (p & 0x80000000)
                        ((Link *)(p & 0x7FFFFFFF))->sym = (Sym_func_00007E00 *)nx;
                    else
                        ((Link *)p)->next = nx;
                }
                if (nx != 0)
                    nx->prev = p;
                s = l->sym;
                *(volatile int *)&l->next = 0;
                *(volatile int *)&l->prev = 0;
                l++;
                s->other = 1;
                s->value = DldSysUndefSymbol;
            }
            iosFree(m->links);
            m->links = 0;
        }
        m->flags &= 0x7FFFFFFF;
    }
}

void isysMoveModuleObj(ModObj_isysMoveModuleObj *obj, ModInfo_isysMoveModuleObj *info) {
    Sym_isysMoveModuleObj *syms;

    func_00007B78(info, obj, obj->heap, D_0000A208, func_0000A298, DldSysUndefSymbol, func_000077C0, 0);
    obj->unk20 = info->unk10;
    obj->info = info;
    obj->flags.c = 0;
    if (obj->flags.a) {
        Import *imp = obj->imports;
        if (imp != 0) {
            int start = info->first ? info->first + 1 : 2;
            int n;
            Sym_isysMoveModuleObj *s;
            n = info->nsym - start;
            syms = info->syms;
            s = &syms[start];
            while (n-- != 0) {
                if (s->shndx != 0) {
                    if (imp->sym != 0) {
                        Ref *r = imp->refs;
                        imp->sym = s;
                        imp->refs = 0;
                        while (r != 0) {
                            Sym_isysMoveModuleObj *rs = r->sym;
                            Ref *next = r->next;
                            rs->undef = 1;
                            rs->value = DldSysUndefSymbol;
                            ((volatile Ref *)r)->unk8 = 0;
                            ((volatile Ref *)r)->next = 0;
                            r = next;
                        }
                    }
                    imp++;
                }
                s++;
            }
        }
        syms = info->syms;
        {
            Export *e = obj->exports;
            int *idx = info->idx;
            int n = info->nidx;
            while (n-- != 0) {
                e->sym = &syms[*idx++];
                e++;
            }
        }
    }
}

ModObj_isysCreateModuleObjExisted *isysCreateModuleObjExisted(ModInfo_isysCreateModuleObjExisted *mod, int extra,
                                                              void *heap, int sym, int res, int link, int arg6) {
    int saved;
    ModObj_isysCreateModuleObjExisted *obj;
    ModInfo_isysCreateModuleObjExisted *r;
    ModInfo_isysCreateModuleObjExisted *info;
    int found;
    int size = extra;

    if (link != 0) {
        int n, d, x, t;
        n = mod->first ? mod->first + 1 : 2;
        d = mod->unk24 - mod->unk1C - n;
        x = d ? d * 16 + 0x33 : 0;
        t = mod->unk1C ? x + mod->unk1C * 16 + 0x33 : x;
        size = t + extra;
    }
    saved = 0;
    obj = _isysCreateObj(heap, 1, 0x38, size, (int)func_0000A350, 4);
    obj->flags.a = 0;
    r = func_00007B78(mod, obj, obj->heap, D_0000A208, func_0000A298, DldSysUndefSymbol, func_000077C0, arg6);
    if (r != 0) {
        saved = obj->flags.a;
    }
    info = r ? r : mod;
    obj->unk20 = r ? r->heap : mod->unk10;
    obj->info = info;
    obj->flags.a = 0;
    obj->flags.b = found = (r != 0);
    obj->flags.c = 0;
    if (!found) {
        if (info->unk24 != 0 && sym != 0) {
            isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
        }
        if (info->unk1C != 0 && res != 0) {
            isysAddGroupWithLinkParam(obj, needResolveModuleGroup, 0, 0);
        }
        if (link != 0) {
            func_00007968(obj, obj->heap);
        }
        func_00007F80(obj->list, rootPtn, info);
    }
    if (r != 0) {
        obj->flags.a = saved;
    }
    return obj;
}

static inline int resolve_module(char *object) {
    int pending;
    iosResetCpuRapCounter(2);
    pending = func_00007E00(object);
    iosGetCpuRapCountPar1Int();
    if (*(int *)(object + 0x2C) & 0x20000000) {
        if (pending != 0) {
            func_00007810(object, 0);
        }
    } else {
        func_00007810(object, 1);
        *(int *)(object + 0x2C) |= 0x20000000;
    }
    iosGetCpuRapCountPar1Int();
    return pending;
}

int isysResolveAllModuleObjHasUndefSymbol(void) {
    char *object = 0;
    void **link;
    iosGetTCount();
    for (link = isysGroupForFirst(needResolveModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        object = *link;
        resolve_module(object);
    }
    if (object != 0) {
        isysGroupForExit(object, 0);
    }
    return 1;
}

/* Creates a module object for an XFF image: sizes its work area from the symbol counts, links it and adds it to the
 * symbol groups. */
static ModObj_isysCreateModuleObjExisted *func_00008770(void *name, int size, void *heap, int sym, int res, int link) {
    int saved;
    ModObj_isysCreateModuleObjExisted *obj;
    ModInfo_isysCreateModuleObjExisted *mod;
    ModInfo_isysCreateModuleObjExisted *r;
    ModInfo_isysCreateModuleObjExisted *info;
    int found;
    int n, d, x;

    mod = iosMallocAlign(rootPtn, size, 0x10);
    func_0000A1A8(mod, name, size);
    {
        register int f __asm__("$2");
        f = mod->first;
        n = f + 1;
        if (f == 0) {
            n = 2;
            __asm__ volatile("");
        }
    }
    d = mod->unk24 - mod->unk1C - n;
    x = d ? d * 16 + 0x33 : 0;
    if (mod->unk1C != 0) {
        x = x + mod->unk1C * 16 + 0x33;
    }
    saved = 0;
    obj = _isysCreateObj(heap, 1, 0x38, x, (int)func_0000A350, 4);
    obj->flags.a = 0;
    r = func_00007B78(mod, obj, obj->heap, D_0000A208, func_0000A298, DldSysUndefSymbol, func_000077C0, 0);
    if (r != 0) {
        saved = obj->flags.a;
    }
    info = r ? r : mod;
    obj->unk20 = r ? r->heap : mod->unk10;
    obj->info = info;
    obj->flags.a = 0;
    obj->flags.b = found = (r != 0);
    obj->flags.c = 0;
    if (!found) {
        if (info->unk24 != 0 && sym != 0) {
            isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
        }
        if (info->unk1C != 0 && res != 0) {
            isysAddGroupWithLinkParam(obj, needResolveModuleGroup, 0, 0);
        }
        if (link != 0) {
            func_00007968(obj, obj->heap);
        }
        func_00007F80(obj->list, rootPtn, info);
    }
    if (r != 0) {
        obj->flags.a = saved;
    }
    return obj;
}

static int func_000089C0(ModObj_func_000089C0 *obj, char *name, ModInfo_func_000089C0 *mod) {
    int saved = 0;
    ModInfo_func_000089C0 *r;
    ModInfo_func_000089C0 *info;
    int found;

    obj->flags.a = 0;
    r = func_00007B78(mod, obj, obj->heap, D_0000A208, func_0000A250, DldSysUndefSymbol, func_000077C0, 0);
    if (r != 0) {
        saved = obj->flags.a;
    }
    info = r ? r : mod;
    obj->unk20 = r ? r->heap : mod->unk10;
    obj->info = info;
    obj->flags.a = 0;
    obj->flags.b = found = (r != 0);
    obj->flags.c = 0;
    if (!found) {
        if (info->unk24 != 0) {
            isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
        }
        if (info->unk1C != 0) {
            isysAddGroupWithLinkParam(obj, needResolveModuleGroup, 0, 0);
        }
        func_00007968(obj, obj->heap);
        func_00007F80(obj->list, rootPtn, info);
    }
    if (r != 0) {
        obj->flags.a = saved;
    }
    if (name != 0) {
        obj->name = iosMallocAlign((void *)obj->heap, strlen(name) + 1, 1);
        strcpy(obj->name, name);
    } else {
        obj->name = D_00040904;
    }
    isysAddGroupWithLinkParam(obj, executableModuleGroup, 0, 0);
    obj->unk3C = 0;
    return 1;
}

static ModObj_func_00008BB0 *func_00008BB0(char *name, int size, void *heap) {
    int old = D_00040900;
    ModInfo_isysCreateModuleObjExisted *mod;
    ModObj_func_00008BB0 *obj;
    int n, d, x, t;

    mod = iosMallocAlign(rootPtn, size, 0x40);
    func_0000A1A8(mod, name, size);
    n = mod->first ? mod->first + 1 : 2;
    d = mod->unk24 - mod->unk1C - n;
    x = d ? d * 16 + 0x33 : 0;
    t = mod->unk1C ? x + mod->unk1C * 16 + 0x33 : x;
    obj = _isysCreateObj(heap, 2, 0x40, strlen(name) + t + 1, (int)func_0000A440, 4);
    func_000089C0(obj, name, mod);
    D_00040900 += size;
    obj->size = D_00040900 - old;
    return obj;
}

static ModObj_isysCreateModuleObjExisted *func_00008CE0(char *name, ModInfo_isysCreateModuleObjExisted *info,
                                                        void *heap) {
    ModObj_isysCreateModuleObjExisted *obj;
    int n, d, x, t;

    n = info->first ? info->first + 1 : 2;
    d = info->unk24 - info->unk1C - n;
    x = d ? d * 16 + 0x33 : 0;
    t = info->unk1C ? x + info->unk1C * 16 + 0x33 : x;
    obj = _isysCreateObj(heap, 2, 0x40, strlen(name) + t + 1, 0, 4);
    obj->unk20 = info->unk10;
    obj->flags.a = 0;
    obj->info = info;
    obj->flags.b = 0;
    obj->flags.c = 0;
    if (info->unk24 != 0) {
        isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
    }
    if (info->unk1C != 0) {
        isysAddGroupWithLinkParam(obj, needResolveModuleGroup, 0, 0);
    }
    func_00007968(obj, obj->heap);
    func_00007F80(obj->list, rootPtn, info);
    if (name != 0) {
        obj->name = iosMallocAlign((void *)obj->heap, strlen(name) + 1, 1);
        strcpy(obj->name, name);
    } else {
        obj->name = D_00040904;
    }
    isysAddGroupWithLinkParam(obj, executableModuleGroup, 0, 0);
    obj->unk3C = 0;
    return obj;
}

static inline int resolve_all(void *group) {
    int count = 0;
    char *object = 0;
    void **link;

    for (link = isysGroupForFirst(group, 0); link != 0; link = isysGroupForNext(link, 0)) {
        object = *link;
        resolve_module(object);
        count++;
    }
    if (object != 0) {
        isysGroupForExit(object, 0);
    }
    return count;
}
#define SECT(x) ((Sect_isysLaunchModule *)(x)->sect)
void isysLaunchModule(Module_isysLaunchModule *m) {
    char buf[0x400];
    Xff *x, *y;
    int size;
    int n;
    int i;

    resolve_all(needResolveModuleGroup);
    y = m->xff;
    iosSPrintf(buf, RO_00042A48, m->name);
    OutputLinkerScriptFile(y, buf, printf);
    size = 0;
    x = m->xff;
    if (x->magic == D_STR_00040908) {
        n = x->nsect >> 1;
        for (i = 0; i < n; i++)
            size += SECT(x)[i].size;
        func_0000A748(x, (void *)(SECT(x)[0].addr + size * 8), 0);
        for (i = 0; i < n; i++)
            SECT(x)[n + i].size = 0;
        size = x->x14 - (SECT(x)[n].addr - (int)x);
    }
    m->x3C -= size;
    *(volatile int *)&D_00040900 -= size;
}

static inline Module_IosCdvdManagerSimulation *readE(char *name, void *arg, CdFile *fp) {
    Module_IosCdvdManagerSimulation *result = 0;

    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(fp, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        if (fp->size >= 0) {
            result = (Module_IosCdvdManagerSimulation *)func_00008BB0(name, fp->size, arg);
        }
    } else {
        int n = iosLoaderGetFileSizeName(name);

        if (n >= 0) {
            result = (Module_IosCdvdManagerSimulation *)func_00008BB0(name, n, arg);
            goto end;
        }
    }
end:
    return result;
}
static inline Module_IosCdvdManagerSimulation *readA(char *name, void *arg, CdFile *fp) {
    Module_IosCdvdManagerSimulation *r;
    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(fp, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        r = 0;
        if (fp->size >= 0)
            r = (Module_IosCdvdManagerSimulation *)func_00008BB0(name, fp->size, arg);
    } else {
        register int n asm("$5") = iosLoaderGetFileSizeName(name);
        r = 0;
        if (n >= 0)
            r = (Module_IosCdvdManagerSimulation *)func_00008BB0(name, n, arg);
    }
    return r;
}
static inline void launch(Module_IosCdvdManagerSimulation *m) {
    int (*entry)(void *);

    isysLaunchModule(m);
    entry = m->head->entry;
    FlushCache(0);
    FlushCache(2);
    entry(m);
}
/* Loads and launches three E modules. The helpers share the caller's one CdFile, as the
   Original's 0x60 frame has a single CdFile; readE is readEModule's body (its calls
   cross-jump), readA a variant whose two calls don't. */
int IosCdvdManagerSimulation(void) {
    Module_IosCdvdManagerSimulation *m;
    CdFile file;

    if ((iosDefaultPadData & 0x900) != 0x900) {
        m = readA(RO_00042AC8, rootPtn, &file);
        if (m == 0)
            return 0;
        launch(m);
        m = readE(RO_00042AE0, rootPtn, &file);
        if (m == 0)
            return 0;
        LoaderSysHookPoint();
        launch(m);
    } else {
        m = readE(RO_00042AF8, rootPtn, &file);
        if (m == 0)
            return 0;
        launch(m);
    }
    return 1;
}

/* Matches only with -fno-strict-aliasing (config/ee_cflags.json). */
char *isysGetXffEntryPointPreRelocation(XffHdr *h) {
    XffSect *s;
    int i;

    h->sects = (XffSect *)((char *)h + h->shoff);
    s = h->sects + 1;
    for (i = 1; i < h->nsect; i++, s++) {
        s->addr = (char *)h + s->offset;
        if (s->size == 0)
            continue;
        switch (s->type) {
        case 1:
        case 0x7FFFF420:
            if (s->flags != 0) {
                iosJumpRecoverPoint(RO_000428E0);
                break;
            }
            if ((int)s->addr & (s->align - 1)) {
                iosJumpRecoverPoint(RO_00042940, s->align);
                break;
            }
            return s->addr + h->entry;
        case 8:
            iosJumpRecoverPoint(RO_000429A8, s->align);
            break;
        }
    }
    return 0;
}

void InitDld(void) {
    iosCdInit();
    InitStrHash(B_00054398, rootPtn, 0x10000);
    isysInitGroup(executableModuleGroup);
    isysInitGroup(needResolveModuleGroup);
    isysInitGroup(symbolDefModuleGroup);
    LoaderSysGetMemoryInfo(B_00054330);
    func_00008CE0(B_00054330 + 0x20, (void *)*(int *)(B_00054330 + 0x64), rootPtn);
    isysCreateExceptionThread();
}

int IosLoadIrxSimulation(void) {
    iosLoadIopModule(RO_00042A50, RO_00042A70, 0, 0);
    iosLoadIopModule(RO_00042A78, RO_00042A90, 0, 0);
    return iosLoadIopModule(RO_00042AA0, RO_00042AC0, 0, 0);
}

void *IosGetMergeDataFileName(void) { return RO_00042B20; }

int isysSearchSymbol(int *out, int name) {
    Ent *e;
    if (name == 0) {
        *out = 0;
        return 1;
    }
    e = SearchStrHashKey(B_00054398, name);
    if (e != 0)
        *out = e->sym[1];
    return e != 0;
}

static inline char *findName(ModInfo_isysSearchModuleFuncNameByAddr *mod, unsigned int address) {
    int n = mod->count - 1;
    ElfSym *sym = mod->syms;
    char *strtab = mod->strtab;
    while (n--) {
        if (sym->shndx != 0xFFF1 && (sym->info & 0xF) == 2 && sym->value == address)
            return strtab + sym->name;
        sym++;
    }
    return 0;
}
int isysSearchModuleFuncNameByAddr(char *module_name, char *function_name, unsigned int address) {
    ModObj_isysSearchModuleFuncNameByAddr *object = 0;
    void **link;
    int found = 0;
    for (link = isysGroupForFirst(executableModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        char *name;
        object = *link;
        name = findName(object->mod, address);
        if (name) {
            if (module_name)
                strcpy(module_name, object->name);
            if (function_name)
                strcpy(function_name, name);
            found = 1;
            break;
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return found;
}

void isysDumpExecutableModules(void) {
    void *object = 0;
    void **link;
    for (link = isysGroupForFirst(executableModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        object = *link;
    }
    if (object != 0) {
        isysGroupForExit(object, 0);
    }
}

static inline int search_symbol(int *out, char *name, Module_isysSearchModuleSymbolByGroup *mod) {
    int hash = MakeStrHashValue(name);
    ModInfo_isysSearchModuleSymbolByGroup *info = mod->info;

    if (mod->flags & 0x80000000) {
        Ent *e = SearchStrHashKey(B_00054398, hash);
        if (e != 0) {
            *out = e->sym[1];
            return 1;
        }
    } else {
        Sym_func_00007F80 *s = info->syms;
        int n = info->nsyms - 2;
        char *strtab = info->strtab;
        while (n != -1) {
            if (s->shndx != 0 && strcmp(strtab + s->name, name) == 0) {
                *out = s->value;
                return 1;
            }
            n--;
        }
    }
    return 0;
}
Module_isysSearchModuleSymbolByGroup *isysSearchModuleSymbolByGroup(int *out, char *name, void *group,
                                                                    Module_isysSearchModuleSymbolByGroup *skip) {
    Module_isysSearchModuleSymbolByGroup *mod = 0;
    Module_isysSearchModuleSymbolByGroup *found = 0;
    void **link;

    for (link = isysGroupForFirst(group, 0); link != 0; link = isysGroupForNext(link, 0)) {
        mod = *link;
        if (mod == skip) {
            continue;
        }
        if (search_symbol(out, name, mod)) {
            found = mod;
            break;
        }
    }
    if (mod != 0) {
        isysGroupForExit(mod, 0);
    }
    return found;
}

void isysRemoveModuleObjGroup(char *m) {
    char *x = *(char **)(m + 0x1C);
    if (*(int *)(x + 0x24) != 0) {
        _isysDeleteGroup(m, symbolDefModuleGroup, 0);
        x = *(char **)(m + 0x1C);
    }
    if (*(int *)(x + 0x1C) != 0)
        _isysDeleteGroup(m, needResolveModuleGroup, 0);
}

int isysResolveOneModuleObj(void *object) { return resolve_module(object); }

int isysResolveAllProgramModule(void) {
    char *object = 0;
    void **link;
    iosGetTCount();
    for (link = isysGroupForFirst(executableModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        object = *link;
        resolve_module(object);
    }
    if (object != 0) {
        isysGroupForExit(object, 0);
    }
    return 1;
}

int isysLaunchExecModule(char *m) {
    int (*f)(char *);
    isysLaunchModule(m);
    f = *(int (**)(char *))(*(char **)(m + 0x1C) + 0x10);
    FlushCache(0);
    FlushCache(2);
    return f(m);
}

ModObj_func_000089C0 *isysInitModuleObjExisted(ModObj_func_000089C0 *obj, ModInfo_func_000089C0 *mod, int sym, int res,
                                               int link, int arg5) {
    int saved = 0;
    ModInfo_func_000089C0 *r;
    ModInfo_func_000089C0 *info;
    int found;

    obj->flags.a = 0;
    r = func_00007B78(mod, obj, obj->heap, D_0000A208, func_0000A298, DldSysUndefSymbol, func_000077C0, arg5);
    if (r != 0) {
        saved = obj->flags.a;
    }
    info = r ? r : mod;
    obj->unk20 = r ? r->heap : mod->unk10;
    obj->info = info;
    obj->flags.a = 0;
    obj->flags.b = found = (r != 0);
    obj->flags.c = 0;
    if (!found) {
        if (info->unk24 != 0 && sym != 0) {
            isysAddGroupWithLinkParam(obj, symbolDefModuleGroup, 0, 0);
        }
        if (info->unk1C != 0 && res != 0) {
            isysAddGroupWithLinkParam(obj, needResolveModuleGroup, 0, 0);
        }
        if (link != 0) {
            func_00007968(obj, obj->heap);
        }
        func_00007F80(obj->list, rootPtn, info);
    }
    if (r != 0) {
        obj->flags.a = saved;
    }
    return obj;
}

int isysFlushModuleObj(char *object) {
    char *module;
    char *entry;
    char *state;
    int count;
    if (*(int *)(object + 0x2C) & 0x40000000) {
        iosFree(*(void **)(*(char **)(object + 0x1C) + 4));
        func_00008108(object);
    } else {
        state = object + 0x30;
        if (*(void **)(state + 4) != 0) {
            iosFree(*(void **)(state + 4));
            *(int *)state = 0;
        }
        func_00008108(object);
        module = *(char **)(object + 0x1C);
        if (module != 0) {
            count = *(int *)(module + 0x40) - 2;
            entry = *(char **)(module + 0x30) + 0x20;
            while (count != -1) {
                if (*(int *)(entry + 0x18) != 0) {
                    *(int *)(entry + 0x18) = 0;
                    iosFree(*(void **)entry);
                }
                count--;
                entry += 0x20;
            }
            iosFree(module);
        }
    }
    return 0;
}

int GetSymbolByIndex(char *obj, int index) {
    char *t = *(char **)(obj + 0x1C);

    return *(int *)(t + 0x2C) + *(int *)(*(char **)(t + 0x28) + (index + *(int *)(t + 0x40)) * 16);
}

/* Relocates a module object once; bit 0x20000000 at +0x2C marks it done.
   The register pin keeps the 0 argument in the beqz delay slot. */
void isysRelocateModuleObj(char *object) {
    int flag = 0x20000000;
    register int arg asm("$5") = 0;
    if (*(int *)(object + 0x2C) & flag) {
        func_00007810(object, arg);
        return;
    }
    func_00007810(object, 1);
    *(int *)(object + 0x2C) |= flag;
}

int isysGetXffWorkSize(XffHeader *xff) {
    int extra;
    int count;
    int size;

    if (xff->nreloc != 0) {
        extra = xff->nreloc + 1;
    } else {
        extra = 2;
    }
    count = xff->nall - xff->nsym - extra;
    size = count != 0 ? count * 16 + 0x33 : 0;
    if (xff->nsym != 0) {
        size += xff->nsym * 16 + 0x33;
    }
    return size;
}

int isysGetModuleObjMallocSize(char *m) {
    int *p;
    if (*(int *)(m + 0x2C) & 0x40000000)
        p = (int *)(*(int **)(m + 0x1C))[1] - 1;
    else
        p = *(int **)(m + 0x1C) - 1;
    return (**(int **)p & 0xFFFFFF) * 4;
}

int isysDisposeModuleObjRelocationElement(RelObj *obj) {
    RelInfo *info = obj->info;
    int n;
    int total;
    int i;
    RelElem *e;

    if (info->magic != D_00040908) {
        return 0;
    }
    n = info->nrel >> 1;
    total = 0;
    for (i = 0; i < n; i++) {
        total += info->rel[i].count;
    }
    func_0000A748(info, info->rel->data + total * 8, 0);
    for (i = 0; i < n; i++) {
        info->rel[n + i].count = 0;
    }
    {
        register int sz __asm__("$5") = info->size;
        register RelElem *rl __asm__("$4") = info->rel;
        register int off __asm__("$2") = n * 28;
        register RelElem *e2 __asm__("$2") = (RelElem *)(off + (int)rl);
        register char *dt __asm__("$3") = e2->data;
        register int dd __asm__("$3") = dt - (char *)info;
        return sz - dd;
    }
}

int GetExecModuleSize(void) { return D_00040900; }

int getModuleSize(void *arg0) { return (*(int *)((char *)((*(void **)((char *)(arg0) + 0x1C))) + 0x14)); }

static void *func_0000A078(int size, int align) { return iosMallocAlign(B_000543A0, size, align); }

int isysGetUndefModuleObjNum(void) {
    void *last = 0;
    int n = 0;
    void **e;
    for (e = isysGroupForFirst(needResolveModuleGroup, 0); e != 0; e = isysGroupForNext(e, 0)) {
        last = *e;
        n++;
    }
    if (last != 0)
        isysGroupForExit(last, 0);
    return n;
}

int isysGetSymdefModuleObjNum(void) {
    void *last = 0;
    int n = 0;
    void **e;
    for (e = isysGroupForFirst(symbolDefModuleGroup, 0); e != 0; e = isysGroupForNext(e, 0)) {
        last = *e;
        n++;
    }
    if (last != 0)
        isysGroupForExit(last, 0);
    return n;
}

static int func_0000A1A8(int buf, void *name, int size) {
    int fd = iosLoaderFOpen(name, 1, 0);
    iosLoaderFRead(fd, buf, size);
    return iosLoaderFClose(fd);
}

static void *func_0000A250(int size) {
    void *p = iosMallocAlign(rootPtn, size, 0x40);
    D_00040900 += size;
    return p;
}

static int func_0000A298(void) {
    iosJumpRecoverPoint("dld:\tError. this file no needs for allocate memory.\n");
    return 0;
}

static void *func_0000A2C0(char *p) {
    char *e;
    int n;

    if (p != 0) {
        n = *(int *)(p + 0x40) - 2;
        e = *(char **)(p + 0x30) + 0x20;
        while (n != -1) {
            if (*(int *)(e + 0x18) != 0) {
                *(int *)(e + 0x18) = 0;
                iosFree(*(void **)e);
            }
            n--;
            e += 0x20;
        }
        iosFree(p);
    }
    return p;
}

static void func_0000A350(Obj *o) {
    Table_func_0000A350 *t;

    if (o->flags & 0x40000000) {
        iosFree(*(void **)((char *)o->table + 4));
        func_00008108(o);
        return;
    }
    {
        Buffer *sub = &o->sub;

        if (sub->buf) {
            iosFree(sub->buf);
            sub->head = 0;
        }
    }
    func_00008108(o);
    t = o->table;
    if (t) {
        Entry_func_0000A350 *e = &t->entries[1];
        int n = t->count - 1;

        while (n--) {
            if (e->used) {
                e->used = 0;
                iosFree(e->buf);
            }
            e++;
        }
        iosFree(t);
    }
}

static void func_0000A440(Obj_func_0000A440 *o) {
    if (o->flags & 0x40000000) {
        iosFree(((void **)o->table)[1]);
        func_00008108(o);
    } else {
        Table_func_0000A440 *t;
        Buf *b = &o->buf;
        if (b->p) {
            iosFree(b->p);
            b->a = 0;
        }
        func_00008108(o);
        t = o->table;
        if (t) {
            int n = t->count - 2;
            Entry_func_0000A440 *e = t->entries + 1;
            for (; n != -1; n--, e++) {
                if (e->used) {
                    e->used = 0;
                    iosFree(e->ptr);
                }
            }
            iosFree(t);
        }
    }
    *(volatile int *)&D_00040900 -= o->size;
}

int isysResolveAllModuleObjOfGroup(void *group) {
    int count = 0;
    char *object = 0;
    void **link;

    for (link = isysGroupForFirst(group, 0); link != 0; link = isysGroupForNext(link, 0)) {
        object = *link;
        resolve_module(object);
        count++;
    }
    if (object != 0) {
        isysGroupForExit(object, 0);
    }
    return count;
}

/* Both paths end in their own call; the goto removes the fall-through so gcc can
   cross-jump the two calls onto one jal as in the Original. */
int readEModule(char *name, int arg) {
    int result = 0;
    CdFile file;

    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(&file, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        if (file.size >= 0) {
            result = (int)func_00008BB0(name, file.size, (void *)arg);
        }
    } else {
        int n = iosLoaderGetFileSizeName(name);

        if (n >= 0) {
            result = (int)func_00008BB0(name, n, (void *)arg);
            goto end;
        }
    }
end:
    return result;
}

void isysWriteLinkerScriptFile(char *m) {
    char buf[0x400];
    void *o = *(void **)(m + 0x1C);
    iosSPrintf(buf, RO_00042A48, *(int *)(m + 0x38));
    OutputLinkerScriptFile(o, buf, printf);
}

static int func_0000A748(void *a, void *b, int c) { return iosFreeParts(a, b, 0); }

void *loadtest(const char *path, void *partition) {
    int size;
    void *module;
    size = iosLoaderGetFileSizeName(path);
    module = 0;
    if (size >= 0)
        module = func_00008BB0((char *)path, size, partition);
    return module;
}
