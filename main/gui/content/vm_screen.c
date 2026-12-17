#include "vm_screen.h"
#include "core/lv_event.h"
#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "extra/layouts/flex/lv_flex.h"
#include "font/lv_font.h"
#include "misc/lv_area.h"
#include "misc/lv_color.h"
#include "misc/lv_txt.h"
#include "vm_variable_info.h"

#include "lvgl.h"
#include <stdint.h>
#include <stdio.h>
#include "esp_lvgl_port.h"
#include "widgets/lv_label.h"
#include "widgets/lv_table.h"

#define HEX_ADDRESS_STRLEN_NL 7
#define UINT8_T_STRLEN_NL 4
#define UINT64_T_STRLEN_NL 21

#define WMSTAT_PAUSED			0x4000
#define WMSTAT_STOPPED			0x8000

static lv_obj_t *screen = NULL;
static lv_obj_t *table = NULL;
static lv_obj_t *sys_tick_label = NULL;
static lv_obj_t *vm_status_label = NULL;

void vm_screen_update_variables(uint64_t *variables_value, int variable_count){
    if(lvgl_port_lock(0)){
        for(int i = 0; i < variable_count; i++){
            char variable_value_text[UINT64_T_STRLEN_NL];
            sprintf(variable_value_text, "%" PRIu64, variables_value[i]);
            lv_table_set_cell_value(table, i+1, 4, variable_value_text);
        }
        lvgl_port_unlock();
    }
}

void vm_screen_update_systicks(uint64_t systick){
    static char sys_tick_text[UINT64_T_STRLEN_NL];

    if(lvgl_port_lock(0)){

        sprintf(sys_tick_text, "%" PRIu64, systick);
        lv_label_set_text(sys_tick_label, sys_tick_text);
        lvgl_port_unlock();
    }
}

void vm_screen_update_vm_status(uint16_t wStatus){

    if((wStatus & WMSTAT_STOPPED) == WMSTAT_STOPPED){
        lv_label_set_text(vm_status_label, "STOPPED");  
    }
    else{
        lv_label_set_text(vm_status_label, "RUNNING");
    }
}

static void table_draw_event_cb(lv_event_t *e){
    lv_obj_t *table = lv_event_get_target(e);
    lv_obj_draw_part_dsc_t *dsc = lv_event_get_draw_part_dsc(e);

    if(dsc->part == LV_PART_ITEMS){
        uint32_t row = dsc->id / lv_table_get_col_cnt(table);

        if(row == 0){
            dsc->rect_dsc->bg_color = lv_color_hex(0xF1F5F9);
            dsc->rect_dsc->bg_opa = LV_OPA_COVER;
            dsc->label_dsc->font = &lv_font_montserrat_14;
        }
    }
}

