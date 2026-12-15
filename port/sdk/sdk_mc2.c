#include "sdk_mc2.h"

#include "sdk_hostfs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Host paths are built in buffers of this size. */
#define HOST_PATH_MAX 4096
/* Path components a command can name: SDK_MC2_PATH_MAX bytes hold at most
 * this many. */
#define MAX_DEPTH (SDK_MC2_PATH_MAX / 2)
/* Suffix of the temporary files writes go through. '%' followed by
 * anything but two hex digits never comes out of the name mapping, so these
 * can't collide with a card entry and never list as one. */
#define TMP_SUFFIX "%tmp"

typedef struct Socket {
    int used;
    int card;
    char cwd[SDK_MC2_PATH_MAX]; /* absolute, "/" or "/a/b" */
} Socket;

static struct {
    char *root;
    int inserted[SDK_MC2_CARDS];
    int new_device[SDK_MC2_CARDS];
    int init;
    Socket sockets[SDK_MC2_MAX_SOCKETS];
    int pending, pending_cmd, pending_result;
    int ready; /* the defaults below are set */
} mc;

static void defaults(void)
{
    if (mc.ready)
        return;
    mc.ready = 1;
    mc.inserted[0] = 1;
    mc.new_device[0] = 1;
}

void sdk_mc2_set_root(const char *root)
{
    free(mc.root);
    mc.root = NULL;
    if (root) {
        size_t n = strlen(root);

        mc.root = (char *)malloc(n + 1);
        if (mc.root) {
            memcpy(mc.root, root, n + 1);
            /* No trailing separator, so joins come out clean. */
            while (n > 1 && (mc.root[n - 1] == '/' || mc.root[n - 1] == '\\'))
                mc.root[--n] = 0;
        }
    }
}

int sdk_mc2_insert(int card, int inserted)
{
    defaults();
    if (card < 0 || card >= SDK_MC2_CARDS)
        return -1;
    if (inserted && !mc.inserted[card])
        mc.new_device[card] = 1;
    mc.inserted[card] = inserted != 0;
    return 0;
}

void sdk_mc2_reset(void)
{
    memset(mc.sockets, 0, sizeof mc.sockets);
    memset(mc.inserted, 0, sizeof mc.inserted);
    memset(mc.new_device, 0, sizeof mc.new_device);
    mc.init = 0;
    mc.pending = 0;
    mc.ready = 0;
    defaults();
}

/* Names. */

/* Bytes kept as they are in host names: what Windows, macOS and Linux all
 * allow, '%' (the escape) left out. */
static int plain_byte(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return 1;
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return 1;
    return c != 0 && strchr(" !#$&'()+,-.;=@[]^_`{}~", c) != NULL;
}

/* Windows device names, which no folder or file may be called even with an
 * extension. */
static int reserved_name(const char *name)
{
    static const char *const names[] = {"CON", "PRN", "AUX", "NUL"};
    char base[5];
    size_t n = strcspn(name, ".");

    if (n < 3 || n > 4)
        return 0;
    for (size_t i = 0; i < n; i++)
        base[i] = (char)(name[i] >= 'a' && name[i] <= 'z' ? name[i] - 32 : name[i]);
    base[n] = 0;
    if (n == 3) {
        for (size_t i = 0; i < sizeof names / sizeof names[0]; i++)
            if (strcmp(base, names[i]) == 0)
                return 1;
        return 0;
    }
    return (memcmp(base, "COM", 3) == 0 || memcmp(base, "LPT", 3) == 0) && base[3] >= '0' && base[3] <= '9';
}

int sdk_mc2_host_name(const char *card_name, char *host, int host_size)
{
    static const char hex[] = "0123456789ABCDEF";
    size_t len = strlen(card_name);
    int reserved = reserved_name(card_name);
    int out = 0;

    if (len == 0 || len >= SDK_MC2_NAME_MAX)
        return -1;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)card_name[i];
        /* Escape what the host can't keep, plus a leading space, a trailing
         * dot or space (Windows drops them) and the first letter of a
         * device name. */
        int esc = !plain_byte(c) || (i == 0 && c == ' ') || (i == len - 1 && (c == '.' || c == ' ')) ||
                  (i == 0 && reserved);

        if (out + (esc ? 3 : 1) >= host_size)
            return -1;
        if (esc) {
            host[out++] = '%';
            host[out++] = hex[c >> 4];
            host[out++] = hex[c & 15];
        } else {
            host[out++] = (char)c;
        }
    }
    host[out] = 0;
    return out;
}

