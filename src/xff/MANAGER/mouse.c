/* USB mouse: button and motion state filled by the usbdev callback, and the cursor drawn as a sprite. */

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

extern Mouse B_0014DBB8;
extern float D_00137724; /* time of the last mouse report */
extern float iosGetSecondFromTCount(int);
extern int iosGetTCountExtension(void);
extern void gsReg(int, long);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void spriteDraw(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void usbdevAddCallbackFunc(void (*)(void *), int);

static inline int bit(int v, int m)
{
    return (v & m) != 0;
}

static inline void clearStatus(Mouse *m)
{
    m->dbl[0] = m->dbl[1] = m->dbl[2] = m->press[0] = m->press[1] = m->press[2] = m->release[0] = m->release[1] = m->release[2] = m->on[0] = m->on[1] = 0;
    m->x = m->y = m->z = 0.0f;
    m->on[2] = 0;
}

void mouseDrawCursor(int arg0, float x, float y)
{
    int ox, oy, u, v;

    if (iosGetSecondFromTCount(iosGetTCountExtension()) - D_00137724 > 5.0f)
        return;
    if (arg0 == 6)
        return;
    gsRegBegin();
    gsReg(8, 5);
    gsReg(0x42, (0x80L << 0x20) | 0x44);
    gsReg(0x14, 0);
    gsReg(0x47, 0x30000);
    switch (arg0) {
    case 2:
        ox = -8;
        oy = -4;
        u = 0x30;
        v = 0;
        break;
    case 1:
        ox = -4;
        oy = -8;
        u = 0x20;
        v = 0x10;
        break;
    case 3:
        ox = -8;
        oy = -8;
        u = 0x30;
        v = 0x10;
        break;
    case 4:
        ox = -8;
        oy = -8;
        u = 0x20;
        v = 0x20;
        break;
    default:
        ox = 0;
        oy = 0;
        u = 0x20;
        v = 0;
        break;
    }
    spriteDraw((int)(x + (float)ox), (int)(y + (float)oy), 0x10, 0x10, 0xFFFFFF, u, v, u + 0x10, v + 0x10, 0xFF, 0xFF, 0xFF, 0x80);
    gsReg(0x47, 0x5000D);
    gsRegEnd();
}

static int func_000CF510(MouseData *d)
{
    Mouse *m = &B_0014DBB8;
    Mouse *m2;
    Mouse *m3;
    float now;
    int o1, o2, o4;
    int n1, n2, n4;
    int d1, d2, d4;
    int r1, r2, r4, p1, p2, p4;

    now = iosGetSecondFromTCount(iosGetTCountExtension());
    D_00137724 = now;
    d1 = 0;
    o1 = m->prev & 1;
    o2 = bit(m->prev, 2);
    o4 = bit(m->prev, 4);
    m->x += (float)d->s.dx;
    m->y += (float)d->s.dy;
    m->z += (float)d->s.dz;
    n1 = d->s.buttons & 1;
    n2 = bit(d->s.buttons, 2);
    n4 = bit(d->s.buttons, 4);
    r1 = o1 ? !n1 : 0;
    r2 = o2 ? !n2 : 0;
    r4 = o4 ? !n4 : 0;
    p1 = o1 ? 0 : n1;
    p2 = o2 ? 0 : n2;
    p4 = o4 ? 0 : n4;
    m->on[0] |= n1;
    m->on[1] |= n2;
    m->on[2] |= n4;
    m->release[0] |= r1;
    m->release[1] |= r2;
    m->release[2] |= r4;
    m->press[0] |= p1;
    m->press[1] |= p2;
    m->press[2] |= p4;
    if (!o1 && n1 && now - m->time[0] < 0.25f)
        d1 = 1;
    m2 = &B_0014DBB8;
    d2 = 0;
    m->dbl[0] |= d1;
    if (!o2 && n2 && D_00137724 - m2->time[1] < 0.25f)
        d2 = 1;
    m3 = &B_0014DBB8;
    d4 = 0;
    m2->dbl[1] |= d2;
    if (!o4 && n4 && D_00137724 - m3->time[2] < 0.25f)
        d4 = 1;
    m3->dbl[2] |= d4;
    if (!B_0014DBB8.dbl[0] && B_0014DBB8.press[0])
        B_0014DBB8.time[0] = D_00137724;
    if (!B_0014DBB8.dbl[1] && B_0014DBB8.press[1])
        B_0014DBB8.time[1] = D_00137724;
    if (!B_0014DBB8.dbl[2] && B_0014DBB8.press[2])
        B_0014DBB8.time[2] = D_00137724;
    B_0014DBB8.prev = d->s.buttons;
    return 1;
}

void mouseGetStatus(Mouse *out)
{
    float cx, cy, ox, oy;

    B_0014DBB8.cursor_x += (float)(int)B_0014DBB8.x;
    B_0014DBB8.cursor_y += (float)(int)B_0014DBB8.y;
    cx = B_0014DBB8.cursor_x;
    if ((float)(getDrawScreenWidth() >> 1) < B_0014DBB8.cursor_x)
        ox = cx - (float)(getDrawScreenWidth() >> 1);
    else if (B_0014DBB8.cursor_x < -(float)(getDrawScreenWidth() >> 1))
        ox = cx + (float)(getDrawScreenWidth() >> 1);
    else
        ox = cx - B_0014DBB8.cursor_x;
    cy = B_0014DBB8.cursor_y;
    if ((float)(getDrawScreenHeight() >> 1) < B_0014DBB8.cursor_y)
        oy = cy - (float)(getDrawScreenHeight() >> 1);
    else if (B_0014DBB8.cursor_y < -(float)(getDrawScreenHeight() >> 1))
        oy = cy + (float)(getDrawScreenHeight() >> 1);
    else
        oy = cy - B_0014DBB8.cursor_y;
    B_0014DBB8.cursor_x -= ox;
    B_0014DBB8.cursor_y -= oy;
    B_0014DBB8.x -= ox;
    B_0014DBB8.y -= oy;
    *out = B_0014DBB8;
    clearStatus(&B_0014DBB8);
}

void mouseSetCursorPosition(float x, float y)
{
    B_0014DBB8.cursor_x = x;
    B_0014DBB8.cursor_y = y;
}

/* The same stores as clearStatus, written out: calling the inline function here stores the
 * float zeros with sw instead of the Original's mtc1/swc1. */
void mouseClearStatus(Mouse *m)
{
    m->dbl[0] = m->dbl[1] = m->dbl[2] = m->press[0] = m->press[1] = m->press[2] = m->release[0] = m->release[1] = m->release[2] = m->on[0] = m->on[1] = 0;
    m->x = m->y = m->z = 0.0f;
    m->on[2] = 0;
}

void mouseDispCursor(void)
{
    D_00137724 = iosGetSecondFromTCount(iosGetTCountExtension());
}

void mouseInit(void)
{
    usbdevAddCallbackFunc((void (*)(void *))func_000CF510, 0);
    B_0014DBB8.cursor_x = (float)(8 - (getDrawScreenWidth() >> 1));
    B_0014DBB8.cursor_y = (float)(8 - (getDrawScreenHeight() >> 1));
    clearStatus(&B_0014DBB8);
}
