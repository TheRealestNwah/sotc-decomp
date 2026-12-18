#ifndef MANAGER_LIGHTOBJ_H
#define MANAGER_LIGHTOBJ_H

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct {
    char prefix[0x7C];
    int kind;
    Vec4 first;
    Vec4 second;
    float param0;
    float param1;
} LightDefinition;

unsigned char *CreateLightObj(void *heap, int extra, LightDefinition *definition);
char *GetLightClass(unsigned char *p);
unsigned char *CreateAmbientLightObj(void *heap, int extra, int *col);
int InitLightObj(unsigned char *object, LightDefinition *definition);
char *GetAmbientLightClass(unsigned char *p);

#endif /* MANAGER_LIGHTOBJ_H */
