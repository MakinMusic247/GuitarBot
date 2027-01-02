/*
    Set the overall theme of the UI
    References:
        https://lvgl.io/docs/open/common-widget-features/styles/themes
*/

#include "theme.h"


static lv_theme_t main_theme;
static lv_style_t style_white_text;

static void theme_apply_cb(lv_theme_t *th, lv_obj_t *obj)
{
    LV_UNUSED(th);
    lv_obj_add_style(obj, &style_white_text, 0);
}

void ui_theme_init()
{
    lv_display_t * disp = lv_display_get_default();
    lv_style_init(&style_white_text);
    lv_style_set_text_color(&style_white_text, lv_color_white());

    lv_theme_t *base = lv_theme_default_init(disp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_CYAN), true, &lv_font_montserrat_14);
    main_theme = *base;                         
    lv_theme_set_parent(&main_theme, base);
    lv_theme_set_apply_cb(&main_theme, theme_apply_cb);
    lv_display_set_theme(disp, &main_theme);
}