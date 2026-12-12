typedef struct { int name; int value; int size; unsigned char info; unsigned char other; unsigned short shndx; } Sym;
typedef struct { unsigned int offset; unsigned int info; } Rel;
typedef struct { int type; unsigned int count; int shdr; Rel *rels; char pad10[0xC]; } RelSect;
typedef struct { int addr; char pad4[0x1C]; } Shdr;
typedef struct {
    char pad0[0x28];
    Sym *syms;
    char *strtab;
    Shdr *shdrs;
    char pad34[4];
    int nsects;
    RelSect *sects;
} ModInfo;
typedef struct { char pad0[0x1C]; ModInfo *info; } Module;

extern char symbolDefModuleGroup[];
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);

static char *func_0000AF78(int addr)
{
    Module *mod = 0;
    char *ret = 0;
    void **link;

    for (link = isysGroupForFirst(symbolDefModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        ModInfo *info;
        int r;
        RelSect *p;
        int offset;
        mod = *link;
        info = mod->info;
        r = 0;
        if (info->nsects > 0) {
            int rela = 4; /* SHT_RELA */
            int rel = 9; /* SHT_REL */
            offset = 0;
            p = info->sects;
            do {
                if (p->type == rela || p->type == rel) {
                    unsigned int j = 0;
                    if (p->count != 0) {
                        RelSect *s = (RelSect *)((char *)info->sects + offset);
                        Sym *syms = info->syms;
                        Rel *rl;
                        unsigned int count = s->count;
                        rl = s->rels;
                        do {
                            Sym *sym = &syms[rl->info >> 8];
                            if (sym->shndx == 0 && info->shdrs[s->shdr].addr + rl->offset == addr) {
                                ret = info->strtab + sym->name;
                                goto done;
                            }
                            rl++;
                        } while (++j < count);
                    }
                }
                offset += sizeof(*p);
                r++;
                p++;
            } while (r < info->nsects);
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
