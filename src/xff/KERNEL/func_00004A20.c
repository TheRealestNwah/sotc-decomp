#ifdef NONMATCHING
/* Parked at 17 differing words across 0x210 bytes, including the tail
 * labeled func_00004BF8. The allocation call setup and the registers
 * holding the client pointer and connection ID still differ. */
typedef struct {
    int cid;
    unsigned int *buf;
    char client[0x3C];
} NetConn;

typedef struct {
    int type;
    int local_port;
    char remote_addr[0x10];
    int remote_port;
    char pad1C[0x24];
} InetParam;

extern NetConn B_000508B0[];
extern char rootPtn[];
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);
extern int sscanf(const char *, const char *, ...);
extern void sceSifMInitRpc(int);
extern void *iosMallocAlign(void *, int, int);
extern int sceLibnetInitialize(void *, int, int, int);
extern int sceLibnetRegisterHandler(void *, unsigned int *);
extern int sceInetName2Address(void *, unsigned int *, int, void *, const char *, int, int);
extern int sceInetCreate(void *, unsigned int *, InetParam *);
extern int sceInetOpen(void *, unsigned int *, int, int);

static int func_00004A20(const char *host)
{
    unsigned int k;
    InetParam *param;
    char *nm;
    int cid;
    int i;
    char name[0x100];
    InetParam p;
    int slot;
    int off;
    unsigned int **buffer;
    NetConn *base;
    char *client;
    register unsigned int **buf __asm__("$16");

    for (i = 0; i < 10; i++) {
        if (B_000508B0[i].cid == -1) {
            slot = i;
            goto found;
        }
    }
    slot = -1;
found:
    /* The Original clears cid in the branch delay slot even on failure. */
    B_000508B0[slot].cid = 0;
    if (slot < 0)
        return -1;

    param = &p;
    memset(param, 0, sizeof(p));
    p.type = 1;
    p.local_port = -1;
    p.remote_port = -1;
    strcpy(name, host);
    nm = name;
    for (k = 0; k < strlen(nm); k++) {
        if (name[k] == ':') {
            name[k] = 0;
            sscanf(&name[k + 1], "%d", &p.remote_port);
            break;
        }
    }

    sceSifMInitRpc(0);
    /* Keep the field bases and the slot's word offset separate. */
    base = B_000508B0;
    __asm__("" : "+r"(base));
    client = base->client;
    buf = &base->buf;
    off = slot * (sizeof(NetConn) / 4);
    __asm__("" : "+r"(off));
    off *= 4;
    __asm__("" : "+r"(buf));

    buffer = (unsigned int **)(off + (char *)buf);
    *buffer = iosMallocAlign(rootPtn, 0x800, 0x40);
    sceLibnetInitialize(off + client, 0x800, 0x2000, 0x20);
    sceLibnetRegisterHandler(off + client, *buffer);
    sceInetName2Address(off + client, *buffer,
                        0, p.remote_addr, nm, -1, -1);
    /* A single iteration keeps the Original's saved-register allocation closer. */
    do {
        cid = sceInetCreate(off + client, *buffer, param);
    } while (0);
    __asm__("" : "+r"(client), "+r"(cid));
    if (sceInetOpen(off + client, *buffer, cid, -1) != 0)
        return -1;

    B_000508B0[slot].cid = cid;
    return slot;
}
#endif
