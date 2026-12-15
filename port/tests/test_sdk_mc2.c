/* libmc2 over memory card folders, in a scratch directory under the test's
 * working directory. Synthetic data only. */
#include "check.h"
#include "sdk_hostfs.h"
#include "sdk_mc2.h"

#include <stdlib.h>
#include <string.h>

#define ROOT "mc2_scratch"
#define CARD0 ROOT "/memcard0"
#define DIR "/BASCUS-97472nico"
#define E(code) SDK_MC2_ERROR(SDK_MC2_##code)

static int remove_tree(const char *path);

static int remove_entry(void *user, const char *name)
{
    char p[1024];

    snprintf(p, sizeof p, "%s/%s", (const char *)user, name);
    remove_tree(p);
    return 0;
}

static int remove_tree(const char *path)
{
    HostfsStat st;

    if (hostfs_stat(path, &st) != 0 || st.type == HOSTFS_NONE)
        return 0;
    if (st.type == HOSTFS_FILE)
        return hostfs_remove(path);
    hostfs_list(path, remove_entry, (void *)path);
    return hostfs_rmdir(path);
}

static int host_type(const char *path)
{
    HostfsStat st;

    return hostfs_stat(path, &st) == 0 ? st.type : -1;
}

static long host_size(const char *path)
{
    HostfsStat st;

    return hostfs_stat(path, &st) == 0 && st.type == HOSTFS_FILE ? (long)st.size : -1;
}

static void write_host(const char *path, const char *text)
{
    FILE *f = hostfs_fopen(path, "wb");

    if (f) {
        fputs(text, f);
        fclose(f);
    }
}

static int free_clusters(int socket)
{
    SceMc2InfoParam info;
    int r = sceMc2GetInfo(socket, &info);

    return r == 0 ? info.freeClust : r;
}

/* A fresh card 0 and the game's two sockets, as iosMcInit makes them. */
static void start(int sockets[2])
{
    SceMc2SocketParam param;

    remove_tree(ROOT);
    sdk_mc2_reset();
    sdk_mc2_set_root(ROOT);
    CHECK_EQ(sceMc2Init(0), 0);
    for (int i = 0; i < 2; i++) {
        param.type = 2;
        param.port = i == 0 ? 2 : 3;
        param.slot = 0;
        sockets[i] = sceMc2CreateSocket(&param, NULL);
        CHECK_EQ(sockets[i], i);
        CHECK_EQ(sceMc2Sync(NULL, NULL), -1); /* nothing pending */
    }
}

static void test_names(void)
{
    char host[128], card[64];

    CHECK_EQ(sdk_mc2_host_name("BASCUS-97472nico", host, sizeof host), 16);
    CHECK(strcmp(host, "BASCUS-97472nico") == 0);
    CHECK_EQ(sdk_mc2_host_name("icon.sys", host, sizeof host), 8);
    CHECK(strcmp(host, "icon.sys") == 0);

    /* What hosts can't keep. */
    sdk_mc2_host_name("a\\b:c*?\"<>|%", host, sizeof host);
    CHECK(strcmp(host, "a%5Cb%3Ac%2A%3F%22%3C%3E%7C%25") == 0);
    sdk_mc2_host_name("x.", host, sizeof host);
    CHECK(strcmp(host, "x%2E") == 0);
    sdk_mc2_host_name(" x ", host, sizeof host);
    CHECK(strcmp(host, "%20x%20") == 0);
    sdk_mc2_host_name("con.dat", host, sizeof host);
    CHECK(strcmp(host, "%63on.dat") == 0);
    sdk_mc2_host_name("COM1", host, sizeof host);
    CHECK(strcmp(host, "%43OM1") == 0);
    sdk_mc2_host_name("CONSOLE", host, sizeof host);
    CHECK(strcmp(host, "CONSOLE") == 0);
    sdk_mc2_host_name("\x83\x56\x83\x93", host, sizeof host); /* Shift-JIS bytes */
    CHECK(strcmp(host, "%83V%83%93") == 0);

    /* Round trips. */
    CHECK_EQ(sdk_mc2_card_name("a%5Cb%3Ac%2A%3F%22%3C%3E%7C%25", card, sizeof card), 12);
    CHECK(strcmp(card, "a\\b:c*?\"<>|%") == 0);
    CHECK_EQ(sdk_mc2_card_name("%83V%83%93", card, sizeof card), 4);
    CHECK(memcmp(card, "\x83\x56\x83\x93", 5) == 0);

    /* Lengths: card names hold 31 bytes. */
    CHECK_EQ(sdk_mc2_host_name("0123456789012345678901234567890", host, sizeof host), 31);
    CHECK_EQ(sdk_mc2_host_name("01234567890123456789012345678901", host, sizeof host), -1);
    CHECK_EQ(sdk_mc2_host_name("", host, sizeof host), -1);
    CHECK_EQ(sdk_mc2_host_name("abc", host, 3), -1);

    /* Host names this mapping never makes. */
    CHECK_EQ(sdk_mc2_card_name("x%tmp", card, sizeof card), -1);
    CHECK_EQ(sdk_mc2_card_name("a%2a", card, sizeof card), -1);  /* lowercase hex */
    CHECK_EQ(sdk_mc2_card_name("%41", card, sizeof card), -1);   /* 'A' needs no escape */
    CHECK_EQ(sdk_mc2_card_name("a%2Fb", card, sizeof card), -1); /* '/' */
    CHECK_EQ(sdk_mc2_card_name("%00", card, sizeof card), -1);
    CHECK_EQ(sdk_mc2_card_name("x.", card, sizeof card), -1);    /* Windows drops the dot */
    CHECK_EQ(sdk_mc2_card_name("..", card, sizeof card), -1);
    CHECK_EQ(sdk_mc2_card_name("%2E%2E", card, sizeof card), -1);
    CHECK_EQ(sdk_mc2_card_name("01234567890123456789012345678901", card, sizeof card), -1);
}

