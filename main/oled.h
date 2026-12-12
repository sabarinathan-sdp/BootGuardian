/* Minimal SSD1306 text driver: 8 rows x 21 columns. Lower case prints as upper. */
#pragma once
#include <stdint.h>
void oled_init(void);              /* a missing display is logged, not fatal */
void oled_clear(void);
void oled_print(uint8_t row, const char *text);
