#include "lcd.h"
#include "driver/i2c_master.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_types.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TAG "LCD"

static esp_lcd_panel_handle_t lcd_panel;
static i2c_master_dev_handle_t screen_mode;
static i2c_master_dev_handle_t screen_output;

static void init_screen(i2c_master_bus_handle_t i2c_bus) {
  i2c_device_config_t config = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = 0x24,
      .scl_speed_hz = 100000,
  };

  ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &config, &screen_mode));

  config.device_address = 0x38;

  ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &config, &screen_output));

  uint8_t value = 0x01;

  ESP_ERROR_CHECK(i2c_master_transmit(screen_mode, &value, 1, 100));

  value = 0x12;

  ESP_ERROR_CHECK(i2c_master_transmit(screen_output, &value, 1, 100));

  vTaskDelay(pdMS_TO_TICKS(100));

  ESP_LOGI(TAG, "Screen initialized");
}

static void init_backlight() {
  uint8_t value = 0x1E;

  ESP_ERROR_CHECK(i2c_master_transmit(screen_output, &value, 1, 100));
}

void lcd_init(i2c_master_bus_handle_t i2c_bus, lcd_conf_t *conf)
{
    init_screen(i2c_bus);
    init_backlight();

    esp_lcd_rgb_panel_config_t config = {
      .clk_src = LCD_CLK_SRC_DEFAULT,

      .timings =
          {
              .pclk_hz = conf->pclk_Mhz * 1000 * 1000,

              .h_res = conf->width,
              .v_res = conf->height,

              .hsync_pulse_width = 4,
              .hsync_back_porch = 8,
              .hsync_front_porch = 8,

              .vsync_pulse_width = 4,
              .vsync_back_porch = 8,
              .vsync_front_porch = 8,

              .flags.pclk_active_neg = true,
          },

      .data_width = 16,
      .bounce_buffer_size_px = conf->width * 10,
      .in_color_format = LCD_COLOR_FMT_RGB565,
      .out_color_format = LCD_COLOR_FMT_RGB565,

      .dma_burst_size = 64,

      .num_fbs = 1,

      .hsync_gpio_num = GPIO_NUM_46,
      .vsync_gpio_num = GPIO_NUM_3,
      .de_gpio_num = GPIO_NUM_5,
      .pclk_gpio_num = GPIO_NUM_7,

      .disp_gpio_num = -1,

      .data_gpio_nums =
          {// BLUE
           14, 38, 18, 17, 10,

           // GREEN
           39, 0, 45, 48, 47, 21,

           // RED
           1, 2, 42, 41, 40},

      .flags.fb_in_psram = true,
  };

  ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&config, &lcd_panel));

  ESP_ERROR_CHECK(esp_lcd_panel_reset(lcd_panel));

  ESP_ERROR_CHECK(esp_lcd_panel_init(lcd_panel));

  ESP_LOGI(TAG, "LCD initialized");
}


esp_lcd_panel_handle_t lcd_get_panel(){
    return lcd_panel;
}