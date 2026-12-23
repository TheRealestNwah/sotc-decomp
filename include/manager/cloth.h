#ifndef MANAGER_CLOTH_H
#define MANAGER_CLOTH_H

/* MANAGER cloths (src/xff/MANAGER/cloth.c). Structs are padded views: only the fields the file reads are named. */

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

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
    float *param; /* By use: ClothAnchor or ClothDefStrand per strand, or for a chain the segment lengths. */
    int surface;
    char *name;
} ClothDef;

/* The bytes 0x1C on are texture coordinates and colours, one per point. */
typedef struct {
    char pad0[0x1C];
    float (*uv)[2];
    unsigned char (*col)[4];
} ClothDefStrand;

typedef struct {
    Vec4 *buf[2];
    Vec4 *vel;
    Vec4 *nrm;
    Vec4 *pts;
    Vec4 *old;
} ClothStrand;

typedef struct { int w[5]; } CollisionFinder;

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
    CollisionFinder finder;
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

typedef void (*ClothCallback)(Cloth *, void *, void *);

int GetClothWorkSize(ClothDef *def);
ClothWork *InitClothWork(void *heap, void *obj, int *init);
void CreateClothChildLayoutObj(void *obj, char *res, int secure);
void FlushClothWork(void *obj);
int GetClothDynamics(void *obj, float t0, float t1, int mode, void *arg);
int getClothDynamics(Cloth *cloth, void *work, int flag, ClothCallback callback, void *arg, float t0, float t1);
void ResetClothDynamics(void *obj);
int DispCloth(ClothWork *work);
int DebugDispCloth(ClothWork *work);
void DebugDumpClothResources(ClothDef *def);
void SetClothAccessSwitch(ClothWork *work, int enabled);
void SetClothAccessSwitch_SystemSetting(ClothWork *work, int enabled);
void SetClothWorkDispFlag(ClothWork *work, int index, int enabled);
void GetClothPosition(Vec4 *out, void *obj, int cloth, int vertex, float time);
void GetClothQuaternion(Vec4 *out, void *obj, int cloth, int vertex, float time);
signed char CheckClothChainExist(ClothWork *work);
int CheckClothChainDetect(void *point, void *obj, float *pos, float r);
void SetClothSingleFixedChainLeafFixGeometryPointer(Cloth *cloth, int a, int b, int c);
void SetClothSingleFixedChainLeafFixNodeOffset(Cloth *cloth, signed char offset);

#endif
