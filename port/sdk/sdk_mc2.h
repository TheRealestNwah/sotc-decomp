/*
 * libmc2 for the Native port: PS2 memory cards as folders on the PC
 * (ADR 0011, ADR 0013; contracts in docs/sdk-adapters.md).
 *
 * Each card is a folder, `<save root>/memcard0` for the card in the first
 * slot and `memcard1` for the second, whose subfolders and files are the
 * card's directories and files with byte-identical contents. Card names map
 * to host names by escaping the bytes a host can't keep as `%XX`; the
 * folder of a card that has never been written to need not exist (it reads
 * as an empty, formatted card). An unformatted card is a `memcardN.unformatted`
 * marker file beside the folder.
 *
 * Every command runs to completion when it is issued, so the asynchronous
 * calls finish at once and sceMc2Sync only hands back their result. As on
 * the PS2, one asynchronous command at a time: issuing another before its
 * result has been collected fails with SDK_MC2_EBUSY.
 */
#ifndef SOTC_PORT_SDK_MC2_H
#define SOTC_PORT_SDK_MC2_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Results: 0 or a byte count on success, otherwise a negative value whose
 * low 16 bits are one of these codes (the game reads only those bits). */
#define SDK_MC2_ERROR(code) ((int)(0x81010000u | (unsigned)(code)))
#define SDK_MC2_ENOENT 0x0002
#define SDK_MC2_EBUSY 0x0010
#define SDK_MC2_EEXIST 0x0011
#define SDK_MC2_ENODEV 0x0013
#define SDK_MC2_ENOTDIR 0x0014
#define SDK_MC2_EINVAL 0x0016
#define SDK_MC2_ENFILE 0x0017
#define SDK_MC2_ENOSPC 0x001C
#define SDK_MC2_EFORMAT 0x002F
#define SDK_MC2_ENOTEMPTY 0x005A
#define SDK_MC2_ENAMETOOLONG 0x005B
#define SDK_MC2_ENOTSUP 0x0086
#define SDK_MC2_EINIT 0x8001
#define SDK_MC2_EID 0x8002
#define SDK_MC2_EDEVICE_BROKEN 0x9001
#define SDK_MC2_EFILE_BROKEN 0x9002
#define SDK_MC2_ENEW_DEVICE 0x9003

#define SDK_MC2_CARDS 2
#define SDK_MC2_MAX_SOCKETS 8
/* Longest path a command takes, terminator included. */
#define SDK_MC2_PATH_MAX 128
/* Longest entry name, terminator included. */
#define SDK_MC2_NAME_MAX 32

/* The 8 MB card's geometry: 1 KB clusters, of which 8000 are allocatable
 * (the rest of the 8192 hold the superblock, the FAT and spare blocks).
 * Directory entries are 512 bytes, two per cluster; every directory holds
 * "." and ".." besides its entries. A blank card has 7999 free clusters. */
#define SDK_MC2_CLUSTER_SIZE 1024
#define SDK_MC2_CLUSTERS 8000

/* Card entry attributes, as the card stores them. */
#define SDK_MC2_ATTR_FILE 0x8417
#define SDK_MC2_ATTR_DIR 0x8427

/* Command numbers sceMc2CheckAsync and sceMc2Sync report (the port's own). */
enum {
    SDK_MC2_CMD_GETINFO = 1,
    SDK_MC2_CMD_FORMAT,
    SDK_MC2_CMD_UNFORMAT,
    SDK_MC2_CMD_GETDIR,
    SDK_MC2_CMD_CHDIR,
    SDK_MC2_CMD_MKDIR,
    SDK_MC2_CMD_CREATEFILE,
    SDK_MC2_CMD_DELETE,
    SDK_MC2_CMD_READFILE,
    SDK_MC2_CMD_WRITEFILE,
};

/* The socket parameters, as the game fills them. */
typedef struct SceMc2SocketParam {
    int type; /* 2 in the game */
    int port; /* 2: first card slot, 3: second */
    int slot; /* multitap slot, 0 */
} SceMc2SocketParam;

/* What sceMc2GetInfo fills. The game reads only the free cluster count; the
 * port leaves the other words 0. */
typedef struct SceMc2InfoParam {
    int reserve0;
    int reserve1;
    int freeClust;
    int reserve3;
} SceMc2InfoParam;

