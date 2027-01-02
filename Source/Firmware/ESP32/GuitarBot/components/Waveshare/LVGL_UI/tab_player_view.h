#ifndef __TAB_PLAYER_VIEW_H__
#define __TAB_PLAYER_VIEW_H__

#include "lvgl.h"
#include "esp_lvgl_port.h"
#include "LVGL_Driver.h"

#include "SD_MMC.h"
#include "Servo.h"
#include "Guitarbot.h"
#include "Servo.h"
#include "components.h"

lv_obj_t *_lv_tab_player_page_create(lv_obj_t *parent, file_t *tab_file);


#endif