idf_component_register(SRCS "inzynierka.cpp" "gui/gui.c" "gui/main_screen.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_lcd esp_driver_i2c esp_lvgl_port lvgl bsp cpdev)