static void test_save_round_trip(void)
{
    int sk[2], count = 0, cmd = 0;
    static uint8_t data[0x5800], back[0x5800];
    SceMc2InfoParam info;
    SceMc2DirParam list[18];

    start(sk);
    for (size_t i = 0; i < sizeof data; i++)
        data[i] = (uint8_t)(i * 7 + 3);

    /* First access after insertion: a new card, with its info filled. */
    memset(&info, 0xFF, sizeof info);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(ENEW_DEVICE));
    CHECK_EQ(info.freeClust, 7999);
    CHECK_EQ(info.reserve0, 0);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), 0);
    CHECK_EQ(info.freeClust, 7999);
    /* Nothing on the host until something is written. */
    CHECK_EQ(host_type(CARD0), HOSTFS_NONE);
    /* Card 1 is out. */
    CHECK_EQ(sceMc2GetInfo(sk[1], &info), E(ENODEV));
    CHECK_EQ(sceMc2Mkdir(sk[1], DIR), E(ENODEV));

    /* The game's save: mkdir, chdir, create, write in slots, read back. */
    CHECK_EQ(sceMc2GetDir(sk[0], DIR "/*", 0, 18, list, &count), E(ENOENT));
    CHECK_EQ(sceMc2Mkdir(sk[0], DIR), 0);
    CHECK_EQ(host_type(CARD0 DIR), HOSTFS_DIR);
    CHECK_EQ(free_clusters(sk[0]), 7997); /* root's 2nd cluster, the dir's own */
    CHECK_EQ(sceMc2Chdir(sk[0], DIR, NULL), 0);
    CHECK_EQ(sceMc2CreateFile(sk[0], "BASCUS-97472nico"), 0);
    CHECK_EQ(host_size(CARD0 DIR "/BASCUS-97472nico"), 0);
    CHECK_EQ(free_clusters(sk[0]), 7996);
    CHECK_EQ(sceMc2WriteFile(sk[0], "BASCUS-97472nico", data, 0x800 + 0x5800, 0x5800), 0x5800);
    CHECK_EQ(host_size(CARD0 DIR "/BASCUS-97472nico"), 0x800 + 2 * 0x5800);
    CHECK_EQ(free_clusters(sk[0]), 7996 - 46);
    CHECK_EQ(sceMc2WriteFile(sk[0], "BASCUS-97472nico", data, 0, 0x800), 0x800);
    CHECK_EQ(host_size(CARD0 DIR "/BASCUS-97472nico"), 0x800 + 2 * 0x5800);

    memset(back, 0xAA, sizeof back);
    CHECK_EQ(sceMc2ReadFile(sk[0], "BASCUS-97472nico", back, 0x800 + 0x5800, 0x5800), 0x5800);
    CHECK(memcmp(back, data, sizeof data) == 0);
    /* The gap before the written slot reads as zeros. */
    CHECK_EQ(sceMc2ReadFile(sk[0], DIR "/BASCUS-97472nico", back, 0x800, 0x10), 0x10);
    CHECK_EQ(back[0], 0);
    CHECK_EQ(back[15], 0);
    /* Short read at the end, none past it. */
    CHECK_EQ(sceMc2ReadFile(sk[0], "BASCUS-97472nico", back, 0x800 + 2 * 0x5800 - 4, 0x100), 4);
    CHECK_EQ(sceMc2ReadFile(sk[0], "BASCUS-97472nico", back, 0x100000, 0x100), 0);

    /* Byte-identical on the host. */
    {
        FILE *f = hostfs_fopen(CARD0 DIR "/BASCUS-97472nico", "rb");

        CHECK(f != NULL);
        if (f) {
            CHECK_EQ(fseek(f, 0x800 + 0x5800, SEEK_SET), 0);
            CHECK_EQ(fread(back, 1, sizeof back, f), sizeof back);
            CHECK(memcmp(back, data, sizeof data) == 0);
            fclose(f);
        }
    }

    /* The game's listing of its directory: ".", "..", then the file. */
    CHECK_EQ(sceMc2GetDir(sk[0], DIR "/*", 0, 18, list, &count), 0);
    CHECK_EQ(count, 3);
    CHECK(strcmp(list[0].name, ".") == 0);
    CHECK_EQ(list[0].attr, SDK_MC2_ATTR_DIR);
    CHECK_EQ(list[0].size, 3u);
    CHECK(strcmp(list[1].name, "..") == 0);
    CHECK_EQ(list[1].size, 3u);
    CHECK(strcmp(list[2].name, "BASCUS-97472nico") == 0);
    CHECK_EQ(list[2].attr, SDK_MC2_ATTR_FILE);
    CHECK_EQ(list[2].size, 0x800u + 2 * 0x5800);
    CHECK(list[2].modified.year >= 2024 && list[2].modified.month >= 1 && list[2].modified.month <= 12);
    CHECK(list[2].modified.day >= 1 && list[2].modified.day <= 31 && list[2].modified.hour < 24);
    CHECK_EQ(sizeof(SceMc2DirParam), 56u);

    /* Root lists no "." or ".."; one exact name lists itself. */
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", 0, 18, list, &count), 0);
    CHECK_EQ(count, 1);
    CHECK(strcmp(list[0].name, "BASCUS-97472nico") == 0);
    CHECK_EQ(list[0].size, 3u);
    CHECK_EQ(sceMc2GetDir(sk[0], DIR "/BASCUS-97472nico", 0, 1, list, &count), 0);
    CHECK_EQ(count, 1);
    CHECK_EQ(list[0].size, 0x800u + 2 * 0x5800);
    CHECK_EQ(sceMc2GetDir(sk[0], DIR "/nothing", 0, 1, list, &count), 0);
    CHECK_EQ(count, 0);

    /* Chdir hands back the old directory; relative names follow it. */
    {
        char prev[SDK_MC2_PATH_MAX];

        CHECK_EQ(sceMc2Chdir(sk[0], "..", prev), 0);
        CHECK(strcmp(prev, DIR) == 0);
        CHECK_EQ(sceMc2ReadFile(sk[0], "BASCUS-97472nico/BASCUS-97472nico", back, 0, 4), 4);
    }

    /* Delete: not while the directory has entries. */
    CHECK_EQ(sceMc2Delete(sk[0], DIR), E(ENOTEMPTY));
    CHECK_EQ(sceMc2Delete(sk[0], DIR "/BASCUS-97472nico"), 0);
    CHECK_EQ(sceMc2Delete(sk[0], DIR "/BASCUS-97472nico"), E(ENOENT));
    CHECK_EQ(sceMc2Delete(sk[0], DIR), 0);
    CHECK_EQ(host_type(CARD0 DIR), HOSTFS_NONE);
    CHECK_EQ(free_clusters(sk[0]), 7999);

    CHECK_EQ(sceMc2Sync(&cmd, NULL), -1);
    sceMc2DeleteSocket(sk[0]);
    sceMc2DeleteSocket(sk[1]);
    CHECK_EQ(sceMc2End(), 0);
}

