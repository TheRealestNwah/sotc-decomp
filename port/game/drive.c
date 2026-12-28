/*
 * --drive: closed-loop control for scripted play (tools/port_drive.py). Before
 * each frame the game's state is printed as one "@S" line and the pad for that
 * frame is read back from stdin:
 *   <buttons hex> <lx> <ly> <rx> <ry> [draw 0|1] [shot <file.ppm>] [peek <address>:<words>] [warp <x>,<y>,<z>]
 * An address is a sum of hex numbers, module or data-file names, and player, horse or
 * boss (their CharacterClass); a leading * reads the word there. Words that are a
 * data-file name's value are printed with it. warp is a testing aid that puts the player
 * there (as the state line reports positions), past what scripted input can't do yet.
 * [node <n>[,<dy>[,<dx>,<dz>]]] puts the player by node n of the colossus, [kill 1] uses up its life
 * and weak points, [weaken <attr>] all but one stab of the weak point with that surface attribute and [die 1] the player's health: testing aids too.
 * In a fight the state also has boss_life (now, at the start), held (the surface attribute
 * under or held by the player) and weakN_mode (each weak point's attribute, decimal).
 */
#include "drive.h"

#include <windows.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int getVIntrCnt(void);
extern void *GAMEUTIL_get_player_obj(void), *GAMEUTIL_get_boss_obj(void);
extern void *nico_GetPlayerCharacterRidingHorseObject(void *obj);
extern void *GetCharacterClass(void *obj);
extern void *SCRGetFirstObj(void *group);
extern float getPlayerHp(void), getPlayerGrip(void);
extern void *bossStatGetActiveBoss(void), *bossStatSrhSheetAliveBoss(void);
extern void YattsukeGetSeamlessAreaCenter(float *center, int area);
extern void gameflowSetPos(void *obj, float x, float y, float z, float rx, float ry, float rz);
extern void *GetSCRCharaAIWorkPtr(void *obj);
extern void SCRGetCharNodePos(float *pos, void *obj, const int *node); /* the node is node[2] */
extern void setPlayerHp(float hp);
extern int ClipCollisionDirectCallBack(void *hit, const float *from, const float *to, const void *group, void *objects,
                                       void *nodes, void *boundaries, void *surfaces, void *user);
extern long long GetGeometryPointerCharColAttr(void *geometry);
extern void *GetGeometryPointerObject(void *geometry);
extern void GetGeometryPointerPosition(float *out, void *geometry);
extern int SendCharaAttackMsg(void *from, void *to, void *geometry, void *kind, float weapon);
extern int getSelectWeapon(void);
extern long long *GetCollisionDBAttributeAdr(void *geometry);
extern char gcGlobalVar[];
extern char B_0019FD40[]; /* the main camera's context */

/* ObjCharacter (include/object_class.h) and BossStatus (include/boss_status.h). */
#define CHAR_WORLD_POS 0x134
#define CHAR_MODE 0x750 /* a ControlMode_* value, a data file name's address on the port */
#define BOSS_AREA 0x51
#define BOSS_HORSE_POS 0x64
#define OBJ_GROUPS 0x2A8 /* GcGlobalVar.objGroups */
#define GROUP_HORSE 3
#define HIT_GROUP_PLAYER 0x230 /* GcGlobalVar.collisionGroups[OBJ_PLAYER]: what his sword can hit */
#define CHAR_HELD_ATTR 0x690 /* ObjCharacter.parentAttr: of the surface it stands on or holds */
/* BossWork and its parts (include/gamecore/boss_work.h). */
#define BOSS_PARTS 0x10
#define BOSS_LIFE_MAX 0x40
#define BOSS_LIFE 0x44
#define BOSS_PART_NUM 0x54
#define PART_SIZE 0x58
#define PART_WEAK 0x28
#define PART_LIFE 0x1C
#define BOSS_SAVE 0xE8 /* BossSave: a total and this frame's damage for each part, from 0x24 */
#define WEAK_POINT (3ull << 54)

