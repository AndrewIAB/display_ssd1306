#pragma once

enum SSD1306_Commands {
	SSD1306_OFF = 0xAE,
	SSD1306_ON = 0xAF,
	SSD1306_SET_START_LINE = 0x40,
	SSD1306_SET_SEG_REMAP_0 = 0xA0,
	SSD1306_SET_SEG_REMAP_127 = 0xA1,
	SSD1306_SET_MUX_RATIO = 0xA8,
	SSD1306_SET_DISP_OFFSET = 0xD3,
	SSD1306_SET_COM_OUT_SCAN_DIR_RES = 0xC0,
	SSD1306_SET_COM_OUT_SCAN_DIR = 0xC8,
	SSD1306_SET_COM_PINS_CONF = 0xDA,
	SSD1306_SET_CONTRAST = 0x81,
	SSD1306_RESUME = 0xA4,
	SSD1306_FORCE_ON = 0xA5,
	SSD1306_SET_OSCILLATOR_FREQ = 0xD5,
	SSD1306_CHARGE_PUMP_SETTING = 0x8D,

	SSD1306_SET_ADDRESSING_MODE = 0x20,
	SSD1306_SET_COLUMN_ADDR = 0x21,
	SSD1306_SET_PAGE_ADDR = 0x22,

	SSD1306_INVERT_OFF = 0xA6,
	SSD1306_INVERT_ON = 0xA7
};

// Open/close i2c connection
int ssd1306_open();
void ssd1306_close();

int ssd1306_get_handle();

// Send command
void ssd1306_command(char val);
void ssd1306_command_list(const char* buf, int len);

// Send GDDRAM data
void ssd1306_data(const char* buf, int len);

// Send initiatialising commands
void ssd1306_init();

// Setting column and page address ranges
void ssd1306_set_column_address(unsigned char start, unsigned char end);
void ssd1306_set_page_address(unsigned char start, unsigned char end);

