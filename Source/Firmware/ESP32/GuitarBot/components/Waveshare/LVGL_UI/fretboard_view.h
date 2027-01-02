#ifndef __FRETBOARD_VIEW_H__
#define __FRETBOARD_VIEW_H__

#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "demos/lv_demos.h"
// #include "examples/lv_examples.h"
#include "LVGL_Driver.h"

#include "SD_MMC.h"
#include "Servo.h"
#include "Guitarbot.h"
#include "Servo.h"
#include "components.h"

lv_obj_t *_lv_fretboard_page_create(lv_obj_t *parent);


#endif