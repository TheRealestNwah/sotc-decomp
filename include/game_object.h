#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

/* An entry of the game object sheet (GameObject_<NAME>). */
typedef struct {
    char pad0[0x8];
    void *obj; /* the object while it exists, or 0 */
} GameObject;

#endif /* GAME_OBJECT_H */