static void test_errors(void)
{
    int sk[2], count;
    char buf[16];
    SceMc2DirParam list[2];
    char long_path[SDK_MC2_PATH_MAX + 1];

    start(sk);
    sceMc2GetInfo(sk[0], NULL); /* the new-card report */

    CHECK_EQ(sceMc2Mkdir(sk[0], "/a"), 0);
    CHECK_EQ(sceMc2Mkdir(sk[0], "/a"), E(EEXIST));
    CHECK_EQ(sceMc2Mkdir(sk[0], "/"), E(EEXIST));
    CHECK_EQ(sceMc2CreateFile(sk[0], "/a/f"), 0);
    CHECK_EQ(sceMc2CreateFile(sk[0], "/a/f"), E(EEXIST));
    CHECK_EQ(sceMc2Mkdir(sk[0], "/a/f"), E(EEXIST));
    CHECK_EQ(sceMc2Mkdir(sk[0], "/b/c"), E(ENOENT));
    CHECK_EQ(sceMc2CreateFile(sk[0], "/a/f/g"), E(ENOTDIR));
    CHECK_EQ(sceMc2Chdir(sk[0], "/a/f", NULL), E(ENOTDIR));
    CHECK_EQ(sceMc2Chdir(sk[0], "/b", NULL), E(ENOENT));
    CHECK_EQ(sceMc2GetDir(sk[0], "/a/f/*", 0, 2, list, &count), E(ENOTDIR));
    CHECK_EQ(sceMc2ReadFile(sk[0], "/a", buf, 0, 4), E(EINVAL));
    CHECK_EQ(sceMc2ReadFile(sk[0], "/a/none", buf, 0, 4), E(ENOENT));
    CHECK_EQ(sceMc2WriteFile(sk[0], "/a/none", buf, 0, 4), E(ENOENT));
    CHECK_EQ(sceMc2ReadFile(sk[0], "/a/f", buf, -1, 4), E(EINVAL));
    CHECK_EQ(sceMc2Delete(sk[0], "/"), E(EINVAL));

    /* Bad names: a 32-byte entry name, a path of 128 bytes or more. */
    CHECK_EQ(sceMc2Mkdir(sk[0], "/01234567890123456789012345678901"), E(ENAMETOOLONG));
    CHECK_EQ(sceMc2Mkdir(sk[0], "/0123456789012345678901234567890"), 0);
    memset(long_path, 'x', SDK_MC2_PATH_MAX);
    long_path[0] = '/';
    long_path[SDK_MC2_PATH_MAX] = 0;
    CHECK_EQ(sceMc2CreateFile(sk[0], long_path), E(ENAMETOOLONG));
    CHECK_EQ(sceMc2Sync(NULL, NULL), -1); /* refused at issue: nothing pending */
    CHECK_EQ(sceMc2Mkdir(sk[0], NULL), E(EINVAL));

    /* Traversal stays on the card. */
    CHECK_EQ(sceMc2Mkdir(sk[0], "../../../evil"), 0);
    CHECK_EQ(host_type(CARD0 "/evil"), HOSTFS_DIR);
    CHECK_EQ(host_type(ROOT "/evil"), HOSTFS_NONE);
    CHECK_EQ(sceMc2CreateFile(sk[0], "/evil/..\\..\\x"), 0);
    CHECK_EQ(host_type(CARD0 "/evil/..%5C..%5Cx"), HOSTFS_FILE);
    CHECK_EQ(sceMc2Mkdir(sk[0], "/evil/.."), E(EEXIST));
    CHECK_EQ(sceMc2CreateFile(sk[0], "/evil/C:"), 0);
    CHECK_EQ(host_type(CARD0 "/evil/C%3A"), HOSTFS_FILE);

    /* Sockets and init. */
    CHECK_EQ(sceMc2GetInfo(99, NULL), E(EID));
    CHECK_EQ(sceMc2GetInfo(5, NULL), E(EID));
    CHECK_EQ(sceMc2DeleteSocket(sk[1]), 0);
    CHECK_EQ(sceMc2DeleteSocket(sk[1]), E(EID));
    {
        SceMc2SocketParam p = {2, 4, 0};
        int n = 1, s;

        CHECK_EQ(sceMc2CreateSocket(&p, NULL), E(EINVAL));
        p.port = 3;
        p.slot = 1;
        CHECK_EQ(sceMc2CreateSocket(&p, NULL), E(EINVAL));
        p.slot = 0;
        while ((s = sceMc2CreateSocket(&p, NULL)) >= 0)
            n++;
        CHECK_EQ(s, E(ENFILE));
        CHECK_EQ(n, SDK_MC2_MAX_SOCKETS);
    }
    CHECK_EQ(sceMc2End(), 0);
    CHECK_EQ(sceMc2GetInfo(sk[0], NULL), E(EINIT));
    {
        SceMc2SocketParam p = {2, 2, 0};

        CHECK_EQ(sceMc2CreateSocket(&p, NULL), E(EINIT));
    }
}