static int hex_digit(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

int sdk_mc2_card_name(const char *host_name, char *card, int card_size)
{
    char check[3 * SDK_MC2_NAME_MAX + 1];
    int out = 0;

    for (const char *p = host_name; *p; p++) {
        int c = (unsigned char)*p;

        if (c == '%') {
            int hi = hex_digit(p[1]), lo = hi < 0 ? -1 : hex_digit(p[2]);

            if (lo < 0)
                return -1;
            c = hi << 4 | lo;
            p += 2;
        }
        if (c == 0 || out + 1 >= card_size || out + 1 >= SDK_MC2_NAME_MAX)
            return -1;
        card[out++] = (char)c;
    }
    card[out] = 0;
    if (out == 0 || strcmp(card, ".") == 0 || strcmp(card, "..") == 0 || strchr(card, '/'))
        return -1;
    /* Only the one spelling the mapping makes, so each entry lists once. */
    if (sdk_mc2_host_name(card, check, (int)sizeof check) < 0 || strcmp(check, host_name) != 0)
        return -1;
    return out;
}

/* Paths on a card. */

typedef struct Path {
    int depth;
    char names[MAX_DEPTH][SDK_MC2_NAME_MAX];
} Path;

/* Resolves `path` against `cwd` ("." and ".." taken lexically; ".." at the
 * root stays there, as on the card). Returns 0 or an error code. */
static int resolve(const char *cwd, const char *path, Path *out)
{
    const char *parts[2] = {cwd, path};

    out->depth = 0;
    for (int k = path[0] == '/' ? 1 : 0; k < 2; k++) {
        const char *p = parts[k];

        while (*p) {
            size_t n;

            while (*p == '/')
                p++;
            n = strcspn(p, "/");
            if (n == 0)
                break;
            if (n == 1 && p[0] == '.') {
            } else if (n == 2 && p[0] == '.' && p[1] == '.') {
                if (out->depth > 0)
                    out->depth--;
            } else {
                if (n >= SDK_MC2_NAME_MAX)
                    return SDK_MC2_ENAMETOOLONG;
                if (out->depth == MAX_DEPTH)
                    return SDK_MC2_ENAMETOOLONG;
                memcpy(out->names[out->depth], p, n);
                out->names[out->depth][n] = 0;
                out->depth++;
            }
            p += n;
        }
    }
    return 0;
}

static void path_string(const Path *path, int depth, char *out, size_t size)
{
    size_t n = 0;

    out[0] = 0;
    for (int i = 0; i < depth; i++) {
        int w = snprintf(out + n, size - n, "/%s", path->names[i]);

        if (w < 0 || (size_t)w >= size - n)
            break;
        n += (size_t)w;
    }
    if (n == 0)
        snprintf(out, size, "/");
}

static int card_dir(int card, char *out, size_t size)
{
    int n = snprintf(out, size, "%s/memcard%d", mc.root, card);

    return n < 0 || (size_t)n >= size ? -1 : n;
}

/* The host path of a card path's first `depth` names. Returns 0, or -1 if
 * it doesn't fit. */
static int host_path(int card, const Path *path, int depth, char *out, size_t size)
{
    int n = card_dir(card, out, size);

    if (n < 0)
        return -1;
    for (int i = 0; i < depth; i++) {
        size_t len = (size_t)n;

        if (len + 2 >= size)
            return -1;
        out[len++] = '/';
        n = sdk_mc2_host_name(path->names[i], out + len, (int)(size - len));
        if (n < 0)
            return -1;
        n += (int)len;
    }
    return 0;
}

static int marker_path(int card, char *out, size_t size)
{
    int n = snprintf(out, size, "%s/memcard%d.unformatted", mc.root, card);

    return n < 0 || (size_t)n >= size ? -1 : 0;
}

/* Card state. */

static int card_formatted(int card)
{
    char p[HOST_PATH_MAX];
    HostfsStat st;

    if (marker_path(card, p, sizeof p) != 0 || hostfs_stat(p, &st) != 0)
        return 0;
    return st.type == HOSTFS_NONE;
}

/* 0 when the socket's card can take file commands, else an error code. */
static int card_ready(int card)
{
    if (!mc.root || !mc.inserted[card])
        return SDK_MC2_ENODEV;
    if (!card_formatted(card))
        return SDK_MC2_EFORMAT;
    return 0;
}

/* Walks the card entries of a host directory. */
typedef struct Entry {
    char name[SDK_MC2_NAME_MAX];
    char host[HOST_PATH_MAX];
    HostfsStat st;
} Entry;

typedef struct Listing {
    const char *dir;
    Entry *entries;
    int count, cap, error;
} Listing;

static int collect(void *user, const char *host_name)
{
    Listing *l = (Listing *)user;
    char name[SDK_MC2_NAME_MAX];
    Entry *e;

    if (sdk_mc2_card_name(host_name, name, (int)sizeof name) < 0)
        return 0; /* not a card entry (temporary files among them) */
    if (l->count == l->cap) {
        int cap = l->cap ? l->cap * 2 : 16;
        Entry *grown = (Entry *)realloc(l->entries, (size_t)cap * sizeof(Entry));

        if (!grown) {
            l->error = 1;
            return 1;
        }
        l->entries = grown;
        l->cap = cap;
    }
    e = &l->entries[l->count];
    memcpy(e->name, name, sizeof name);
    if (snprintf(e->host, sizeof e->host, "%s/%s", l->dir, host_name) >= (int)sizeof e->host ||
        hostfs_stat(e->host, &e->st) != 0 || e->st.type == HOSTFS_NONE)
        return 0;
    l->count++;
    return 0;
}

static int by_name(const void *a, const void *b)
{
    return strcmp(((const Entry *)a)->name, ((const Entry *)b)->name);
}

/* Lists a directory's card entries sorted by name. A missing directory is
 * empty. Returns 0, or -1 (nothing to free). */
static int list_dir(const char *dir, Listing *l)
{
    HostfsStat st;

    memset(l, 0, sizeof *l);
    l->dir = dir;
    if (hostfs_stat(dir, &st) != 0)
        return -1;
    if (st.type == HOSTFS_NONE)
        return 0;
    if (hostfs_list(dir, collect, l) < 0 || l->error) {
        free(l->entries);
        return -1;
    }
    if (l->count > 1)
        qsort(l->entries, (size_t)l->count, sizeof(Entry), by_name);
    return 0;
}

static uint32_t clusters_for(uint64_t bytes)
{
    return (uint32_t)((bytes + SDK_MC2_CLUSTER_SIZE - 1) / SDK_MC2_CLUSTER_SIZE);
}

/* Clusters a directory takes for `entries` entries, "." and ".." added. */
static uint32_t dir_clusters(int entries)
{
    return (uint32_t)(entries + 2 + 1) / 2;
}

/* Clusters used by a directory and everything under it; -1 on host error. */
static int64_t usage(const char *dir, int depth)
{
    Listing l;
    int64_t total;

    if (depth > MAX_DEPTH || list_dir(dir, &l) != 0)
        return -1;
    total = dir_clusters(l.count);
    for (int i = 0; i < l.count && total >= 0; i++) {
        if (l.entries[i].st.type == HOSTFS_DIR) {
            int64_t sub = usage(l.entries[i].host, depth + 1);

            total = sub < 0 ? -1 : total + sub;
        } else {
            total += clusters_for(l.entries[i].st.size);
        }
    }
    free(l.entries);
    return total;
}

static int64_t free_clusters(int card)
{
    char dir[HOST_PATH_MAX];
    int64_t used;

    if (card_dir(card, dir, sizeof dir) < 0 || (used = usage(dir, 0)) < 0)
        return -1;
    return used >= SDK_MC2_CLUSTERS ? 0 : SDK_MC2_CLUSTERS - used;
}

/* Entries directly in a host directory; -1 on host error. */
static int entry_count(const char *dir)
{
    Listing l;
    int n;

    if (list_dir(dir, &l) != 0)
        return -1;
    n = l.count;
    free(l.entries);
    return n;
}

/* Removes everything under a host directory (and the directory itself
 * when `self`). Returns 0, or -1. */
static int remove_tree(const char *dir, int self);

static int remove_entry(void *user, const char *name)
{
    const char *dir = (const char *)user;
    char p[HOST_PATH_MAX];
    HostfsStat st;

    if (snprintf(p, sizeof p, "%s/%s", dir, name) >= (int)sizeof p || hostfs_stat(p, &st) != 0)
        return 1;
    if (st.type == HOSTFS_DIR)
        return remove_tree(p, 1) != 0;
    return hostfs_remove(p) != 0;
}

static int remove_tree(const char *dir, int self)
{
    HostfsStat st;

    if (hostfs_stat(dir, &st) != 0)
        return -1;
    if (st.type == HOSTFS_NONE)
        return 0;
    if (hostfs_list(dir, remove_entry, (void *)dir) != 0)
        return -1;
    return self ? hostfs_rmdir(dir) : 0;
}

/* Checks the directories leading to a path's last name. Returns 0 or an
 * error code. */
static int check_parents(int card, const Path *path)
{
    char p[HOST_PATH_MAX];
    HostfsStat st;

    for (int i = 1; i < path->depth; i++) {
        if (host_path(card, path, i, p, sizeof p) != 0 || hostfs_stat(p, &st) != 0)
            return SDK_MC2_EDEVICE_BROKEN;
        if (st.type == HOSTFS_NONE)
            return SDK_MC2_ENOENT;
        if (st.type != HOSTFS_DIR)
            return SDK_MC2_ENOTDIR;
    }
    return 0;
}

/* Resolves a command's path and stats it. Returns 0 or an error code. */
static int lookup(const Socket *s, const char *name, Path *path, char *host, size_t size, HostfsStat *st)
{
    int r = resolve(s->cwd, name, path);

    if (r == 0)
        r = check_parents(s->card, path);
    if (r == 0 && (host_path(s->card, path, path->depth, host, size) != 0 || hostfs_stat(host, st) != 0))
        r = SDK_MC2_EDEVICE_BROKEN;
    /* The card's root always exists, even before its folder does. */
    if (r == 0 && path->depth == 0)
        st->type = HOSTFS_DIR;
    return r;
}

static int tmp_path(const char *host, char *out, size_t size)
{
    int n = snprintf(out, size, "%s%s", host, TMP_SUFFIX);

    return n < 0 || (size_t)n >= size ? -1 : 0;
}

/* Dates. */

static void date_from_time(int64_t utc, SceMc2DateParam *d)
{
    /* Japan time; days to a civil date after Howard Hinnant's algorithm. */
    int64_t t = utc + 9 * 3600, days = t / 86400, secs = t % 86400;
    int64_t z, era, doe, yoe, doy, mp, y;

    if (secs < 0) {
        secs += 86400;
        days--;
    }
    z = days + 719468;
    era = (z >= 0 ? z : z - 146096) / 146097;
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = yoe + era * 400;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    d->resv = 0;
    d->day = (uint8_t)(doy - (153 * mp + 2) / 5 + 1);
    d->month = (uint8_t)(mp < 10 ? mp + 3 : mp - 9);
    d->year = (uint16_t)(y + (d->month <= 2));
    d->hour = (uint8_t)(secs / 3600);
    d->min = (uint8_t)(secs / 60 % 60);
    d->sec = (uint8_t)(secs % 60);
}

static void fill_entry(SceMc2DirParam *e, const char *name, const HostfsStat *st, int entries)
{
    memset(e, 0, sizeof *e);
    date_from_time(st->ctime, &e->created);
    date_from_time(st->mtime, &e->modified);
    if (st->type == HOSTFS_DIR) {
        e->attr = SDK_MC2_ATTR_DIR;
        e->size = (uint32_t)(entries + 2);
    } else {
        e->attr = SDK_MC2_ATTR_FILE;
        e->size = (uint32_t)st->size;
    }
    memcpy(e->name, name, strlen(name) + 1);
}

/* '*' any run of bytes, '?' any one byte. */
static int glob_match(const char *pat, const char *name)
{
    const char *star = NULL, *resume = NULL;

    while (*name) {
        if (*pat == '*') {
            star = pat++;
            resume = name;
        } else if (*pat == '?' || *pat == *name) {
            pat++;
            name++;
        } else if (star) {
            pat = star + 1;
            name = ++resume;
        } else {
            return 0;
        }
    }
    while (*pat == '*')
        pat++;
    return *pat == 0;
}

/* Commands: each returns its result, 0 (or a byte count) or a negative
 * error. */

static int cmd_getinfo(int card, SceMc2InfoParam *info)
{
    int64_t free_count = 0;
    int r;

    if (info)
        memset(info, 0, sizeof *info);
    if (!mc.root || !mc.inserted[card])
        return SDK_MC2_ERROR(SDK_MC2_ENODEV);
    r = card_formatted(card) ? 0 : SDK_MC2_EFORMAT;
    if (r == 0 && (free_count = free_clusters(card)) < 0)
        return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    if (info)
        info->freeClust = (int)free_count;
    if (mc.new_device[card]) {
        mc.new_device[card] = 0;
        return SDK_MC2_ERROR(SDK_MC2_ENEW_DEVICE);
    }
    return r ? SDK_MC2_ERROR(r) : 0;
}

static int cmd_format(int card, int formatted)
{
    char dir[HOST_PATH_MAX], marker[HOST_PATH_MAX];

    if (!mc.root || !mc.inserted[card])
        return SDK_MC2_ERROR(SDK_MC2_ENODEV);
    if (card_dir(card, dir, sizeof dir) < 0 || marker_path(card, marker, sizeof marker) != 0 ||
        remove_tree(dir, 1) != 0)
        return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    if (formatted) {
        HostfsStat st;

        if (hostfs_stat(marker, &st) != 0 || (st.type != HOSTFS_NONE && hostfs_remove(marker) != 0))
            return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    } else {
        char tmp[HOST_PATH_MAX];

        if (hostfs_mkdirs(mc.root) != 0 || tmp_path(marker, tmp, sizeof tmp) != 0 ||
            hostfs_write_atomic(marker, tmp, NULL, 0) != 0)
            return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    }
    /* Every socket on the card is back at the root. */
    for (int i = 0; i < SDK_MC2_MAX_SOCKETS; i++)
        if (mc.sockets[i].used && mc.sockets[i].card == card)
            snprintf(mc.sockets[i].cwd, sizeof mc.sockets[i].cwd, "/");
    return 0;
}

static int cmd_getdir(Socket *s, const char *pattern, int offset, int maxent, SceMc2DirParam *list, int *count)
{
    char dirpath[SDK_MC2_PATH_MAX], host[HOST_PATH_MAX];
    const char *slash = strrchr(pattern, '/'), *pat = slash ? slash + 1 : pattern;
    Path path;
    HostfsStat st;
    Listing l;
    int r, n = 0, seen = 0;

    if (count)
        *count = 0;
    if ((r = card_ready(s->card)) != 0)
        return SDK_MC2_ERROR(r);
    if (offset < 0 || maxent < 0 || (maxent > 0 && !list))
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    if (strlen(pat) >= SDK_MC2_NAME_MAX)
        return SDK_MC2_ERROR(SDK_MC2_ENAMETOOLONG);
    /* The directory part: "" for a bare pattern, "/" for "/x". */
    if (slash) {
        size_t len = (size_t)(slash - pattern);

        memcpy(dirpath, pattern, len);
        dirpath[len] = 0;
        if (len == 0)
            snprintf(dirpath, sizeof dirpath, "/");
    } else {
        dirpath[0] = 0;
    }
    if ((r = lookup(s, dirpath, &path, host, sizeof host, &st)) != 0)
        return SDK_MC2_ERROR(r);
    if (st.type == HOSTFS_NONE)
        return SDK_MC2_ERROR(SDK_MC2_ENOENT);
    if (st.type != HOSTFS_DIR)
        return SDK_MC2_ERROR(SDK_MC2_ENOTDIR);
    if (list_dir(host, &l) != 0)
        return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);

    /* A subdirectory lists "." and ".." first; the root lists neither. */
    if (path.depth > 0) {
        for (int k = 0; k < 2; k++) {
            const char *name = k == 0 ? "." : "..";
            char p[HOST_PATH_MAX];
            HostfsStat dst;
            int entries;

            if (!glob_match(pat, name))
                continue;
            if (seen++ < offset || n >= maxent)
                continue;
            if (k == 0) {
                dst = st;
                entries = l.count;
            } else {
                if (host_path(s->card, &path, path.depth - 1, p, sizeof p) != 0 || hostfs_stat(p, &dst) != 0 ||
                    (entries = entry_count(p)) < 0) {
                    free(l.entries);
                    return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
                }
                dst.type = HOSTFS_DIR;
            }
            fill_entry(&list[n++], name, &dst, entries);
        }
    }
    for (int i = 0; i < l.count && n < maxent; i++) {
        int entries = 0;

        if (!glob_match(pat, l.entries[i].name) || seen++ < offset)
            continue;
        if (l.entries[i].st.type == HOSTFS_DIR && (entries = entry_count(l.entries[i].host)) < 0) {
            free(l.entries);
            return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
        }
        fill_entry(&list[n++], l.entries[i].name, &l.entries[i].st, entries);
    }
    free(l.entries);
    if (count)
        *count = n;
    return 0;
}

