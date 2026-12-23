#ifndef KERNEL_STR_HASH_H
#define KERNEL_STR_HASH_H

typedef struct StrHashKey {
    int key;
    int a, b;
    struct StrHashKey *next;
} StrHashKey;

typedef struct {
    int size;
    StrHashKey **table;
} StrHash;

int GetStrHashWorkBuffer(int bits, int count);
void InitStrHash(StrHash *hash, void *partition, int size);
void AddStrHashKey(StrHash *hash, StrHashKey *k);
int MakeStrHashValue(const char *string);
StrHashKey *SearchStrHashKey(StrHash *hash, int key);
void ReleaseStrHashKeyAll(StrHash *hash);
void DeleteStrHashKey(StrHash *hash, StrHashKey *k);

#endif /* KERNEL_STR_HASH_H */
