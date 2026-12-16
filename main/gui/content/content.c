#include "content.h"

#include "lvgl.h"
#include "misc/lv_area.h"
#include "misc/lv_color.h"
#include "vm_screen.h"
#include "screens.h"
#include "esp_log.h"

#define TAG "CONTENT"

static lv_obj_t* hmi_screen_debug = NULL;

static void toggle(lv_event_t *e){
    lv_event_code_t code = lv_event_get_code(e);
    void (*toggle_hmi)(void) = (void (*)(void))lv_event_get_user_data(e);

    if(code == LV_EVENT_CLICKED){
        toggle_hmi();

        lv_obj_update_layout(hmi_screen_debug);

        lv_coord_t w = lv_obj_get_width(hmi_screen_debug);
        lv_coord_t h = lv_obj_get_height(hmi_screen_debug);

        lv_coord_t c_w = lv_obj_get_content_width(hmi_screen_debug);
        lv_coord_t c_h = lv_obj_get_content_height(hmi_screen_debug);

        ESP_LOGI(TAG, "Content: w: %d, h: %d, c_w: %d, c_h: %d", w, h, c_w, c_h);
    }
}

void content_create(lv_obj_t* context, void (*add_screen)(lv_obj_t*, const char*), void (*toggle_hmi)(void)){
    static lv_style_t content_style;
    lv_style_set_size(&content_style, lv_pct(100));
    lv_style_set_pad_all(&content_style, 0);
    lv_style_set_radius(&content_style, 0);
    lv_style_set_border_width(&content_style, 0);
    lv_style_set_bg_opa(&content_style, LV_OPA_TRANSP);
    lv_style_set_border_width(&content_style, 0);
    lv_style_set_shadow_width(&content_style, 0);

    lv_obj_t* content_null = lv_obj_create(context);
    lv_obj_add_style(content_null, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_t* text = lv_label_create(content_null);
    lv_label_set_text(text, "Choose option");
    lv_obj_center(text);
    
    add_screen(content_null, "NULL");

    lv_obj_t *hmi_screen = lv_obj_create(context);
    lv_obj_add_style(hmi_screen, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    // text = lv_label_create(hmi_screen);
    // lv_label_set_text(text, "HMI");
    // lv_obj_center(text);
    lv_obj_add_flag(hmi_screen, LV_OBJ_FLAG_HIDDEN);
    create_screens(hmi_screen);

    add_screen(hmi_screen, "HMI");

    hmi_screen_debug = hmi_screen;

    lv_obj_t* hmi_change_size = lv_btn_create(hmi_screen);
    lv_obj_add_event_cb(hmi_change_size, toggle, LV_EVENT_CLICKED, toggle_hmi);
    lv_obj_t* hmi_change_size_icon = lv_label_create(hmi_change_size);
    lv_label_set_text(hmi_change_size_icon, LV_SYMBOL_PLUS);
    lv_obj_center(hmi_change_size_icon);

    lv_obj_t *vm = lv_obj_create(context);
    lv_obj_add_style(vm, &content_style, LV_PART_MAIN | LV_STATE_DEFAULT);

    vm_screen_create(vm);


    lv_obj_add_flag(vm, LV_OBJ_FLAG_HIDDEN);

    add_screen(vm, "VM");
}

void content_set_active(lv_obj_t* screen){

}