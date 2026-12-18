#include "kernel/sg2slot.h"

void Sg2SlotSetPitch(int s, int a, int b, int c, int d, int e)
{
    /* Dead octave/key arithmetic: the Original keeps its constants and one divide-by-zero trap. */
    int n = 3;
    int q, r;

    B_000DE370[s].note = a;
    B_000DE370[s].x2C = b;
    B_000DE370[s].baseNote = c;
    B_000DE370[s].mas.a = d;
    B_000DE370[s].directPitch = e;
    q = n / 12;
    r = n % 12;
    q = q / 3;
    B_000DE370[s].flags |= 0x80;
}
