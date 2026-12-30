#ifndef __COMPONENTS_H__
#define __COMPONENTS_H__

#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "demos/lv_demos.h"
#include "examples/lv_examples.h"
#include "LVGL_Driver.h"



lv_obj_t * create_icon_text_button(lv_obj_t * parent, const void *sr, const char *text, lv_palette_t color, lv_flex_flow_t flow, bool center);
lv_obj_t *add_grid_cell(lv_obj_t *grid, uint8_t col, uint8_t row);


#endif