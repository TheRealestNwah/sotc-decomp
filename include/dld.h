#ifndef DLD_H
#define DLD_H

/* References to resources in dld modules. A reference's low 18 bits are the distance back to a pointer to the module, or
 * 0 for none. The next 12 bits are the element's index in it. */

typedef struct {
    char pad0[0xC];
    int size; /* of one element */
} DldElementType;

typedef struct {
    char pad0[8];
    DldElementType *type;
    int count;
    char *data;
} DldModule;

/* What a module's pointer holds while the module isn't loaded. */
extern void *DldSysUndefSymbol;

/* The module itself, loaded or not. */
static inline void *dldModule(unsigned int *ref)
{
    int offset = *ref & 0x3FFFF;

    return offset != 0 ? *(void **)((char *)ref - offset) : 0;
}

/* The element the reference points to. */
static inline void *dldResolve(unsigned int *ref)
{
    unsigned int value = *ref;
    int offset = value & 0x3FFFF;
    DldModule *module = offset != 0 ? *(DldModule **)((char *)ref - offset) : 0;

    return (module != 0 && module != DldSysUndefSymbol) ? module->data + ((value >> 18) & 0xFFF) * module->type->size
                                                        : 0;
}

/* The same, reading the reference again for the index. */
static inline void *dldResolveReload(unsigned int *ref)
{
    int offset = *ref & 0x3FFFF;
    DldModule *module = offset != 0 ? *(DldModule **)((char *)ref - offset) : 0;

    return (module != 0 && module != DldSysUndefSymbol) ? module->data + ((*ref >> 18) & 0xFFF) * module->type->size : 0;
}

/* The module's first element. */
static inline void *dldData(unsigned int *ref)
{
    int offset = *ref & 0x3FFFF;
    DldModule *module = offset != 0 ? *(DldModule **)((char *)ref - offset) : 0;

    return (module != 0 && module != DldSysUndefSymbol) ? module->data : 0;
}

/* The number of elements in the module. */
static inline int dldCount(unsigned int *ref)
{
    int offset = *ref & 0x3FFFF;
    DldModule *module = offset != 0 ? *(DldModule **)((char *)ref - offset) : 0;

    return (module != 0 && module != DldSysUndefSymbol) ? module->count : 0;
}

#endif /* DLD_H */
