#ifndef INIT_H
#define INIT_H

#include <stdint.h>
#include "../kernel/libraries/string.h"
#include "../drivers/driver.h"

typedef struct {
    const int key;
    const driver_t *driver;
} drivers_t[];


void print_kernel_logo(int x, int y);
void print_status(string str, int useOkSign);
void crash(string crash_msg);

void init(bool quiet_mode);

#endif