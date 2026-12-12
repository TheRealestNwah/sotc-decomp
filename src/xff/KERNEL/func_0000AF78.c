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

#ifdef NONMATCHING
/* Parked: 18 words differ. A stepping section pointer supplies the type
 * and the initial count check. The relocation loop uses a section address
 * computed from the table base and a byte offset, as in the Original.
 * The section loop setup, register choices and count-check scheduling differ. */
static int func_0000AF78(int addr)
{
    unsigned int count;
    register Module *mod asm("$20") = 0;
    int ret = 0;
    void **link;

    for (link = isysGroupForFirst(symbolDefModuleGroup, 0); link != 0; link = isysGroupForNext(link, 0)) {
        ModInfo *info;
        int r;
        RelSect *p;
        int offset = 0;
        mod = *link;
        info = mod->info;
        p = info->sects;
        for (r = 0; r < info->nsects; offset += sizeof(*p), r++, p++) {
            if (p->type == 4 || p->type == 9) {
                RelSect *s = (RelSect *)((char *)info->sects + offset);
                unsigned int j;
                Sym *syms = info->syms;
                Rel *rl;
                count = s->count;
                rl = s->rels;
                j = 0;
                if (p->count != 0) {
                    do {
                        Sym *sym = &syms[rl->info >> 8];
                        if (sym->shndx == 0 && info->shdrs[s->shdr].addr + rl->offset == addr) {
                            ret = (int)(info->strtab + sym->name);
                            goto done;
                        }
                        rl++;
                    } while (++j < count);
                }
            }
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
#endif