static int cmd_chdir(Socket *s, const char *name, char *prev)
{
    char host[HOST_PATH_MAX];
    Path path;
    HostfsStat st;
    int r;

    if ((r = card_ready(s->card)) != 0 || (r = lookup(s, name, &path, host, sizeof host, &st)) != 0)
        return SDK_MC2_ERROR(r);
    if (st.type == HOSTFS_NONE)
        return SDK_MC2_ERROR(SDK_MC2_ENOENT);
    if (st.type != HOSTFS_DIR)
        return SDK_MC2_ERROR(SDK_MC2_ENOTDIR);
    if (prev)
        memcpy(prev, s->cwd, SDK_MC2_PATH_MAX);
    path_string(&path, path.depth, s->cwd, sizeof s->cwd);
    return 0;
}

/* Mkdir and CreateFile: a new entry in an existing directory. */
static int cmd_create(Socket *s, const char *name, int dir)
{
    char host[HOST_PATH_MAX], parent[HOST_PATH_MAX], tmp[HOST_PATH_MAX];
    Path path;
    HostfsStat st;
    int64_t free_count;
    int r, entries;
    uint32_t need;

    if ((r = card_ready(s->card)) != 0 || (r = lookup(s, name, &path, host, sizeof host, &st)) != 0)
        return SDK_MC2_ERROR(r);
    if (path.depth == 0 || st.type != HOSTFS_NONE)
        return SDK_MC2_ERROR(SDK_MC2_EEXIST);
    if (host_path(s->card, &path, path.depth - 1, parent, sizeof parent) != 0 ||
        (entries = entry_count(parent)) < 0 || (free_count = free_clusters(s->card)) < 0)
        return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    /* The parent may need another cluster for the entry; a directory needs
     * one of its own for "." and "..". */
    need = dir_clusters(entries + 1) - dir_clusters(entries) + (dir ? dir_clusters(0) : 0);
    if (need > free_count)
        return SDK_MC2_ERROR(SDK_MC2_ENOSPC);
    if (hostfs_mkdirs(parent) != 0)
        return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    if (dir)
        r = hostfs_mkdir(host);
    else
        r = tmp_path(host, tmp, sizeof tmp) != 0 ? -1 : hostfs_write_atomic(host, tmp, NULL, 0);
    return r == 0 ? 0 : SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
}

