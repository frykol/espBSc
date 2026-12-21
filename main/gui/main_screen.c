#include "main_screen.h"
#include "core/lv_obj.h"
#include "core/lv_obj_style.h"
#include "gui/content/vm_screen.h"
#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "esp_log.h"

#include "main_screen/main_screen_header.h"
#include "main_screen/main_screen_navbar.h"
#include "content/content.h"
#include "misc/lv_style.h"

#include "gui_styles.h"

#define TAG "MAIN_SCREEN"

#define MAX_SCREENS 5

static content_screen_t screens[MAX_SCREENS] = {0};
static size_t screens_index = 0;
static uint8_t is_hmi_fullscreen = false;
static uint8_t is_navbar_visible = 1;

static lv_obj_t *main_header = NULL;
static lv_obj_t *main_navbar = NULL;

static lv_obj_t *main_content = NULL;
static lv_obj_t *main_content_flex = NULL;

static void add_screen(lv_obj_t* screen, const char *screen_name){
  if(screens_index >= MAX_SCREENS){
    return;
  }

  if(strlen(screen_name) >= MAX_CONTENT_STRING_NAME_LEN){
    return;
  }

  screens[screens_index].content = screen;
  sprintf(screens[screens_index].content_name, "%s", screen_name);
  screens_index++;
}

static void select_screen(lv_obj_t* screen){
  for(int i = 0; i < MAX_SCREENS; i++){
    if(screens[i].content == NULL){
      continue;
    }
    if(screens[i].content == screen){
      lv_obj_clear_flag(screens[i].content, LV_OBJ_FLAG_HIDDEN);
      continue;
    }
    lv_obj_add_flag(screens[i].content, LV_OBJ_FLAG_HIDDEN);
  }
}

static void toggle_hmi(){
  if(is_hmi_fullscreen){
    lv_obj_clear_flag(main_header, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(main_navbar, LV_OBJ_FLAG_HIDDEN);

    lv_obj_set_flex_grow(main_content, 3);
    lv_obj_set_flex_grow(main_content_flex, 7);
    is_navbar_visible = 1;
    vm_screen_recalculate_table_layout(is_navbar_visible);
    is_hmi_fullscreen = 0;
  }
  else{
    lv_obj_add_flag(main_header, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(main_navbar, LV_OBJ_FLAG_HIDDEN);
    
    lv_obj_set_flex_grow(main_content, 1);
    lv_obj_set_flex_grow(main_content_flex, 1);

    is_hmi_fullscreen = 1;
  }
}

static void toggle_navbar(){
  if(is_navbar_visible){
    lv_obj_add_flag(main_navbar, LV_OBJ_FLAG_HIDDEN);
    is_navbar_visible = 0;
  }
  else{
    lv_obj_clear_flag(main_navbar, LV_OBJ_FLAG_HIDDEN);
    is_navbar_visible = 1;
  }
  vm_screen_recalculate_table_layout(is_navbar_visible);
}

void main_screen_create(uint16_t lcd_width, uint16_t led_height){
  if(lvgl_port_lock(0)){
    lv_obj_t *screen = lv_scr_act();
    lv_obj_set_style_bg_color(screen, lv_color_hex(GUI_BACKGROUND), LV_PART_MAIN);
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_column(screen, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);

    lv_obj_t *header = lv_obj_create(screen);
    lv_obj_set_width(header, lv_pct(100));
    //lv_obj_set_flex_grow(header, 1);
    lv_obj_set_height(header, LV_SIZE_CONTENT);
    // lv_obj_set_size(header, 800, 80);
  
    main_screen_header_create(header, toggle_navbar);

    
    lv_obj_t *content_flex = lv_obj_create(screen);
    lv_obj_set_width(content_flex, lv_pct(100));
    lv_obj_set_flex_grow(content_flex, 7);
    lv_obj_set_flex_flow(content_flex, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(content_flex, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(content_flex, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(content_flex, lv_color_hex(GUI_BACKGROUND), LV_PART_MAIN);
    lv_obj_set_style_radius(content_flex, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(content_flex, 0, LV_PART_MAIN);
    
    
    
    lv_obj_t *nav_bar = lv_list_create(content_flex);
    lv_obj_set_height(nav_bar, lv_pct(100));
    lv_obj_set_flex_grow(nav_bar, 1);
    lv_obj_set_style_pad_all(nav_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(nav_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(nav_bar, 0, LV_PART_MAIN);
    
    
    lv_obj_t *content = lv_obj_create(content_flex);
    lv_obj_set_style_pad_all(content, 0, LV_PART_MAIN);
    lv_obj_set_flex_grow(content, 3);
    lv_obj_set_height(content, lv_pct(100));
    lv_obj_set_style_radius(content, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(content, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(content, 0, LV_PART_MAIN);
    
    content_create(content, add_screen, toggle_hmi);
    
    main_screen_navbar_create(nav_bar, screens, MAX_SCREENS, select_screen);
    
    main_header = header;
    main_navbar = nav_bar;
    main_content = content;
    main_content_flex = content_flex;
    

    lvgl_port_unlock();
  }
}