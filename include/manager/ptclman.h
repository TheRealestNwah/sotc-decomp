#ifndef MANAGER_PTCLMAN_H
#define MANAGER_PTCLMAN_H

/* MANAGER particle packet buffer (src/xff/MANAGER/ptclman.c): the GIF/VIF
 * packet that particle drawing appends to, in 16-byte quadwords. */

typedef int s128 __attribute__((mode(TI)));

typedef struct PacketBuf {
    char *base; /* start of the packet */
    int count;  /* quadwords written so far */
    int type;
} PacketBuf;

extern PacketBuf B_001487A8;

void ptclmanEnd(void);
void ptclmanBuildEnvPacket(s128 *a, int type, int matrix, s128 *b, s128 *c);
int *ptclmanGet(void);
void ptclmanPut(int n);

#endif
