/*
 * Host file system calls for the SDK adapters that keep files on the PC
 * (the memory card folders of ADR 0013).
 *
 * Paths are UTF-8 with '/' separators on every host. On Windows they are
 * converted to UTF-16 for the wide-character API, so a save root under a
 * user profile with a non-ASCII name works.
 */
#ifndef SOTC_PORT_SDK_HOSTFS_H
#define SOTC_PORT_SDK_HOSTFS_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    HOSTFS_NONE = 0,
    HOSTFS_FILE = 1,
    HOSTFS_DIR = 2,
};

typedef struct HostfsStat {
    int type;            /* HOSTFS_NONE, HOSTFS_FILE or HOSTFS_DIR */
    uint64_t size;       /* bytes, files only */
    int64_t mtime;       /* last write, seconds since 1970 UTC */
    int64_t ctime;       /* creation on Windows, status change elsewhere */
} HostfsStat;

/* Fills `st` (type HOSTFS_NONE when nothing is there). Returns 0, or -1 on
 * any other error. */
int hostfs_stat(const char *path, HostfsStat *st);
/* Each returns 0, or -1. */
int hostfs_mkdir(const char *path);
int hostfs_rmdir(const char *path);
int hostfs_remove(const char *path);
/* Creates `path` and any missing parents. */
int hostfs_mkdirs(const char *path);
FILE *hostfs_fopen(const char *path, const char *mode);

/* Calls `fn` with each entry name in a directory, "." and ".." left out.
 * Stops early when `fn` returns nonzero and returns that value; otherwise
 * returns 0, or -1 when the directory can't be read. */
int hostfs_list(const char *path, int (*fn)(void *user, const char *name), void *user);

/* Replaces `path` with `size` bytes crash-safely: writes them to `tmp_path`
 * (same directory), flushes it to disk, then renames it over `path`. A
 * crash leaves either the old or the new file, plus at most a stray
 * `tmp_path`. Returns 0, or -1 (and removes `tmp_path`). */
int hostfs_write_atomic(const char *path, const char *tmp_path, const void *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif
