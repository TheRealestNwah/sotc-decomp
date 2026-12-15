#include "kernel/sg2slot.h"

extern int B_000DE360;

#ifdef NONMATCHING
/* Parked: 13 words differ. The counter is read once (seq = B_000DE360) and written back
   as a separate store after the alloc store, and the -1 stores form one chain; this
   drops the daddu copy of seq (18 -> 13). Left: the -1 constant is allocated early, and
   one register differs. */
void Sg2SlotBlock(int owner, int slot) {
    int seq = B_000DE360;

    B_000DE370[slot].flags = 0;
    B_000DE370[slot].alloc = owner;
    B_000DE360 = seq + 1;
    B_000DE370[slot].slotClass = B_000DE370[slot].ch = B_000DE370[slot].x18 = -1;
    B_000DE370[slot].serial = seq;
}
#endif
