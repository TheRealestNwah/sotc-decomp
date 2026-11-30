/* Sg2SlotInit: clears the slot globals and the 48 voice slots, then
 * registers Sg2SlotTickProc as tick handler 3. */
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    int f78;
    int f7C;
    int f80;
    void * f84;
    void * f88;
    void * f8C;
    int f90;
    int f94;
    int f98;
    void * f9C;
    void * fA0;
    void * fA4;
    int fA8;
    int fAC;
    float fB0;
    int fB4;
    int fB8;
    float fBC;
    int fC0;
    int fC4;
    float fC8;
    int fCC;
    int fD0;
    int fD4;
    float fD8;
    float fDC;
} Slot;

extern Slot B_000DE370[];
extern int B_000DE330[2];
extern int B_000DE338[2];
extern int B_000DE340[2];
extern int B_000DE348[2];
extern int B_000DE350[2];
extern int B_000DE358[2];
extern int B_000DE360;
extern int B_000DE364;
extern int B_000DE368;
extern int B_000DE36C;
extern char D_000414A0[];
extern void Sg2SlotTickProc(void);
extern int Sg2CtrlEntryTickProcById(int, void (*)(void));

int Sg2SlotInit(void)
{
    int i;

    B_000DE360 = 0;
    B_000DE364 = 0;
    B_000DE368 = 2;
    B_000DE36C = 1;
    B_000DE350[0] = B_000DE350[1] = 0;
    B_000DE340[0] = B_000DE340[1] = 0;
    B_000DE358[0] = B_000DE358[1] = -1;
    B_000DE348[0] = B_000DE348[1] = -1;
    B_000DE330[0] = B_000DE330[1] = 0;
    B_000DE338[0] = B_000DE338[1] = 0xFFFFFF;
    for (i = 0; i < 48; i++) {
        B_000DE370[i].f00 = 0;
        B_000DE370[i].f04 = B_000DE370[i].f08 = 0;
        B_000DE370[i].f20 = 0;
        B_000DE370[i].f18 = B_000DE370[i].f1C = -1;
        B_000DE370[i].f38 = B_000DE370[i].f3C = 127;
        B_000DE370[i].f40 = B_000DE370[i].f44 = 127;
        B_000DE370[i].f4C = B_000DE370[i].f50 = 0x40;
        B_000DE370[i].f48 = B_000DE370[i].f54 = -1;
        B_000DE370[i].f34 = B_000DE370[i].f70 = 0x1000;
        B_000DE370[i].f30 = 0;
        B_000DE370[i].f94 = 0;
        B_000DE370[i].f58 = 0;
        B_000DE370[i].f5C = 0x40;
        B_000DE370[i].f74 = B_000DE370[i].f76 = 1;
        B_000DE370[i].f84 = B_000DE370[i].f88 = D_000414A0;
        B_000DE370[i].f8C = D_000414A0 + 0x3C;
        B_000DE370[i].f78 = 0;
        B_000DE370[i].f9C = B_000DE370[i].fA0 = D_000414A0;
        B_000DE370[i].fA4 = D_000414A0 + 0x3C;
        B_000DE370[i].f90 = B_000DE370[i].f94 = 0;
        B_000DE370[i].f68 = B_000DE370[i].f6C = -1;
        B_000DE370[i].fCC = B_000DE370[i].fD0 = B_000DE370[i].fD4 = -1;
        B_000DE370[i].fB0 = B_000DE370[i].fC8 = B_000DE370[i].fBC = B_000DE370[i].fD8 = B_000DE370[i].fDC = 0.0f;
    }
    Sg2CtrlEntryTickProcById(3, Sg2SlotTickProc);
    return 0;
}