static void test_card_full(void)
{
    int sk[2];
    uint8_t *big;
    int free_count;

    start(sk);
    sceMc2GetInfo(sk[0], NULL);
    CHECK_EQ(sceMc2Mkdir(sk[0], DIR), 0);
    CHECK_EQ(sceMc2CreateFile(sk[0], DIR "/big"), 0);
    free_count = free_clusters(sk[0]);
    CHECK_EQ(free_count, 7996);
    big = (uint8_t *)calloc((size_t)free_count + 1, SDK_MC2_CLUSTER_SIZE);
    CHECK(big != NULL);
    if (!big)
        return;

    /* One cluster more than is free: refused, the file untouched. */
    CHECK_EQ(sceMc2WriteFile(sk[0], DIR "/big", big, 0, (free_count + 1) * SDK_MC2_CLUSTER_SIZE), E(ENOSPC));
    CHECK_EQ(host_size(CARD0 DIR "/big"), 0);
    /* Exactly what is free fits. */
    CHECK_EQ(sceMc2WriteFile(sk[0], DIR "/big", big, 0, free_count * SDK_MC2_CLUSTER_SIZE - 5),
             free_count * SDK_MC2_CLUSTER_SIZE - 5);
    CHECK_EQ(free_clusters(sk[0]), 0);
    /* Within the last cluster still works; past it doesn't. */
    CHECK_EQ(sceMc2WriteFile(sk[0], DIR "/big", big, free_count * SDK_MC2_CLUSTER_SIZE - 5, 5), 5);
    CHECK_EQ(sceMc2WriteFile(sk[0], DIR "/big", big, free_count * SDK_MC2_CLUSTER_SIZE, 1), E(ENOSPC));
    /* A new directory entry needs a new cluster in the directory (it has
     * ".", ".." and "big": room for one more), a new directory one more. */
    CHECK_EQ(sceMc2CreateFile(sk[0], DIR "/small"), 0);
    CHECK_EQ(sceMc2CreateFile(sk[0], DIR "/small2"), E(ENOSPC));
    CHECK_EQ(sceMc2Mkdir(sk[0], "/x"), E(ENOSPC));
    /* Deleting gives the space back. */
    CHECK_EQ(sceMc2Delete(sk[0], DIR "/big"), 0);
    CHECK_EQ(free_clusters(sk[0]), 7996);
    free(big);
    sceMc2End();
}

