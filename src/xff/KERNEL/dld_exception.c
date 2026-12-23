#include "port.h"
#include "kernel/dld_exception.h"

extern Dld B_000543A8[];
extern char executableModuleGroup[];
extern char symbolDefModuleGroup[];
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern char *strcpy(char *, const char *);
extern void LoaderSysPrintf(const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern char RO_00042B58[];
extern char RO_00042BA8[];
extern char RO_00042C08[];
extern char RO_00042C58[];
extern char RO_00042CB0[];
extern char RO_00042CF0[];
extern char RO_00042D70[];
extern char RO_00042DE8[];
extern char RO_00042E90[];

void initDldSys(void)
{
    int i;
    for (i = 0; i < 8; i++)
        B_000543A8[i].id = -1;
}

static int func_0000AC30(char *module_name, char *function_name, DldModule *m, unsigned int address)
{
    DldElfInfo *e = m->elf;
    int i, j;
    unsigned int k;
    DldSection *s;
    DldRelSection *r;
    DldRelocation *rel;
    DldSymbol *sym;
    char *name;

    if (e == 0)
        return 0;
    for (i = 0; i < e->nsect; i++) {
        s = &e->sect[i];
        if (s->addr == 0 || address < s->addr || address >= s->addr + s->size)
            continue;
        if (module_name != 0)
            strcpy(module_name, m->name);
        if (function_name == 0)
            return 1;
        for (j = 0; j < e->nrel; j++) {
            if (e->rels[j].type != 4 && e->rels[j].type != 9)
                continue;
            for (k = 0; k < e->rels[j].count; k++) {
                r = &e->rels[j];
                rel = &r->rel[k];
                sym = &e->sym[rel->info >> 8];
                if (sym->shndx == 0 && e->sect[r->sect].addr + rel->offset == address) {
                    name = e->str + sym->name;
                    goto found;
                }
            }
        }
        name = 0;
    found:
        if (name != 0) {
            strcpy(function_name, name);
            return 1;
        }
        strcpy(function_name, "*can't search(static or tail call?)*");
        return 2;
    }
    return 0;
}

static void func_0000AE38(void *addr)
{
    char module[0x100];
    char symbol[0x100];
    char *name = module;
    void **p;
    int found = 0;
    DldModule *handle = 0;
    int r;

    for (p = isysGroupForFirst(executableModuleGroup, 0); p != 0; p = isysGroupForNext(p, 0)) {
        handle = *p;
        r = func_0000AC30(name, symbol, handle, (unsigned int)addr);
        if (r) {
            found = r;
            break;
        }
    }
    if (handle)
        isysGroupForExit(handle, 0);
    if (found) {
        if (found == 2) {
            LoaderSysPrintf(RO_00042B58, addr);
            LoaderSysPrintf(RO_00042BA8);
            LoaderSysPrintf(RO_00042C08);
            LoaderSysPrintf(RO_00042C58, addr);
            LoaderSysPrintf(RO_00042CB0, addr, addr);
        }
        iosJumpRecoverPoint(RO_00042CF0, addr, module, symbol);
    } else {
        iosJumpRecoverPoint(RO_00042D70, addr);
    }
}

static char *func_0000AF78(int addr)
{
    DldModule *mod = 0;
    char *ret = 0;
    void **link;

    for (link = isysGroupForFirst(symbolDefModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        DldElfInfo *info;
        int r;
        DldRelSection *p;
        int offset;
        mod = *link;
        info = mod->elf;
        r = 0;
        if (info->nrel > 0) {
            int rela = 4; /* SHT_RELA */
            int rel = 9; /* SHT_REL */
            offset = 0;
            p = info->rels;
            do {
                if (p->type == rela || p->type == rel) {
                    unsigned int j = 0;
                    if (p->count != 0) {
                        DldRelSection *s = (DldRelSection *)((char *)info->rels + offset);
                        DldSymbol *syms = info->sym;
                        DldRelocation *rl;
                        unsigned int count = s->count;
                        rl = s->rel;
                        do {
                            DldSymbol *sym = &syms[rl->info >> 8];
                            if (sym->shndx == 0 && info->sect[s->sect].addr + rl->offset == addr) {
                                ret = info->str + sym->name;
                                goto done;
                            }
                            rl++;
                        } while (++j < count);
                    }
                }
                offset += sizeof(*p);
                r++;
                p++;
            } while (r < info->nrel);
        }
        ret = 0;
    done:
        if (ret != 0)
            break;
    }
    if (mod != 0)
        isysGroupForExit(mod, 0);
    return ret;
}

void DldExceptionByOriginAdr(int adr)
{
    char *name = func_0000AF78(adr);
    if (name != 0)
        iosJumpRecoverPoint(RO_00042DE8, name, adr);
    else
        iosJumpRecoverPoint(RO_00042E90, adr);
}

int isysSearchCalledModuleFuncNameByAddr(char *module_name, char *function_name, unsigned int address)
{
    DldModule *object = 0;
    void **link;
    int found = 0;
    int result;
    for (link = isysGroupForFirst(executableModuleGroup, 0); link != 0;
         link = isysGroupForNext(link, 0)) {
        object = *link;
        result = func_0000AC30(module_name, function_name, object, address);
        if (result) {
            found = result;
            break;
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return found;
}

void isysCreateExceptionThread(void)
{

}

static void func_0000B200(void)
{
    register char *ra REGPIN("$31");

    func_0000AE38(ra - 8);
}
