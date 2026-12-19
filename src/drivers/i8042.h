
#ifndef IPS2_H
#define IPS2_H

#define IPS2_DATA 0x60
#define IPS2_CMD  0x64


void ps2ackmouse();
void ps2write(uint16_t port, uint8_t data);
int ps2c_init();


#endif
