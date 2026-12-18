#ifndef MANAGER_LWSDEMO_ORIENT_H
#define MANAGER_LWSDEMO_ORIENT_H

typedef int s128 __attribute__((mode(TI)));
typedef struct { s128 q; } Q;
typedef struct DemoOrient {
    char pad0[4];
    float f4;
} DemoOrient;
typedef struct {
    Q q;
    int pad;
    DemoOrient *cur;
} OrientList;
typedef struct { char pad[0x90]; int b0; int b4; } OrientSub;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
typedef struct { char pad0[8]; int node; } Elem;
typedef struct {
    void *res;
    void *parent;
    void *a8;
    void *aC;
    void *a10;
    int a14;
    void *a18;
    int a1C;
    int a20;
    int a24;
    int a28;
} SeqParam;

int InitAmbientLightObj(unsigned char *o, int *v);
void ExecLwsDemoOrientManagerObj(char *obj, float a, float dt);
void InitLwsDemoOrientManagerObj(char *obj, int *script);
void *CreateLwsDemoOrientManagerObj(void *heap, int extra, int *script);
void SetLwoDemoOrientManagerObjCutFinishFlag(void *arg0, int arg1);
void FlushLwsDemoOrientManagerObj(void *object);

#endif /* MANAGER_LWSDEMO_ORIENT_H */
