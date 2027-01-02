/*
    Main home screen of GuitarBot.
    Buttons navigate to different screens (e.g. tab explorer, settings, play mode, etc)
    References:
        https://lvgl.io/docs/open/common-widget-features/screens
*/


#include "UI_main.h"
#include <lvgl.h>



typedef struct {
    void *im_src;
    char *text;
    lv_palette_t colour;
} menu_button_t;


void set_dark_theme();
void set_theme();
void create_grid(lv_obj_t *parent, menu_button_t *buttons);



static lv_obj_t * screen_home = NULL;
static lv_obj_t * screen_settings = NULL;
static lv_obj_t * screen_fretboard = NULL;
static lv_obj_t * screen_tabs = NULL;


// Create the initial home page
void ui_init(){

    menu_button_t buttons[] = {
        {LV_SYMBOL_AUDIO, "My Tabs", LV_PALETTE_BLUE},
        {LV_SYMBOL_PLAY, "Play", LV_PALETTE_RED},
        {LV_SYMBOL_SETTINGS, "Settings", LV_PALETTE_YELLOW},
        {LV_SYMBOL_EDIT, "Create", LV_PALETTE_GREEN}
    };

    lv_display_t * disp = lv_display_get_default();
    screen_home = lv_display_get_screen_active(disp);

    // screen_home = ui_page_create();

    set_theme();
    create_grid(screen_home, buttons);

    screen_settings = _lv_settings_page_create(screen_home); // create the settings page
    screen_fretboard = _lv_fretboard_page_create(screen_home); // create the fretboard play page
    screen_tabs = _lv_tab_explorer_page_create(screen_home);
}


static void tabs_btn_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ESP_LOGI("UI", "My Tabs button clicked");
    lv_screen_load(screen_tabs);
}

static void play_btn_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ESP_LOGI("UI", "Play button clicked");
    lv_screen_load(screen_fretboard);
}

static void settings_btn_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ESP_LOGI("UI", "Settings button clicked");
    lv_screen_load(screen_settings);
}

static void create_btn_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ESP_LOGI("UI", "Create button clicked");
    lv_screen_load(screen_settings);
}



/// @brief Create the main grid for the home screen
/// @param  
void create_grid(lv_obj_t *parent, menu_button_t *buttons)
{
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

    lv_obj_t * grid = lv_obj_create(lv_screen_active()); //lv_obj_create(parent);  // lv_screen_active()
    lv_obj_set_size(grid, lv_pct(100), lv_pct(100));
    lv_obj_set_layout(grid, LV_LAYOUT_GRID);
    lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
    
    lv_obj_set_style_pad_all(grid, 0, 0);
    lv_obj_set_style_border_width(grid, 0, 0);
    lv_obj_set_style_pad_row(grid, 4, 0);
    lv_obj_set_style_pad_column(grid, 4, 0);
    lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);
    // lv_obj_add_style(grid, &main_theme, 0);

    // Create the grid cells and buttons with callbacks 
    lv_event_cb_t cbs[4] = { tabs_btn_cb, play_btn_cb, settings_btn_cb, create_btn_cb };

    for(int i = 0; i < 4; i++) {
        lv_obj_t * cell = add_grid_cell(grid, i % 2, i / 2); // create the grid cell
        lv_obj_t * btn = create_icon_text_button(cell, buttons[i].im_src, buttons[i].text, buttons[i].colour, LV_FLEX_FLOW_COLUMN, true); // create the menu button in the cell
        lv_obj_add_event_cb(btn, cbs[i], LV_EVENT_CLICKED, NULL);
    }


    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(grid, LV_OPA_TRANSP, 0);
}

/********************************************************************************************************/
// Themes
// https://lvgl.io/docs/open/common-widget-features/styles/themes


void set_theme() {
    lv_display_t * display = lv_display_get_default();

    lv_theme_t * th = lv_theme_default_init(display,                 /* Use DPI, size, etc. from this display */
                                        lv_palette_main(LV_PALETTE_BLUE),   /* Primary and secondary palette */
                                        lv_palette_main(LV_PALETTE_CYAN),
                                        true,                   /* Dark theme?  False = light theme. */
                                        &lv_font_montserrat_14);
    lv_display_set_theme(display, th); /* Assign theme to display */
}




/********************************************************************************************************/
// Utils

void test() {
    // initial screen setup
    lv_obj_t *scr = lv_screen_active();
    lv_obj_clean(scr); // clean the screen
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);
    lv_refr_now(NULL);
}