static void test_cards_and_format(void)
{
    int sk[2], count;
    SceMc2InfoParam info;
    SceMc2DirParam list[4];

    start(sk);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(ENEW_DEVICE));
    CHECK_EQ(sceMc2Mkdir(sk[0], DIR), 0);

    /* Pull the card: no device. Put it back: new device, same contents. */
    CHECK_EQ(sdk_mc2_insert(0, 0), 0);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(ENODEV));
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", 0, 4, list, &count), E(ENODEV));
    CHECK_EQ(sdk_mc2_insert(0, 1), 0);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(ENEW_DEVICE));
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), 0);
    CHECK_EQ(info.freeClust, 7997);
    CHECK_EQ(sdk_mc2_insert(2, 1), -1);

    /* The second slot is its own folder. */
    CHECK_EQ(sdk_mc2_insert(1, 1), 0);
    CHECK_EQ(sceMc2GetInfo(sk[1], &info), E(ENEW_DEVICE));
    CHECK_EQ(sceMc2CreateFile(sk[1], "/f"), 0);
    CHECK_EQ(host_type(ROOT "/memcard1/f"), HOSTFS_FILE);
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", 0, 4, list, &count), 0);
    CHECK_EQ(count, 1);

    /* Unformat: everything goes, and the card reads as unformatted. */
    CHECK_EQ(sceMc2Chdir(sk[0], DIR, NULL), 0);
    CHECK_EQ(sceMc2Unformat(sk[0]), 0);
    CHECK_EQ(host_type(CARD0), HOSTFS_NONE);
    CHECK_EQ(host_type(ROOT "/memcard0.unformatted"), HOSTFS_FILE);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(EFORMAT));
    CHECK_EQ(info.freeClust, 0);
    CHECK_EQ(sceMc2Mkdir(sk[0], DIR), E(EFORMAT));
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", 0, 4, list, &count), E(EFORMAT));
    /* The other card is untouched. */
    CHECK_EQ(host_type(ROOT "/memcard1/f"), HOSTFS_FILE);

    /* Format: a blank card again, at the root. */
    CHECK_EQ(sceMc2Format(sk[0]), 0);
    CHECK_EQ(host_type(ROOT "/memcard0.unformatted"), HOSTFS_NONE);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), 0);
    CHECK_EQ(info.freeClust, 7999);
    CHECK_EQ(sceMc2CreateFile(sk[0], "g"), 0);
    CHECK_EQ(host_type(CARD0 "/g"), HOSTFS_FILE);
    /* Formatting erases a formatted card too. */
    CHECK_EQ(sceMc2Format(sk[0]), 0);
    CHECK_EQ(host_type(CARD0 "/g"), HOSTFS_NONE);

    /* No save root: no cards. */
    sdk_mc2_set_root(NULL);
    CHECK_EQ(sceMc2GetInfo(sk[0], &info), E(ENODEV));
    CHECK_EQ(sceMc2Format(sk[0]), E(ENODEV));
    sdk_mc2_set_root(ROOT);
    sceMc2End();
}

