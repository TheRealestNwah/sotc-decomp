#ifdef NONMATCHING
/* 51 diffs (105 words, frame 0x1C0 like the Original). Builds a 0xC0-byte creation record (SeqCreate layout like CreateScriptAnimationSequence) in a local, copies it to the outgoing by-value arg slot at sp+0 and calls CreateScriptAnimationObj(a3, 0, rec). Args 5..9 are t0 (ptr, first word copied), t1, t2 (info block, float at 0x18), t3, and the 9th on the stack. Info fields read into locals first (l9 = f0 declared before l4, found by the permuter), and the f2, 0x16 and a2 stores placed last, reproduce the Original's saved-register set. Remaining differences are scheduling only: the Original loads info 0x28, 0x18 and 0x24 after the first batch of stores and stores the zero fields in field order, while ours hoists those loads into the first batch. */
typedef struct {
    int w[0x30];
} __attribute__((aligned(16))) SeqCreate;

typedef struct {
    int f0, f1, f2, f3, f4, f5;
    float f6;
    int f7, f8, f9, f10, f11, f12, f13;
} Info;

extern void *CreateScriptAnimationObj(int, int, SeqCreate);

void *initScriptAnimationObj(int a0, int a1, int a2, int a3, int *t0, int t1, Info *t2, int t3, int t4)
{
    SeqCreate arg;
    SeqCreate c;
    int l0 = *t0, l1 = t2->f13 | 7, l2 = t2->f3, l3 = t2->f11, l9 = t2->f0, l4 = t2->f5, l5 = t2->f8, l6 = t2->f1, l7 = t2->f2, l8 = t2->f4;
    c.w[0xd] = l2;
    c.w[0xe] = l3;
    c.w[0xf] = l1;
    c.w[0x0] = l0;
    c.w[0x9] = l5;
    c.w[0xa] = l9;
    c.w[0xb] = l6;
    c.w[0x10] = l8;
    c.w[0x1] = 1;
    c.w[0x2] = 0;
    c.w[0x3] = 0;
    c.w[0x4] = 0;
    c.w[0x5] = 0;
    c.w[0x6] = 0;
    c.w[0x7] = 0;
    c.w[0x8] = 0;
    c.w[0x11] = 0;
    c.w[0x12] = 0;
    c.w[0x13] = l4;
    *(float *)&c.w[0x14] = t2->f6;
    c.w[0x15] = t2->f9;
    c.w[0x1d] = t2->f10;
    c.w[0x17] = 0;
    c.w[0x18] = 0;
    c.w[0x19] = 0;
    c.w[0x1a] = 0;
    c.w[0x1b] = 0;
    c.w[0x1c] = 0;
    c.w[0x1e] = 0;
    c.w[0x21] = 0x1000;
    c.w[0x22] = t3;
    c.w[0x24] = t4;
    c.w[0x29] = a0;
    c.w[0x2a] = a1;
    c.w[0x2b] = (int)t0;
    c.w[0x2e] = t1;
    c.w[0x2f] = 1;
    c.w[0x20] = 0;
    c.w[0x23] = 0;
    c.w[0x25] = 0;
    c.w[0x26] = 0;
    c.w[0x27] = 0;
    c.w[0x28] = 0;
    c.w[0x2c] = 1;
    c.w[0x2d] = 0;
    c.w[0xc] = l7;
    c.w[0x16] = 0;
    c.w[0x1f] = a2;
    arg = c;
    return CreateScriptAnimationObj(a3, 0, arg);
}
#endif
