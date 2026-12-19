#include <stdint.h>
#include "i8042.h"
#include "../kernel/libraries/hwreg.h"
#include "driver.h"

driver_t PS2_MINIPORT_DRIVER = {
	.name = "i8042 PS/2 Controller Driver",
	.version = "0.1 ALPHA",
	.init = ps2c_init
};


void ps2ackmouse() {
	while (inb(IPS2_CMD) & 1);
	outb(IPS2_CMD, 0xD4);
}

void ps2write(uint16_t port, uint8_t data) {
	if (port != IPS2_DATA || port != IPS2_CMD) return;

	while (inb(IPS2_CMD) & 1);
	outb(port, data);
}


int ps2c_init() {
	return 0;
}
