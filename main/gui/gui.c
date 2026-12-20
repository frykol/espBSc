#include "gui.h"
#include "esp_lvgl_port.h"
#include "esp_log.h"


#include "main_screen.h"
#include "content/vm_screen.h"
#include "vm_variable_info.h"

#define TAG "GUI"

void gui_init(const gui_conf_t *gui_conf){
     const lvgl_port_cfg_t port_config = ESP_LVGL_PORT_INIT_CONFIG();

  ESP_ERROR_CHECK(lvgl_port_init(&port_config));

  const lvgl_port_display_cfg_t display_config = {
      .panel_handle = gui_conf->lcd_panel,

      .buffer_size = gui_conf->width * 80,
      .double_buffer = false,

      .hres = gui_conf->width,
      .vres = gui_conf->height,

      .monochrome = false,
      .flags =
          {
              .buff_dma = false,
              .buff_spiram = false,
          },
  };

  const lvgl_port_display_rgb_cfg_t rgb_config = {
      .flags =
          {
              .bb_mode = true,
              .avoid_tearing = false,
          },
  };

  lv_disp_t *display = lvgl_port_add_disp_rgb(&display_config, &rgb_config);

  assert(display != NULL);

  lvgl_port_touch_cfg_t lvgl_touch_cfg = {
    .disp = display,
    .handle = gui_conf->touch_handle,
  };

  lvgl_port_add_touch(&lvgl_touch_cfg);

  ESP_LOGI(TAG, "LVGL display registered");
}

void gui_create(uint16_t lcd_width, uint16_t lcd_height)
{
    main_screen_create(lcd_width, lcd_height);
}

void gui_vm_screen_fill_table(vm_variable_info_t *variables, int variables_count){
    vm_screen_fill_table(variables, variables_count);
}

void gui_vm_screen_update_variables(vm_variable_info_t* variables, uint64_t *variables_value, int variable_count){
    vm_screen_update_variables(variables, variables_value, variable_count);
}

void gui_vm_screen_update_systicks(uint64_t systick){
    vm_screen_update_systicks(systick);
}

void gui_vm_screen_update_vm_status(uint16_t wStatus){
    vm_screen_update_vm_status(wStatus);
}

void gui_vm_screen_init_cb(void (*vm_machine_action)(int)){
    vm_screen_init_cb(vm_machine_action);
}