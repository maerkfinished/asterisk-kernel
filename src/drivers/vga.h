#ifndef VGA_H
#define VGA_H

#include <stdint.h>
#include <stddef.h>
#include "../kernel/libraries/string.h"

#define PRINT_CLR     0x00FFFFFF


typedef struct {
    volatile uint32_t *base;
    size_t size;
    uint16_t width;
    uint16_t height;
    uint16_t pitch;
    uint8_t  bpp;
} buffer;

extern uint32_t cursor_x;
extern uint32_t cursor_y;
extern bool quiet_mode;


void configure_cursor(bool enabled);
void printint(int num, uint32_t bg, uint32_t fg);
void update_cursor(uint32_t x, uint32_t y);
void clear(uint32_t color);
void scroll(int32_t scroll_len, uint32_t bg, uint32_t fg);
void print(string str, uint32_t bg, uint32_t fg);
void printchar(char c, uint32_t bg, uint32_t fg);
void printhex(uint32_t hex, uint32_t bg, uint32_t fg);
void blank();


void display_init(
	volatile uint32_t* framebuffer_addr,
	uint32_t width,
	uint32_t height,
	uint32_t pitch,
	uint32_t bpp
);


#endif
