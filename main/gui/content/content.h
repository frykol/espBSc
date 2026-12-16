#ifndef CONTENT_H
#define CONTENT_H

#include "lvgl.h"

void content_create(lv_obj_t* context, void (*add_screen)(lv_obj_t*, const char*), void (*toggle_hmi)(void));
void content_set_active(lv_obj_t* screen);


#endif