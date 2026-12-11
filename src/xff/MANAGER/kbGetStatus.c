typedef struct {
    unsigned int on : 1;
    unsigned int press : 1;
    unsigned int release : 1;
    unsigned int repeat : 1;
    int pad[2];
} KeyState;

typedef struct {
    KeyState key0[256];
    int count0;
    KeyState key1[256];
    KeyState key2[256];
    int count1;
    int count2;
} KbWork;

extern KbWork B_0014A6C0;


/* Parked: 88 diffs, same length (105 words). CUR is the key1 array of the work block shifted by count2 * 0xC00 bytes, PREV the key1/key2 array picked by count2, both as byte offsets (108 -> 88). Remaining: the Original reloads count2 per key and selects the PREV offset with movn on plain offsets (i * 12 + 0xC00 / 0x1800) before adding the base, while ours branches and keeps 0xC00 and the base + 4 in registers. */
#ifdef NONMATCHING
#define CUR(i) (((KbWork *)((char *)&B_0014A6C0 + B_0014A6C0.count2 * 0xC00))->key1[i])
#define PREV(i) (*(KeyState *)((char *)&B_0014A6C0 + 4 + ((B_0014A6C0.count2 ? 0xC00 : 0x1800) + (i) * 12)))

void kbGetStatus(KeyState *out, int *count)
{
    int i;

    *count = B_0014A6C0.count1;
    for (i = 0; i < 256; i++) {
        out[i].on = CUR(i).on;
        out[i].press = PREV(i).on ? 0 : CUR(i).on;
        out[i].release = CUR(i).on ? 0 : PREV(i).on;
    }
    B_0014A6C0.count2 ^= 1;
    for (i = 0; i < 256; i++) {
        CUR(i).on = B_0014A6C0.key0[i].on;
    }
    B_0014A6C0.count1 = B_0014A6C0.count0;
}
#else
extern void kbGetStatus(KeyState *out, int *count);
#endif