static void object(const char *name, void *obj)
{
    const char *c = obj ? GetCharacterClass(obj) : NULL;

    if (c) {
        const float *pos = *(const float *const *)(c + CHAR_WORLD_POS);

        printf(" %s=%.1f,%.1f,%.1f %s_mode=%x", name, pos[0], pos[1], pos[2], name, *(const int *)(c + CHAR_MODE));
    }
}

/* The fight: the colossus's life, the surface attribute held and its weak points' attributes. */
static void fight(void *player, void *boss)
{
    void *ai = boss ? GetSCRCharaAIWorkPtr(boss) : NULL;
    const char *w = ai ? *(const char *const *)ai : NULL;
    const char *c = GetCharacterClass(player);

    if (!w || !c)
        return;
    const char *parts = *(const char *const *)(w + BOSS_PARTS);

    printf(" boss_life=%.3f,%.3f held=%d", *(const float *)(w + BOSS_LIFE), *(const float *)(w + BOSS_LIFE_MAX),
           (int)(*(const uint64_t *)(c + CHAR_HELD_ATTR) & 0x3F0));
    for (int i = 0; parts && i < *(const int *)(w + BOSS_PART_NUM); i++)
        if (*(const uint64_t *)(parts + i * PART_SIZE + PART_WEAK) & WEAK_POINT)
            printf(" weak%d_mode=%d", i, *(const int *)(parts + i * PART_SIZE) & 0x3F0);
}

void drive_state(unsigned long frame)
{
    void *player = GAMEUTIL_get_player_obj();

    printf("\n@S frame=%lu vsync=%d", frame, getVIntrCnt());
    if (player) {
        const float *cam = (const float *)(B_0019FD40 + 0x140);
        const char *boss = bossStatGetActiveBoss();

        object("player", player);
        object("horse", SCRGetFirstObj(gcGlobalVar + OBJ_GROUPS + 4 * GROUP_HORSE));
        object("boss", GAMEUTIL_get_boss_obj());
        fight(player, GAMEUTIL_get_boss_obj());
        printf(" riding=%d hp=%.3f grip=%.3f cam=%.1f,%.1f,%.1f", nico_GetPlayerCharacterRidingHorseObject(player) != 0,
               getPlayerHp(), getPlayerGrip(), cam[0], cam[1], cam[2]);
        if (!boss)
            boss = bossStatSrhSheetAliveBoss();
        if (boss) {
            const float *h = (const float *)(boss + BOSS_HORSE_POS);
            float c[4];

            YattsukeGetSeamlessAreaCenter(c, (unsigned char)boss[BOSS_AREA]);
            printf(" goal=%.1f,%.1f,%.1f", c[0] - h[0], c[1] + h[1], c[2] - h[2]);
        }
    }
    putchar('\n');
}

struct PortExport {
    const char *name;
    const void *address;
};
extern const struct PortExport port_exports[]; /* tools/port_link.py */
extern uint32_t port_import_value(const char *name);
extern const char *port_import_name(uint32_t value);

/* The death the last stab gives (attr = -1: every weak point used up and no life left), or one stab of the weak
 * point `attr` short of it. */
static void kill_boss(int attr)
{
    void *boss = GAMEUTIL_get_boss_obj();
    void *ai = boss ? GetSCRCharaAIWorkPtr(boss) : NULL;
    char *w = ai ? *(char **)ai : NULL;

    if (!w)
        return;
    const char *parts = *(const char *const *)(w + BOSS_PARTS);
    char *save = *(char **)(w + BOSS_SAVE);

    for (int i = 0; parts && save && i < *(const int *)(w + BOSS_PART_NUM); i++)
        if (*(const uint64_t *)(parts + i * PART_SIZE + PART_WEAK) & WEAK_POINT)
            *(float *)(save + 0x24 + 8 * i) = *(const float *)(parts + i * PART_SIZE + PART_LIFE) -
                                              ((*(const int *)(parts + i * PART_SIZE) & 0x3F0) == attr ? 1.0f : 0.0f);
    *(float *)(w + BOSS_LIFE) = attr < 0 ? 0.0f : 1.0f;
}

