#ifndef KERNEL_SOUND_H
#define KERNEL_SOUND_H

typedef void (*SoundTickCallback)(void);

int initSound(void);
void tickProcSound(int muted);
void addAdpcmTickProcFunc(SoundTickCallback callback);
void setPcmTickProcFunc(SoundTickCallback callback);
int soundGetTickProcCnt(void);
void soundSetRevMode(int clear, int mode);
int soundGetRevMode(void);
int getSlotInfo(int a, int b, int c, int d);
int setSoundMode(int m);
int getSoundMode(void);

#endif /* KERNEL_SOUND_H */
