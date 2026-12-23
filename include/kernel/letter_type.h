#ifndef KERNEL_LETTER_TYPE_H
#define KERNEL_LETTER_TYPE_H

#define NB_LETTER_TYPES 20

typedef struct {
    int x0;
    int size;
    void (*init)(void *);
    int (*filter)(void *, void *);
    int extra;
    void (*post)(void *);
} LetterType;

void constructor_letter_type(LetterType *type);
int entry_new_letter_type(LetterType *type);
void init_letter_type_store(void);

#endif /* KERNEL_LETTER_TYPE_H */