void vm_screen_create(lv_obj_t *context){
    screen = context;
    lv_obj_set_flex_flow(context, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_width(context, lv_pct(100), LV_PART_MAIN);
    lv_obj_set_style_pad_all(context, 10, LV_PART_MAIN);

    lv_obj_t *header = lv_label_create(context);
    lv_label_set_text(header, "Panel Diagnostyczny");
    lv_obj_set_style_text_font(header, &lv_font_montserrat_22, LV_PART_MAIN);
    lv_obj_set_style_text_color(header, lv_color_hex(0x182B40), LV_PART_MAIN);
    //lv_obj_set_height(header, LV_SIZE_CONTENT);

    lv_obj_t* vm_info_flex = lv_obj_create(context);
    lv_obj_set_style_pad_all(vm_info_flex, 0, LV_PART_MAIN);
    lv_obj_set_flex_flow(vm_info_flex, LV_FLEX_FLOW_ROW);
    lv_obj_set_width(vm_info_flex, lv_pct(100));
    lv_obj_set_height(vm_info_flex, LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(vm_info_flex, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(vm_info_flex, 0, LV_PART_MAIN);

    lv_obj_t *vm_machine_status = lv_obj_create(vm_info_flex);
    lv_obj_set_style_pad_all(vm_machine_status, 10, LV_PART_MAIN);
    lv_obj_set_flex_flow(vm_machine_status, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_grow(vm_machine_status, 1);
    lv_obj_set_height(vm_machine_status, LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(vm_machine_status, 1, LV_PART_MAIN);

    lv_obj_t *vm_machine_status_header = lv_label_create(vm_machine_status);
    lv_label_set_text(vm_machine_status_header, "VM Status");
    lv_obj_set_style_text_font(vm_machine_status_header, &lv_font_montserrat_14, LV_PART_MAIN);

    lv_obj_t *vm_machine_status_text = lv_label_create(vm_machine_status);
    lv_label_set_text(vm_machine_status_text, "RUNNING");
    lv_obj_set_width(vm_machine_status_text, lv_pct(100));
    lv_obj_set_style_text_font(vm_machine_status_text, &lv_font_montserrat_22, LV_PART_MAIN);
    //lv_obj_set_style_pad_all(sys_tick, 20, LV_PART_MAIN);
    lv_obj_set_style_text_align(vm_machine_status_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    vm_status_label = vm_machine_status_text;


    lv_obj_t *vm_info = lv_obj_create(vm_info_flex);
    lv_obj_set_flex_grow(vm_info, 1);
    lv_obj_set_flex_flow(vm_info, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_height(vm_info, LV_SIZE_CONTENT);
    lv_obj_set_style_pad_all(vm_info, 10, LV_PART_MAIN);
    lv_obj_set_style_border_width(vm_info, 1, LV_PART_MAIN);

    lv_obj_t* sys_tick_header = lv_label_create(vm_info);
    lv_label_set_text(sys_tick_header, "VM Ticks");
    lv_obj_set_style_text_font(sys_tick_header, &lv_font_montserrat_14, LV_PART_MAIN);

    lv_obj_t* sys_tick = lv_label_create(vm_info);
    lv_label_set_text(sys_tick, "25545");
    lv_obj_set_width(sys_tick, lv_pct(100));
    lv_obj_set_style_text_font(sys_tick, &lv_font_montserrat_22, LV_PART_MAIN);
    //lv_obj_set_style_pad_all(sys_tick, 20, LV_PART_MAIN);
    lv_obj_set_style_text_align(sys_tick, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

    sys_tick_label = sys_tick;

    lv_obj_t *global_variables_conatiner = lv_obj_create(context);
    lv_obj_set_style_pad_all(global_variables_conatiner, 0, LV_PART_MAIN);
    lv_obj_set_style_width(global_variables_conatiner, lv_pct(100), LV_PART_MAIN);
    lv_obj_set_flex_flow(global_variables_conatiner, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_height(global_variables_conatiner, LV_SIZE_CONTENT);
    //lv_obj_set_flex_grow(global_variables_conatiner, 1);
    lv_obj_set_style_border_width(global_variables_conatiner, 1, LV_PART_MAIN);

    lv_obj_t* text = lv_label_create(global_variables_conatiner);
    lv_label_set_text(text, "Zmienne globalne");
    //lv_obj_center(text);
    lv_obj_set_style_border_width(text, 0, LV_PART_MAIN);
    lv_obj_set_style_width(text, lv_pct(100), LV_PART_MAIN);
    //lv_obj_set_style_text_align(text, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(text, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_text_color(text, lv_color_hex(0x182B40), LV_PART_MAIN);
    lv_obj_set_style_pad_left(text, 20, LV_PART_MAIN);
    lv_obj_set_style_pad_top(text, 10, LV_PART_MAIN);

    table = lv_table_create(global_variables_conatiner);
    lv_obj_set_style_pad_all(table, 0, LV_PART_MAIN);
    lv_obj_set_style_width(table, lv_pct(100), LV_PART_MAIN);
    lv_table_set_row_cnt(table, 2);
    lv_table_set_col_cnt(table, 5);
    lv_obj_set_style_border_width(table, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_top(table, 8, LV_PART_ITEMS);
    lv_obj_set_style_pad_bottom(table, 8, LV_PART_ITEMS);
    lv_obj_set_style_text_font(table, &lv_font_montserrat_16, LV_PART_MAIN);

    lv_table_set_cell_value(table, 0, 0, "Nazwa");
    lv_table_set_cell_value(table, 0, 1, "Typ");
    lv_table_set_cell_value(table, 0, 2, "Adres");
    lv_table_set_cell_value(table, 0, 3, "Rozmiar");
    lv_table_set_cell_value(table, 0, 4, "Wartosc");

    lv_obj_update_layout(context);
    lv_coord_t width = lv_obj_get_content_width(table);
    lv_table_set_col_width(table, 0, width * 25 / 100);
    lv_table_set_col_width(table, 1, width * 20 / 100);
    lv_table_set_col_width(table, 2, width * 15 / 100);
    lv_table_set_col_width(table, 3, width * 20 / 100);
    lv_table_set_col_width(table, 4, width * 20 / 100);

    lv_obj_add_event_cb(table, table_draw_event_cb, LV_EVENT_DRAW_PART_BEGIN, NULL);


    // lv_table_set_cell_value(table, 1, 0, "Temperatura");
    // lv_table_set_cell_value(table, 1, 1, "23.5 °C");
    // lv_table_set_cell_value(table, 1, 2, "Temperatura");
    // lv_table_set_cell_value(table, 1, 3, "23.5 °C");

    //lv_obj_set_style_bg_color(context, lv_color_hex(0xFF0000), LV_PART_MAIN);

    // lv_table_set_cell_value(table, 2, 0, "Wilgotnosc");
    // lv_table_set_cell_value(table, 2, 1, "48 %");
}

void vm_screen_fill_table(vm_variable_info_t *variables, int variables_count){
    if(lvgl_port_lock(0)){
        for(int i = 0; i < variables_count; i++){
            vm_variable_info_t *variable = &variables[i];
            char addres_text[HEX_ADDRESS_STRLEN_NL];
            sprintf(addres_text, "0x%02X", variable->address);

            char size_text[UINT8_T_STRLEN_NL];
            sprintf(size_text, "%d", variable->size);

            lv_table_set_cell_value(table, i+1, 0, variable->name);
            lv_table_set_cell_value(table, i+1, 1, vm_variable_type_to_str(variable->type));
            lv_table_set_cell_value(table, i+1, 2, addres_text);
            lv_table_set_cell_value(table, i+1, 3, size_text);
            lv_table_set_cell_value(table, i+1, 4, "0");
        }
        lvgl_port_unlock();
    }
}

