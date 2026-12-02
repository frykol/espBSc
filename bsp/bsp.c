#include "bsp.h"
#include "lcd.h"
#include "i2c.h"
#include "touch.h"

void bsp_init(bsp_conf_t *bsp_conf, bsp_out_t *bsp_out)
{
    i2c_init();
    i2c_master_bus_handle_t i2c_bus = i2c_get_bus();
    lcd_init(i2c_bus, &bsp_conf->lcd_conf);
    touch_init(i2c_bus, &bsp_conf->lcd_conf);

    touch_out_t touch_out;
    touch_get_handles(&touch_out);

    bsp_out->i2c_bus = i2c_bus;
    bsp_out->lcd_panel = lcd_get_panel();
    bsp_out->touch_handle = touch_out.tp;
    bsp_out->touch_io_handle = touch_out.tp_io_handle;
}