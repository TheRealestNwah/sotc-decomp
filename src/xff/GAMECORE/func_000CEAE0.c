/* Boss-status map icons. Builds a per-boss "show" flag array on the stack (alloca)
   from the game flags (the active boss is hidden while its boot check passes), then draws every
   sprite of each shown boss's icon group at the boss-relative compass position. Continues in
   func_000CECE0 (epilogue). The boot check sits in the VLA size expression so the stack save
   comes before it and the alloca after it, like the Original; the inner loop rereads its count
   from the group each iteration. */
extern int DldSysUndefSymbol;
extern int SH_BossStatusDEFAULT[];
extern void SpriteMenuSetSpriteObjectParam(void *, void *);
extern int _gameFlagChk(int);
extern int bossStatBootChk(void);
extern int bossStatGetActiveBoss(void);
extern void spriteDrawSprite(void *, int, int, int, float, float, float, float, float, float);

typedef struct {
    char pad0[4];
    char *groups;
} IconSet;

static void func_000CEAE0(IconSet *icons, char *cam)
{
    int *sh = DldSysUndefSymbol != (int)SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *bosses = (char *)sh[4];
    int active = bossStatGetActiveBoss();
    int count = sh[3];
    int booting = 0;
    int i;
    int show[({ if (active != 0) booting = bossStatBootChk() > 0; count; })];

    {

    for (i = 0; i < count; i++) {
        int v = 0;
        if (booting == 0 || active != (int)(bosses + i * 0xEC))
            v = _gameFlagChk(*(int *)(bosses + i * 0xEC + 0x18)) != 0;
        show[i] = v;
    }
    for (i = 0; i < count; i++) {
        if (show[i] != 0) {
            char *group = icons->groups + *(int *)(bosses + i * 0xEC + 0x14) * 0x44;
            int k;
            char sprite[0x50] __attribute__((aligned(16)));

            for (k = 0; k < (int)((*(unsigned int *)(group + 8) >> 4) & 0x3FF); k++) {
                char *entry = (char *)(k * 0x1C + (int)*(char **)(group + 4));
                char *e0 = *(char **)entry;
                float s;
                int y;

                SpriteMenuSetSpriteObjectParam(sprite, entry);
                y = *(int *)(cam + 0x58) - 0x18;
                s = *(float *)(cam + 0x18);
                spriteDrawSprite(sprite, *(int *)(group + 0x24), y,
                                 *(int *)(e0 + 0x70),
                                 *(float *)(cam + 0x50) / s - *(float *)(cam + 0x34),
                                 *(float *)(cam + 0x54) / s - (*(float *)(cam + 0x3C) + *(float *)(cam + 0x38) * -0.067f),
                                 s, s, *(float *)(group + 0x30), *(float *)(cam + 0x14));
            }
        }
    }
}
}