/*
 * A testing aid for weak points the node warp misses: rays like the sword's are cast at each of the colossus's nodes
 * from around it, and the player is put on the k-th place where one meets a weak point's surface, from above first.
 */
static void warp_weak(int k)
{
    static const float from[][3] = {{0, 1, 0},  {1, 1, 0},  {-1, 1, 0}, {0, 1, 1},  {0, 1, -1},
                                    {1, 0, 0},  {-1, 0, 0}, {0, 0, 1},  {0, 0, -1}, {0, -1, 0}};
    void *player = GAMEUTIL_get_player_obj(), *boss = GAMEUTIL_get_boss_obj();
    void *ai = boss ? GetSCRCharaAIWorkPtr(boss) : NULL;
    const char *w = ai ? *(const char *const *)ai : NULL;
    float found[64][3];
    int n = 0;

    if (!player || !w)
        return;
    const char *parts = *(const char *const *)(w + BOSS_PARTS);

    for (int d = 0; parts && d < (int)(sizeof(from) / sizeof(from[0])) && n <= k; d++)
        for (int node = 0; node < 90 && n <= k; node++) {
            __declspec(align(16)) float to[4], start[4], at[4];
            __declspec(align(16)) char hit[0x100];
            int index[3] = {0, 0, node}, attr, i, weak = 0, seen = 0;

            SCRGetCharNodePos(to, boss, index);
            to[3] = 1.0f;
            for (i = 0; i < 3; i++)
                start[i] = to[i] + 8.0f * from[d][i];
            start[3] = 1.0f;
            if (!ClipCollisionDirectCallBack(hit, start, to, gcGlobalVar + HIT_GROUP_PLAYER, 0, 0, 0, 0, 0))
                continue;
            if (GetGeometryPointerObject(hit) != boss)
                continue;
            attr = (int)GetGeometryPointerCharColAttr(hit) & 0x3F0;
            for (i = 0; i < *(const int *)(w + BOSS_PART_NUM); i++)
                if ((*(const uint64_t *)(parts + i * PART_SIZE + PART_WEAK) & WEAK_POINT) &&
                    (*(const int *)(parts + i * PART_SIZE) & 0x3F0) == attr)
                    weak = 1;
            if (!weak)
                continue;
            GetGeometryPointerPosition(at, hit);
            for (i = 0; i < n; i++) {
                float x = at[0] - found[i][0], y = at[1] - found[i][1], z = at[2] - found[i][2];
                seen |= x * x + y * y + z * z < 1.0f;
            }
            if (seen)
                continue;
            for (i = 0; i < 3; i++)
                found[n][i] = at[i];
            if (n++ == k) {
                printf("\n@P weak %d: node %d attr %d at %.1f,%.1f,%.1f\n", k, node, attr, at[0], at[1], at[2]);
                gameflowSetPos(player, -(at[0] + 0.3f * from[d][0]), at[1] + 0.3f * from[d][1],
                               -(at[2] + 0.3f * from[d][2]), 0.0f, 0.0f, 0.0f);
            }
        }
    if (n <= k)
        printf("\n@P weak %d: only %d found\n", k, n);
}

/*
 * A testing aid for the colossi whose weak points are behind armour or out of reach: the sword's last hit, without
 * the climb. It weakens the colossus to one stab, finds a surface of it the sword can strike, gives a weak point
 * that surface's attribute and sends the game's own attack message, so the damage and death take their real path.
 * Where the armour is still on and no surface can be struck, it makes one so in the loaded collision data.
 */
