#ifndef VM_SCREEN_H
#define VM_SCREEN_H

#include "lvgl.h"
#include "vm_variable_info.h"

void vm_screen_create(lv_obj_t *context);

//Call this function after creating main_screen to ensure screens exists.
//This function is using lvgl_lock
void vm_screen_fill_table(vm_variable_info_t *variables, int variables_count);
void vm_screen_update_variables(vm_variable_info_t* variables, uint64_t *variables_value, int variable_count);
void vm_screen_update_systicks(uint64_t systick);
void vm_screen_update_vm_status(uint16_t wStatus);
void vm_screen_init_cb(void (*vm_machine_action)(int));
void vm_screen_recalculate_table_layout(uint8_t is_navbar_visible);

#endif