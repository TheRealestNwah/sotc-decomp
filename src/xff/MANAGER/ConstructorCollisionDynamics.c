/* Resets a collision dynamics record: all zero, but for the two factors in the local copy. The Original's compiler reads
 * the local through long, which it takes not to overlap the floats, so the record gets zeros there as well. */
typedef struct {
    int unk0[3];
    float unkC;
    int unk10;
    float unk14;
    long unk18[3];
} CollisionDynamics;

typedef union {
    CollisionDynamics s;
    long l[6];
} CollisionDynamicsWords;

extern void *memset(void *, int, unsigned int);

void ConstructorCollisionDynamics(CollisionDynamicsWords *out)
{
    CollisionDynamics init;
    long *words = (long *)&init;
    float *unk14;
    float *unkC;
    register long word0 __asm__("$3"); /* Pinned: it lands in $a3 otherwise. */
    long word1;
    long word2;
    long word3;
    long word4;
    long word5;

    memset(&init, 0, sizeof(init));
    /* The loop note keeps the stores below going through the pointers until dead stores have been removed. */
    do {
        unk14 = &init.unk14;
        unkC = &init.unkC;
    } while (0);
    word0 = words[0];
    *unkC = 1.0f;
    *unk14 = 1.0f;
    word1 = words[1];
    word2 = words[2];
    word3 = words[3];
    word4 = words[4];
    word5 = words[5];
    out->l[0] = word0;
    out->l[1] = word1;
    out->l[2] = word2;
    out->l[3] = word3;
    out->l[4] = word4;
    out->l[5] = word5;
}