static void strike(void)
{
    static const float from[][3] = {{0, 1, 0},  {1, 1, 0}, {-1, 1, 0}, {0, 1, 1},  {0, 1, -1},
                                    {1, 0, 0},  {-1, 0, 0}, {0, 0, 1}, {0, 0, -1}, {0, -1, 0}};
    void *player = GAMEUTIL_get_player_obj(), *boss = GAMEUTIL_get_boss_obj();
    void *ai = boss ? GetSCRCharaAIWorkPtr(boss) : NULL;
    const char *w = ai ? *(const char *const *)ai : NULL;

    if (!player || !w)
        return;
    char *parts = *(char *const *)(w + BOSS_PARTS);
    int count = parts ? *(const int *)(w + BOSS_PART_NUM) : 0;

    int dirs = (int)(sizeof(from) / sizeof(from[0]));

    for (int n = 0; n < 2 * dirs; n++) /* first only surfaces already open to the sword */
        for (int node = 0, d = n % dirs; node < 90; node++) {
            __declspec(align(16)) float to[4], start[4];
            __declspec(align(16)) char hit[0x100];
            int index[3] = {0, 0, node}, attr, i, part = -1, weak = -1;

            SCRGetCharNodePos(to, boss, index);
            to[3] = 1.0f;
            for (i = 0; i < 3; i++)
                start[i] = to[i] + 8.0f * from[d][i];
            start[3] = 1.0f;
            if (!ClipCollisionDirectCallBack(hit, start, to, gcGlobalVar + HIT_GROUP_PLAYER, 0, 0, 0, 0, 0) ||
                GetGeometryPointerObject(hit) != boss)
                continue;
            attr = (int)GetGeometryPointerCharColAttr(hit);
            if (!(attr & 8) && n < dirs) /* not a surface a blade bites */
                continue;
            for (i = count - 1; i >= 0; i--) {
                if ((*(const int *)(parts + i * PART_SIZE) & 0x3F0) == (attr & 0x3F0))
                    part = i; /* the game takes the first */
                if (*(const uint64_t *)(parts + i * PART_SIZE + PART_WEAK) & WEAK_POINT)
                    weak = i;
            }
            if (weak < 0 || (part >= 0 && !(*(const uint64_t *)(parts + part * PART_SIZE + PART_WEAK) & WEAK_POINT)))
                continue;
            if (part < 0)
                *(int *)(parts + weak * PART_SIZE) = (*(int *)(parts + weak * PART_SIZE) & ~0x3F0) | (attr & 0x3F0);
            *GetCollisionDBAttributeAdr(hit) |= 8;
            kill_boss(attr & 0x3F0);
            /* Kind 5 does the sword's full damage; kind 0 scales it by a charge there is none of here. */
            SendCharaAttackMsg(player, boss, hit, (void *)5, (float)getSelectWeapon());
            printf("\n@P strike: node %d attr %d\n", node, attr & 0x3F0);
            return;
        }
    printf("\n@P strike: no surface\n");
}

static const char *character(void *obj) { return obj ? GetCharacterClass(obj) : NULL; }

static uint32_t term(const char *name)
{
    char *end;
    uint32_t value = (uint32_t)strtoul(name, &end, 16);

    if (end != name && !*end)
        return value;
    if (!strcmp(name, "player"))
        return (uint32_t)(uintptr_t)character(GAMEUTIL_get_player_obj());
    if (!strcmp(name, "horse"))
        return (uint32_t)(uintptr_t)character(SCRGetFirstObj(gcGlobalVar + OBJ_GROUPS + 4 * GROUP_HORSE));
    if (!strcmp(name, "boss"))
        return (uint32_t)(uintptr_t)character(GAMEUTIL_get_boss_obj());
    for (const struct PortExport *e = port_exports; e->name; e++)
        if (!strcmp(e->name, name))
            return (uint32_t)(uintptr_t)e->address;
    return port_import_value(name);
}

/* Readable means committed: a wrong expression prints "bad" instead of crashing the run. */
static int readable(uint32_t address)
{
    return address >= 0x10000 && !IsBadReadPtr((const void *)(uintptr_t)address, 4);
}

