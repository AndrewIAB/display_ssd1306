#pragma once

#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64
#define SSD1306_FRAMEBUFFER_SIZE 1024

#define SSD1306_PAGE_SIZE 128

void ssd1306_set_pixel(unsigned char val, char* framebuffer, unsigned char x, unsigned char y);
char ssd1306_get_pixel(char* framebuffer, unsigned char x, unsigned char y);

void ssd1306_update(char* framebuffer);

void ssd1306_set_image(char* framebuffer, const char* buf, int width, int height);

void ssd1306_set_invert(int val);
