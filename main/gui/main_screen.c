#include "main_screen.h"
#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "esp_log.h"

#define TAG "MAIN_SCREEN"

#define MAX_ELEMENTS 6
#define MAX_LOG_NUMBER 64

static uint8_t log_number = 0;
static uint8_t log_oldest_element = 0;
static lv_obj_t* log_table[MAX_ELEMENTS] = {0};
static uint8_t is_log_hidden = 0;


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


void main_screen_create(uint16_t lcd_width, uint16_t led_height) {
  if (lvgl_port_lock(0)) {
    lv_obj_t *screen = lv_scr_act();

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x182030), LV_PART_MAIN);

    lv_obj_t *label = lv_label_create(screen);

    lv_label_set_text(label, "Siema kurwa ez");

    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_center(label);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *container = lv_obj_create(screen);
    lv_obj_set_size(container, 300, led_height);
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

  ESP_LOGI(TAG, "Main screen created");
}