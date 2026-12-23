#ifndef MANAGER_PTCLMAN_H
#define MANAGER_PTCLMAN_H

/* MANAGER particle packet buffer (src/xff/MANAGER/ptclman.c): the GIF/VIF
 * packet that particle drawing appends to, in 16-byte quadwords. */

#include "common.h"

/* The camera data the particle microprogram reads, double-buffered per frame. */
typedef struct {
    float view[4][4];
    float m40[4][4];
    float m80[4][4];
    float mC0[4][4];
    float pos[4];
    float dir[4];
} ParticleCamera;

typedef struct {
    char *base; /* start of the packet */
    int count;  /* quadwords written so far */
    int type;
    char padC[0xC];
} PacketBuf;

void ptclmanBuildMatPacket(int mode, float u, float v);
void ptclmanBuildVtxPacket(void *dl, unsigned int n);
void ptclDisplayListPut(int n);
char *ptclDisplayListGet(int n);
void ptclmanBegin(void);
void ptclmanEnd(void);
void ptclmanBuildEnvPacket(s128 *a, int type, void *matrix, s128 *b, s128 *c);
int *ptclmanGet(void);
void ptclmanPut(int n);
void ptclmanFrameInit(void);

#endif
