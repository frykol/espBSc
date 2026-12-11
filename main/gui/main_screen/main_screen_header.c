#include "main_screen_header.h"
#include "lvgl.h"

void main_screen_header_create(lv_obj_t* context){
    lv_obj_set_style_bg_color(context, lv_color_hex(0x212f4a), LV_PART_MAIN);
    lv_obj_set_style_radius(context, 0, LV_PART_MAIN);
    lv_obj_set_style_border_color(context, lv_color_hex(0x212f4a), LV_PART_MAIN);
    
    lv_obj_t *label = lv_label_create(context);

    lv_label_set_text(label, "HEADER 123");

    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);


    lv_obj_center(label);
}