#include "vm_screen.h"
#include "lvgl.h"


void vm_screen_create(lv_obj_t *context){

    lv_obj_t* text = lv_label_create(context);
    lv_label_set_text(text, "VM Hejka");
    lv_obj_center(text);
}