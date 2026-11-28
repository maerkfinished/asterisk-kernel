#ifndef PS2MAUZ_H
#define PS2MAUZ_H

typedef struct {
    int x;
    int y;
} coordinate;


coordinate get_mouse_pos();

int ps2_mauz_init();

#endif