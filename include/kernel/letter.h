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
    int state;
    int x4;
    int x8;
    int type;
    LetterType *lt;
    int x14;
    void *data;
    void *data2;
    int x20;
} Letter;

Letter *create_letter(void **out_data, void **out_data2, int type, int a3, int a4);
void init_letter(void *arg0, int *arg1, int *arg2);
int is_hope_letter_type(void *arg0, int arg1);
int get_letter_contents_data(void *arg0);

#endif /* KERNEL_LETTER_H */
