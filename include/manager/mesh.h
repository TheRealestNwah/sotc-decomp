#ifndef MANAGER_MESH_H
#define MANAGER_MESH_H

#include "port.h"

typedef struct {
    char *buf[2]; /* the two packet buffers */
    int count;
    int nodes;
    int cur; /* buffer meshDisp sends; meshFlip toggles it */
    int qwc;
    int nloop;
    int pad1C[5];
    char name[1];
} MeshClass;
typedef struct {
    unsigned EE_LONG dmaTag;
    unsigned int vifCycle;
    unsigned int vifUnpack;
    float matrix[16];
    unsigned int command;
    unsigned int padding[3];
} MatrixPacket;
typedef struct {
    unsigned EE_LONG dmaTag;
    unsigned int vifCycle;
    unsigned int vifUnpack;
    float matrix[2][16];
    unsigned int command;
    unsigned int padding[3];
} LightMatrixPacket;
typedef struct {
    MatrixPacket packet[2];
    unsigned char *mesh;
    unsigned int padding[3];
} MeshInstance;

unsigned char *meshCreate(void *heap, int count, int nodes, int flag, int mode);
MeshClass *GetMeshClass(unsigned char *p);
void meshTransMatrix(void *matrix);
void meshTransLightMatrix(void *first, void *second);
void meshDisp(unsigned char *p);
void meshFlip(unsigned char *p);
void meshInstanceFree(int object);
MeshInstance *meshCreateInstanceCopy(void *heap, unsigned char *mesh);
int meshGetWorkSize(int count, int nodes);
void meshObjectFree(void *object);
unsigned char *CreateMeshObj(void *heap, int a, void *b);

#endif /* MANAGER_MESH_H */
