#include "init.h"
#include "../drivers/vga.h"
#include "../drivers/i8042.h"
#include "../drivers/ps2kbd.h"
#include "../drivers/ps2mauz.h"

extern driver_t PS2_MINIPORT_DRIVER;
extern driver_t PS2_KEYBD_DRIVER;
extern driver_t PS2_MAUZ_DRIVER;


void print_kernel_logo(int x, int y) {
    update_cursor(x, y);

    printchar('\n', 0, 0);
    print("                     *                     \n", 0, 0x00FFFFFF);
    print("                    *%*                    \n", 0, 0x00FFFFFF);
    print("                  *%#$#%*                  \n", 0, 0x00FFFFFF);
    print("                *%#$&&&$#%*                \n", 0, 0x00FFFFFF);
    print("              *$$&&&@@@&&&$$*              \n", 0, 0x00FFFFFF);
    print("           *%$$$&&@@@@@@@&&$$$%*           \n", 0, 0x00FFFFFF);
    print("              *$$&&&@@@&&&$$*              \n", 0, 0x00FFFFFF);
    print("                *%$#&&&#$%*                \n", 0, 0x00FFFFFF);
    print("               %$&$%   %$&$%               \n", 0, 0x00FFFFFF);
    print("               ^%%^     ^%%^            ", 0, 0x00FFFFFF); print("x86\n", 0, 0x00FFFFFF);
    print("===========================================\n", 0, 0x00FFFFFF);
    print("              Asterisk Kernel              \n", 0, 0x00FFFFFF);
    print("             version 0-3.0.10              \n", 0, 0x00FFFFFF);
    print("===========================================\n", 0, 0x00FFFFFF);
}

void crash(string crash_msg) {
    uint32_t bg = 0x000000FF;
    uint32_t fg = 0x00FFFFFF;
    clear(bg);
    update_cursor(0, 0);

    printchar('\n', bg, fg);
    print("             *                             \n", bg, fg);
    print("            *%*                            \n", bg, fg);
    print("          *%#$#%*                          \n", bg, fg);
    print("        *%#$&&&$#%*                        \n", bg, fg);
    print("      *$$&&&@@@&&&$$*                      \n", bg, fg);
    print("   *%$$$&&@@@@@@@&&$$$%*                   \n", bg, fg);
    print("      *$$&&&@@@&&&$$*                      \n", bg, fg);
    print("        *%$#&&&#$%*                        \n", bg, fg);
    print("       %$&$%   %$&$%                       \n", bg, fg);
    print("       ^%%^     ^%%^                    ", bg, fg); print("x86\n", bg, fg);
    print("===========================================\n", bg, fg);
    print("     Asterisk Kernel      |     CRASH      \n", bg, fg);
    print("===========================================\n", bg, fg);
    print("                CRASH INFO:                \n", bg, fg);
    print("at address ", bg, fg); printhex((uint32_t) &crash_msg, bg, fg); print(", ", bg, fg);
    print(crash_msg, bg, fg);

    __asm__ volatile ("hlt");
}

bool print_status_first_time = true;
void print_status(string str, int sign) {
    if (!print_status_first_time) {
        printchar('\n', 0, 0);
    } else {
        print_status_first_time = false;
    }
    if (sign == 0) {
        print("[ ", 0, 0x00FFFFFF);
        print("OK", 0, 0x0000FF00);
        print(" ] ", 0, 0x00FFFFFF);
    }
    else if (sign == 1) {
        print("[ ", 0, 0x00FFFFFF);
        print("INF", 0, 0x00888888);
        print(" ] ", 0, 0x00FFFFFF);
    }
    else if (sign == 2) {
        print("[ ", 0, 0x00FFFFFF);
        print("WARN", 0, 0x00FFFF00);
        print(" ] ", 0, 0x00FFFFFF);
    }
    else if (sign == 3) {
        print("[ ", 0, 0x00FFFFFF);
        print("DBG", 0, 0x000000FF);
        print(" ] ", 0, 0x00FFFFFF);
    }
    else {
        print("[ ", 0, 0x00FFFFFF);
        print("ERR", 0, 0x00FF0000);
        print(" ] ", 0, 0x00FFFFFF);
    }
    print(str, 0, 0x00FFFFFF);
}


void init(bool quiet_mode) {

    quiet_mode = quiet_mode;
    configure_cursor(!quiet_mode);

    drivers_t int_drivers = {
	{0, &PS2_MINIPORT_DRIVER},
        {1, &PS2_KEYBD_DRIVER},
        //{2, &PS2_MAUZ_DRIVER},
    };

    print_status("Loading drivers..", 1);
    for (size_t i = 0; i < 2; i++) {
        int res = int_drivers[i].driver->init();
        print_status("Starting driver ", res > 0 ? 4 : 0);
        print(int_drivers[i].driver->name, 0, 0x00FFFFFF);
        print(" - ", 0, 0x00FFFFFF);
        print(int_drivers[i].driver->version, 0, 0x00FFFFFF);
        print("..", 0, 0x00FFFFFF);
    }


    // coordinate prev = {0, 0};
    // coordinate mouse = get_mouse_pos();
    // mouse_x_max = VGA_WIDTH;
    // mouse_y_max = VGA_HEIGHT;
    // while (!mouse_pressed(0)) {
    //     mouse = get_mouse_pos();
    //     if ((mouse.x != prev.x) && (mouse.y != prev.y)) {
    //         update_cursor(mouse.x, mouse.y);
    //     }
    // }

    while (1) {
	    printchar(kbd_getchar(), 0, 0x00FFFFFF);
    }


    while (1) {
        __asm__ volatile ("hlt");
    }

}
