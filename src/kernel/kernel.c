#include "../init/init.h"
#include "../drivers/driver.h"
#include "../drivers/vga.h"
#include "kernel_config.h"

typedef struct {
	volatile uint32_t* framebuffer_addr;
	uint16_t  width;
	uint16_t  height;
	uint16_t  pitch;
	uint8_t   bpp;
} __attribute__((packed)) BootInfo;

extern void display_init(
        volatile uint32_t* framebuffer_addr,
        uint32_t width,
        uint32_t height,
        uint32_t pitch,
        uint32_t  bpp
);


void kernel_main(BootInfo *bootinfo) {

    BootInfo S_bootinfo = *bootinfo;
    display_init(
	    (volatile uint32_t*) S_bootinfo.framebuffer_addr,
	    S_bootinfo.width,
	    S_bootinfo.height,
	    S_bootinfo.pitch,
	    S_bootinfo.bpp
    );

    if (QUIET) {
            clear(0);
            configure_cursor(false);
    } else {
        print_kernel_logo(0, cursor_y);
    }

    init(QUIET_INIT);
    
}
