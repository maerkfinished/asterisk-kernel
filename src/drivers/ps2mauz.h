#ifndef PS2MAUZ_H
#define PS2MAUZ_H

typedef struct {
    int x;
    int y;
} coordinate;

extern int mouse_x_max;
extern int mouse_y_max;

int mouse_pressed(int button);
coordinate get_mouse_pos();

int ps2_mauz_init();

#endif