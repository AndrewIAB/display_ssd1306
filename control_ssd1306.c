#include "control_ssd1306.h"

#include <string.h>
#include <pigpio.h>

#define DISP_ADDR 0x3C
#define DISP_CONTROL_CMD 0x00
#define DISP_CONTROL_DAT 0x40

static const char DISP_INIT_SEQ[] = {
	SSD1306_SET_MUX_RATIO, 0x3F,
	SSD1306_SET_DISP_OFFSET, 0x00,
	SSD1306_SET_START_LINE,
	SSD1306_SET_SEG_REMAP_0, SSD1306_SET_SEG_REMAP_127,
	SSD1306_SET_COM_OUT_SCAN_DIR_RES, SSD1306_SET_COM_OUT_SCAN_DIR,
	SSD1306_SET_COM_PINS_CONF, 0x02,
	SSD1306_SET_CONTRAST, 0x7F,
	SSD1306_RESUME,
	SSD1306_SET_OSCILLATOR_FREQ, 0x80,
	SSD1306_CHARGE_PUMP_SETTING, 0x14,
	SSD1306_ON,
	SSD1306_INVERT_OFF
};

static int disp_handle = -1;

int ssd1306_open() {
	if (disp_handle < 0) {
		disp_handle = i2cOpen(1, DISP_ADDR, 0); // i2c bus 1, device address, flags 0
	}

	return disp_handle;
}

void ssd1306_close() {
	if (disp_handle < 0) {
		return;
	}

	i2cClose(disp_handle);
	disp_handle = -1;
}

int ssd1306_get_handle() {
	return disp_handle;
}

void ssd1306_command(char val) {
	char buf[] = { DISP_CONTROL_CMD, val };
	i2cWriteDevice(disp_handle, buf, 2);
}

void ssd1306_command_list(const char* buf, int len) {
	for (int i = 0; i < len; i++) {
		ssd1306_command(buf[i]);
	}
}

void ssd1306_data(const char* buf, int len) {
	char write_buf[len + 1];
	write_buf[0] = DISP_CONTROL_DAT;
	memcpy(write_buf + 1, buf, len);
	
	i2cWriteDevice(disp_handle, write_buf, len + 1);
	//for (int i = 0; i < len; i ++) {
	//	char buf_dat[] = { DISP_CONTROL_DAT, buf[i] };
	//	i2cWriteDevice(disp_handle, buf_dat, 2);
	//}
}

void ssd1306_init() {
	ssd1306_command_list(DISP_INIT_SEQ, sizeof(DISP_INIT_SEQ));
}

void ssd1306_set_column_address(unsigned char start, unsigned char end) {
	ssd1306_command(SSD1306_SET_COLUMN_ADDR);
	ssd1306_command(start);
	ssd1306_command(end);
}

void ssd1306_set_page_address(unsigned char start, unsigned char end) {
	ssd1306_command(SSD1306_SET_PAGE_ADDR);
	ssd1306_command(start & 0x07);
	ssd1306_command(end & 0x07);
}
