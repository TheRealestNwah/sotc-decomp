#ifndef GAMECORE_GUARD_SWORD_PICKUP_H
#define GAMECORE_GUARD_SWORD_PICKUP_H

typedef union {
    struct {
        float x;
        float y;
        float z;
        float w;
    } f;
    int i[4];
} __attribute__((aligned(8))) Vec4;

void SCRGuardSwordPickup(void *character);
void SCRGuardSwordPickupEnd(void *character);

#endif /* GAMECORE_GUARD_SWORD_PICKUP_H */
