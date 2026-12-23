#ifndef MANAGER_MODEL_H
#define MANAGER_MODEL_H

/* MANAGER model.c: the model resource and its display class. */

#include "port.h"
#include "common.h"

typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) Matrix;

typedef union {
    u128 q;
    float f[4];
} Vec4;

typedef union {
    unsigned EE_LONG d;
    unsigned int w[2];
} Word64;

/* A bounding box tree node; children are indices into the same array, or -1. */
typedef struct {
    float min[4];
    float max[4];
    int left;
    int right;
    char pad28[0x4];
    int clip; /* 0 partly inside, 1 outside, 2 inside */
} ClipNode;

/* How a model's level of detail and fading follow its distance. */
typedef struct {
    char pad0[0x14];
    int distMode;     /* which distance selects the level of detail */
    float lodDist[3]; /* the distances where levels 1 to 3 start */
    float lodMargin;
    int hideFar; /* hidden, not clamped, past its last level */
    char pad2C[0x4];
    float nearClip;
    float radiusScale;
    int layerMode;
} ModelWork;

typedef struct {
    char pad0[0x28];
    void *packet;
} ModelTextureData;

typedef struct {
    char pad0[0xC];
    ModelTextureData *data;
} ModelTextureRef;

typedef struct {
    char pad0[0x10];
    union {
        ModelTextureRef *ref; /* until modelInitialize resolves it */
        void *obj;
    } u;
    char pad14[0xC];
} ModelTexture;

/* A surface: its material flags, textures and GS packets. */
typedef struct {
    char pad0[0x18];
    union {
        unsigned EE_LONG d;
        unsigned int w[2]; /* flags, texture count */
        struct {
            unsigned EE_LONG l0 : 4;
            unsigned char b4 : 1;
            unsigned EE_LONG l5 : 7;
            unsigned char b12 : 1;
        } b;
    } flags;
    char pad20[0xC];
    int texture;
    char pad30[0xC];
    int texture2;
    int index;
    char pad44[0x1C];
    char packet[0x60];
    char packet2[0x4C]; /* for the second pass some surfaces have */
    unsigned int alpha;
    char pad110[0x10];
} ModelSurface;

/* DMA calls into a surface's packets. */
typedef struct {
    Word64 tag0;
    unsigned int w8, wC;
    Word64 end0;
    unsigned int w18, w1C;
    Word64 tag1;
    unsigned int w28, w2C;
    Word64 end1;
    unsigned int w38, w3C;
} SurfacePacket;

/* DMA calls for one element: its surface's packet, then its vertex data. */
typedef struct {
    Word64 tag;
    unsigned int w8, wC;
    Word64 dma;
    Word64 direct;
    Word64 end;
    unsigned int w28, w2C;
} ElementPacket;

typedef struct {
    ElementPacket *elements;
    SurfacePacket *surfaces;
} ModelPacketSet;

typedef struct {
    unsigned int addr; /* 0 ends the list */
    int lod;
    int surface;
    int node; /* its bounding box, or -1 */
    unsigned int size;
    char pad14[0x8];
    ElementPacket *packet;
} ModelElement;

typedef struct {
    char pad0[0x8];
    ModelWork *work;
    float *fadeTable;
    char pad10[0x4];
    ModelPacketSet *packetSet;
    union {
        EE_LONG l;
        unsigned EE_LONG d;
        struct {
            int flags;
            unsigned int lods;
        } w;
        struct {
            unsigned EE_LONG a : 9;
            unsigned int links : 15;
            unsigned EE_LONG b : 40;
        } b;
    } u18;
    Vec4 sphere;
    ClipNode *nodes[4];
    ModelTexture *textures;
    unsigned int textureCount;
    char pad48[0x8];
    ModelSurface *surfaces;
    unsigned int surfaceCount;
    char pad58[0x8];
    ModelElement *elements;
    unsigned int elementCount;
    char pad68[0x8];
    int name;
} Model;

typedef struct {
    char pad0[0x20];
    Model *model;
} ModelObj;

/* The light and matrix packet sent before a model, one per work buffer. */
typedef struct {
    unsigned EE_LONG tag;
    int w8, wC;
    char light[0x40];
    char light2[0x40];
    char mtx[0x40];
    float params[4]; /* specularity three times, then alpha */
    float v1[4];
    int wF0, wF4, wF8, wFC;
    unsigned int blocks;
    int pad104[3];
} DispPacket;

typedef struct {
    ModelObj *obj;
    int unk4, unk8;
    DispPacket *packet;
    DispPacket packets[2];
    float dist[3]; /* the distances ModelWork.distMode selects */
    int unk23C;
    int unk240;
    float fade;
    float fade2;
    float specularity;
    union {
        struct {
            float scale;
            unsigned char unk254;
            unsigned EE_LONG lod : 3;
        } s;
        struct {
            EE_LONG pad : 40;
            EE_LONG lod : 3;
        } b;
    } u250;
    unsigned int layers; /* the draw layers its surfaces use */
    char pad25C[0x4];
    union {
        unsigned EE_LONG d;
        struct {
            unsigned EE_LONG f0 : 1;
            unsigned char f1 : 1, f2 : 1;
            unsigned EE_LONG f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1, f8 : 1, f9 : 1, f10 : 1;
        } b;
    } flags;
    int pad268[2];
    Vec4 unk270;
} DispModel;

typedef struct {
    int width;
    int height;
    float aspect;
    float dist;
    char pad10[0x20];
    float farz;
    char pad34[0x10C];
    Vec4 pos;
    Vec4 dir;
    char pad160[0x40];
    float m1A0[4][4];
    float m1E0[4][4];
    float m220[4][4];
    float m260[4][4];
    char pad2A0[0x200];
    float m4A0[4][4];
    char pad4E0[0x40];
    float m520[4][4];
    char pad560[0x40];
    float m5A0[4][4];
} ModelCamera;

/* The constants the model microprograms read, unpacked to VU1 address 0x3C0. */
typedef struct {
    float world[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    Vec4 fog;
    Vec4 fogCopy;
    float center[2];
    float scale[2];
    unsigned int end[4];
} Environment;

typedef struct {
    unsigned EE_LONG dma;
    unsigned int vif0;
    unsigned int vif1;
    Environment env;
} EnvironmentPacket;

typedef struct {
    unsigned EE_LONG tag;
    unsigned int stcycl;
    unsigned int unpack;
} DmaTag;

#endif /* MANAGER_MODEL_H */
