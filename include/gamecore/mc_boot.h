#ifndef GAMECORE_MC_BOOT_H
#define GAMECORE_MC_BOOT_H

typedef struct {
    char pad[0x18];
    char name[0x20];
} McDirEnt;

typedef struct {
    char pad0[0xC];
    int valid;
    char pad10[0x24];
    int stat;
    char pad38[8];
    long long time;
} McSaveHead;

typedef struct {
    int kind;
    char pad4[0x3C];
    McSaveHead head;
    char pad88[0x6C8 - 0x88];
} McMainInfo;

extern int D_0017A97C;
extern int D_0017A980;
extern int D_0017A984;
extern int B_0018A4D8;
extern int B_0018A4DC;

void st_mcBootChk(int *done);

#endif /* GAMECORE_MC_BOOT_H */
