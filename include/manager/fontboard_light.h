#ifndef MANAGER_FONTBOARD_LIGHT_H
#define MANAGER_FONTBOARD_LIGHT_H

typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec;
typedef struct { float x, y, z, w; } Vec4;
typedef union { int i; float f; } IF;
typedef struct LightParam {
    char pad0[0x34];
    float amb;
    IF col0;
    float d0[3];
    float p0[3];
    IF col1;
    float d1[3];
    float p1[3];
    IF col2;
    float d2[3];
    float p2[3];
    IF col3;
    float d3[3];
} LightParam;
typedef struct {
    char pad0[0xC];
    unsigned char (*colors)[4];
} AmbPal;
typedef struct {
    char pad0[0xC];
    AmbPal *pal;
    char pad10[4];
    int offset;
    char pad18[4];
    union {
        unsigned int flags;
        struct {
            unsigned short lo;
            unsigned short w : 4;
            unsigned short rest : 12;
        } b;
    } f;
} AmbGrid;
typedef struct {
    char pad0[0x20];
    AmbGrid *grid;
} AmbRes;
typedef struct {
    AmbRes *res;
    int x;
    int z;
} AmbLight;

void *getFontBoard(void);
void setLightParam(LightParam *p);
void setLight(void *colorMat, void *normalMat);
int getAmbientColorC(float *col, float *pos);
void *getSpecularity(void);
void setSpecularity(float fparg0);
int getAmbientColor(float *c, float *pos);
void *lightsw0(void);
void *getlc0_r(void);
void *getlc0_g(void);
void *getlc0_b(void);
void *getlv0_h(void);
void *getlv0_p(void);
void *getlv0_b(void);
void *lightsw1(void);
void *getlc1_r(void);
void *getlc1_g(void);
void *getlc1_b(void);
void *getlv1_h(void);
void *getlv1_p(void);
void *getlv1_b(void);
void *lightsw2(void);
void *getlc2_r(void);
void *getlc2_g(void);
void *getlc2_b(void);
void *getlv2_h(void);
void *getlv2_p(void);
void *getlv2_b(void);
void *lightsw3(void);
void *getamb_r(void);
void *getamb_g(void);
void *getamb_b(void);
void setLightParamDefault(void);
void rotLightVector(int index, float *angle);

#endif /* MANAGER_FONTBOARD_LIGHT_H */
