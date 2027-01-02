/*
    Guitar tab SD card explorer view based on: https://lvgl.io/docs/open/examples/widgets/table
    References:
        https://lvgl.io/docs/open/main-modules/fs
*/


#include "tab_explorer_view.h"

#include <stdlib.h>
#include <string.h>


lv_obj_t *_lv_tab_view_create(lv_obj_t * parent);
static lv_obj_t *create_main_grid(lv_obj_t *parent);


static lv_obj_t *main_page = NULL;
static lv_obj_t *this_page = NULL;
lv_obj_t * cell1 = NULL;
lv_obj_t * cell2 = NULL;

lv_obj_t * tab_panel = NULL; // Overall panel of page
file_t *files = NULL;
uint16_t file_count = 0;



lv_obj_t *_lv_tab_explorer_page_create(lv_obj_t *parent)
{
    main_page = parent;
    this_page = ui_page_create(); //lv_obj_create(NULL);

    // Create structure of page
    lv_obj_t * main_grid = create_main_grid(this_page);

    _lv_tab_view_create(cell2);

    return this_page;
}





/// @brief Get the files from the SD card
/// @return 
uint16_t get_files()
{
    uint16_t count = Get_Folder("/sdcard", &files);
    ESP_LOGI("UI", "Retrieved %d files", count); 
    return count; 
}


/// @brief Load the tab player page on menu item click
/// @param e 
static void file_clicked_event_handler(lv_event_t * e)
{
    ESP_LOGI("UI", "Sd card file clicked"); 
    file_t *file = (file_t *)lv_event_get_user_data(e); // Get the user data (pointer to the file that was clicked)
    if(!file){
        ESP_LOGE("UI", "Error: file not found"); 
    }
    ESP_LOGI("UI", "Opening %s", file->file_path);

    lv_obj_t *tab_player = _lv_tab_player_page_create(lv_screen_active(), file);
    lv_screen_load(tab_player);

    // read_tab(file->file_path);
    // lv_label_set_text(tab_label, "Opened");
    
}


static void menu_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * menu = lv_event_get_target(e);

    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("Clicked");

        // Check if back button was clicked
        lv_obj_t * back_btn = lv_event_get_current_target(e); 
        if(lv_menu_back_button_is_root(menu, back_btn)) {
            ESP_LOGI("UI", "Root back button pressed!\n");
        } else {
            ESP_LOGI("UI", "Subpage back button pressed!\n");
        }
    }
}


lv_obj_t *_lv_tab_view_create(lv_obj_t * parent)
{
    /*Create a panel*/
    tab_panel = lv_obj_create(parent);
    lv_obj_set_height(tab_panel, lv_pct(100)); //LV_SIZE_CONTENT);
    lv_obj_set_width(tab_panel, lv_pct(100));

    /*Create a menu object*/
    lv_obj_t * menu = lv_menu_create(tab_panel);
    
    lv_obj_set_size(menu, lv_pct(100), lv_pct(100));
    lv_obj_center(menu);
    lv_obj_add_event_cb(menu, menu_event_cb, LV_EVENT_CLICKED, NULL);
    lv_menu_set_mode_header(menu, LV_MENU_HEADER_TOP_FIXED);
    lv_menu_set_mode_root_back_button(menu, LV_MENU_ROOT_BACK_BUTTON_ENABLED);
    // lv_obj_add_event_cb(menu, back_event_cb, LV_EVENT_CLICKED, menu);

    /*Create a main page*/
    lv_obj_t * menu_main_page = lv_menu_page_create(menu, NULL);
    

    file_count = get_files(); // Get files from SD card

    if(file_count > 0)
    {
        for(int i = 0; i<file_count; i++){
            // Add a menu item
            lv_obj_t *row = lv_menu_cont_create(menu_main_page);
            lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_t *row_label = lv_label_create(row);
            lv_label_set_text(row_label, files[i].file_name);

            lv_obj_add_event_cb(row, file_clicked_event_handler, LV_EVENT_CLICKED, &files[i]);
        }
    }else{
        // No files found
        lv_obj_t * mbox1 = lv_msgbox_create(NULL);
        lv_msgbox_add_title(mbox1, "Warning");
        lv_msgbox_add_text(mbox1, "No files found. Check SD card");
        lv_msgbox_add_close_button(mbox1);
    }

    
    lv_menu_set_page(menu, menu_main_page);

    return menu;
}


/*******************************************************************************/
// Page content

// return to home page
static void btn_home_cb(lv_event_t * e) {
    if(tab_playing()) guitar_tab_stop();
    lv_obj_t *home = lv_event_get_user_data(e);
    lv_screen_load(home);
}


// Create overall page grid (including row for navigation buttons)
static lv_obj_t *create_main_grid(lv_obj_t *parent)
{
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(7), LV_GRID_TEMPLATE_LAST};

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
    // lv_obj_set_style_bg_color(cell1, lv_color_hex(0x0000FF), 0);
    lv_obj_set_style_bg_opa(cell1, LV_OPA_COVER, 0);
    cell2 = add_grid_cell(grid, 0, 1);
    lv_obj_set_flex_flow(cell2, LV_FLEX_FLOW_ROW);
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_HOME, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    // lv_obj_set_style_bg_color(btn, lv_color_hex(0x00FF00), 0);
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, main_page); // home button callback

    return grid;
}

