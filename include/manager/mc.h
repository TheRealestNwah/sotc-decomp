/* Memory card manager: the save file's layout and the requests to its thread. */
#ifndef MANAGER_MC_H
#define MANAGER_MC_H

#include "port.h"

/* A directory entry as iosMcGetDir returns it. */
typedef struct {
    char created[8];
    char modified[8];
    int size;
    unsigned short attr;
    unsigned short reserve1;
    unsigned char name[32];
} McDirEntry;

/* The game's own part of a save slot header. */
typedef struct {
    EE_LONG flags; /* 0x200: game cleared, 0x400 and 0x800: time attacks completed */
    char pad8[0x14];
    int clearCount;
    char pad20[8];
    EE_LONG id; /* identifies the save that was loaded or written last */
    char pad30[0x40];
} McHeader;

typedef struct {
    char magic[10] __attribute__((aligned(8)));
    int used;
    int index;
    McHeader header;
    char magic2[10] __attribute__((aligned(8)));
} McSaveSlot;

/* What a card check returns: its state, the save file's directory entry and the slot headers. */
typedef struct {
    int state; /* 1: usable, 2: not enough space */
    McDirEntry entry;
    int pad3C;
    McSaveSlot system; /* its index is the last slot written */
    McSaveSlot slot[10];
} McSaveData;

/* The part of the save file that mcRead and mcWrite work through. */
typedef struct {
    char name[0x20];
    int port;
    int slot;
    int reserved;
    int offset;
    int used;
} McFile;

typedef struct {
    int (*save)(McFile *);
    int (*load)(McFile *);
} McStep;

/* A data file that is copied next to the save file. */
typedef struct {
    int file;
    char *name;
} McFileEntry;

/* A request to the memory card thread; busy holds the request's number until it is done. */
typedef struct {
    int busy;
    int port;
    int slot;
    const char *name;
    McHeader *header;
    int index;
    int size; /* also a directory mode or a file offset */
    int length;
    McDirEntry *list;
    int *count; /* also a buffer */
    McSaveData *data;
    int result;
} McReq;

typedef void (*McWaitFunction)(void);

extern int mcMainNeedCluster;

int mcWrite(McFile *file, void *buf, int size);
int mcRead(McFile *file, void *buf, int size);
void mcReqSetWaitFunc(McWaitFunction wait);
int mcGetInfo(int port, int slot);
int mcGetMainDataInfo(int port, int slot, McSaveData *data);
int mcSaveGameData(int port, int slot, int index, McHeader *header, McSaveData *data);
int mcLoadGameData(int port, int slot, int index, McSaveData *data);
int mcDeleteGameData(int port, int slot, int index, McSaveData *data);
int mcLoadOptionData(int port, int slot);
int mcFormat(int port, int slot);
int mcUnformat(int port, int slot);
float mcGetProcessPer(void);
int mcDirectFileCreate(int port, int slot, const char *name, int *size);
int mcDirectFileDelete(int port, int slot, const char *name);
int mcDirectFileWrite(int port, int slot, const char *name, int offset, void *buf, int length);
int mcDirectFileRead(int port, int slot, const char *name, int offset, void *buf, int length);
int mcReqGetDir(int port, int slot, const char *name, int mode, int max, McDirEntry *list, int *count);
int mcGetLastSaveGameDataIndex(McSaveData *data);
int mcGetGameClearFlag(void);
void mcSetGameClearFlag(void);
void mcGetCompleteTimeAttack(int *normal, int *hard);
void mcSetCompleteTimeAttack(int normal, int hard);
void initMcManager(McFileEntry *list, McStep *systemSteps, McStep *slotSteps);
int mcReqSync(McReq *req);

#endif
