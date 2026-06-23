#include "image_ssd1306.h"

#include <stdio.h>
#include <stdint.h>

#include "control_ssd1306.h"

#define BIT_MASK(X) (1 << (X))
#define GET_BIT(VAL, X) ((VAL >> X) & 1)

typedef struct {
	unsigned char bit_mask;
	uint16_t byte_idx;
} s_PixIndex;

static s_PixIndex get_pix_idx(unsigned char x, unsigned char y) {
	x &= 127;
	y &= 63;

	s_PixIndex idx;
	idx.bit_mask = BIT_MASK((y >> 1) & 0b111);

	unsigned char page_num = (GET_BIT(y, 0) << 2) | (GET_BIT(y, 5) << 1) | GET_BIT(y, 4);
	
	idx.byte_idx = SSD1306_PAGE_SIZE * (int)page_num + (int)x;

	return idx;
}

void ssd1306_set_pixel(unsigned char val, char* framebuffer, unsigned char x, unsigned char y) {
	s_PixIndex idx = get_pix_idx(x, y);

	if (val == 0) {
		framebuffer[idx.byte_idx] &= ~(idx.bit_mask);
	} else {
		framebuffer[idx.byte_idx] |= idx.bit_mask;
	}
}

char ssd1306_get_pixel(char* framebuffer, unsigned char x, unsigned char y) {
	s_PixIndex idx = get_pix_idx(x, y);
	return framebuffer[idx.byte_idx] & idx.bit_mask;
}

void ssd1306_update(char* framebuffer) {
	ssd1306_data(framebuffer, SSD1306_FRAMEBUFFER_SIZE);
}

void ssd1306_set_image(char* framebuffer, const char* buf, int width, int height) {
	uint64_t x, y, x_src, y_src, i_src;
	for (uint64_t i = 0; i < SSD1306_WIDTH * SSD1306_HEIGHT; i ++) {
		x = i % SSD1306_WIDTH;
		y = i / SSD1306_WIDTH;
		
		x_src = width * x / SSD1306_WIDTH;
		y_src = height * y / SSD1306_HEIGHT;
		
		i_src = x_src + y_src * width;
		
		ssd1306_set_pixel(buf[i_src], framebuffer, (unsigned char)x, (unsigned char)y);
	}
}

void ssd1306_set_invert(int val) {
	if (val) {
		ssd1306_command(SSD1306_INVERT_ON);
	} else {
		ssd1306_command(SSD1306_INVERT_OFF);
	}
}
