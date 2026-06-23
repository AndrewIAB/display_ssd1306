#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pigpio.h>

#include "display_ssd1306.h"

int main() {
	printf("hello wolrd!1 :33\n");

	if (display_ssd1306_init() < 0) {
		printf("Failed to initialise display!!\n");
		return -1;
	}
	
	printf("Writing display data\n");
	
	// Set column bounds to full width of the display
	// Set current column to 0
	ssd1306_set_column_address(0, 127);
	// Page bound to all pages
	ssd1306_set_page_address(0, 7);
	
	ssd1306_command(SSD1306_SET_ADDRESSING_MODE);
	ssd1306_command(0x00);
	
	char framebuffer[128 * 8];
	memset(framebuffer, 0x00, sizeof(framebuffer));
	
	ssd1306_data(framebuffer, sizeof(framebuffer));
	
	for (int i = 0; i < 64; i++) {
		ssd1306_set_pixel(1, framebuffer, 0, i);
	}
	
	ssd1306_update(framebuffer);
	
	sleep(3);
	
	display_ssd1306_quit();
	return 0;
}
