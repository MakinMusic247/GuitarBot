idf_component_register(
                         SRCS 
                              # "./Audio_Driver/PCM5101.c" 
                              "./LCD_Driver/Vernon_ST7789T/Vernon_ST7789T.c" 
                              "./LCD_Driver/ST7789.c"
                              # "./Touch_Driver/esp_lcd_touch/esp_lcd_touch.c"        
                              "./Touch_Driver/CST328.c"    
                              "./Touch_Driver/CST3530.c"  
                              "./LVGL_Driver/LVGL_Driver.c"
                              "./LVGL_UI/UI_main.c"
                              "./LVGL_UI/settings_view.c"
                              "./LVGL_UI/components.c"
                              "./SD_Card/SD_MMC.c" 
                              "./PWR_Key/PWR_Key.c"

                         INCLUDE_DIRS 
                              "./LCD_Driver/Vernon_ST7789T" 
                              "./LCD_Driver"    
                              "./Touch_Driver"
                              "./LVGL_Driver" 
                              "./LVGL_UI" 
                              "./SD_Card" 
                              "./PWR_Key"
                              "."
                         
                         REQUIRES 
                              esp_driver_gpio
                              driver
                              esp_driver_ledc
                              esp_driver_i2c
                              esp_lcd
                              esp_timer
                              fatfs
                              sdmmc
                              esp_wifi
                              esp_netif
                              nvs_flash
                              spi_flash
                              bt
                              esp_adc
                              lvgl__lvgl
                              esp_lvgl_port
                              esp_lcd_touch
                              Guitarbot
                              Servo
                       )