static int cmd_delete(Socket *s, const char *name)
{
    char host[HOST_PATH_MAX];
    Path path;
    HostfsStat st;
    int r;

    if ((r = card_ready(s->card)) != 0 || (r = lookup(s, name, &path, host, sizeof host, &st)) != 0)
        return SDK_MC2_ERROR(r);
    if (path.depth == 0)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    if (st.type == HOSTFS_NONE)
        return SDK_MC2_ERROR(SDK_MC2_ENOENT);
    if (st.type == HOSTFS_DIR) {
        int entries = entry_count(host);

        if (entries < 0)
            return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
        if (entries > 0)
            return SDK_MC2_ERROR(SDK_MC2_ENOTEMPTY);
        /* Only stray temporary files can be left in it. */
        r = remove_tree(host, 1);
    } else {
        r = hostfs_remove(host);
    }
    return r == 0 ? 0 : SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
}

/* Reads a whole host file into a new buffer of at least `min_size` bytes
 * (zero-filled past the file). Returns 0, or -1. */
static int load_file(const char *host, uint64_t size, uint64_t min_size, uint8_t **out)
{
    uint64_t cap = size > min_size ? size : min_size;
    uint8_t *buf = (uint8_t *)calloc(1, cap ? (size_t)cap : 1);
    FILE *f;
    int ok;

    if (!buf)
        return -1;
    f = hostfs_fopen(host, "rb");
    ok = f && (size == 0 || fread(buf, 1, (size_t)size, f) == size);
    if (f)
        fclose(f);
    if (!ok) {
        free(buf);
        return -1;
    }
    *out = buf;
    return 0;
}

