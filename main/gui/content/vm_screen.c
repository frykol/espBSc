#include "vm_screen.h"
#include "vm_variable_info.h"

#include "lvgl.h"
#include <stdio.h>
#include "esp_lvgl_port.h"

#define HEX_ADDRESS_STRLEN_NL 7
#define UINT8_T_STRLEN_NL 4

static lv_obj_t *screen = NULL;
static lv_obj_t *table = NULL;

void vm_screen_create(lv_obj_t *context){
    screen = context;
    lv_obj_set_flex_flow(context, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(context, 20, LV_PART_MAIN);

    lv_obj_t* text = lv_label_create(context);
    lv_label_set_text(text, "Zmienne globalne");
    lv_obj_center(text);

    table = lv_table_create(context);
    lv_table_set_row_cnt(table, 2);
    lv_table_set_col_cnt(table, 4);
    lv_obj_set_style_border_width(table, 0, LV_PART_MAIN);

    lv_table_set_cell_value(table, 0, 0, "Nazwa");
    lv_table_set_cell_value(table, 0, 1, "Typ");
    lv_table_set_cell_value(table, 0, 2, "Addres");
    lv_table_set_cell_value(table, 0, 3, "Rozmiar");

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
            sprintf(addres_text, "0x%04X", variable->address);

            char size_text[UINT8_T_STRLEN_NL];
            sprintf(size_text, "%d", variable->size);

            lv_table_set_cell_value(table, i+1, 0, variable->name);
            lv_table_set_cell_value(table, i+1, 1, vm_variable_type_to_str(variable->type));
            lv_table_set_cell_value(table, i+1, 2, addres_text);
            lv_table_set_cell_value(table, i+1, 3, size_text);
        }
        lvgl_port_unlock();
    }
}

