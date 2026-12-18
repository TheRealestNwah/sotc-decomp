#include "kernel/sg2slot.h"

void Sg2SlotSetLfoPitchSpeed(int slot, int speed)
{
    if (speed != 0) {
        speed = 0xF0 / (0x3C - speed * 58 / 127);
    }
    B_000DE370[slot].lfoPitch.speed = speed;
    B_000DE370[slot].lfoPitch.count = 0;
    if (speed != 0 && B_000DE370[slot].lfoPitch.depth != 0) {
        B_000DE370[slot].flags |= 0x400;
    } else {
        B_000DE370[slot].flags &= ~0x400;
    }
}
