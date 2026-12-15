/* Host file system calls, in a scratch directory under the test's working
 * directory. */
#include "check.h"
#include "sdk_hostfs.h"

#include <stdlib.h>
#include <string.h>

#define ROOT "hostfs_scratch"
/* "Saves é" with a non-ASCII byte pair, as a user profile name might have. */
#define WIDE ROOT "/Saves \xC3\xA9"

/* Removes a tree made of directories and files, depth first. */
static int remove_tree(const char *path);

static int remove_entry(void *user, const char *name)
{
    const char *dir = (const char *)user;
    size_t n = strlen(dir) + strlen(name) + 2;
    char *p = (char *)malloc(n);

    if (!p)
        return -1;
    snprintf(p, n, "%s/%s", dir, name);
    remove_tree(p);
    free(p);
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

static int count_entry(void *user, const char *name)
{
    (void)name;
    (*(int *)user)++;
    return 0;
}

static int stop_at_second(void *user, const char *name)
{
    (void)name;
    return ++*(int *)user == 2 ? 7 : 0;
}

static size_t read_all(const char *path, char *buf, size_t cap)
{
    FILE *f = hostfs_fopen(path, "rb");
    size_t n;

    if (!f)
        return (size_t)-1;
    n = fread(buf, 1, cap, f);
    fclose(f);
    return n;
}

static void test_dirs_and_files(void)
{
    HostfsStat st;
    int count = 0;
    char buf[64];

    CHECK_EQ(hostfs_stat(ROOT "/missing", &st), 0);
    CHECK_EQ(st.type, HOSTFS_NONE);

    CHECK_EQ(hostfs_mkdirs(WIDE "/a/b"), 0);
    CHECK_EQ(hostfs_stat(WIDE "/a/b", &st), 0);
    CHECK_EQ(st.type, HOSTFS_DIR);
    /* Already there: fine. */
    CHECK_EQ(hostfs_mkdirs(WIDE "/a/b"), 0);
    CHECK_EQ(hostfs_mkdir(WIDE "/a/b"), -1);

    CHECK_EQ(hostfs_write_atomic(WIDE "/a/f", WIDE "/a/f.tmp", "hello", 5), 0);
    CHECK_EQ(hostfs_stat(WIDE "/a/f", &st), 0);
    CHECK_EQ(st.type, HOSTFS_FILE);
    CHECK_EQ(st.size, 5u);
    CHECK(st.mtime > 0);
    CHECK_EQ(hostfs_stat(WIDE "/a/f.tmp", &st), 0);
    CHECK_EQ(st.type, HOSTFS_NONE);

    /* Replacing keeps one file, with the new contents. */
    CHECK_EQ(hostfs_write_atomic(WIDE "/a/f", WIDE "/a/f.tmp", "hi", 2), 0);
    CHECK_EQ(read_all(WIDE "/a/f", buf, sizeof buf), 2u);
    CHECK(memcmp(buf, "hi", 2) == 0);
    CHECK_EQ(hostfs_write_atomic(WIDE "/a/empty", WIDE "/a/empty.tmp", NULL, 0), 0);
    CHECK_EQ(hostfs_stat(WIDE "/a/empty", &st), 0);
    CHECK_EQ(st.type, HOSTFS_FILE);
    CHECK_EQ(st.size, 0u);

    /* A file in the way of a directory. */
    CHECK_EQ(hostfs_mkdirs(WIDE "/a/f/x"), -1);
    /* Writing into a missing directory fails and leaves nothing. */
    CHECK_EQ(hostfs_write_atomic(WIDE "/nope/f", WIDE "/nope/f.tmp", "x", 1), -1);

    CHECK_EQ(hostfs_list(WIDE "/a", count_entry, &count), 0);
    CHECK_EQ(count, 3); /* b, f, empty */
    count = 0;
    CHECK_EQ(hostfs_list(WIDE "/a", stop_at_second, &count), 7);
    CHECK_EQ(count, 2);
    CHECK_EQ(hostfs_list(WIDE "/nope", count_entry, &count), -1);

    CHECK_EQ(hostfs_rmdir(WIDE "/a"), -1); /* not empty */
    CHECK_EQ(hostfs_remove(WIDE "/a/f"), 0);
    CHECK_EQ(hostfs_remove(WIDE "/a/f"), -1);
    CHECK_EQ(hostfs_rmdir(WIDE "/a/b"), 0);
}

int main(void)
{
    remove_tree(ROOT);
    test_dirs_and_files();
    CHECK_EQ(remove_tree(ROOT), 0);
    return check_finish("test_sdk_hostfs");
}
