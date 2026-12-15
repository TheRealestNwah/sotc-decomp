#include "kernel/sg2slot.h"

extern int B_000DE360;

void Sg2SlotBlock(int owner, int slot) {
    int seq = B_000DE360;

    B_000DE370[slot].flags = 0;
    B_000DE370[slot].alloc = owner;
    B_000DE370[slot].slotClass = B_000DE370[slot].ch = B_000DE370[slot].x18 = -1;
    B_000DE370[slot].serial = seq;
    B_000DE360 = seq + 1;
}
