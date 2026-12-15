#if !defined(_WIN32)
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif
#endif

#include "sdk_hostfs.h"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <direct.h>
#include <io.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <wchar.h>
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

#ifdef _WIN32

/* UTF-8 to a newly allocated UTF-16 string, '/' turned into '\\'. */
static wchar_t *widen(const char *path)
{
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, NULL, 0);
    wchar_t *w;

    if (n <= 0)
        return NULL;
    w = (wchar_t *)malloc((size_t)n * sizeof(wchar_t));
    if (!w)
        return NULL;
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, w, n) != n) {
        free(w);
        return NULL;
    }
    for (int i = 0; i < n; i++)
        if (w[i] == L'/')
            w[i] = L'\\';
    return w;
}

static char *narrow(const wchar_t *w)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, NULL, 0, NULL, NULL);
    char *s;

    if (n <= 0)
        return NULL;
    s = (char *)malloc((size_t)n);
    if (!s)
        return NULL;
    if (WideCharToMultiByte(CP_UTF8, 0, w, -1, s, n, NULL, NULL) != n) {
        free(s);
        return NULL;
    }
    return s;
}

int hostfs_stat(const char *path, HostfsStat *st)
{
    wchar_t *w = widen(path);
    struct _stat64 s;
    int r;

    memset(st, 0, sizeof *st);
    if (!w)
        return -1;
    r = _wstat64(w, &s);
    free(w);
    if (r != 0)
        return 0;
    st->type = (s.st_mode & _S_IFDIR) ? HOSTFS_DIR : HOSTFS_FILE;
    st->size = st->type == HOSTFS_FILE ? (uint64_t)s.st_size : 0;
    st->mtime = (int64_t)s.st_mtime;
    st->ctime = (int64_t)s.st_ctime;
    return 0;
}

int hostfs_mkdir(const char *path)
{
    wchar_t *w = widen(path);
    int r;

    if (!w)
        return -1;
    r = _wmkdir(w);
    free(w);
    return r == 0 ? 0 : -1;
}

int hostfs_rmdir(const char *path)
{
    wchar_t *w = widen(path);
    int r;

    if (!w)
        return -1;
    r = _wrmdir(w);
    free(w);
    return r == 0 ? 0 : -1;
}

int hostfs_remove(const char *path)
{
    wchar_t *w = widen(path);
    int r;

    if (!w)
        return -1;
    r = _wremove(w);
    free(w);
    return r == 0 ? 0 : -1;
}

FILE *hostfs_fopen(const char *path, const char *mode)
{
    wchar_t *w = widen(path), *wm = widen(mode);
    FILE *f = NULL;

    if (w && wm)
        f = _wfopen(w, wm);
    free(w);
    free(wm);
    return f;
}

int hostfs_list(const char *path, int (*fn)(void *user, const char *name), void *user)
{
    size_t len = strlen(path);
    char *pattern = (char *)malloc(len + 3);
    wchar_t *w;
    WIN32_FIND_DATAW fd;
    HANDLE h;
    int r = 0;

    if (!pattern)
        return -1;
    memcpy(pattern, path, len);
    memcpy(pattern + len, "/*", 3);
    w = widen(pattern);
    free(pattern);
    if (!w)
        return -1;
    h = FindFirstFileW(w, &fd);
    free(w);
    if (h == INVALID_HANDLE_VALUE)
        return -1;
    do {
        char *name;

        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0)
            continue;
        name = narrow(fd.cFileName);
        if (!name) {
            r = -1;
            break;
        }
        r = fn(user, name);
        free(name);
    } while (r == 0 && FindNextFileW(h, &fd));
    FindClose(h);
    return r;
}

static int flush_file(FILE *f)
{
    if (fflush(f) != 0)
        return -1;
    return _commit(_fileno(f)) == 0 ? 0 : -1;
}

static int replace_file(const char *from, const char *to)
{
    wchar_t *wf = widen(from), *wt = widen(to);
    int ok = 0;

    if (wf && wt)
        ok = MoveFileExW(wf, wt, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
    free(wf);
    free(wt);
    return ok ? 0 : -1;
}

#else

int hostfs_stat(const char *path, HostfsStat *st)
{
    struct stat s;

    memset(st, 0, sizeof *st);
    if (stat(path, &s) != 0)
        return errno == ENOENT || errno == ENOTDIR ? 0 : -1;
    st->type = S_ISDIR(s.st_mode) ? HOSTFS_DIR : HOSTFS_FILE;
    st->size = st->type == HOSTFS_FILE ? (uint64_t)s.st_size : 0;
    st->mtime = (int64_t)s.st_mtime;
    st->ctime = (int64_t)s.st_ctime;
    return 0;
}

int hostfs_mkdir(const char *path)
{
    return mkdir(path, 0777) == 0 ? 0 : -1;
}

int hostfs_rmdir(const char *path)
{
    return rmdir(path) == 0 ? 0 : -1;
}

int hostfs_remove(const char *path)
{
    return unlink(path) == 0 ? 0 : -1;
}

FILE *hostfs_fopen(const char *path, const char *mode)
{
    return fopen(path, mode);
}

int hostfs_list(const char *path, int (*fn)(void *user, const char *name), void *user)
{
    DIR *d = opendir(path);
    struct dirent *e;
    int r = 0;

    if (!d)
        return -1;
    while (r == 0 && (e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;
        r = fn(user, e->d_name);
    }
    closedir(d);
    return r;
}

static int flush_file(FILE *f)
{
    if (fflush(f) != 0)
        return -1;
    return fsync(fileno(f)) == 0 ? 0 : -1;
}

static int replace_file(const char *from, const char *to)
{
    const char *slash;

    if (rename(from, to) != 0)
        return -1;
    /* Make the rename itself durable: sync the directory (best effort). */
    slash = strrchr(to, '/');
    if (slash) {
        size_t n = (size_t)(slash - to);
        char *dir = (char *)malloc(n + 2);

        if (dir) {
            int fd;

            if (n == 0)
                dir[n++] = '/';
            memcpy(dir, to, n);
            dir[n] = 0;
            fd = open(dir, O_RDONLY);
            if (fd >= 0) {
                fsync(fd);
                close(fd);
            }
            free(dir);
        }
    }
    return 0;
}

#endif

int hostfs_mkdirs(const char *path)
{
    size_t len = strlen(path);
    char *p = (char *)malloc(len + 1);
    HostfsStat st;
    int r = 0;

    if (!p)
        return -1;
    memcpy(p, path, len + 1);
    for (size_t i = 1; i <= len && r == 0; i++) {
        char c = p[i];

        if (c != '/' && c != '\\' && c != 0)
            continue;
        /* Skip a Windows drive ("C:") and repeated separators. */
        if (i > 0 && (p[i - 1] == ':' || p[i - 1] == '/' || p[i - 1] == '\\'))
            continue;
        p[i] = 0;
        if (hostfs_stat(p, &st) != 0)
            r = -1;
        else if (st.type == HOSTFS_NONE)
            r = hostfs_mkdir(p);
        else if (st.type != HOSTFS_DIR)
            r = -1;
        p[i] = c;
    }
    free(p);
    return r;
}

int hostfs_write_atomic(const char *path, const char *tmp_path, const void *data, size_t size)
{
    FILE *f = hostfs_fopen(tmp_path, "wb");
    int ok;

    if (!f)
        return -1;
    ok = (size == 0 || fwrite(data, 1, size, f) == size) && flush_file(f) == 0;
    ok = fclose(f) == 0 && ok;
    if (ok && replace_file(tmp_path, path) == 0)
        return 0;
    hostfs_remove(tmp_path);
    return -1;
}
