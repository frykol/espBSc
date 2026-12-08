#ifndef BSP_H
#define BSP_H

#include "esp_lcd_touch.h"
#include "lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct{
    lcd_conf_t lcd_conf;
}bsp_conf_t;

typedef struct{
    i2c_master_bus_handle_t i2c_bus;
    esp_lcd_panel_handle_t lcd_panel;
    esp_lcd_panel_io_handle_t touch_io_handle;
    esp_lcd_touch_handle_t touch_handle;
}bsp_out_t;

void bsp_init(bsp_conf_t *bsp_conf, bsp_out_t *bsp_out);

#ifdef __cplusplus
}
#endif

#endif
