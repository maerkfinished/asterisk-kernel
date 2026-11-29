#include "init.h"
#include "../drivers/vga.h"
#include "../drivers/ps2kbd.h"
#include "../drivers/ps2mauz.h"

extern driver_t PS2_KEYBD_DRIVER;
extern driver_t PS2_MAUZ_DRIVER;


void print_kernel_logo(int x, int y) {
    update_cursor(x, y);

    printchar('\n', 0);
    print("                     *                     \n", 0);
    print("                    *%*                    \n", 0);
    print("                  *%#$#%*                  \n", 0);
    print("                *%#$&&&$#%*                \n", 0);
    print("              *$$&&&@@@&&&$$*              \n", 0);
    print("           *%$$$&&@@@@@@@&&$$$%*           \n", 0);
    print("              *$$&&&@@@&&&$$*              \n", 0);
    print("                *%$#&&&#$%*                \n", 0);
    print("               %$&$%   %$&$%               \n", 0);
    print("               ^%%^     ^%%^            ", 0); print("x86\n", 0);
    print("===========================================\n", 0);
    print("              Asterisk Kernel              \n", 0);
    print("              version 0-3.0.1              \n", 0);
    print("===========================================\n", 0);
}

void print_crash(int x, int y, string crash_msg) {
    clear(0xF0);
    update_cursor(x, y);

    printchar('\n', 0xF0);
    print("             *                             \n", 0xF0);
    print("            *%*                            \n", 0xF0);
    print("          *%#$#%*                          \n", 0xF0);
    print("        *%#$&&&$#%*                        \n", 0xF0);
    print("      *$$&&&@@@&&&$$*                      \n", 0xF0);
    print("   *%$$$&&@@@@@@@&&$$$%*                   \n", 0xF0);
    print("      *$$&&&@@@&&&$$*                      \n", 0xF0);
    print("        *%$#&&&#$%*                        \n", 0xF0);
    print("       %$&$%   %$&$%                       \n", 0xF0);
    print("       ^%%^     ^%%^                    ", 0xF0); print("x86\n", 0xF0);
    print("===========================================\n", 0xF0);
    print("    Asterisk Kernel    |       CRASH       \n", 0xF0);
    print("===========================================\n", 0xF0);
    print("                CRASH INFO:                \n", 0xF0);
    print(crash_msg, 0xF0);
}

bool print_status_first_time = true;
void print_status(string str, int sign) {
    if (!print_status_first_time) {
        printchar('\n', 0);
    } else {
        print_status_first_time = false;
    }
    if (sign == 0) {
        print("[ ", 0);
        print("OK", 0x0A);
        print(" ] ", 0);
    }
    else if (sign == 1) {
        print("[ ", 0);
        print("INF", 0x08);
        print(" ] ", 0);
    }
    else if (sign == 2) {
        print("[ ", 0);
        print("WARN", 0x0E);
        print(" ] ", 0);
    }
    else {
        print("[ ", 0);
        print("ERR", 0x0C);
        print(" ] ", 0);
    }
    print(str, 0);
}


void init(bool quiet_mode) {

    quiet_mode = quiet_mode;
    configure_cursor(!quiet_mode);

    drivers_t int_drivers = {
        {0, &PS2_KEYBD_DRIVER},
        {1, &PS2_MAUZ_DRIVER},
    };

    print_status("Loading drivers..", 1);
    for (size_t i = 0; i < 2; i++) {
        int res = int_drivers[i].driver->init();
        print_status("Starting driver ", res > 0 ? 3 : 0);
        print(int_drivers[i].driver->name, 0);
        print(" - ", 0);
        print(int_drivers[i].driver->version, 0);
        print("..", 0);
    }


    coordinate prev = {0, 0};
    coordinate mouse = get_mouse_pos();
    mouse_x_max = VGA_WIDTH;
    mouse_y_max = VGA_HEIGHT;
    while (!mouse_pressed(0)) {
        mouse = get_mouse_pos();
        if ((mouse.x != prev.x) && (mouse.y != prev.y)) {
            update_cursor(mouse.x, mouse.y);
        }
    }
    printchar('A', 0);
    while (1) {
        printchar(kbd_getchar(), 0);
    }


    while (1) {
        __asm__ volatile ("hlt");
    }

}