#include "content.h"
#include "core/lv_obj.h"
#include "lvgl.h"
#include "vm_screen.h"

void content_create(lv_obj_t* context, void (*add_screen)(lv_obj_t*, const char*)){
    static lv_style_t content_style;
    lv_style_set_size(&content_style, lv_pct(100));
    lv_style_set_pad_all(&content_style, 0);
    lv_style_set_radius(&content_style, 0);
    lv_style_set_border_width(&content_style, 0);

    lv_obj_t* content_null = lv_obj_create(context);
    lv_obj_add_style(content_null, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_t* text = lv_label_create(content_null);
    lv_label_set_text(text, "Choose option");
    lv_obj_center(text);
    
    add_screen(content_null, "NULL");

    lv_obj_t *hmi_screen = lv_obj_create(context);
    lv_obj_add_style(hmi_screen, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    text = lv_label_create(hmi_screen);
    lv_label_set_text(text, "HMI");
    lv_obj_center(text);
    lv_obj_add_flag(hmi_screen, LV_OBJ_FLAG_HIDDEN);

    add_screen(hmi_screen, "HMI");

    lv_obj_t *vm = lv_obj_create(context);
    lv_obj_add_style(vm, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    vm_screen_create(vm);

    lv_obj_add_flag(vm, LV_OBJ_FLAG_HIDDEN);

    add_screen(vm, "VM");
}

void content_set_active(lv_obj_t* screen){

}