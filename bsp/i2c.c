#include "i2c.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

#define TAG "I2C"

static i2c_master_bus_handle_t i2c_bus;

void i2c_init() {
  i2c_master_bus_config_t config = {
      .i2c_port = I2C_NUM_0,
      .sda_io_num = GPIO_NUM_8,
      .scl_io_num = GPIO_NUM_9,
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = true,
  };
  ESP_ERROR_CHECK(i2c_new_master_bus(&config, &i2c_bus));
  ESP_LOGI(TAG, "I2C initialized");
}

i2c_master_bus_handle_t i2c_get_bus(){
    return i2c_bus;
}