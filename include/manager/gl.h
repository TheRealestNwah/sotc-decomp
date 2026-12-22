#ifndef MANAGER_GL_H
#define MANAGER_GL_H

#include "common.h"

/* The GL-style immediate mode layer of MANAGER (src/xff/MANAGER/gl.c). */

typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) Matrix;

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

/* One buffered vertex: clip space position, model space position, texture coordinates, color. */
typedef union {
    struct {
        s128 view;
        s128 pos;
        s128 st;
        s128 color;
    } q;
    struct {
        float view[4];
        float pos[4];
        float st[4];
        float color[4];
    } f;
} GlVertex;

#define GL_MAX_VERTICES 256

/* A line or polygon while it is clipped, one array per vertex attribute. */
typedef struct {
    float p[24][4] __attribute__((aligned(16)));
    s128 pos[48];
    s128 st[24];
    s128 color[24];
    int n;
} GlPrim;

typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs1 : 60;
} GifTag;

typedef struct {
    unsigned long dma;
    unsigned int vif0;
    unsigned int vif1;
    union {
        u128 q;
        unsigned long raw;
        GifTag bits;
    } giftag;
} GlTag;

typedef struct {
    char *camera;       /* the current camera context */
    unsigned long *pkt; /* write position in the GS packet, 0 outside glBegin/glEnd */
    GlTag *tag;         /* the packet's DMA tag and GIF tag */
    int mode;           /* glBegin mode */
    int prim;           /* GS primitive type */
    int gouraud;
    int texture;
    int blend;
    int lineSmooth;
    int polygonSmooth;
    int fogEnable;
    int uv; /* 0: ST coordinates, 1: UV coordinates */
    int context2;
    int zTest;
    int zWrite;
    char pad3C[0x5C - 0x3C];
    int persp;
    unsigned int fog;
    char pad64[0x80 - 0x64];
    float normal[4] __attribute__((aligned(16)));
    Vec4 color;
    float s;
    float t;
    float r;
    int q;
    char padB0[0x130 - 0xB0];
    Matrix lightVector;
    Matrix lightColor;
    union {
        unsigned long all;
        struct {
            unsigned long normalSet : 1;
            unsigned long lighting : 1;
            unsigned long f2 : 1;
            unsigned long transform : 1;
            unsigned long fanClipped : 1;
        } bits;
        struct {
            int lo;
            int kick; /* vertices left that must not draw */
        } w;
    } flags;
    int f1B8;
    char pad1BC[0x1F0 - 0x1BC];
    GlVertex v[GL_MAX_VERTICES];
    int n;
    float zScale;
    char clipped[0x108]; /* set for a vertex whose primitive needs clipping */
    GlPrim work[2];
    int suspended;
} GlState;

int glBeginWithDlLayerNo(int mode, int layer);
void glEnd(void);
void glBlendFunc(int sfactor, int dfactor);
void glBlendFuncParticle(int mode);
void glRotatef(int angle, float x, float y, float z);
void glReset(void);
void glEnable(int cap);
void glDisable(int cap);
void glMatrixMode(void);
void glBegin(int mode);
void glNormal3f(float x, float y, float z);
void glNormal3fv(float *v);
void glNormal4f(float x, float y, float z, float w);
void glNormal4fv(float *v);
void glColor3f(float r, float g, float b);
void glColor3fv(float *c);
void glColor4f(float r, float g, float b, float a);
void glColor4fv(float *c);
void glTexCoord2f(float s, float t);
void glTexCoord2fv(float *v);
void glVertex2f(float x, float y);
void glVertex2fv(float *v);
void glVertex3f(float x, float y, float z);
void glVertex3fv(float *v);
void glVertex4f(float x, float y, float z, float w);
void glVertex4fv(float *v);
void glGetColor(Vec4 *c);
int glGetZTest(void);
void glLoadIdentity(void);
void glLoadMatrixf(void *m);
void glGetMatrixf(void *m);
void glPushMatrix(void);
void glPopMatrix(void);
void glTranslatef(float x, float y, float z);
void glScalef(float x, float y, float z);
void glRotatex(float angle);
void glRotatey(float angle);
void glRotatez(float angle);
void glZOffset(float offset);
void glSetReg(long reg, long data);
void glGetCurrentMatrix(void *m);
void glLightVector(float *v, int light);
void glSetLightVector(void *m);
void glSetLightColor(void *m);
void gluSetWrapMode(int wrapS, int wrapT);
void *iosgluGetCameraContext(void);
float glSetFogFactor(float *position);
void glSetFogFactorDirect(int fog);
void gluGetLookAtPosition(Vec4 *out, float s);
void iosgluGetViewCoordPosition(float *out, float *v);
void gluGetCameraSpaceXYZ(Vec4 *right, Vec4 *up, Vec4 *forward);
void gluUpdateCameraContext(void *camera);
float gluGetBrightness(void *color);
int glGetLineSmooth(void);

#endif /* MANAGER_GL_H */
