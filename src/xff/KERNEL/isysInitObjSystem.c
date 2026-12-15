typedef struct {
    char pad0[0xE];
    short next;
    char pad10[8];
} ObjSlot;

extern ObjSlot B_0006D640[];
extern int B_000BF6C0;
extern int B_000BF6C4;
extern int B_000BF6C8;
extern int B_000BF6CC;
extern void *memset(void *, int, unsigned int);
extern int iosCreateSema(int, int, int);

/* Writes its argument twice; with the per-iteration byte offset, loop.c combines the
   induction variables onto off as in the Original. */
#define OBJ_INDEX(x) ((x) ? (x) - B_0006D640 : 0)

void isysInitObjSystem(void) {
    ObjSlot *p;
    int i;
    int off;

    B_000BF6C8 = 0;
    B_000BF6C4 = 0;
    memset(B_0006D640, 0, 0x52080);
    for (i = 0; i < 0x36AF; i++) {
        off = i * sizeof(ObjSlot);
        p = (ObjSlot *)((char *)B_0006D640 + off);
        p->next = OBJ_INDEX((ObjSlot *)((char *)&B_0006D640[1] + off));
    }
    *(ObjSlot **)&B_000BF6C0 = &B_0006D640[1];
    B_000BF6CC = iosCreateSema(1, 1, 0);
}
