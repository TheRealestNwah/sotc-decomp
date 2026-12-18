#ifndef GAMECORE_NICO_BEARD_H
#define GAMECORE_NICO_BEARD_H

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct { float x, y, z, w; } __attribute__((aligned(8))) F4;

typedef struct GlobalVar {
    char pad0[0x190];
    float unk190;
    float unk194;
    char pad198[0xA0];
    char unk238[1];
} GlobalVar;

typedef struct BeardWork {
    Vec4 pos;
    Vec4 unk10;
    Vec4 unk20;
    Vec4 unk30;
    Vec4 vel;
    int initialized;
    char pad54[0xC];
} BeardWork;

typedef struct CharacterClass {
    char pad0[0x5B4];
    int unk5B4;
    char pad5B8[0x110C - 0x5B8];
    BeardWork *beard;
} CharacterClass;

typedef struct BeardArg {
    int chara;
    Vec4 *unk4;
    char *matrices;
    Vec4 *unkC;
    char *unk10;
    int index;
    unsigned int *unk18;
    char pad1C[0xB4 - 0x1C];
    int unkB4;
    int unkB8;
} BeardArg;

typedef struct BeardParam {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
} BeardParam;

void nico_BeardNext(BeardArg *arg);
void nico_BeardLast(BeardArg *arg);

#endif /* GAMECORE_NICO_BEARD_H */
