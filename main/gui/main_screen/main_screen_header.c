#include "main_screen_header.h"
#include "core/lv_event.h"
#include "core/lv_obj.h"
#include "core/lv_obj_style.h"
#include "font/lv_symbol_def.h"
#include "lvgl.h"
#include "widgets/lv_label.h"

void btn_callback(lv_event_t *e){
    void (*toggle_navbar)(void) = (void(*)(void))lv_event_get_user_data(e);
    toggle_navbar();
}

void main_screen_header_create(lv_obj_t* context, void (*toggle_navbar)(void)){
    lv_obj_set_style_bg_color(context, lv_color_hex(0x212f4a), LV_PART_MAIN);
    lv_obj_set_style_radius(context, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(context, lv_color_hex(0x212f4a), LV_PART_MAIN);
    lv_obj_set_style_pad_all(context, 10, LV_PART_MAIN);
    
    lv_obj_t *label = lv_label_create(context);

    lv_label_set_text(label, "HEADER 123");

    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_t *btn = lv_btn_create(context);
    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, LV_SYMBOL_BARS);
    lv_obj_add_event_cb(btn, btn_callback, LV_EVENT_CLICKED, toggle_navbar);

    lv_obj_center(label);
}