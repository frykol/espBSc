#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_tree.h"
#include "esp_err.h"
#include "esp_lcd_io_i2c.h"
#include "esp_lcd_touch.h"
#include "esp_lcd_types.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "esp_lvgl_port_touch.h"
#include "extra/layouts/flex/lv_flex.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include <assert.h>
#include <stdint.h>
#include "esp_lcd_touch_gt911.h"

#include "driver/i2c_master.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "portmacro.h"

#define LCD_WIDTH 800
#define LCD_HEIGHT 480

#define MAX_ELEMENTS 6
#define MAX_LOG_NUMBER 64

static const char *TAG = "MAIN";

static i2c_master_dev_handle_t screen_mode;
static i2c_master_dev_handle_t screen_output;
static i2c_master_bus_handle_t i2c_bus;
static esp_lcd_panel_handle_t lcd_panel;
static esp_lcd_panel_io_handle_t tp_io_handle = NULL;
static esp_lcd_touch_handle_t tp = NULL;


static uint8_t log_number = 0;
static uint8_t log_oldest_element = 0;
static lv_obj_t* log_table[MAX_ELEMENTS] = {0};

static void init_i2c() {
  i2c_master_bus_config_t config = {
      .i2c_port = I2C_NUM_0,
      .sda_io_num = GPIO_NUM_8,
      .scl_io_num = GPIO_NUM_9,
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = true,
  };
  ESP_ERROR_CHECK(i2c_new_master_bus(&config, &i2c_bus));
  ESP_LOGI(TAG, "I2C initialized");
}

static void init_screen() {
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

static void init_lcd(void) {
  esp_lcd_rgb_panel_config_t config = {
      .clk_src = LCD_CLK_SRC_DEFAULT,

      .timings =
          {
              .pclk_hz = 19 * 1000 * 1000,

              .h_res = LCD_WIDTH,
              .v_res = LCD_HEIGHT,

              .hsync_pulse_width = 4,
              .hsync_back_porch = 8,
              .hsync_front_porch = 8,

              .vsync_pulse_width = 4,
              .vsync_back_porch = 8,
              .vsync_front_porch = 8,

              .flags.pclk_active_neg = true,
          },

      .data_width = 16,
      .bounce_buffer_size_px = LCD_WIDTH * 10,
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

static void init_touch(){
  esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();

  esp_lcd_touch_io_gt911_config_t tp_gt911_config = {
    .dev_addr = io_config.dev_addr
  };

  ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(
    i2c_bus,
    &io_config,
    &tp_io_handle));

  esp_lcd_touch_config_t tp_cfg = {
    .x_max = LCD_WIDTH,
    .y_max = LCD_HEIGHT,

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

static void init_lvgl() {
  const lvgl_port_cfg_t port_config = ESP_LVGL_PORT_INIT_CONFIG();

  ESP_ERROR_CHECK(lvgl_port_init(&port_config));

  const lvgl_port_display_cfg_t display_config = {
      .panel_handle = lcd_panel,

      .buffer_size = LCD_WIDTH * 80,
      .double_buffer = false,

      .hres = LCD_WIDTH,
      .vres = LCD_HEIGHT,

      .monochrome = false,
      .flags =
          {
              .buff_dma = false,
              .buff_spiram = false,
          },
  };

  const lvgl_port_display_rgb_cfg_t rgb_config = {
      .flags =
          {
              .bb_mode = true,
              .avoid_tearing = false,
          },
  };

  lv_disp_t *display = lvgl_port_add_disp_rgb(&display_config, &rgb_config);

  assert(display != NULL);

  lvgl_port_touch_cfg_t lvgl_touch_cfg = {
    .disp = display,
    .handle = tp,
  };

  lvgl_port_add_touch(&lvgl_touch_cfg);

  ESP_LOGI(TAG, "LVGL display registered");
}

static void update_flex(void *pvParameters){
  while(1){
    if(lvgl_port_lock(0)){
      
      lv_obj_move_to_index(log_table[log_oldest_element], -1);
      
      lv_obj_t *text = lv_obj_get_child(log_table[log_oldest_element], 0);
      
      lv_label_set_text_fmt(text, "Log: %d", log_number);

      log_number = (log_number + 1) % MAX_LOG_NUMBER;

      log_oldest_element = (log_oldest_element + 1) % MAX_ELEMENTS;


      lvgl_port_unlock();
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }

  vTaskDelete(NULL);
}

static void create_gui() {
  if (lvgl_port_lock(0)) {
    lv_obj_t *screen = lv_scr_act();

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x182030), LV_PART_MAIN);

    lv_obj_t *label = lv_label_create(screen);

    lv_label_set_text(label, "Siema kurwa ez");

    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_center(label);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *container = lv_obj_create(screen);

    lv_obj_set_size(container, 300, LCD_HEIGHT);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);

    uint8_t i;
    for(i = 0; i < MAX_ELEMENTS; i++){
      lv_obj_t *obj = lv_obj_create(container);
      lv_obj_set_size(obj, 200, 70);


      label = lv_label_create(obj);

      lv_label_set_text_fmt(label, "Witam: %d", i);

      lv_obj_set_style_text_color(label, lv_color_hex(0x0), LV_PART_MAIN);
      lv_obj_center(label);
      log_table[i] = obj;
    }

    lvgl_port_unlock();
  }


  //Create task to update flex items
  TaskHandle_t task_handle = NULL;

  BaseType_t result = xTaskCreate(update_flex, "update_flex", 2048, NULL, 5, &task_handle);

  if (result != pdPASS){
    ESP_LOGE(TAG, "error creating update task");
  }

  ESP_LOGI(TAG, "GUI created");
}

void app_main(void) {
  ESP_LOGI(TAG, "System is starting");

  init_i2c();
  init_screen();
  init_backlight();
  init_lcd();
  init_touch();
  init_lvgl();
  create_gui();

  while (1) {
    ESP_LOGI(TAG, "RUNNING");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
