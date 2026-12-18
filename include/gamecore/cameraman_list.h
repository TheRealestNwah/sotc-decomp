#ifndef GAMECORE_CAMERAMAN_LIST_H
#define GAMECORE_CAMERAMAN_LIST_H

typedef struct { int a; int n; int man[5]; } CameraMen;

void *get_cameraman(int i);
void *get_cameraman_camera_obj(int i);
int employ_cameraman(void *m);
void change_main_cameraman(int arg0);
int get_main_cameraman_id(void);
int is_main_cameraman_exist(void);
int get_total_cameraman(void);
int get_max_cameraman(void);

#endif /* GAMECORE_CAMERAMAN_LIST_H */
