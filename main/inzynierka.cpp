#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"

#include "bsp.h"
#include "gui/gui.h"

#define LCD_WIDTH 800
#define LCD_HEIGHT 480

static const char *TAG = "MAIN";

extern "C" void app_main(void) {
  ESP_LOGI(TAG, "System is starting");

  bsp_conf_t conf = {
    .lcd_conf = {
      .width = LCD_WIDTH,
      .height = LCD_HEIGHT,
      .pclk_Mhz = 19
    },
  };

  bsp_out_t bsp_out = {};

  bsp_init(&conf, &bsp_out);

  gui_conf_t gui_conf = {
    .lcd_panel = bsp_out.lcd_panel,
    .touch_handle = bsp_out.touch_handle,
    .width = LCD_WIDTH,
    .height = LCD_HEIGHT,
  };

  gui_init(&gui_conf);
  gui_create(LCD_WIDTH, LCD_HEIGHT);

  while (1) {
    ESP_LOGI(TAG, "RUNNING");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
