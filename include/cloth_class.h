#ifndef CLOTH_CLASS_H
#define CLOTH_CLASS_H

/* Cloths of a layout object (its clothWork). MANAGER cloth.c runs them, GAMECORE adds the callbacks that keep their
 * points out of bodies. Structs are padded views: only the fields the code reads are named. */

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} ClothVec;

/* One cloth of a layout object's definition; the list ends at type < 0. */
typedef struct {
    short type; /* 0: a drawn sheet; 1: a chain of layout objects. */
    short sub;
    int count; /* Strands. */
    int n;     /* Points per strand. */
    float stiffness;
    char pad10[4];
    float gravity;
    float drag;
    float damping;
    float wind;
    char pad24[4];
    float *param; /* By use: ClothDefStrand or (MANAGER cloth.c) ClothAnchor per strand. */
    int surface;
    char *name;
} ClothDef;

typedef struct {
    float *side; /* Distance to the next strand, and the inverse distance from which it pulls. */
    float length; /* The same between the points of the strand. */
    float limit;
    char padC[0x10];
    float (*uv)[2]; /* One per point, like col. */
    unsigned char (*col)[4];
} ClothDefStrand;

typedef struct {
    ClothVec *buf[2];
    ClothVec *vel;
    ClothVec *nrm;
    ClothVec *pts;
    ClothVec *old;
} ClothStrand;

typedef struct { int w[5]; } ClothFinder;

/* The geometry point a chain's last point is fixed to. */
typedef struct {
    char pad0[0x40];
    char fixed;
    char nodeOffset;
} ClothFix;

typedef struct {
    ClothDef *def;
    char pad4[4];
    char group[4];
    ClothStrand *strands;
    ClothFinder finder;
    void *mesh;
    char *layout;
    char pad2C[4];
    ClothFix fix;
    char pad72[0x80 - 0x72];
    unsigned char flip; /* Which of a strand's buffers holds the current points. */
    char skipDraw;
    char access;
    char pad83[0x90 - 0x83];
} Cloth;

typedef struct {
    Cloth *cloths;
    short count;
    unsigned char hasChain;
    signed char systemAccess;
    signed char access;
    char pad9[3];
    int xC;
    int (*check)(Cloth *, void *);
    int (*override)(void *, float, float, int, void *);
} ClothWork;

#endif /* CLOTH_CLASS_H */
