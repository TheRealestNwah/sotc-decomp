#ifndef MANAGER_MOUSE_H
#define MANAGER_MOUSE_H

typedef struct {
    float cursor_x;
    float cursor_y;
    float x;
    float y;
    float z;
    int on[3];      /* buttons held at any point since the last clear */
    int press[3];
    int dbl[3];     /* double clicks */
    int release[3];
    float time[3];  /* time of the last press, for double-click detection */
    int prev;       /* button bits of the last report */
} Mouse;
typedef union {
    struct { int pad0; int pad4; int buttons; int dx; int dy; int dz; } s;
    float f[6];
} MouseData;

void mouseDrawCursor(int arg0, float x, float y);
void mouseGetStatus(Mouse *out);
void mouseSetCursorPosition(float x, float y);
void mouseClearStatus(Mouse *m);
void mouseDispCursor(void);
void mouseInit(void);

#endif /* MANAGER_MOUSE_H */
