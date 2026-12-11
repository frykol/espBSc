#ifndef MAIN_SCREEN_NAVBAR_H
#define MAIN_SCREEN_NAVBAR_H

#include "lvgl.h"

struct content_screen;

void main_screen_navbar_create(lv_obj_t *context,struct content_screen *screens, size_t screens_len, void (*select_screen)(lv_obj_t*));

#endif