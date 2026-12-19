#include "../kernel/libraries/hwreg.h"
#include "../kernel/libraries/math.h"
#include "vga.h"
#include "ps2mauz.h"
#include "ps2.h"
#include "driver.h"
#include "../init/init.h"

driver_t PS2_MAUZ_DRIVER = {
    .name = "PS/2 Mouse Driver",
    .version = "0.1.3",
    .init = ps2_mauz_init
};


static int mouse_x = 0;
static int mouse_y = 0;
int mouse_x_max = 1000;
int mouse_y_max = 1000;
int mouse_id    = 0;
int mouse_pressed(int button) {

    if (!(inb(REG_PS2_STAT) & 0x01)) {
        return 0;
    }

    uint8_t dat = inb(REG_PS2_DATA);
    if ((dat >> 4) & 0) {
        return 0;
    }
    while (!(inb(REG_PS2_STAT) & 0x01));
    inb(REG_PS2_DATA);
    while (!(inb(REG_PS2_STAT) & 0x01));
    inb(REG_PS2_DATA);
    if (!(dat & 0x08)) {
        return 0;
    }
    if (button >= 0 && button <= 2) {
        return (dat >> button) & 1;
    }
    if (mouse_id != 0) {
        while(!(inb(REG_PS2_STAT) & 0x01));
        inb(REG_PS2_DATA);
    }

    return 0;
}
coordinate get_mouse_pos() {

    while (inb(REG_PS2_STAT) & 0x02);
    outb(REG_PS2_STAT, 0xD4);

    if (!(inb(REG_PS2_STAT) & 0x01)) {
        return (coordinate) {mouse_x, mouse_y};
    }

    uint8_t dat = inb(REG_PS2_DATA);
    if (!(dat & 0x08)) {
        return (coordinate) {mouse_x, mouse_y};
    }
    while (!(inb(REG_PS2_STAT) & 0x01));
    uint8_t x = inb(REG_PS2_DATA);
    while (!(inb(REG_PS2_STAT) & 0x01));
    uint8_t y = inb(REG_PS2_DATA);
    if (mouse_id != 0) {
        while(!(inb(REG_PS2_STAT) & 0x01));
        inb(REG_PS2_DATA);
    }

    if ((dat & 0x40) || (dat & 0x80)) {
        return (coordinate) {mouse_x, mouse_y};
    }

    int rel_x = x - ((dat << 4) & 0x100);
    int rel_y = y - ((dat << 3) & 0x100);
    mouse_x = clamp(mouse_x + rel_x, -1, mouse_x_max - 1);
    mouse_y = clamp(mouse_y - rel_y, -1, mouse_y_max - 1);



    return (coordinate) {mouse_x, mouse_y};
}

int ps2_mauz_init() {

    uint8_t result = 0xFE;
    while (result == 0xFE) {
        while (inb(REG_PS2_STAT) & 0x01) inb(REG_PS2_DATA); // DO NOT REMOVE

        while (inb(REG_PS2_STAT) & 0x02);

        print_status("PS2MAUZ: Testing data port 0xF5..", 3);
        outb(REG_PS2_DATA, 0xF5);
        while (!(inb(REG_PS2_STAT) & 0x01));
        result = inb(REG_PS2_DATA);
    }
    //while (inb(REG_PS2_DATA) == 0xFE) outb(REG_PS2_DATA, 0xF5);
    printhex(inb(REG_PS2_DATA), 0, 0x00FFFFFF);
    printchar('\n', 0, 0x00FFFFFF);
    while (inb(REG_PS2_DATA) != 0xFA); //printhex(inb(REG_PS2_DATA), 0);
    outb(REG_PS2_STAT, 0xD4);
    while (inb(REG_PS2_DATA) != 0xFA); //printhex(inb(REG_PS2_DATA), 0);
    printchar('1', 0, 0x00FFFFFF);
    outb(REG_PS2_DATA, 0xF4);
    while (inb(REG_PS2_DATA) != 0xFA);
    printchar('2', 0, 0x00FFFFFF);
    outb(REG_PS2_STAT, 0xEA);
    while (inb(REG_PS2_DATA) != 0xFA);
    printchar('3', 0, 0x00FFFFFF);
    // outb(REG_PS2_DATA, 0xF2);
    // while (inb(REG_PS2_DATA) != 0xFA);
    // printchar('4', 0, 0x00FFFFFF);
    outb(REG_PS2_STAT, 0xD4);
    outb(REG_PS2_DATA, 0xF2);
    while (inb(REG_PS2_DATA) == 0xFA);
    uint8_t tempres = inb(REG_PS2_DATA);
    if (tempres == 0xFA) {
        mouse_id = inb(REG_PS2_DATA);
        while (mouse_id == 0xFA) {
            outb(REG_PS2_STAT, 0xD4);
            outb(REG_PS2_DATA, 0xF2);
            mouse_id = inb(REG_PS2_DATA);
        }
    } else {
        mouse_id = tempres;
    }
    if (mouse_id >= 0xAA) {
        return 1;
    }
    printhex(mouse_id, 0, 0x00FFFFFF);

    return 0;

}
