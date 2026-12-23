#ifndef GAMECORE_JUMPHOKORAFLOW_H
#define GAMECORE_JUMPHOKORAFLOW_H

typedef struct {
    unsigned long pad : 4;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
} HydeFlags;

typedef struct { char pad[0x260]; union { HydeFlags f; unsigned long w; } u; } Model;

typedef struct {
    char pad[0x10C];
    char link[0x38];
    Model *model;
    char pad148[0x30];
    int cloth;
    char pad17C[4];
    int hasCloth;
} Layout;

typedef struct { char pad[0x168]; float time; char pad2[0x40]; int flag; } GcGlobal;

void parseHydeObject(int id, unsigned int *tbl, int n, int on, unsigned int mask);
void st_jumphokoraflow(void);

#endif /* GAMECORE_JUMPHOKORAFLOW_H */
