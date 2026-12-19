/* Reports whether the camera's base default direction attributes changed: 1 unless the current
 * (p + 0x6B0) and previous (p + 0x5C) attribute blocks agree. Every failed test in sameAttr leaves
 * through one shared `return 0` (goto zero): separate ones get their zero hoisted above the first
 * branch, which keeps the result out of $v1. */
static inline int sameAttr(char *a, char *b)
{
    int kind = *(int *)(a + 0x8C);
    if (kind != *(int *)(b + 0x8C)) goto zero;
    if (*(int *)(a + 0xA8) != *(int *)(b + 0xA8)) goto zero;
    if (kind == 1) return 1;
    { int v = *(int *)(a + 0x90);
    if (v != *(int *)(b + 0x90)) goto zero;
    if (!((unsigned int)(v - 0x64) < 3)) goto zero; }
    if (kind == 0 || kind == 4 || kind == 5 || kind == 6) return 1;
zero:
    return 0;
}

int is_base_default_dir_attr_change_game_camera_param_manager(int *p)
{
    if (*p != 0) {
        int same;
        int *q = p + 4;
        if (q != 0)
            same = sameAttr((char *)p + 0x6B0, (char *)p + 0x5C);
        else
            same = 0;
        if (same == 0) return 1;
    }
    return 0;
}