static void test_async(void)
{
    int sk[2], cmd = 0, result = 7, count = -1;
    SceMc2InfoParam info;
    SceMc2DirParam list[2];

    start(sk);
    /* One command at a time; its result waits until collected. */
    CHECK_EQ(sceMc2GetInfoAsync(sk[0], &info), 0);
    CHECK_EQ(info.freeClust, 7999);
    CHECK_EQ(sceMc2GetInfoAsync(sk[1], &info), E(EBUSY));
    CHECK_EQ(sceMc2MkdirAsync(sk[0], DIR), E(EBUSY));
    CHECK_EQ(sceMc2Mkdir(sk[0], DIR), E(EBUSY)); /* the synchronous call too */
    CHECK_EQ(host_type(CARD0 DIR), HOSTFS_NONE);
    CHECK_EQ(sceMc2CheckAsync(&cmd, &result), 1);
    CHECK_EQ(cmd, SDK_MC2_CMD_GETINFO);
    CHECK_EQ(result, E(ENEW_DEVICE));
    CHECK_EQ(sceMc2CheckAsync(&cmd, &result), -1);

    /* An error is the command's result, not the call's. */
    CHECK_EQ(sceMc2GetDirAsync(sk[0], DIR "/*", 0, 2, list, &count), 0);
    CHECK_EQ(sceMc2Sync(&cmd, &result), 1);
    CHECK_EQ(cmd, SDK_MC2_CMD_GETDIR);
    CHECK_EQ(result, E(ENOENT));
    CHECK_EQ(count, 0);

    CHECK_EQ(sceMc2MkdirAsync(sk[0], DIR), 0);
    CHECK_EQ(sceMc2Sync(NULL, &result), 1);
    CHECK_EQ(result, 0);
    CHECK_EQ(sceMc2CreateFileAsync(sk[0], DIR "/f"), 0);
    CHECK_EQ(sceMc2Sync(&cmd, NULL), 1);
    CHECK_EQ(cmd, SDK_MC2_CMD_CREATEFILE);
    CHECK_EQ(sceMc2WriteFileAsync(sk[0], DIR "/f", "abcd", 0, 4), 0);
    CHECK_EQ(sceMc2Sync(&cmd, &result), 1);
    CHECK_EQ(cmd, SDK_MC2_CMD_WRITEFILE);
    CHECK_EQ(result, 4);
    {
        char back[4];

        CHECK_EQ(sceMc2ReadFileAsync(sk[0], DIR "/f", back, 1, 4), 0);
        CHECK_EQ(sceMc2Sync(&cmd, &result), 1);
        CHECK_EQ(cmd, SDK_MC2_CMD_READFILE);
        CHECK_EQ(result, 3);
        CHECK(memcmp(back, "bcd", 3) == 0);
    }
    /* End drops an uncollected result. */
    CHECK_EQ(sceMc2DeleteAsync(sk[0], DIR "/f"), 0);
    sceMc2End();
    CHECK_EQ(sceMc2Sync(NULL, NULL), -1);
}

