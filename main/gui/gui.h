#ifndef GUI_H
#define GUI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "esp_lcd_touch.h"
#include "esp_lcd_types.h"
#include <stdint.h>
#include "vm_variable_info.h"
#include "content/logs_screen.h"

typedef struct{
    esp_lcd_panel_handle_t lcd_panel; 
    esp_lcd_touch_handle_t touch_handle;
    uint16_t width;
    uint16_t height;
}gui_conf_t;

#define LOG_INFO(x)     add_log(LOG_TYPE_INFO, (x))
#define LOG_WARNING(x)  add_log(LOG_TYPE_WARNING, (x))
#define LOG_ERROR(x)    add_log(LOG_TYPE_ERROR, (x))

void gui_init(const gui_conf_t *gui_conf);
void gui_create(uint16_t lcd_width, uint16_t lcd_height);

void gui_vm_screen_fill_table(vm_variable_info_t *variables, int variables_count);
void gui_vm_screen_update_variables(vm_variable_info_t* variables, uint64_t *variables_value, int variable_count);
void gui_vm_screen_update_systicks(uint64_t systick);
void gui_vm_screen_update_vm_status(uint16_t wStatus);
void gui_vm_screen_init_cb(void (*vm_machine_action)(int));

#ifdef __cplusplus
}
#endif

#endif