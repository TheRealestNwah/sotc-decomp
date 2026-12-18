#ifndef KERNEL_LETTER_MANAGER_H
#define KERNEL_LETTER_MANAGER_H

typedef struct {
    char pad0[0xC];
    int (*filter)(void *, void *);
} Receiver;

typedef struct {
    char pad0[0x1C];
    int post;
} Postman;

void doit_letter_manager(void);
void init_letter_manager(void);
void send_letter(int *arg0);

#endif /* KERNEL_LETTER_MANAGER_H */