static int cmd_rw(Socket *s, const char *name, void *rbuf, const void *wbuf, int offset, int size)
{
    char host[HOST_PATH_MAX], tmp[HOST_PATH_MAX];
    Path path;
    HostfsStat st;
    uint8_t *data;
    int r;

    if ((r = card_ready(s->card)) != 0 || (r = lookup(s, name, &path, host, sizeof host, &st)) != 0)
        return SDK_MC2_ERROR(r);
    if (st.type == HOSTFS_NONE)
        return SDK_MC2_ERROR(SDK_MC2_ENOENT);
    if (st.type != HOSTFS_FILE || offset < 0 || size < 0 || (size > 0 && !(rbuf || wbuf)))
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    if (rbuf) {
        uint64_t avail = (uint64_t)offset < st.size ? st.size - (uint64_t)offset : 0;
        int n = (uint64_t)size < avail ? size : (int)avail;

        if (n > 0) {
            FILE *f = hostfs_fopen(host, "rb");
            int ok = f && fseek(f, offset, SEEK_SET) == 0 && fread(rbuf, 1, (size_t)n, f) == (size_t)n;

            if (f)
                fclose(f);
            if (!ok)
                return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
        }
        return n;
    }

    {
        uint64_t end = (uint64_t)offset + (uint64_t)size;
        uint64_t new_size = end > st.size ? end : st.size;
        uint32_t grow = clusters_for(new_size) - clusters_for(st.size);

        if (grow > 0) {
            int64_t free_count = free_clusters(s->card);

            if (free_count < 0)
                return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
            if (grow > free_count)
                return SDK_MC2_ERROR(SDK_MC2_ENOSPC);
        }
        if (load_file(host, st.size, new_size, &data) != 0)
            return SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
        if (size > 0)
            memcpy(data + offset, wbuf, (size_t)size);
        r = tmp_path(host, tmp, sizeof tmp) != 0 ? -1 : hostfs_write_atomic(host, tmp, data, (size_t)new_size);
        free(data);
        return r == 0 ? size : SDK_MC2_ERROR(SDK_MC2_EDEVICE_BROKEN);
    }
}

