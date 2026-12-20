#ifndef MAIN_SCREEN_HEADER_H
#define MAIN_SCREEN_HEADER_H

#include "lvgl.h"


//use under lvgl_port_lock()
void main_screen_header_create(lv_obj_t* context, void (*toggle_navbar)(void));

#endif