/* Times are Japan time (UTC+9), as the PS2 keeps them. */
typedef struct SceMc2DateParam {
    uint8_t resv;
    uint8_t sec;
    uint8_t min;
    uint8_t hour;
    uint8_t day;
    uint8_t month;
    uint16_t year;
} SceMc2DateParam;

/* One sceMc2GetDir entry, 56 bytes. For a directory, `size` is its entry
 * count, "." and ".." included. */
typedef struct SceMc2DirParam {
    SceMc2DateParam created;
    SceMc2DateParam modified;
    uint32_t size;
    uint16_t attr;
    uint16_t reserve;
    char name[SDK_MC2_NAME_MAX];
} SceMc2DirParam;

/* Host side. */

/* Sets the folder holding the cards (UTF-8; NULL: no cards). Doesn't
 * create it. */
void sdk_mc2_set_root(const char *root);
/* Inserts (1) or removes (0) the card in a slot (0 or 1). The first
 * sceMc2GetInfo after an insertion reports SDK_MC2_ENEW_DEVICE. Returns 0,
 * or -1 for a bad slot. */
int sdk_mc2_insert(int card, int inserted);
/* Closes every socket, forgets the pending command and leaves card 0
 * inserted and card 1 out; the root stays. */
void sdk_mc2_reset(void);
/* A card entry name to its host name and back. Each returns the length
 * written, or -1 when the name doesn't fit or (for the host name) isn't one
 * this mapping makes. */
int sdk_mc2_host_name(const char *card_name, char *host, int host_size);
int sdk_mc2_card_name(const char *host_name, char *card, int card_size);

/* libmc2 */

int sceMc2Init(int option);
int sceMc2End(void);
/* Returns a socket number (0 or more) or an error. `buffer` is the game's
 * work area, which the port does not need. */
int sceMc2CreateSocket(const SceMc2SocketParam *param, void *buffer);
int sceMc2DeleteSocket(int socket);

/* Each issues a command and returns 0, or an error if it can't be issued:
 * SDK_MC2_EINIT, SDK_MC2_EID (bad socket), SDK_MC2_EBUSY (a result not yet
 * collected) or SDK_MC2_ENAMETOOLONG. */
int sceMc2GetInfoAsync(int socket, SceMc2InfoParam *info);
int sceMc2FormatAsync(int socket);
int sceMc2UnformatAsync(int socket);
/* Lists the entries matching `pattern` ('*' and '?' in its last part),
 * skipping the first `offset`, at most `maxent` into `list`; `*count` gets
 * how many. */
int sceMc2GetDirAsync(int socket, const char *pattern, int offset, int maxent, SceMc2DirParam *list, int *count);
/* `prev`, when not NULL, gets the previous current directory
 * (SDK_MC2_PATH_MAX bytes). */
int sceMc2ChdirAsync(int socket, const char *path, char *prev);
int sceMc2MkdirAsync(int socket, const char *path);
int sceMc2CreateFileAsync(int socket, const char *path);
int sceMc2DeleteAsync(int socket, const char *path);
/* The results are byte counts. Writing past the end grows the file. */
int sceMc2ReadFileAsync(int socket, const char *path, void *buffer, int offset, int size);
int sceMc2WriteFileAsync(int socket, const char *path, const void *buffer, int offset, int size);

/* Collect the command's result: 1 with `*cmd` and `*result` filled (either
 * may be NULL), or -1 when there is none. sceMc2CheckAsync would return 0
 * for a command still running; on the port none is. */
int sceMc2CheckAsync(int *cmd, int *result);
int sceMc2Sync(int *cmd, int *result);

/* The synchronous calls: issue, then return the command's result. */
int sceMc2GetInfo(int socket, SceMc2InfoParam *info);
int sceMc2Format(int socket);
int sceMc2Unformat(int socket);
int sceMc2GetDir(int socket, const char *pattern, int offset, int maxent, SceMc2DirParam *list, int *count);
int sceMc2Chdir(int socket, const char *path, char *prev);
int sceMc2Mkdir(int socket, const char *path);
int sceMc2CreateFile(int socket, const char *path);
int sceMc2Delete(int socket, const char *path);
int sceMc2ReadFile(int socket, const char *path, void *buffer, int offset, int size);
int sceMc2WriteFile(int socket, const char *path, const void *buffer, int offset, int size);

#ifdef __cplusplus
}
#endif

#endif