/* libmc2 */

int sceMc2Init(int option)
{
    (void)option;
    defaults();
    mc.init = 1;
    return 0;
}

int sceMc2End(void)
{
    memset(mc.sockets, 0, sizeof mc.sockets);
    mc.pending = 0;
    mc.init = 0;
    return 0;
}

int sceMc2CreateSocket(const SceMc2SocketParam *param, void *buffer)
{
    (void)buffer;
    if (!mc.init)
        return SDK_MC2_ERROR(SDK_MC2_EINIT);
    if (!param || param->port < 2 || param->port >= 2 + SDK_MC2_CARDS || param->slot != 0)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    for (int i = 0; i < SDK_MC2_MAX_SOCKETS; i++) {
        if (!mc.sockets[i].used) {
            mc.sockets[i].used = 1;
            mc.sockets[i].card = param->port - 2;
            snprintf(mc.sockets[i].cwd, sizeof mc.sockets[i].cwd, "/");
            return i;
        }
    }
    return SDK_MC2_ERROR(SDK_MC2_ENFILE);
}

static Socket *socket_of(int socket)
{
    if (socket < 0 || socket >= SDK_MC2_MAX_SOCKETS || !mc.sockets[socket].used)
        return NULL;
    return &mc.sockets[socket];
}

int sceMc2DeleteSocket(int socket)
{
    Socket *s;

    if (!mc.init)
        return SDK_MC2_ERROR(SDK_MC2_EINIT);
    if (!(s = socket_of(socket)))
        return SDK_MC2_ERROR(SDK_MC2_EID);
    s->used = 0;
    return 0;
}

