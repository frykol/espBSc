#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"

#include "bsp.h"
#include "gui/gui.h"

#include "vm/vm.h"
#include "vm_arduino.h"
#include "vm_variable.h"
#include "dcp_data.h"
#include "vm_variable_info.h"
#include "xcp_data.h"

#include "esp_heap_caps.h"
#include <cstdint>

#define LCD_WIDTH 800
#define LCD_HEIGHT 480

static const char *TAG = "MAIN";

typedef struct {
  VMArduino *vm;
  vm_variable_info_t* variables;
  int variables_count;
}variables_refresh_t;

// for quick testing
static void vm_loop(void *pvParameters){
  VMArduino* vm = (VMArduino*)pvParameters;
  ESP_LOGI(TAG, "Starting virual machine");
  vm->WM_Run(0);
  vTaskDelete(NULL);
}

static void variables_refresh(void *pvParameters){
  variables_refresh_t* vars = (variables_refresh_t*)pvParameters;
  uint64_t *variables_get = (uint64_t*)calloc(vars->variables_count, sizeof(uint64_t));
  uint64_t zm = 100;
  vars->vm->WM_SetDataQueue(vars->variables[0].address, vars->variables[0].size, (WM_BYTE*)&zm);
  while(1){

    for(int i = 0; i < vars->variables_count; i++){
      vars->vm->WM_GetDataQueue(vars->variables[i].address, vars->variables[i].size, (WM_BYTE*)&variables_get[i]);
    }

    gui_vm_screen_update_variables(variables_get, vars->variables_count);

    uint64_t systicks = vars->vm->WM_GetCycles();

    gui_vm_screen_update_systicks(systicks);

    uint16_t wStatus = vars->vm->WM_GetStatus1();

    gui_vm_screen_update_vm_status(wStatus);
    vTaskDelay(pdMS_TO_TICKS(100));
  }
  vTaskDelete(NULL);
}

static void screen_init(bsp_out_t* bsp_out){
  bsp_conf_t conf = {
    .lcd_conf = {
      .width = LCD_WIDTH,
      .height = LCD_HEIGHT,
      .pclk_Mhz = 19
    },
  };

  //bsp_out_t bsp_out = {};

  bsp_init(&conf, bsp_out);
}

static void gui_init(bsp_out_t *bsp_out){
  gui_conf_t gui_conf = {
    .lcd_panel = bsp_out->lcd_panel,
    .touch_handle = bsp_out->touch_handle,
    .width = LCD_WIDTH,
    .height = LCD_HEIGHT,
  };

  gui_init(&gui_conf);
  gui_create(LCD_WIDTH, LCD_HEIGHT);
}

extern "C" void app_main(void) {
  ESP_LOGI(TAG, "System is starting");

  bsp_out_t bsp_out = {};
  screen_init(&bsp_out);
  gui_init(&bsp_out);

  VMArduino vm;

  int ret = vm.VMP_LoadProgramFromArray(program_data);

  VMDCP vmdcp;
  vmdcp.LoadArray((char*)dcp_data, dcp_data_len);

  int number_of_variables = vmdcp.GetVariablesCount();
  vm_variable_info_t *variables = (vm_variable_info_t*)malloc(sizeof(vm_variable_info_t) * number_of_variables);

  for(int i = 0; i < number_of_variables; i++){
    int ret = vmdcp.GenerateNextVariable(&variables[i]);
    if(ret != 0)
      break;
  }

  vm.WM_InitProcessImage(variables, number_of_variables);

  if(ret != 0){
    ESP_LOGE(TAG, "Couldn't initialized program");
  }
  else{

    TaskHandle_t task_handle = NULL;
    
    BaseType_t result = xTaskCreate(vm_loop, "vm_loop", 2048, &vm, 5, &task_handle);
    
    if (result != pdPASS){
      ESP_LOGE(TAG, "error creating update task");
    }
  }

  static variables_refresh_t var_refresh = {
    .vm = &vm,
    .variables = variables,
    .variables_count = number_of_variables,
  };

  TaskHandle_t refresh_handle = NULL;
  BaseType_t result = xTaskCreate(variables_refresh, "variables_refresh", 2048, &var_refresh, 5, &refresh_handle);
  if (result != pdPASS){
    ESP_LOGE(TAG, "error creating refresh task");
  }
  gui_vm_screen_fill_table(variables, number_of_variables);


  // heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  // heap_caps_print_heap_info(MALLOC_CAP_INTERNAL);
  // heap_caps_print_heap_info(MALLOC_CAP_SPIRAM);

  while (1) {
    ESP_LOGI(TAG, "RUNNING");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
