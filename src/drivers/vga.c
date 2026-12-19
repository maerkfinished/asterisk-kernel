#include "vga.h"
#define FONT8x16_IMPLEMENTATION
#include "font8x16.h"
#include "driver.h"
#include "../kernel/libraries/hwreg.h"
#include "../kernel/libraries/stdmem.h"
#include "../kernel/libraries/math.h"

extern const string hex_chars;
uint32_t cursor_x = 0;
uint32_t cursor_y = 0;
bool quiet_mode = false;
buffer VGA;


void_driver_t VGA_DRIVER = {
    .name = "VGA Standard Driver",
    .version = "0.6.5 ALPHA",
    .init = blank,
};


static void hw_update_cursor() {
    cursor_x = 0;
    cursor_y = 0;
    return;

    // This part of the code is deprecated since version 0.6.5
    //uint16_t pos = 0;

    // outb(REG_CRTC_ADDR, REG_CUR_LOC_HIGH);
    // pos |= ((uint16_t) inb(REG_CRTC_DATA)) << 8;

    // outb(REG_CRTC_ADDR, REG_CUR_LOC_LOW);
    // pos |= inb(REG_CRTC_DATA);

    // cursor_x = pos % VGA_WIDTH;
    // cursor_y = pos / VGA_WIDTH;
}

static inline uint32_t vgaconvlin(uint32_t x, uint32_t y) {
    return y * (VGA.pitch / 4) + x;
}


static void wbufvga(size_t idx, uint32_t color) {

    if (idx < VGA.size) {
	    VGA.base[idx] = color;
    }

}
// Unused function, it comes from the VGA 0.5 rewrite
// static uint16_t rbufvga(size_t idx) {
//     if (idx < VGATXT_BUF.size) return VGATXT_BUF.base[idx]; else return 0;
// }

static void _rawPrintchar(uint32_t pos, char c, uint32_t bg, uint32_t fg) {
	if (!c) return;

	uint8_t* bitmap = font8x16[(uint8_t) c];
	uint32_t _Tpos = 0;

	for (uint32_t y = 0; y < 16; y++) {

		uint8_t _Sc = bitmap[y];
		for (uint32_t x = 0; x < 8; x++) {
			_Tpos = pos + vgaconvlin(x, y);
			if (_Sc & (0x80 >> x)) VGA.base[_Tpos] = fg;
			else VGA.base[_Tpos] = bg;
		}
	}
}


void configure_cursor(bool enabled) {

    return;
    // Deprecated since version 0.6.5
    outb(REG_CRTC_ADDR, REG_CUR_START); 
    if (!enabled) {
        outb(REG_CRTC_DATA, REG_CUR_DISABLE);
        return;
    }

    outb(REG_CRTC_DATA, REG_CUR_ENABLE_T);
    outb(REG_CRTC_ADDR, REG_CUR_END);
    outb(REG_CRTC_DATA, REG_CUR_ENABLE_B);
}

void printint(int num, uint32_t bg, uint32_t fg) {
    if (quiet_mode) return;

    if (bg == 0) {
        bg = PRINT_CLR;
    }
    if (fg == 0) {
        fg = PRINT_CLR;
    }
    string buf = (string) num;

    if (num == 0) {
        printchar('0', bg, fg);
        return;
    } else if (num < 0) {
        printchar('-', bg, fg);
        num = -num;
    }

    int i = 0;
    while (num > 0) {
        buf[i] = '0' + (num % 10);
        i++;
        num /= 10;
    }
    while (i > 0) {
        i--;
	printchar(buf[i], bg, fg);
    }

}

static void backspace_cursor() {

    return;

    cursor_x = VGA.width;
    cursor_y --;

    uint32_t pos = vgaconvlin(cursor_x, cursor_y);
    uint32_t end = VGA.width;
    size_t i     = 1;

    while (i < end && ((char) (VGA.base[pos - i] & 0xFF) == '\0' || (char) (VGA.base[pos - i] & 0xFF) == ' ')) {
        i++;
    }
    i--;

    if (i + 1 <= pos) {
        pos -= i;
        if (pos % VGA.width == 0) {
            pos--;
        }
        
        cursor_x = pos % VGA.width;
        cursor_y = pos / VGA.width;
        if (cursor_x == (uint32_t) VGA.width - 1) {
            printchar(pos, ' ', 0);
        }

        update_cursor(cursor_x, cursor_y);
    } else {
        update_cursor(0, 0);
    }
}


