#ifndef GAMECORE_JUMPHOKORAFLOW_H
#define GAMECORE_JUMPHOKORAFLOW_H

#include "port.h"

typedef struct {
    unsigned EE_LONG pad : 4;
    unsigned EE_LONG b4 : 1;
    unsigned EE_LONG b5 : 1;
    unsigned EE_LONG b6 : 1;
    unsigned EE_LONG b7 : 1;
} HydeFlags;

typedef struct { char pad[0x260]; union { HydeFlags f; unsigned EE_LONG w; } u; } Model;

typedef struct {
    char pad[0x10C];
    char link[0x38];
    Model *model;
    char pad148[0x30];
    int cloth;
    char pad17C[4];
    int hasCloth;
} Layout;

void parseHydeObject(int id, unsigned int *tbl, int n, int on, unsigned int mask);
void st_jumphokoraflow(void);

#endif /* GAMECORE_JUMPHOKORAFLOW_H */
