#ifndef KERNEL_SG2STADPCM_H
#define KERNEL_SG2STADPCM_H

typedef struct {
    unsigned char mode;
    char padding[3];
    unsigned int value04;
    unsigned int value08;
    unsigned int value0C;
    unsigned int value10;
    unsigned int value14;
} OpenParameters;

int Sg2StAdpcmOpen(OpenParameters *parameters);
int Sg2StAdpcmClose(int a);
int Sg2StAdpcmSetVolume(unsigned long id, unsigned int l, int r);
int Sg2StAdpcmSetPitch(unsigned long id, unsigned int pitch);
int Sg2StAdpcmPlay(unsigned long id);
int Sg2StAdpcmStop(unsigned long id);
int Sg2StAdpcmIopReadAdr(int channel);
int Sg2StAdpcmInit(void);
int Sg2StAdpcmQuit(void);

#endif /* KERNEL_SG2STADPCM_H */
