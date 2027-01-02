#include "tab_player_view.h"


lv_obj_t *_lv_tab_player_create(lv_obj_t * parent);
static lv_obj_t *create_main_grid(lv_obj_t *parent);
static void btn_play_event_handler(lv_event_t * e);
static bool read_tab_file(file_t *file);

static lv_obj_t *main_page = NULL;
static lv_obj_t *this_page = NULL;
static lv_obj_t * cell1 = NULL;
static lv_obj_t * cell2 = NULL;
static lv_obj_t * cell3 = NULL;
static lv_obj_t * cell4 = NULL;


lv_obj_t *_lv_tab_player_page_create(lv_obj_t *parent, file_t *tab_file){
    main_page = parent;
    this_page = ui_page_create(); //lv_obj_create(NULL);

    bool read = read_tab_file(tab_file);
    if(!read){
        lv_obj_t * mbox1 = lv_msgbox_create(NULL);
        lv_msgbox_add_title(mbox1, "Error");
        lv_msgbox_add_text(mbox1, "Could not read guitar tab");
        lv_msgbox_add_close_button(mbox1);
    }

    // Create structure of page
    lv_obj_t * main_grid = create_main_grid(this_page);

    _lv_tab_player_create(cell3);

    return this_page;
}



lv_obj_t *_lv_tab_player_create(lv_obj_t * parent){

    lv_obj_t * btn_play = lv_button_create(parent);
    lv_obj_add_event_cb(btn_play, btn_play_event_handler, LV_EVENT_ALL, NULL);

    lv_obj_align(btn_play, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_size(btn_play, lv_pct(100), lv_pct(100));
    lv_obj_set_checkable(btn_play, true);
    lv_obj_set_checked(btn_play, false);
    lv_obj_t * label = lv_label_create(btn_play);
    lv_obj_set_align(label, LV_ALIGN_CENTER);
    lv_label_set_text(label, "Play");

    return btn_play;
}


static bool read_tab_file(file_t *file)
{
    ESP_LOGI("UI", "Sd card file clicked"); 
    if(!file){
        ESP_LOGE("UI", "Error: file not found"); 
    }
    ESP_LOGI("UI", "Opening %s", file->file_path);

    esp_err_t err = read_tab(file->file_path);
    if(err != ESP_OK) return false;

    return true;
}


/// @brief On play button pressed event
/// @param e 
static void btn_play_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("Clicked");
    }
    else if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("Toggled");
        if(!tab_playing()){
          if(setup_complete()){
            // test_play();
            guitar_tab_play(); // Play the guitar tab

          }
        } else{
            guitar_tab_stop(); // Stop the guitar tab
        }
    }
}


/****************************************************************************/


// return to home page
static void btn_home_cb(lv_event_t * e) {
    // if(tab_playing()) guitar_tab_stop();
    lv_obj_t *home = lv_event_get_user_data(e);
    lv_screen_load(home);
}


// Create overall page grid
static lv_obj_t *create_main_grid(lv_obj_t *parent)
{
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(6), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

    lv_obj_t * grid = lv_obj_create(parent); 
    lv_obj_set_size(grid, lv_pct(100), lv_pct(100));
    lv_obj_set_layout(grid, LV_LAYOUT_GRID);
    lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
    
    lv_obj_set_style_pad_all(grid, 0, 0);
    lv_obj_set_style_border_width(grid, 0, 0);
    lv_obj_set_style_pad_row(grid, 4, 0);
    lv_obj_set_style_pad_column(grid, 4, 0);
    lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(parent, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(grid, LV_OPA_TRANSP, 0);

    // Create content
    cell1 = add_grid_cell(grid, 0, 0);
    lv_obj_set_style_bg_opa(cell1, LV_OPA_COVER, 0);
    cell2 = add_grid_cell(grid, 0, 1);
    lv_obj_set_flex_flow(cell2, LV_FLEX_FLOW_ROW);
    cell3 = add_grid_cell(grid, 0, 2);
    lv_obj_set_style_bg_opa(cell3, LV_OPA_COVER, 0);
    cell4 = add_grid_cell(grid, 0, 3);
    lv_obj_set_style_bg_opa(cell4, LV_OPA_COVER, 0);

    // Create back button
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_LEFT, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    // lv_obj_set_style_bg_color(btn, lv_color_hex(0x00FF00), 0);
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, this_page); // home button callback


    return grid;
}