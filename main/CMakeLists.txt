idf_component_register(
                    SRC_DIRS "." "gui" "gui/main_screen" "gui/content" "gui/eez_studio"
                    INCLUDE_DIRS "." "gui/eez_studio"
                    REQUIRES esp_lcd esp_driver_i2c esp_lvgl_port lvgl bsp cpdev)