void update_cursor(uint32_t x, uint32_t y) {
    if (x >= VGA.width) x = 0;
    if (y >= VGA.height) y = 0;

    cursor_x = x;
    cursor_y = y;
    return;

    uint32_t pos = vgaconvlin(x, y);


    // Deprecated since version 0.6.5
    outb(REG_CRTC_ADDR, 0x0F);
    outb(REG_CRTC_DATA, pos & 0xFF);

    outb(REG_CRTC_ADDR, 0x0E);
    outb(REG_CRTC_DATA, (pos >> 8) & 0xFF);
}

void clear(uint32_t color) {

    for (size_t i = 0; i < VGA.size; i++) {
        wbufvga(i, color);
    }

    update_cursor(0, 0);
}

void scroll(int32_t scroll_len, uint32_t bg, uint32_t fg) {
    if (scroll_len == 0) return;
    if (bg == 0) {
        bg = PRINT_CLR;
    }
    if (fg == 0) {
        fg = PRINT_CLR;
    }

    return;


    int32_t shift = scroll_len * VGA.width;
    size_t keep  = VGA.size - shift;

    memmove(VGA.base, VGA.base + shift, keep * sizeof(VGA.size));

    if (scroll_len < 0) {
        for (int32_t i = abs(shift); i > 0; i--) {
	    cursor_x = i % VGA.width;
	    cursor_y = i / VGA.height;
	    printchar(' ', bg, fg);
        }
    } else {
        for (size_t i = keep; i < VGA.size; i++) {
	    cursor_x = i % VGA.width;
            cursor_y = i / VGA.height;
	    printchar(' ', bg, fg);
        }
    }

}

void print(string str, uint32_t bg, uint32_t fg) {
    if (quiet_mode) return;

    for (size_t i = 0; str[i] != '\0'; i++) {
        printchar(str[i], bg, fg);
    }
}

void printchar(char c, uint32_t bg, uint32_t fg) {
    if (quiet_mode) return;

    uint32_t pos = vgaconvlin(cursor_x, cursor_y);
    if (c == '\n') {
        cursor_x = 0;
        cursor_y += 16;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x -= 8;
	    pos = vgaconvlin(cursor_x, cursor_y);
            _rawPrintchar(pos, '\0', bg, fg);
        } else {
            //backspace_cursor();
        }
    } else if (c == '\t') {
        for (uint8_t i = 0; i < 32; i += 8) {
            _rawPrintchar(pos + i, '\0', bg, fg);
            cursor_x += 8;
        }
    } else if (c == '\1') {
        if (cursor_x > 0) {
            cursor_x -= 8;
        } else {
            backspace_cursor();
        }
    } else if (c == '\2') {
        if (cursor_y > 0) {
            cursor_y -= 16;
        }
    } else if (c == '\3') {
        if (cursor_y < (uint32_t) VGA.height - 1) {
            cursor_y += 16;
        }
    }
    else if (c == '\4') {
        if (cursor_x < (uint32_t) VGA.width - 1) {
            cursor_x += 8;
        } else {
            cursor_x = 0;
            cursor_y += 16;
        }
    }
    else {
        _rawPrintchar(pos, c, bg, fg);
        cursor_x += 8;

        if (cursor_x >= VGA.width) {
            cursor_x = 0;
            cursor_y += 16;
        }
    }

    if (cursor_y >= VGA.height) {
        //scroll(1, 0, 0);
    }

    update_cursor(cursor_x, cursor_y);

}

void printhex(uint32_t hex, uint32_t bg, uint32_t fg) {
    if (quiet_mode) return;

    string buf = "0x00000000";

    for (int i = 9; i >= 2; i--) {
        buf[i] = hex_chars[hex & 0xF];
        hex >>= 4;
    }

    print(buf, bg, fg);

}


void display_init(
	volatile uint32_t* framebuffer_addr,
        uint32_t  width,
        uint32_t  height,
        uint32_t  pitch,
        uint32_t   bpp
) {
	
	extern buffer VGA;
	VGA = (buffer) {
		.base   = (volatile uint32_t*) framebuffer_addr,
		.size   = width * height,
		.width  = width,
		.height = height,
		.pitch  = pitch,
		.bpp    = bpp
	};

	hw_update_cursor();

}

void blank() {
	return;
}
