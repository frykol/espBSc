#ifndef TOUCH_H
#define TOUCH_H

#include "driver/i2c_types.h"
#include "esp_lcd_touch.h"
#include "lcd.h"

typedef struct{
    esp_lcd_panel_io_handle_t tp_io_handle;
    esp_lcd_touch_handle_t tp;
}touch_out_t;

void touch_init(i2c_master_bus_handle_t i2c_bus, lcd_conf_t *conf);

void touch_get_handles(touch_out_t *out);

#endif