#pragma once

#include <stdint.h>

extern uint8_t framebuffer[144][160];
extern void setPixel(int x, int y, uint8_t color);
extern void drawFramebuffer(void);