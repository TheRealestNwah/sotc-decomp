#ifndef KERNEL_SG2VAB_H
#define KERNEL_SG2VAB_H

/* KERNEL Sg2 VAB banks (src/xff/KERNEL/sg2vab.c): the eight-entry bank table
 * B_000E2200, 0x2C bytes per bank, and the VAB header each bank points to. */

typedef struct {
    int unknown00;
    int bdSize;
    int unknown08;
    int magic;
    int offset[6];
    char unknown28[8];
    int chunk[6]; /* 0 prog, 3 seseq, 5 seprog */
    char unknown48[0x34];
    int unknown7C;
} VabHeader;

typedef struct {
    int alive;
    int hd;
    int unknown08;
    int info; /* also the BD address */
    int unknown10;
    VabHeader *header;
    int progCount; /* also the velocity table size */
    unsigned short *progTable; /* also the velocity table */
    int splitCount; /* also the LFO rate */
    unsigned short *splitChunk; /* also the LFO depth */
    unsigned short *splitTable; /* also the LFO table */
} Vab;

/* Views of the same table: the velocity and LFO getters read it as two
 * nested records (which changes how gcc splits the field offsets), and
 * Sg2VabHdClose clears it through fields whose types put the pointer and
 * float stores in their own alias sets, so sched1 orders them as in the
 * Original. */
typedef struct {
    int pad[2];
    int size;
    unsigned char *table;
} VabVelTbl;

typedef struct {
    int rate;
    int depth;
    int table;
} VabLfoTbl;

typedef struct {
    char pad[0x10];
    VabVelTbl vel;
    VabLfoTbl lfo;
} VabTblView;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int *f14;
    int f18;
    void *f1C;
    int f20;
    void *f24;
    float f28;
} VabClearView;

extern Vab B_000E2200[];
extern VabTblView vabTbl[] asm("B_000E2200");
extern VabClearView vabClear[] asm("B_000E2200");
extern unsigned char B_000E2210[]; /* B_000E2200[0].unknown10 */

int get_vabid(void);
int vab_check_alive(int i);
int vab_get_info(int i, int *info, int *alive);
void *vab_get_seseq(int bank, unsigned int program, unsigned int sequence);
void *vab_get_seprogchunk(int i, unsigned int prog);
void *vab_get_progchunk(int i, unsigned int prog);
char *vab_get_splitchunk(char *p);
unsigned char *vab_get_veltbl(int i, int *size);
int vab_get_lfotbl_param(int i, int *rate, int *depth);
int vab_set_semastervol(int arg0, int arg1);
int vab_get_semastervol(int id);
int Sg2VabHdOpen(void *hd);
int Sg2VabGetBdSize(int id);
int Sg2VabBdOpen(int id, int bd);
int Sg2VabClose(int arg0);
int Sg2VabHdClose(int id);
int Sg2VabInit(int reserved);

#endif
