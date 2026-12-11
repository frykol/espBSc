#ifndef MAIN_SCREEN_H
#define MAIN_SCREEN_H

#include <stdint.h>
#include "lvgl.h"

#define MAX_CONTENT_STRING_NAME_LEN 20

// struct content_screens{
//     lv_obj_t *hmi;
//     lv_obj_t *vm_info;
// };

typedef struct content_screen{
    lv_obj_t *content;
    char content_name[MAX_CONTENT_STRING_NAME_LEN];
}content_screen_t;

void main_screen_create(uint16_t lcd_width, uint16_t led_height);

#endif