/* Parked: 2 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 119 without; was 21). Case 6 uses a local McReq *r = &B_0014CAD0 and size = 0x400 set before strcpy, which also drops the old park's unreachable read through an uninitialized pointer. Remaining: hi(&B_0014CAD0) and hi(RO_0011AAB8) hoisted into swapped $s7/$fp. */
#ifdef NONMATCHING
typedef struct McStep {
    int arg;
    int (*fn)(void *);
} McStep;

typedef struct McReq {
    char name[0x20];
    int port;
    int slot;
    int unk28;
    int size;
    int unk30;
} McReq;

typedef struct McMsg {
    int type;
    int port;
    int slot;
    int name;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int result;
} McMsg;

extern McStep *B_0014DB38;
extern McReq B_0014CAD0;
extern char B_0014DB10[];
extern char RO_0011AA90[];
extern char RO_0011AAB8[];
extern char RO_0011AAE8[];
extern void iosRecvMsg(void *, void *, int);
extern int iosMcGetInfo(int, int, void *);
extern int iosMcChDir(int, int, char *);
extern int iosMcFormat(int, int);
extern int iosMcUnformat(int, int);
extern int iosMcGetDir(int, int, int, int, int, int, int);
extern int iosMcDeleteFile(int, int, int);
extern int iosMcWriteFile(int, int, int, int, int, int);
extern int iosMcReadFile(int, int, int, int, int, int);
extern void LoaderSysPrintf(const char *, ...);
extern char *strcpy(char *, const char *);
extern void func_000CCCF0(McMsg *);
extern void func_000CD2B8(McMsg *);
extern void func_000CDAA8(McMsg *);
extern void func_000CDC38(McMsg *);
extern void func_000CDD98(McMsg *);

void mcManager(void)
{
    McMsg *msg;
    int info;
    for (;;) {
        McMsg *req;
        iosRecvMsg(B_0014DB10, &msg, 1);
        req = msg;
        switch (req->type) {
        case 1:
            msg->result = iosMcGetInfo(req->port, req->slot, &info);
            break;
        case 2:
            func_000CCCF0(req);
            break;
        case 3:
            func_000CD2B8(req);
            break;
        case 4:
            func_000CDAA8(req);
            break;
        case 5:
            func_000CDC38(req);
            break;
        case 6: {
            int port = req->port;
            int slot = req->slot;
            McReq *r;
            int size;
            McStep *s;
            if ((req->result = iosMcChDir(port, slot, RO_0011AA90)) != 0)
                break;
            r = &B_0014CAD0;
            size = 0x400;
            r->port = port;
            r->slot = slot;
            strcpy(r->name, RO_0011AAB8);
            r->unk28 = size;
            r->size = size;
            r->unk30 = 0;
            for (s = B_0014DB38; s->fn != 0; s++) {
                if ((req->result = s->fn(r)) != 0)
                    goto done;
            }
            req->result = 0;
            break;
        }
        case 7:
            req->result = iosMcFormat(req->port, req->slot);
            break;
        case 8:
            req->result = iosMcUnformat(req->port, req->slot);
            break;
        case 10:
            msg->result = iosMcGetDir(req->port, req->slot, req->name, req->unk18, req->unk1C, req->unk20, req->unk24);
            break;
        case 11:
            func_000CDD98(req);
            break;
        case 12:
            req->result = iosMcDeleteFile(req->port, req->slot, req->name);
            break;
        case 14:
            req->result = iosMcWriteFile(req->port, req->slot, req->name, req->unk24, req->unk18, req->unk1C);
            break;
        case 13:
            req->result = iosMcReadFile(req->port, req->slot, req->name, req->unk24, req->unk18, req->unk1C);
            break;
        default:
            LoaderSysPrintf(RO_0011AAE8, msg->type);
            break;
        }
    done:
        msg->type = 0;
    }
}
#endif
