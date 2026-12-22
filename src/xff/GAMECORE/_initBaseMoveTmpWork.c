/* Fills the per-frame base-move work of obj from its character: passages, speeds in radians, and the frame time,
 * at most chkTime2Int. Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef struct {
    char pad0[0x74];
    int angle;
} MoveParam;

typedef struct {
    MoveParam *param;
    char pad4[0x18];
    float x1C;
} MoveInfo;

typedef struct {
    char pad0[0x1C0];
    MoveInfo move;
    char pad1E0[0x374 - 0x1E0];
    float x374;
    char pad378[0x524 - 0x378];
    float x524;
    char pad528[0x570 - 0x528];
    float x570;
    float x574;
    char pad578[0x72C - 0x578];
    float x72C;
} Character;

typedef struct {
    int *state;
    int path;
    int obj;
    int passage0;
    int passage1;
    Character *chr;
    int layout;
    MoveInfo *move;
    char pad20[0xA0 - 0x20];
    float dt;
    float xA4;
    float xA8;
    float xAC;
    float xB0;
    float xB4;
    float xB8;
} BaseMoveWork;

extern struct {
    char pad[0x190];
    float dt;
} gcGlobalVar;
extern const float chkTime2Int;
extern int getPassageWork(int, int);
extern Character *GetCharacterClass(int);
extern int GetLayoutClass(int);

void _initBaseMoveTmpWork(int obj, BaseMoveWork *w, int *state, int path)
{
    MoveInfo *move;
    Character *chr;

    w->obj = obj;
    w->state = state;
    w->path = path;
    w->passage0 = getPassageWork(path, 0);
    w->passage1 = getPassageWork(path, 1);
    w->chr = GetCharacterClass(obj);
    w->layout = GetLayoutClass(obj);
    chr = w->chr;
    move = &chr->move;
    w->move = move;
    w->xA4 = move->param->angle * 0.0174532924f;
    w->xA8 = chr->x72C * 0.0174532924f;
    w->xAC = move->x1C;
    w->xB0 = 1.0f / (chr->x374 * move->x1C * chr->x524);
    w->xB4 = chr->x574;
    w->xB8 = chr->x570;
    w->dt = gcGlobalVar.dt;
    if (w->dt > chkTime2Int)
        w->dt = chkTime2Int;
    *state = 0;
}
