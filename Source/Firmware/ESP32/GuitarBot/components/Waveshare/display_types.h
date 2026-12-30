
#ifndef __DISPLAY_TYPES_H__
#define __DISPLAY_TYPES_H__

#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_touch.h"

/* Struct returned from LCD_Init that provides the lcd io + touch handles for the LVGL driver */
typedef struct {
    esp_lcd_panel_io_handle_t   io;
    esp_lcd_panel_handle_t      panel;
    esp_lcd_touch_handle_t      touch; 
} display_handle_t;

#endif