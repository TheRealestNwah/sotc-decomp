/* Draws a debug window's controls, clipping each to the window and growing the
 * window's content size to fit them. */
typedef unsigned long u64;

typedef struct {
    float x, y, w, h;
} Rect;

typedef struct {
    int r, g, b, a;
} Color;

typedef struct {
    unsigned int r, g, b, a;
} UColor;

typedef struct {
    int r, g, b, a;
    int mode;
} __attribute__((aligned(16))) FontColor;

typedef struct {
    unsigned short u;
    char pad2[2];
    unsigned short v;
} TexOrigin;

typedef struct {
    char pad0[0xC];
    TexOrigin *origin;
} TexInfo;

typedef struct {
    char pad0[0x20];
    TexInfo *info;
} Texture;

typedef struct Control {
    char pad0[0x28];
    int type;
    Rect rect;
    char pad3C[4];
    Color back;
    char pad50[0x20];
    Color color;
    char pad80[0x20];
    int mode;
    char padA4[0x14];
    void *data;
    char padBC[4];
    void (*draw)(struct Control *);
    char padC4[4];
    struct Control *next;
} Control;

typedef struct {
    char pad0[0x198];
    float unk198;
    float unk19C;
    float unk1A0;
    float unk1A4;
    char pad1A8[8];
    float unk1B0;
    float unk1B4;
    char pad1B8[0x1F0 - 0x1B8];
    FontColor font;
    char pad210[0x26C - 0x210];
    float unk26C;
    float unk270;
    char pad274[0x3E4 - 0x274];
    Control *controls;
} Window;

extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int gsRegBegin(void);
extern void gsReg(int, u64);
extern void gsRegEnd(void);
extern void spriteDrawNoTex(int x, int y, int w, int h, int z, int r, int g, int b, int a);
extern void texTransRequest(Texture *, int, int);
extern void texGetSize(Texture *, int *, int *);
extern void spriteDrawUVSensitive(int x, int y, int w, int h, int z, int u0, int v0, int u1, int v1, int r, int g,
                                  int b, int a);
extern void windowPrintf(Window *, const char *, float, float, ...);

static inline void drawNoTex(Window *win, Rect r, float z, Color *col)
{
    int x, y;

    iosDlPushLayer(0x1E);
    gsRegBegin();
    gsReg(0x47, 0x30000);
    x = (int)(r.x + win->unk198 - win->unk26C * 0.5f);
    y = (int)(r.y + win->unk19C - win->unk270 * 0.5f);
    spriteDrawNoTex(x, y,
                    (r.w != 0.0f) ? (int)r.w : (int)(win->unk26C + 1.0f),
                    (r.h != 0.0f) ? (int)r.h : (int)(win->unk270 + 1.0f),
                    (int)z, col->r, col->g, col->b, col->a);
    gsReg(0x47, 0x5140B);
    gsRegEnd();
    iosDlPopLayer();
}

static inline void drawSprite(Window *win, Rect r, float z, UColor *col, Texture *tex)
{
    int tw = 0;
    int th = 0;

    if (tex != 0) {
        TexOrigin *origin;
        iosDlPushLayer(0x1E);
        texTransRequest(tex, 3, 0);
        texGetSize(tex, &tw, &th);
        gsRegBegin();
        origin = tex->info->origin;
        gsReg(0x47, 0x30000);
        spriteDrawUVSensitive((int)(r.x + win->unk198 - win->unk26C * 0.5f),
                              (int)(r.y + win->unk19C - win->unk270 * 0.5f),
                              (r.w != 0.0f) ? (int)r.w : (int)win->unk26C,
                              (r.h != 0.0f) ? (int)r.h : (int)win->unk270, (int)z,
                              origin->u, origin->v, ((tw - 1) << 4) + origin->u, ((th - 1) << 4) + origin->v,
                              col->r >> 1, col->g >> 1, col->b >> 1, col->a);
        gsReg(0x47, 0x5140B);
        gsRegEnd();
        iosDlPopLayer();
    }
}

static inline void setFontColor(Window *win, FontColor c)
{
    win->font = c;
}

static void func_000D73F0(Window *win, int z)
{
    Control *ctl;

    for (ctl = win->controls; ctl != 0; ctl = ctl->next) {
        if (win->unk1A0 < ctl->rect.x + ctl->rect.w)
            win->unk1A0 = ctl->rect.x + ctl->rect.w;
        if (win->unk1A4 < ctl->rect.y + ctl->rect.h)
            win->unk1A4 = ctl->rect.y + ctl->rect.h;
        if (ctl->rect.x + ctl->rect.w + win->unk198 >= 0.0f && ctl->rect.x + win->unk198 < win->unk1B0
            && ctl->rect.y + ctl->rect.h + win->unk19C >= 0.0f && ctl->rect.y + win->unk19C < win->unk1B4) {
            switch (ctl->type) {
            case 0:
                drawNoTex(win, ctl->rect, z, &ctl->back);
                setFontColor(win, (FontColor){ ctl->color.r, ctl->color.g, ctl->color.b, ctl->color.a, ctl->mode });
                windowPrintf(win, "%s", ctl->rect.x, ctl->rect.y, ctl->data);
                break;
            case 3:
                drawSprite(win, ctl->rect, z, (UColor *)&ctl->color, ctl->data);
                break;
            case 4:
                drawNoTex(win, ctl->rect, z, &ctl->color);
                break;
            }
            if (ctl->draw != 0)
                ctl->draw(ctl);
        }
    }
}
