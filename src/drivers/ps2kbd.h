#ifndef PS2_KEYBD
#define PS2_KEYBD

#include "ps2.h"

typedef struct {
    const int key;
    int val;
} dict_hex[];



char kbd_getchar();

int ps2_keyboard_init();

#endif