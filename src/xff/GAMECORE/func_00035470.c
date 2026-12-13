typedef struct {
    char pad[0x18];
    char name[0x20];
} McDirEnt;

extern int mcGetInfo(int, int);
extern int mcReqGetDir(int, int, const char *, int, int, McDirEnt *, int *);
extern int strcmp(const char *, const char *);
extern void gstatBootMcSetExistIcoData(int);

static void func_00035470(int mask) {
    char *names[6] = {
        "BISCPS-11003ico", "BASCUS-97113ico", "BESCES-50760ico",
        "BISCPS-56001ico", "BISCPS-55001ico", "BISCCS-40005ico",
    };
    McDirEnt dir[5];
    int count;
    int found;
    int port;
    int off;
    int i;
    char *nm;
    unsigned int j;

    found = 0;
    for (port = 0; mask > 0; mask >>= 1, port++) {
        if (mcGetInfo(port, 0) != 0) {
            continue;
        }
        off = 0;
        if (mask & 1) {
            do {
                if (mcReqGetDir(port, 0, "/*ico", off, 5, dir, &count) != 0) {
                    goto next;
                }
                i = 0;
                if (i < count) {
                    nm = dir[0].name;
                    do {
                        for (j = 0; j < 6; j++) {
                            if (strcmp(names[j], nm) == 0) {
                                found = 1;
                                goto end;
                            }
                        }
                        nm += sizeof(McDirEnt);
                    } while (++i < count);
                }
                off += count;
            } while (count == 5);
        }
    next:;
    }
end:
    gstatBootMcSetExistIcoData(found);
}

typedef struct { long d[14]; } OmakeStat;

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

extern int mcGetMainDataInfo(int, int, void *);
extern int mcLoadOptionData(int, int);
extern void mcReqSetWaitFunc(void (*)(void));
extern void scrRun(void);
extern void scrRunM(int);
extern void gstatBootMcSetExistNicoData(int, int);
extern void gstatBootMcSetLastSaveOmakeStat(OmakeStat *);

extern int D_0017A97C;
extern int D_0017A980;
extern int D_0017A984;
extern int D_0017A988;
extern int B_0018A4D8;
extern int B_0018A4DC;
extern McMainInfo B_00189E10;
extern int opflowMcBootLoadedOptionData;

void st_mcBootChk(int *done)
{
    int found;
    int stat;
    long long time;
    int mask;
    int slot;
    int res;
    int port;
    int i;
    int r;
    int m;
    int cur;
    int ret;

    mcReqSetWaitFunc(scrRun);
    while (D_0017A984 == 0)
        scrRun();
retry:
    D_0017A980 = -1;
    B_0018A4D8 = 1;
    D_0017A97C = 0;
top:
    do {
        found = 0;
        D_0017A97C = 0;
        mask = 0;
        stat = 0;
        slot = 0;
        res = 0;
        for (i = 0; i < 2; i++) {
            do
                r = mcGetInfo(i, 0);
            while (r == 2);
            if (r != 1)
                mask |= 1 << i;
            if (res == 0 && (r == 3 || r == 5))
                res = 1;
        }
        port = 0;
        if (mask != 0) {
            m = mask;
            found = 0;
            stat = 0;
            for (; m > 0; m >>= 1, port++) {
                McMainInfo *p;

                if (!(m & 1))
                    continue;
                p = &B_00189E10;
                ret = mcGetMainDataInfo(port, 0, p);
                if (ret == 0) {
                    if (p->kind == 1) {
                        McSaveHead *h = &p->head;

                        res = 1;
                        if (h->valid == 1 && (found == 0 || time < h->time)) {
                            stat = h->stat;
                            slot = port;
                            time = h->time;
                            found = 1;
                            gstatBootMcSetLastSaveOmakeStat((OmakeStat *)((char *)p + 0x58));
                        }
                    } else if (res != 1) {
                        res = 3;
                        D_0017A980 = port;
                    }
                } else if (ret == 3 || ret == 5 || ret == 4) {
                    res = 1;
                }
            }
            if (found != 0 && D_0017A988 != 0) {
                res = 4;
                D_0017A97C = res;
                res = 0;
                B_0018A4DC = slot;
                r = mcLoadOptionData(slot, 0);
                D_0017A97C = 0;
                if (r != 0)
                    goto retry;
                D_0017A988 = 0;
                opflowMcBootLoadedOptionData = 1;
            }
        } else {
            res = 2;
            D_0017A980 = 0;
        }
        D_0017A97C = res;
        if (res != 0) {
            if (B_0018A4D8 != 0) {
            again:
                if (mask != 0) {
                    cur = 0;
                    for (i = 0; i < 2; i++) {
                        r = mcGetInfo(i, 0);
                        if (r != 1) {
                            cur |= 1 << i;
                            if ((unsigned int)r - 2U < 2 || r == 5) {
                                D_0017A97C = 0;
                                scrRunM(10);
                            }
                        }
                    }
                    if (cur != mask) {
                        D_0017A97C = 0;
                        scrRunM(10);
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mcGetInfo(i, 0) != 1) {
                            D_0017A97C = 0;
                            scrRunM(10);
                        }
                    }
                }
                if (D_0017A97C != 0 && B_0018A4D8 != 0)
                    goto again;
            }
        }
    } while (B_0018A4D8 != 0);
    func_00035470(mask);
    gstatBootMcSetExistNicoData(found, stat);
    if (B_0018A4D8 != 0)
        goto top;
    *done = 1;
}
