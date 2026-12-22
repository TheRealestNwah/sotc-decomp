/* Picks the map areas around the camera: the current one, and a neighbour when the camera is
 * within 20 units of its edge. The empty asm raises the priority of req, and the two pins fix
 * the register numbering of the area arithmetic. */
typedef struct {
    char pad0[0x14];
    float w;
    float h;
    char pad1C[0x18];
    int nx;
    int ny;
    int cw;
    int ch;
} AreaMap;

extern AreaMap *D_0017A868;
extern char gcGlobalVar[];
extern int func_00028058(int *, int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline int listHas(int *list, int v)
{
    int i;

    for (i = 0; list[i] >= 0; i++) {
        if (list[i] == v)
            return 1;
    }
    return 0;
}

static inline int hasArea(int *list, int x, int y)
{
    int id = func_00028058(list, x, y);

    if (id >= 0) {
        if (listHas(list, id))
            return 1;
    }
    return 0;
}

static inline int setReq(int *req, int x, int y)
{
    int r = func_00028058(req, x, y);

    if (r >= 0) {
        *req = r;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline int clampPos(int i, float max)
{
    int r;

    if (i >= 0) {
        float f = i;
        r = f;
        if (max < f)
            r = max - 1.0f;
    } else {
        r = 0;
    }
    return r;
}

static void func_0002AEA8(int *req, int *cur)
{
    float *cam = (float *)(gcGlobalVar + 0x340);
    float w = D_0017A868->w * (float)D_0017A868->nx;
    int x = (int)(w * 0.5f - cam[0]);
    int y = (int)(cam[2] + D_0017A868->h * (float)D_0017A868->ny * 0.5f);
    int n;
    int cw, ch;
    int cx, cy, rx, ry;
    int nx, ny;
    int v, a, ox, oy;

    x = clampPos(x, w);
    if (y >= 0) {
        float f = y;

        y = f;
        if (D_0017A868->h * (float)D_0017A868->ny < f)
            y = D_0017A868->h * (float)D_0017A868->ny - 1.0f;
    } else {
        y = 0;
    }
    n = 0;
    cw = (int)(D_0017A868->w / (float)D_0017A868->cw);
    ch = (int)(D_0017A868->h / (float)D_0017A868->ch);
    cx = x / cw;
    rx = x % cw;
    nx = cx;
    cy = y / ch;
    ry = y % ch;
    ny = cy;
    if (hasArea(cur, nx, ny)) {
        if (setReq(req, cx, cy))
            n = 1;
    } else {
        register int nx1 __asm__("$2");
        register int b __asm__("$5");

        __asm__("" : : "r"(req), "r"(req));
        v = *req;
        a = (v >> 5) & 0x3FF;
        b = (v << 27) >> 27;
        nx1 = D_0017A868->nx;
        ox = (a % nx1) * D_0017A868->cw + b % D_0017A868->cw;
        oy = (a / nx1) * D_0017A868->ch;
        oy += b / D_0017A868->cw;
        if (ox < 0) {
            if (setReq(req, cx, cy))
                n = 1;
        } else if (ABS(cx - ox) >= 2 || ABS(cy - oy) >= 2) {
            if (setReq(req, cx, cy))
                n = 1;
        } else {
            if (cx < ox && cw - 20 < rx)
                nx = cx + 1;
            else if (ox < cx)
                nx = cx - (rx < 20);
            if (cy < oy && ch - 20 < ry)
                ny = cy + 1;
            else if (oy < cy)
                ny = cy - (ry < 20);
            n = setReq(req, nx, ny) != 0;
        }
    }
    req[n] = -1;
}
