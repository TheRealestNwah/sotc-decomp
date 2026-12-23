#ifndef KERNEL_LETTER_H
#define KERNEL_LETTER_H

typedef struct {
    int x0;
    int size;
    void (*init)(void *);
    int xC;
    int extra;
    void (*post)(void *);
} LetterType;

typedef struct {
    int refs;
    float delay;
    float elapsed;
    int type;
    LetterType *lt;
    int x14;
    void *data;
    void *data2;
    int initialized;
} Letter;

Letter *create_letter(void **out_data, void **out_data2, int type, int a3, int a4);
void init_letter(Letter *letter, int *arg1, int *arg2);
int is_hope_letter_type(Letter *letter, int type);
void *get_letter_contents_data(Letter *letter);
void increment_letter_refcount(Letter *letter);
int decrement_letter_refcount(Letter **letter);
int is_letter_reach_time(Letter *letter, float dt);
int is_init_letter_called(Letter *letter);
LetterType *get_reference_letter_type(Letter *letter);
int get_letter_receiver_obj_group(Letter *letter);
void *get_letter_receiver_data(Letter *letter);

#endif /* KERNEL_LETTER_H */
