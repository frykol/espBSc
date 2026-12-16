idf_component_register(SRCS "inzynierka.cpp" "gui/gui.c" "gui/main_screen.c" "gui/main_screen/main_screen_header.c" "gui/main_screen/main_screen_navbar.c" "gui/content/content.c" "gui/content/vm_screen.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_lcd esp_driver_i2c esp_lvgl_port lvgl bsp cpdev)
