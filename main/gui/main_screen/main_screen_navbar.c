#include "main_screen_navbar.h"

#include "core/lv_event.h"
#include "lv_conf_internal.h"
#include "lvgl.h"
#include "../main_screen.h"

static lv_obj_t *selected_button = NULL;
static void (*select_scr)(lv_obj_t*) = NULL;

static void button_select(lv_event_t *e){
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t* button = lv_event_get_target(e);
    lv_obj_t* screen = (lv_obj_t*)lv_event_get_user_data(e);

    if(code == LV_EVENT_CLICKED){
        if(selected_button != NULL && selected_button != button){
            // lv_obj_clear_flag(button, LV_STATE_CHECKED);
            lv_obj_clear_state(selected_button, LV_STATE_CHECKED);
        }

        lv_obj_add_state(button, LV_STATE_CHECKED);
        selected_button = button;

        select_scr(screen);
    }
}

void main_screen_navbar_create(lv_obj_t *context, struct content_screen *screens, size_t screens_len, void (*select_screen)(lv_obj_t*)){
    select_scr = select_screen;
    static lv_style_t style_sel;
    lv_style_init(&style_sel);
    lv_style_set_bg_color(&style_sel, lv_color_hex(0x35486e));
    lv_style_set_text_color(&style_sel, lv_color_white());
    

    for(int i = 1; i < screens_len; i++){

        if(screens[i].content == NULL){
            continue;
        }

        lv_obj_t *button = lv_list_add_btn(context, LV_SYMBOL_SETTINGS, screens[i].content_name);
        lv_obj_set_style_text_font(button, &lv_font_montserrat_20, LV_PART_MAIN);

        lv_obj_add_style(button, &style_sel, LV_STATE_CHECKED);
        lv_obj_add_event_cb(button, button_select, LV_EVENT_CLICKED, screens[i].content);
    }
}