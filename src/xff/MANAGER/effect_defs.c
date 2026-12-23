/* Finds a MANAGER definition by its name in a table of them. */
extern void *DldSysUndefSymbol;
extern int strcmp(const char *, const char *);

typedef struct {
    char x0[0xC];
    int size;
} DldType;

typedef struct {
    char x0[0x8];
    DldType *type;
    int count;
    char *data;
} DldTable;

typedef struct {
    const char *name;
    char rest[40];
} DamageDefinition;

typedef struct {
    int flags;
    const char *name;
} EffectDef;

typedef struct {
    int value;
    unsigned int handle;
} AttributeRelation;

typedef struct {
    const char *name;
    char rest[4];
} FogDefinition;

static inline DldTable *dldTable(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    if (offset)
        return *(DldTable **)((char *)reference - offset);
    return 0;
}

static inline int dldCount(unsigned int *reference)
{
    DldTable *table = dldTable(reference);

    if (table && table != DldSysUndefSymbol)
        return table->count;
    return 0;
}

static inline void *dldData(unsigned int *reference)
{
    DldTable *table = dldTable(reference);

    if (table && table != DldSysUndefSymbol)
        return table->data;
    return 0;
}

static inline void *dldElement(unsigned int *reference)
{
    DldTable *table = dldTable(reference);

    return table != 0 && table != DldSysUndefSymbol
               ? table->data + ((*reference >> 18) & 0xFFF) * table->type->size
               : 0;
}

static inline DamageDefinition *findDamage(DamageDefinition *entry, int count, const char *name)
{
    int remaining;
    for (remaining = count - 1; remaining != -1; --remaining, ++entry) {
        if (strcmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}

DamageDefinition *GetDamageDefByName(unsigned int *reference, const char *name)
{
    int count = dldCount(reference);
    DamageDefinition *entry = dldData(reference);

    return findDamage(entry, count, name);
}

/* The same count and data, read the way the two effect lookups below need. */
static inline int tableCount(unsigned int *reference)
{
    unsigned int encoded = *reference;
    int offset = encoded & 0x3FFFF;
    DldTable *table = offset != 0 ? *(DldTable **)((char *)reference - offset) : 0;

    return table != 0 && table != DldSysUndefSymbol ? table->count : 0;
}

static inline void *tableData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    int offset = encoded & 0x3FFFF;
    DldTable *table = offset != 0 ? *(DldTable **)((char *)reference - offset) : 0;

    return table != 0 && table != DldSysUndefSymbol ? table->data : 0;
}

EffectDef *GetAttributeRelationEffectDefByName(int *out, unsigned int *resource, const char *name)
{
    int count = tableCount(resource);
    if (count != 0) {
        AttributeRelation *relation = tableData(resource);
        for (; count != 0; count--, relation++) {
            EffectDef *effect = dldElement(&relation->handle);
            if (strcmp(effect->name, name) == 0) {
                *out = relation->value;
                return effect;
            }
        }
    }
    return 0;
}

EffectDef *GetAnimationEffectDefByName(unsigned int *resource, const char *name)
{
    int count = tableCount(resource);
    if (count != 0) {
        EffectDef *effect = tableData(resource);
        for (; count != 0; count--, effect++) {
            if (strcmp(effect->name, name) == 0)
                return effect;
        }
    }
    return 0;
}

static inline EffectDef *findWater(EffectDef *entry, int count, const char *name)
{
    int index;
    for (index = 0; index < count; ++index, ++entry) {
        if (strcmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}

static inline EffectDef *lookupWater(unsigned int *reference, int count, const char *name)
{
    if (count) {
        EffectDef *entry = dldData(reference);
        return findWater(entry, count, name);
    }
    return 0;
}

EffectDef *GetCollisionDetectEffectWaterOnlyDefByName(unsigned int *reference, const char *name)
{
    int count = dldCount(reference);
    return lookupWater(reference, count, name);
}

static inline FogDefinition *findFog(FogDefinition *entry, int count, const char *name)
{
    int index;
    for (index = 0; index < count; ++index, ++entry) {
        if (strcmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}

static inline FogDefinition *lookupFog(unsigned int *reference, int count, const char *name)
{
    if (count) {
        FogDefinition *entry = dldData(reference);
        return findFog(entry, count, name);
    }
    return 0;
}

FogDefinition *GetAnimationFogDefByName(unsigned int *reference, const char *name)
{
    int count = dldCount(reference);
    return lookupFog(reference, count, name);
}
