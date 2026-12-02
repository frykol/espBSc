#ifndef I2C_H
#define I2C_H

#include "driver/i2c_types.h"

void i2c_init();
i2c_master_bus_handle_t i2c_get_bus();

#endif