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

#define LCD_WIDTH 800
#define LCD_HEIGHT 480

static const char *TAG = "MAIN";

// for quick testing
static void vm_loop(void *pvParameters){
  VMArduino* vm = (VMArduino*)pvParameters;
  ESP_LOGI(TAG, "Starting virual machine");
  vm->WM_Run(0);
  vTaskDelete(NULL);
}

extern "C" void app_main(void) {
  ESP_LOGI(TAG, "System is starting");

  bsp_conf_t conf = {
    .lcd_conf = {
      .width = LCD_WIDTH,
      .height = LCD_HEIGHT,
      .pclk_Mhz = 19
    },
  };

  bsp_out_t bsp_out = {};

  bsp_init(&conf, &bsp_out);

  gui_conf_t gui_conf = {
    .lcd_panel = bsp_out.lcd_panel,
    .touch_handle = bsp_out.touch_handle,
    .width = LCD_WIDTH,
    .height = LCD_HEIGHT,
  };

  gui_init(&gui_conf);
  gui_create(LCD_WIDTH, LCD_HEIGHT);

  VMArduino vm;

  int ret = vm.VMP_LoadProgramFromArray(program_data);

  VMDCP vmdcp;
  vmdcp.LoadArray((char*)dcp_data, dcp_data_len);
  VMVariable* counter = vmdcp.InitVariable("COUNTER");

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

  int number_of_variables = vmdcp.GetVariablesCount();
  vm_variable_info_t *variables = (vm_variable_info_t*)malloc(sizeof(vm_variable_info_t) * number_of_variables);

  for(int i = 0; i < number_of_variables; i++){
    int ret = vmdcp.GenerateNextVariable(&variables[i]);
    if(ret != 0)
      break;
  }

  ESP_LOGI(TAG, "----VARIABLES TESTING---------");
  for(int i = 0; i < number_of_variables; i++){
    ESP_LOGI(TAG, "(%d) VAR_NAME: %s, VAR_ADDR: %d, VAR_SIZE: %d, VAR_TYPE: %s", i, variables[i].name, variables[i].address, variables[i].size, vm_variable_type_to_str(variables[i].type));
  }
  ESP_LOGI(TAG, "----END VARIABLES TESTING---------");


  while (1) {
    ESP_LOGI(TAG, "RUNNING");
    ESP_LOGI(TAG, "-----DEBUG INFO-----");
    ESP_LOGI(TAG, "VM Cycles: %d", vm.WM_GetCycles());
    if(counter != NULL)
    {
      WM_INT counter_int;
      vm.WM_GetData(counter->GetAddress(), sizeof(WM_INT), (WM_BYTE*)&counter_int);
      //WM_BYTE counter_var = vm.WM_GetDataByte(counter);
      ESP_LOGI(TAG, "Counter: %d", counter_int);
    }
    ESP_LOGI(TAG, "--------END DEBUG INFO--------");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
