#include "logs_screen.h"
#include "freertos/idf_additions.h"
#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "esp_timer.h"
#include "gui/gui_styles.h"
#include "stdint.h"
#include <stdio.h>

#define MAX_LOGS 30
#define UPTIME_STR_LEN 16

typedef struct{
    int   log_type;
    char* log_message;
    int16_t timestamp;
}log_queue_item_t;

static lv_obj_t         *s_logs_container   = NULL;

static lv_obj_t         *logs[MAX_LOGS]     = {0};
static int              logs_iterator       = 0;

static log_queue_item_t log_queue[MAX_LOGS] = {0};
static int              log_queue_iterator  = 0;

static SemaphoreHandle_t log_mutex = NULL;



void get_uptime_hms_to_text(char *buffer, int buffer_size){
    int64_t total_seconds = esp_timer_get_time() / 1000000;

    int hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;

    snprintf(buffer, buffer_size, "%02d:%02d:%02d", hours, minutes, seconds);
}

void add_log(int log_type, const char *log_text){
    if(!s_logs_container)
        return;

    if(lvgl_port_lock(0)){

        if(logs[logs_iterator]){
            lv_obj_del(logs[logs_iterator]);
        }

        lv_obj_t *log = lv_obj_create(s_logs_container);
        lv_obj_set_style_width(log, lv_pct(100), LV_PART_MAIN);
        lv_obj_set_height(log, LV_SIZE_CONTENT);
        lv_obj_set_style_pad_all(log, 10, LV_PART_MAIN);
        lv_obj_set_style_border_width(log, 0, LV_PART_MAIN);
        lv_obj_set_flex_flow(log, LV_FLEX_FLOW_ROW);

        char uptime_str[UPTIME_STR_LEN];
        get_uptime_hms_to_text(uptime_str, UPTIME_STR_LEN);
        lv_obj_t *time_label = lv_label_create(log);
        lv_label_set_text(time_label, uptime_str);
        lv_obj_set_width(time_label, 80);
        
        lv_obj_t *type_label = lv_label_create(log);
        lv_obj_set_width(type_label, 60);
        if(log_type == LOG_TYPE_INFO){
            lv_label_set_text(type_label, "INFO |");
            lv_obj_set_style_text_color(type_label, lv_color_hex(GUI_INFO), LV_PART_MAIN);
        }
        else if(log_type == LOG_TYPE_WARNING){
            lv_label_set_text(type_label, "WARNING |");
            lv_obj_set_style_text_color(type_label, lv_color_hex(GUI_WARRNING), LV_PART_MAIN);
        }
        else if(log_type == LOG_TYPE_ERROR){
            lv_label_set_text(type_label, "ERROR |");
            lv_obj_set_style_text_color(type_label, lv_color_hex(GUI_ERROR), LV_PART_MAIN);
        }

        lv_obj_t *log_content = lv_label_create(log);
        lv_obj_set_flex_grow(log_content, 1);
        lv_label_set_text(log_content, log_text);
        logs[logs_iterator] = log;

        logs_iterator = (logs_iterator + 1) % MAX_LOGS;

        lvgl_port_unlock();
    }

}

//TODO: Implement later
static void add_log_queue(int log_type, const char *log_text){
    if(!log_text)
        return;
    if(!log_mutex)
        return;

    if(xSemaphoreTake(log_mutex, 0)){
        if(log_queue[log_queue_iterator].log_message){
            free(log_queue[log_queue_iterator].log_message);
            log_queue[log_queue_iterator].log_message = NULL;
        }

        int log_text_size = strlen(log_text) + 1;
        char *log_text_copy = malloc(log_text_size);

        if(log_text_copy == NULL){
            xSemaphoreGive(log_mutex);
            return;
        }

        memcpy(log_text_copy, log_text, log_text_size);

        log_queue[log_queue_iterator].log_message = log_text_copy;
        log_queue[log_queue_iterator].log_type = log_type;
        log_queue[log_queue_iterator].timestamp = esp_timer_get_time();

        log_queue_iterator = (log_queue_iterator + 1) % MAX_LOGS;

        xSemaphoreGive(log_mutex);
    }

}

void logs_screen_create(lv_obj_t *context){
    lv_obj_set_flex_flow(context, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_width(context, lv_pct(100), LV_PART_MAIN);
    lv_obj_set_style_pad_all(context, 10, LV_PART_MAIN);

    

    lv_obj_t *header = lv_label_create(context);
    lv_obj_set_style_text_font(header, &lv_font_montserrat_22, LV_PART_MAIN);
    lv_obj_set_style_text_color(header, lv_color_hex(GUI_MAIN), LV_PART_MAIN);
    lv_label_set_text(header, "Logi Systemowe");

    lv_obj_t *logs_container = lv_obj_create(context);
    lv_obj_set_flex_flow(logs_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_width(logs_container, lv_pct(100));
    lv_obj_set_height(logs_container, LV_SIZE_CONTENT);
    lv_obj_set_style_pad_all(logs_container, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(logs_container, 0, LV_PART_MAIN);

    s_logs_container = logs_container;

    log_mutex = xSemaphoreCreateMutex();
}