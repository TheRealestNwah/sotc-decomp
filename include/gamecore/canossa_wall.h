#ifndef GAMECORE_CANOSSA_WALL_H
#define GAMECORE_CANOSSA_WALL_H

typedef struct {
    char pad0[8];
    int id;
} GameObject;

void SCRCanossaWallBreakEnd(void *character);
void SCRCanossaWallDelete(void *character);

#endif /* GAMECORE_CANOSSA_WALL_H */
