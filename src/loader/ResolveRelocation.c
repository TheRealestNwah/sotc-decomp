/* Parked attempt: about 14 instructions differ, all in case 5's scan for the
   paired LO16. The Original copies rels and saved into temporaries, recomputes
   j * 8 on each pass and keeps 5 and 6 in registers; gcc here strength-reduces
   the loop to pointers, so the function is 2 words short. */
#ifdef NONMATCHING
struct ElfRel {
    unsigned int offset;
    unsigned int info;
};

struct ElfSym {
    int name;
    int value;
    int size;
    int other;
};

struct ElfSection {
    int addr;
    char unk4[0x1C];
};

struct RelocSaved {
    int value;
    int unk4;
};

struct RelocSection {
    int type;
    int count;
    int target;
    struct ElfRel *rels;
    struct RelocSaved *saved;
};

struct ElfInfo {
    char unk0[0x28];
    struct ElfSym *symbols;
    char unk2C[4];
    struct ElfSection *sections;
};

extern int LoaderSysPrintf(const char *format, ...);
extern char D_00136120[];
extern char D_00136160[];

static inline int AddHi(unsigned int s, int a)
{
    return s + (a << 16);
}

int ResolveRelocation(struct ElfInfo *info, struct RelocSection *section, int index)
{
    struct ElfRel *rels;
    struct ElfRel *rel;
    unsigned int *where;
    unsigned int type;
    int a;
    unsigned int s;
    unsigned int t;
    int lo;
    int j;

    rels = section->rels;
    rel = &rels[index];
    type = rel->info & 0xFF;
    where = (unsigned int *)(info->sections[section->target].addr + rel->offset);
    s = info->symbols[rel->info >> 8].value;
    a = section->saved[index].value;
    switch (type) {
    case 0:
        break;
    case 2:
        *where = a + s;
        break;
    case 4:
        *where = a + ((s >> 2) & 0x3FFFFFF);
        break;
    case 5:
        for (j = index + 1; ; j++) {
            t = *(unsigned char *)&rels[j].info;
            if (t != 5) {
                if (t != 6) {
                    LoaderSysPrintf(D_00136120, index);
                    lo = 0;
                } else {
                    lo = section->saved[j].value;
                }
                break;
            }
        }
        *where = (a & 0xFFFF0000) | (((((int)(AddHi(s, a) + (short)lo) >> 15) + 1) >> 1) & 0xFFFF);
        break;
    case 6:
        *where = (a & 0xFFFF0000) | ((s + a) & 0xFFFF);
        break;
    default:
        LoaderSysPrintf(D_00136160, type, rel->offset);
        return 0;
    }
    return 1;
}
#endif