/* The checks every command makes before it is issued. Returns 0 or an
 * error. */
static int issue(int socket, const char *path, Socket **s)
{
    if (!mc.init)
        return SDK_MC2_ERROR(SDK_MC2_EINIT);
    if (!(*s = socket_of(socket)))
        return SDK_MC2_ERROR(SDK_MC2_EID);
    if (mc.pending)
        return SDK_MC2_ERROR(SDK_MC2_EBUSY);
    if (path && strlen(path) >= SDK_MC2_PATH_MAX)
        return SDK_MC2_ERROR(SDK_MC2_ENAMETOOLONG);
    return 0;
}

static int done(int cmd, int result)
{
    mc.pending = 1;
    mc.pending_cmd = cmd;
    mc.pending_result = result;
    return 0;
}

#define ISSUE(socket, path)                       \
    Socket *s;                                    \
    int err = issue((socket), (path), &s);        \
    if (err != 0)                                 \
        return err;

int sceMc2GetInfoAsync(int socket, SceMc2InfoParam *info)
{
    ISSUE(socket, NULL)
    return done(SDK_MC2_CMD_GETINFO, cmd_getinfo(s->card, info));
}

int sceMc2FormatAsync(int socket)
{
    ISSUE(socket, NULL)
    return done(SDK_MC2_CMD_FORMAT, cmd_format(s->card, 1));
}

