idf_component_register(
    SRCS "bsp.c" "lcd.c" "i2c.c" "touch.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_i2c esp_lcd esp_lcd_touch_gt911
)