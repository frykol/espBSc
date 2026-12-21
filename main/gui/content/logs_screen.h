#ifndef LOGS_SCREEN_H
#define LOGS_SCREEN_H

#include "lvgl.h"

#define LOG_TYPE_INFO    0
#define LOG_TYPE_WARNING 1
#define LOG_TYPE_ERROR   2


void logs_screen_create(lv_obj_t *context);
void add_log(int log_type, const char *log_text);

#endif