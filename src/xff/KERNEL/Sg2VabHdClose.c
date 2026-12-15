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
} Vab;
extern Vab B_000E2200[];
extern int vab_check_alive(int id);
/* The fields are cleared with plain stores; their types put f14, f1C/f24 and f28 in
   separate alias sets, which lets sched1 reorder the stores like the Original. */
int Sg2VabHdClose(int id) {
    if (vab_check_alive(id) == 0) {
        return -1;
    }
    B_000E2200[id].f0 = 0;
    B_000E2200[id].f4 = 0;
    B_000E2200[id].f8 = 0;
    B_000E2200[id].fC = 0;
    B_000E2200[id].f10 = 0;
    B_000E2200[id].f14 = 0;
    B_000E2200[id].f18 = 0;
    B_000E2200[id].f1C = 0;
    B_000E2200[id].f20 = 0;
    B_000E2200[id].f24 = 0;
    B_000E2200[id].f28 = 0;
    return 0;
}
