#ifndef KERNEL_IOSDLD_H
#define KERNEL_IOSDLD_H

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

void endSCEDemo(void);
void Init_ShockVoiceSet(ShockVoiceSet *s, unsigned short *base);
void Init_Shock(void);
int Shock_SetShockVoiceSet(unsigned int i, int v);
void Init_Player(Player *player);
void Init_Controler(char *p);
ShockReq *Shock_Request(void *pad, unsigned int index, ShockPattern pattern, int arg3, int arg4);
void Shock_Decode(Shock *s, unsigned char *bits_out, unsigned char *level_out);
void Shock_SetMotor(unsigned char port, unsigned char level, ShockMotor *m);
void isysMoveModuleObj(ModObj_isysMoveModuleObj *obj, ModInfo_isysMoveModuleObj *info);
int isysResolveAllModuleObjHasUndefSymbol(void);
void isysLaunchModule(Module_isysLaunchModule *m);
int IosCdvdManagerSimulation(void);
char *isysGetXffEntryPointPreRelocation(XffHdr *h);
void InitDld(void);
int IosLoadIrxSimulation(void);
void *IosGetMergeDataFileName(void);
int isysSearchSymbol(int *out, int name);
int isysSearchModuleFuncNameByAddr(char *module_name, char *function_name, unsigned int address);
void isysDumpExecutableModules(void);
void isysRemoveModuleObjGroup(char *m);
int isysResolveOneModuleObj(void *object);
int isysResolveAllProgramModule(void);
int isysLaunchExecModule(char *m);
int isysFlushModuleObj(char *object);
int GetSymbolByIndex(char *obj, int index);
void isysRelocateModuleObj(char *object);
int isysGetXffWorkSize(XffHeader *xff);
int isysGetModuleObjMallocSize(char *m);
int isysDisposeModuleObjRelocationElement(RelObj *obj);
int GetExecModuleSize(void);
int getModuleSize(void *arg0);
int isysGetUndefModuleObjNum(void);
int isysGetSymdefModuleObjNum(void);
int isysResolveAllModuleObjOfGroup(void *group);
int readEModule(char *name, int arg);
void isysWriteLinkerScriptFile(char *m);
void *loadtest(const char *path, void *partition);

#endif /* KERNEL_IOSDLD_H */
