#ifndef KERNEL_SND_VAB_H
#define KERNEL_SND_VAB_H

#define NB_VAB 20

typedef struct {
    unsigned int flags;
    int id;
    int unk8;
    int header;
    int spu; /* address of the samples */
    int pad14[2];
} Vab;

Vab *sndVabCreate(void);
void sndVabDelete(Vab *vab);
void sndVabHDOpen(Vab *vab, int header, int unk8);
int sndVabHDClose(Vab *vab);
void sndBDOpen(Vab *vab, int (*read)(void), int req, int size, void (*idle)(void));
void sndBDClose(void);
void sndVabInit(void);

#endif /* KERNEL_SND_VAB_H */
