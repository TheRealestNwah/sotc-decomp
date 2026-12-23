/* KERNEL hash tables of names. */
#include "kernel/str_hash.h"

extern char RO_00044978[];
extern void iosFree(void *);
extern void iosJumpRecoverPoint(void *, ...);
extern void *iosMallocAlign(void *, int, int);
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);

/* Bytes of work memory for a table of 1 << bits heads and count keys. */
int GetStrHashWorkBuffer(int bits, int count)
{
    return (4 << bits) + (count * 0x10) + 0x66;
}

void InitStrHash(StrHash *hash, void *partition, int size)
{
    int bits = -2;
    int i;

    while (size != 0) {
        size >>= 1;
        ++bits;
    }
    if (bits < 0)
        bits = 0;
    hash->size = 1 << bits;
    hash->table = iosMallocAlign(partition, hash->size * 4, 16);
    for (i = 0; i < hash->size; ++i)
        hash->table[i] = 0;
}

void AddStrHashKey(StrHash *hash, StrHashKey *k)
{
    int key = k->key;

    k->next = hash->table[key & (hash->size - 1)];
    hash->table[key & (hash->size - 1)] = k;
}

int MakeStrHashValue(const char *string)
{
    int value = 0;
    int parity;
    unsigned int offset;
    if (!string || strcmp("NULL", string) == 0)
        return 0;
    for (parity = 0; parity < 2; parity++)
        for (offset = parity; offset < strlen(string); offset += 2) {
            int product = value * 77;
            int character = (signed char)string[offset] - 45;
            value = product + character;
        }
    return value;
}

StrHashKey *SearchStrHashKey(StrHash *hash, int key)
{
    StrHashKey *e;
    for (e = hash->table[key & (hash->size - 1)]; e != 0; e = e->next) {
        if (key == e->key)
            return e;
    }
    return 0;
}

void ReleaseStrHashKeyAll(StrHash *hash)
{
    iosFree(hash->table);
    hash->table = 0;
    hash->size = 0;
}

void DeleteStrHashKey(StrHash *hash, StrHashKey *k)
{
    StrHashKey *e;
    StrHashKey *next;
    StrHashKey *prev;

    prev = 0;
    e = hash->table[k->key & (hash->size - 1)];
    while (e != 0) {
        next = e->next;
        if (k == e) {
            if (prev == 0) {
                hash->table[e->key & (hash->size - 1)] = next;
            } else {
                prev->next = next;
            }
            return;
        }
        prev = e;
        e = next;
    }
    iosJumpRecoverPoint(RO_00044978);
}
