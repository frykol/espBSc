#ifndef LCD_H
#define LCD_H

#include "driver/i2c_types.h"
#include "esp_lcd_types.h"
#include <stdint.h>

typedef struct{
    uint16_t width;
    uint16_t height;
    uint8_t pclk_Mhz;
}lcd_conf_t;

void lcd_init(i2c_master_bus_handle_t i2c_bus, lcd_conf_t *conf);

esp_lcd_panel_handle_t lcd_get_panel();

#endif