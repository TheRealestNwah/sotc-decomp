typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
} Vab;

extern Vab B_000E2200[];
extern int vab_check_alive(int id);

#ifdef NONMATCHING
/* Parked: 13 words differ. One chained "= 0" assignment gives the Original's
   field address computations (19 before); four address registers and the
   store order still differ. Sweep-style reorders and a 30-minute permuter
   run found nothing valid better. */
int Sg2VabHdClose(int id)
{
    if (vab_check_alive(id) == 0) {
        return -1;
    }
    B_000E2200[id].f0 = B_000E2200[id].f4 = B_000E2200[id].f8 = B_000E2200[id].fC =
        B_000E2200[id].f10 = B_000E2200[id].f14 = B_000E2200[id].f18 = B_000E2200[id].f1C =
        B_000E2200[id].f20 = B_000E2200[id].f24 = B_000E2200[id].f28 = 0;
    return 0;
}
#endif