static void test_listing(void)
{
    int sk[2], count, total = 0, off = 0;
    SceMc2DirParam list[5];
    static const char *const ico[] = {"BASCUS-97113ico", "BESCES-50760ico", "BISCPS-11003ico", "BISCPS-55001ico",
                                      "BISCPS-56001ico", "BISCPS-99999ico"};
    /* What the "ico" pattern lists: the game's own "...nico" directory too. */
    static const char *const found[] = {"BASCUS-97113ico", "BASCUS-97472nico", "BESCES-50760ico", "BISCPS-11003ico",
                                        "BISCPS-55001ico", "BISCPS-56001ico", "BISCPS-99999ico"};

    start(sk);
    sceMc2GetInfo(sk[0], NULL);
    for (size_t i = 0; i < sizeof ico / sizeof ico[0]; i++)
        CHECK_EQ(sceMc2Mkdir(sk[0], ico[sizeof ico / sizeof ico[0] - 1 - i]), 0);
    CHECK_EQ(sceMc2Mkdir(sk[0], "BASCUS-97472nico"), 0);

    /* The Ico-save search: every root entry ending "ico", five at a time,
     * sorted by name. */
    do {
        CHECK_EQ(sceMc2GetDir(sk[0], "/*ico", off, 5, list, &count), 0);
        for (int i = 0; i < count && total + i < 7; i++)
            CHECK(strcmp(list[i].name, found[total + i]) == 0);
        total += count;
        off += count;
    } while (count == 5);
    CHECK_EQ(total, 7);
    CHECK_EQ(sceMc2GetDir(sk[0], "/BISCPS-5?001ico", 0, 5, list, &count), 0);
    CHECK_EQ(count, 2);
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", 0, 0, NULL, &count), 0);
    CHECK_EQ(count, 0);
    CHECK_EQ(sceMc2GetDir(sk[0], "/*", -1, 5, list, &count), E(EINVAL));

    /* Leftovers from a crashed write and foreign host files aren't entries:
     * not listed, not counted, and they don't keep a directory alive. */
    write_host(CARD0 "/BASCUS-97472nico/data%tmp", "partial");
    write_host(CARD0 "/BASCUS-97472nico/x%2e", "odd");
    CHECK_EQ(sceMc2GetDir(sk[0], "/BASCUS-97472nico/*", 0, 5, list, &count), 0);
    CHECK_EQ(count, 2);
    CHECK_EQ(sceMc2Delete(sk[0], "/BASCUS-97472nico"), 0);
    CHECK_EQ(host_type(CARD0 "/BASCUS-97472nico"), HOSTFS_NONE);

    /* A crashed write's temp file doesn't block the next write. */
    CHECK_EQ(sceMc2CreateFile(sk[0], "/BASCUS-97113ico/f"), 0);
    write_host(CARD0 "/BASCUS-97113ico/f%tmp", "partial");
    CHECK_EQ(sceMc2WriteFile(sk[0], "/BASCUS-97113ico/f", "data", 0, 4), 4);
    CHECK_EQ(host_size(CARD0 "/BASCUS-97113ico/f"), 4);
    CHECK_EQ(host_type(CARD0 "/BASCUS-97113ico/f%tmp"), HOSTFS_NONE);
    sceMc2End();
}

int main(void)
{
    test_names();
    test_save_round_trip();
    test_errors();
    test_card_full();
    test_cards_and_format();
    test_async();
    test_listing();
    sdk_mc2_set_root(NULL);
    CHECK_EQ(remove_tree(ROOT), 0);
    return check_finish("test_sdk_mc2");
}
