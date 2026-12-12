#ifndef KERNEL_DLD_EXCEPTION_H
#define KERNEL_DLD_EXCEPTION_H

typedef struct {
    int id;
    int p;
} Dld;

typedef struct {
    unsigned int addr;
    int pad4;
    unsigned int size;
    char padC[0x14];
} DldSection;

typedef struct {
    int name;
    int value;
    int size;
    unsigned char info;
    unsigned char other;
    unsigned short shndx;
} DldSymbol;

typedef struct {
    unsigned int offset;
    unsigned int info;
} DldRelocation;

typedef struct {
    int type;
    unsigned int count;
    int sect;
    DldRelocation *rel;
    char pad10[0xC];
} DldRelSection;

typedef struct DldElfInfo {
    char pad0[0x28];
    DldSymbol *sym;
    char *str;
    DldSection *sect;
    char pad34[4];
    int nrel;
    DldRelSection *rels;
    int nsect;
} DldElfInfo;

typedef struct {
    char pad0[0x1C];
    DldElfInfo *elf;
    char pad20[0x18];
    char *name;
} DldModule;

void initDldSys(void);
void DldExceptionByOriginAdr(int adr);
int isysSearchCalledModuleFuncNameByAddr(char *module_name, char *function_name, unsigned int address);
void isysCreateExceptionThread(void);

#endif
