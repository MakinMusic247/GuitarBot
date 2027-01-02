#ifndef __SETTINGS_VIEW_H__
#define __SETTINGS_VIEW_H__

#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "demos/lv_demos.h"
#include "examples/lv_examples.h"
#include "LVGL_Driver.h"

#include "SD_MMC.h"
#include "Servo.h"
#include "Guitarbot.h"
#include "Servo.h"
#include "components.h"

lv_obj_t *_lv_settings_page_create(lv_obj_t *parent);


typedef struct {
    servo_t *servo;
    lv_obj_t *view; // main view
    lv_obj_t *angle_label;
    lv_obj_t *arc;
    lv_subject_t *subject_value;
    uint8_t servo_channel;
} servo_settings_t;


#endif