static void peek(char *expr)
{
    char *colon = strchr(expr, ':'), *part;
    int words = colon ? atoi(colon + 1) : 4, deref = 0;
    uint32_t address = 0;

    if (colon)
        *colon = 0;
    printf("\n@P %s", expr);
    for (part = strtok(expr, "+"); part; part = strtok(NULL, "+")) {
        for (deref = 0; *part == '*'; part++)
            deref++;
        uint32_t value = term(part);
        while (deref--)
            value = readable(value) ? *(const uint32_t *)(uintptr_t)value : 0;
        address += value;
    }
    printf(" [%x]:", address);
    for (int i = 0; i < words; i++, address += 4) {
        const char *name;
        uint32_t w;
        float f;

        if (!readable(address)) {
            printf(" bad");
            break;
        }
        w = *(const uint32_t *)(uintptr_t)address;
        memcpy(&f, &w, 4);
        printf(" %x", w);
        if ((name = port_import_name(w)))
            printf("(%s)", name);
        else if (w > 0x30000000u && w < 0x50000000u)
            printf("(%g)", f);
    }
    putchar('\n');
}

int drive_read(Ps2PadState *pad, int *draw, char *shot, size_t shot_size)
{
    char line[1200], word[8], arg[1024];
    unsigned buttons, lx, ly, rx, ry;
    const char *p;
    int n;

    if (!fgets(line, sizeof(line), stdin) ||
        sscanf(line, "%x %u %u %u %u%n", &buttons, &lx, &ly, &rx, &ry, &n) != 5)
        return 0;
    pad_neutral(pad);
    pad->buttons = (uint16_t)buttons;
    pad->lx = (uint8_t)lx;
    pad->ly = (uint8_t)ly;
    pad->rx = (uint8_t)rx;
    pad->ry = (uint8_t)ry;
    memset(pad->pressure, buttons ? 0xFF : 0, sizeof(pad->pressure));
    shot[0] = 0;
    for (p = line + n; sscanf(p, "%7s %1023s%n", word, arg, &n) == 2; p += n) {
        if (!strcmp(word, "draw"))
            *draw = atoi(arg);
        else if (!strcmp(word, "shot"))
            snprintf(shot, shot_size, "%s", arg);
        else if (!strcmp(word, "peek"))
            peek(arg);
        else if (!strcmp(word, "kill"))
            kill_boss(-1);
        else if (!strcmp(word, "weaken"))
            kill_boss(atoi(arg));
        else if (!strcmp(word, "die"))
            setPlayerHp(0.0f);
        else if (!strcmp(word, "strike"))
            strike();
        else if (!strcmp(word, "weak"))
            warp_weak(atoi(arg) < 63 ? atoi(arg) : 63);
        else if (!strcmp(word, "node")) {
            void *player = GAMEUTIL_get_player_obj(), *boss = GAMEUTIL_get_boss_obj();
            int node[3] = {0};
            float at[4], dy = 0.0f, dx = 0.0f, dz = 0.0f;

            if (player && boss && sscanf(arg, "%d,%f,%f,%f", &node[2], &dy, &dx, &dz) >= 1) {
                SCRGetCharNodePos(at, boss, node);
                printf("\n@P node %d: %.1f,%.1f,%.1f\n", node[2], at[0], at[1], at[2]);
                gameflowSetPos(player, -(at[0] + dx), at[1] + dy, -(at[2] + dz), 0.0f, 0.0f, 0.0f);
            }
        } else if (!strcmp(word, "warp")) {
            void *player = GAMEUTIL_get_player_obj();
            float x, y, z;

            if (player && sscanf(arg, "%f,%f,%f", &x, &y, &z) == 3)
                gameflowSetPos(player, -x, y, -z, 0.0f, 0.0f, 0.0f); /* it takes x and z negated */
        }
    }
    return 1;
}
