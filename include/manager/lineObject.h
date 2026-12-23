#ifndef MANAGER_LINEOBJECT_H
#define MANAGER_LINEOBJECT_H

/* MANAGER lineObject.c: wireframe and solid debug shapes, drawn from prebuilt packets. */

#include "common.h"

/* A quadword, or the same data as doublewords or words. */
typedef union {
    s128 q;
    s64 l[2];
    int w[4];
} Quad;

typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) Mtx;

/* One vertex. The tables are only 8-byte aligned by type, as in the Original. */
typedef union {
    float f[4];
    s64 l[2];
} Vec;

/* A VIF code: STCYCL's immediate is the CL and WL cycle counts. */
typedef union {
    int w;
    struct {
        unsigned char cl, wl, num, cmd;
    } b;
} VifCode;

/* A shape's draw packet: two copies, one per work buffer, right after this header. */
typedef struct {
    int id;
    int cur; /* the copy lineObjectFlip switches */
    int *pkt[2];
    int pad10[4];
} DrawPacketSet;

/* The matrix upload that goes before a shape. */
typedef struct {
    u64 tag;
    int w8, wC;
    Mtx m;
    int w50, w54, w58, w5C;
} LineMatrixPacket;

/* The GS register setup that goes before a shape: PRIM, RGBAQ and TEST. */
typedef struct {
    u64 tag;
    int w8, wC;
    int w10, w14, w18, w1C;
    u64 d20, d28, rgbaq, d38, test, d48, prim, d58;
} LineAttrPacket;

typedef struct {
    LineAttrPacket attr;
    LineMatrixPacket buf[2];
    Mtx mtx;
    Vec scale;
    DrawPacketSet *set;
    unsigned int visible : 1;
    unsigned int billboard : 1;
} Line;

typedef struct {
    char pad0[0x20];
    Line l;
} LineObj;

/* A debug line matrix packet: a VIF unpack header, a 4x3 matrix and the microprogram start. */
typedef struct {
    u64 w[8];
} LinePacket;

extern void debugLineObjectCreateAndSetAttributreIfChange(int mode, int width, int flag, float r,
                                                          float g, float b, float a);
extern LineObj *lineObjectCreatef(int type, int prim, int iip, float r, float g, float b, float a);
extern void lineObjectDispImmediate(int type, Mtx *mtx, int r, int g, int b, int a, int prim,
                                    int iip, float sx, float sy, float sz, int billboard);
extern void lineObjectFlip(void);
extern void debugLineObjectSetup(void);
extern void debugLineObjectSetAttribute(int attr);
extern void *debugLineObjectCreateAttributre(int mode, int width, int flag, float r, float g,
                                             float b, float a);
extern void debugLineObjectSetMatrix(float *matrix);
extern void debugLineObjectSetBillboardMatrix(float *matrix, float sx, float sy, float sz);
extern void debugLineObjectDisp(int type);
extern void lineObjectDispImmediatef(int type, Mtx *mtx, int prim, int iip, float sx, float sy,
                                     float sz, float r, float g, float b, float a, int billboard);
extern LineObj *lineObjectCreate(int type, int r, int g, int b, int a, int prim, int iip);
extern void lineObjectDelete(void *object);
extern void lineObjectInit(void);

#endif /* MANAGER_LINEOBJECT_H */
