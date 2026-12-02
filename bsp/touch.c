#include "touch.h"
#include "esp_lcd_io_i2c.h"
#include "esp_lcd_touch_gt911.h"


static esp_lcd_panel_io_handle_t tp_io_handle = NULL;
static esp_lcd_touch_handle_t tp = NULL;

void touch_init(i2c_master_bus_handle_t i2c_bus, lcd_conf_t *conf){
  esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();

  esp_lcd_panel_io_i2c_config_t tp_gt911_config = {
    .dev_addr = io_config.dev_addr
  };

  ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(
    i2c_bus,
    &io_config,
    &tp_io_handle));

  esp_lcd_touch_config_t tp_cfg = {
    .x_max = conf->width,
    .y_max = conf->height,

    .rst_gpio_num = -1,
    .int_gpio_num = -1,
    .levels = {
      .reset = 0,
      .interrupt = 0,
    },

    .flags = {
      .swap_xy = 0,
      .mirror_x = 0,
      .mirror_y = 0
    },
    .driver_data = &tp_gt911_config,
  };


  ESP_ERROR_CHECK(esp_lcd_touch_new_i2c_gt911(tp_io_handle, &tp_cfg, &tp));
}

void touch_get_handles(touch_out_t *out){
    out->tp = tp;
    out->tp_io_handle = tp_io_handle;
}