int sceMc2UnformatAsync(int socket)
{
    ISSUE(socket, NULL)
    return done(SDK_MC2_CMD_UNFORMAT, cmd_format(s->card, 0));
}

int sceMc2GetDirAsync(int socket, const char *pattern, int offset, int maxent, SceMc2DirParam *list, int *count)
{
    if (!pattern)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, pattern)
        return done(SDK_MC2_CMD_GETDIR, cmd_getdir(s, pattern, offset, maxent, list, count));
    }
}

int sceMc2ChdirAsync(int socket, const char *path, char *prev)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_CHDIR, cmd_chdir(s, path, prev));
    }
}

int sceMc2MkdirAsync(int socket, const char *path)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_MKDIR, cmd_create(s, path, 1));
    }
}

int sceMc2CreateFileAsync(int socket, const char *path)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_CREATEFILE, cmd_create(s, path, 0));
    }
}

int sceMc2DeleteAsync(int socket, const char *path)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_DELETE, cmd_delete(s, path));
    }
}

int sceMc2ReadFileAsync(int socket, const char *path, void *buffer, int offset, int size)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_READFILE, cmd_rw(s, path, buffer, NULL, offset, size));
    }
}

int sceMc2WriteFileAsync(int socket, const char *path, const void *buffer, int offset, int size)
{
    if (!path)
        return SDK_MC2_ERROR(SDK_MC2_EINVAL);
    {
        ISSUE(socket, path)
        return done(SDK_MC2_CMD_WRITEFILE, cmd_rw(s, path, NULL, buffer, offset, size));
    }
}

int sceMc2CheckAsync(int *cmd, int *result)
{
    return sceMc2Sync(cmd, result);
}

int sceMc2Sync(int *cmd, int *result)
{
    if (!mc.pending)
        return -1;
    if (cmd)
        *cmd = mc.pending_cmd;
    if (result)
        *result = mc.pending_result;
    mc.pending = 0;
    return 1;
}

/* Issue, then collect: the start's error or the command's result. */
static int finish(int started)
{
    int result;

    if (started != 0)
        return started;
    sceMc2Sync(NULL, &result);
    return result;
}

int sceMc2GetInfo(int socket, SceMc2InfoParam *info)
{
    return finish(sceMc2GetInfoAsync(socket, info));
}

int sceMc2Format(int socket)
{
    return finish(sceMc2FormatAsync(socket));
}

int sceMc2Unformat(int socket)
{
    return finish(sceMc2UnformatAsync(socket));
}

int sceMc2GetDir(int socket, const char *pattern, int offset, int maxent, SceMc2DirParam *list, int *count)
{
    return finish(sceMc2GetDirAsync(socket, pattern, offset, maxent, list, count));
}

int sceMc2Chdir(int socket, const char *path, char *prev)
{
    return finish(sceMc2ChdirAsync(socket, path, prev));
}

int sceMc2Mkdir(int socket, const char *path)
{
    return finish(sceMc2MkdirAsync(socket, path));
}

int sceMc2CreateFile(int socket, const char *path)
{
    return finish(sceMc2CreateFileAsync(socket, path));
}

int sceMc2Delete(int socket, const char *path)
{
    return finish(sceMc2DeleteAsync(socket, path));
}

int sceMc2ReadFile(int socket, const char *path, void *buffer, int offset, int size)
{
    return finish(sceMc2ReadFileAsync(socket, path, buffer, offset, size));
}

int sceMc2WriteFile(int socket, const char *path, const void *buffer, int offset, int size)
{
    return finish(sceMc2WriteFileAsync(socket, path, buffer, offset, size));
}
