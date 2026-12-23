/* ADPCM stream manager (its strings call it adpcmMgr): three stream slots, fed by Sg2ExStAdpcm. */
#ifndef MANAGER_ADPCM_MANAGER_H
#define MANAGER_ADPCM_MANAGER_H

#include "manager/sheetfile.h"

/* What _adpcmOpenReq is asked to play (0x38 bytes). */
typedef struct {
    int x00;
    int x04;
    int seg[12]; /* indices into the file sheet's data */
} AdpcmSeq;

/* Header of the file and sequence sheets. */
typedef struct {
    char x00[0xC];
    int count;
    void *data;
} AdpcmSheet;

typedef struct {
    char x00[0xC];
    int preload;
    int addr;
    int end;
} AdpcmData;

/* An entry of the file sheet (0x14 bytes). */
typedef struct {
    char x00[0x10];
    AdpcmData *data;
} AdpcmFile;

/* A queued piece of a file: read into IOP memory, then played. */
typedef struct AdpcmBuf {
    AdpcmFile *file;
    int base;
    int count;
    int addr;
    int tag;
    struct AdpcmBuf *next;
} AdpcmBuf;

typedef void (*AdpcmSeekFn)(unsigned int ch, int end, void *x04, int *seg, int user);

/* One stream slot. */
typedef struct {
    int active;
    AdpcmSeq seq;
    /* Flags, accessed as the doubleword at 0x38. */
    unsigned int start : 1; /* play as soon as ready */
    unsigned int playing : 1;
    unsigned int b34 : 1;
    unsigned int loading : 1;
    unsigned int ready : 1;
    unsigned int close : 1;
    unsigned int b38 : 1;
    unsigned int fade : 1;
    unsigned int b40 : 1;
    unsigned int cur : 5; /* index into seq.seg */
    unsigned int mode : 2; /* output mode */
    unsigned int rest : 16;
    int paused;
    int *done;
    unsigned int tick;
    float vol;
    float volStep;
    float lastMaster;
    float volTarget;
    float pitch;
    float pitchTarget;
    float pitchStep;
    float pan;
    float lastPan;
    int iopBuf; /* IOP addresses */
    int iopEnd;
    int spuAddr;
    AdpcmSeekFn seek;
    int user;
    AdpcmBuf bufs[20];
    AdpcmBuf *free;
    AdpcmBuf *queue;
    AdpcmBuf *tail;
    AdpcmBuf *list;
    AdpcmFile *file;
    int pos;
    int addr; /* next IOP address */
    char work[0x560 - 0x280]; /* Sg2ExStAdpcm's */
} __attribute__((aligned(8))) AdpcmSlot;

int _adpcmOpenReq(AdpcmSeq *seq, int start, AdpcmSeekFn seek, int user);
int adpcmOpenChkComplete(int ch);
void adpcmPlay(int ch, float volume);
void adpcmCloseReq(int ch, int *done);
void adpcmCloseFadeReq(int ch, int *done, float step);
void adpcmCloseFadeSetVol(int ch, float step);
int adpcmCloseChkComplete(int done);
void adpcmDeleteAdpcmSeq(int ch);
void adpcmSetVol(int ch, float volume, float step);
void adpcmSetPitch(int ch, float pitch, float step);
void adpcmSetPan(int ch, float pan);
void adpcmMgrInit(void);
void adpcmGamePause(int pause);
int adpcmLoadStsFile(SheetEvent *event, int unused, int size);
void createAdpcmTest(void);

#endif
