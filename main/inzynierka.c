//#include "core/lv_event.h"
#include "lvgl.h"
#include "esp_err.h"
#include "esp_lcd_touch.h"
#include "esp_lcd_types.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include <assert.h>
#include <stdint.h>

#include "portmacro.h"

#include "bsp.h"

#define LCD_WIDTH 800
#define LCD_HEIGHT 480

#define MAX_ELEMENTS 6
#define MAX_LOG_NUMBER 64

static const char *TAG = "MAIN";



static uint8_t log_number = 0;
static uint8_t log_oldest_element = 0;
static lv_obj_t* log_table[MAX_ELEMENTS] = {0};
static uint8_t is_log_hidden = 0;

static void init_lvgl(esp_lcd_panel_handle_t lcd_panel, esp_lcd_touch_handle_t tp) {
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

static void btn_hide_log(lv_event_t *e){
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t *container = (lv_obj_t*)lv_event_get_user_data(e);
  lv_obj_t *container_flex = lv_obj_get_child(container, 1);
  if(code == LV_EVENT_CLICKED){
    if(is_log_hidden){
      is_log_hidden = 0;
      lv_obj_update_layout(container);
      lv_obj_set_x(container, 0);
      return;
    }
    is_log_hidden = 1;
    lv_obj_update_layout(container);
    lv_obj_set_x(container, -lv_obj_get_width(container_flex) - 20);
    return;
  }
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
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_ROW_REVERSE);
    lv_obj_clear_flag(container, LV_OBJ_FLAG_SCROLLABLE);
    
    //lv_obj_set_style_pad_column(container, 102, 0);
    
    lv_obj_t *container_button = lv_btn_create(container);
    lv_obj_add_event_cb(container_button, btn_hide_log, LV_EVENT_CLICKED, container);

    lv_obj_set_size(container_button, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_t *container_button_text = lv_label_create(container_button);
    lv_label_set_text(container_button_text, LV_SYMBOL_BARS);
    lv_obj_center(container_button_text);   

    lv_obj_t *container_flex = lv_obj_create(container);
    lv_obj_set_flex_flow(container_flex, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_size(container_flex, lv_pct(100), lv_pct(100));

    lv_obj_set_flex_grow(container_flex, 1);

    uint8_t i;
    for(i = 0; i < MAX_ELEMENTS; i++){
      lv_obj_t *obj = lv_obj_create(container_flex);
      lv_obj_set_size(obj, lv_pct(100), 70);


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

  bsp_conf_t conf = {
    .lcd_conf = {
      .width = LCD_WIDTH,
      .height = LCD_HEIGHT,
      .pclk_Mhz = 19
    },
  };

  bsp_out_t bsp_out = {0};

  bsp_init(&conf, &bsp_out);
  init_lvgl(bsp_out.lcd_panel, bsp_out.touch_handle);
  create_gui();

  while (1) {
    ESP_LOGI(TAG, "RUNNING");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
