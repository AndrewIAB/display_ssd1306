#include "display_ssd1306.h"

#include <pigpio.h>

int display_ssd1306_init() {
	if (gpioInitialise() < 0) {
		return -1;
	}
	
	int handle = ssd1306_open();
	ssd1306_init();
	
	if (handle < 0) {
		return -1;
	}
	
	// Set column bounds to full width of the display
	// Set current column to 0
	ssd1306_set_column_address(0, 127);
	// Page bound to all pages
	ssd1306_set_page_address(0, 7);
	
	return handle;
}

void display_ssd1306_quit() {
	ssd1306_command(SSD1306_OFF);
	ssd1306_close();
	gpioTerminate();
}
