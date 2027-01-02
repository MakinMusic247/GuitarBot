
#include "components.h"



static lv_style_t style_page;
static lv_style_t style_matrix_main;
static lv_style_t style_matrix_item;
static lv_style_t style_matrix_item_pressed;

void ui_styles_init(void)            // call once after the theme is set, with the LVGL lock
{
    lv_style_init(&style_page);
    lv_style_set_bg_color(&style_page, lv_color_black());
    lv_style_set_bg_opa(&style_page, LV_OPA_COVER);
    lv_style_set_text_color(&style_page, lv_color_white());

    lv_style_init(&style_matrix_main);               // the matrix container
    lv_style_set_bg_opa(&style_matrix_main, LV_OPA_TRANSP);
    lv_style_set_border_width(&style_matrix_main, 0);
    lv_style_set_pad_all(&style_matrix_main, 0);

    lv_style_init(&style_matrix_item);               // each button
    lv_style_set_bg_color(&style_matrix_item, lv_palette_main(LV_PALETTE_BLUE_GREY));
    lv_style_set_bg_opa(&style_matrix_item, LV_OPA_COVER);
    lv_style_set_text_color(&style_matrix_item, lv_color_white());

    lv_style_init(&style_matrix_item_pressed);
    lv_style_set_bg_color(&style_matrix_item_pressed, lv_palette_darken(LV_PALETTE_BLUE_GREY, 2));
}


lv_obj_t *ui_page_create(void)
{
    lv_obj_t *p = lv_obj_create(NULL);
    lv_obj_add_style(p, &style_page, 0);
    lv_obj_remove_flag(p, LV_OBJ_FLAG_SCROLLABLE);
    return p;
}


/// @brief Create a default home button
/// @param parent 
/// @param sr 
/// @param text 
/// @param color 
/// @return 
lv_obj_t * create_icon_text_button(lv_obj_t * parent, const void *sr, const char *text, lv_palette_t color, lv_flex_flow_t flow, bool center) {
    // Create the button
    lv_obj_t *btn = lv_button_create(parent);
    lv_obj_set_size(btn, LV_PCT(100), LV_PCT(100));
    if(center) lv_obj_center(btn);

    // set column flex alignment
    lv_obj_set_flex_flow(btn, flow); // LV_FLEX_FLOW_COLUMN, LV_FLEX_FLOW_ROW
    if(center) lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    else lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_column(btn, 0, 0);

    // style
    lv_obj_set_style_bg_color(btn, lv_palette_main(color), LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(btn, lv_palette_darken(color, 2), LV_STATE_PRESSED);

    // Add the image and text
    lv_obj_t * img = lv_image_create(btn);
    lv_image_set_src(img, sr);
    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, text);

    return btn;
}


/// @brief Add a cell to a grid
/// @param grid 
/// @param col 
/// @param row 
/// @return 
lv_obj_t *add_grid_cell(lv_obj_t *grid, uint8_t col, uint8_t row){
    lv_obj_t * cell = lv_obj_create(grid);
    lv_obj_set_grid_cell(cell, LV_GRID_ALIGN_STRETCH, col, 1, LV_GRID_ALIGN_STRETCH, row, 1);
    lv_obj_set_style_bg_opa(cell, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cell, 0, 0);
    lv_obj_set_style_pad_all(cell, 0, 0);
    return cell;
}



// return to home page
static void btn_home_cb(lv_event_t * e) {
    lv_obj_t *home = lv_event_get_user_data(e);
    lv_screen_load(home);
}


// Create overall page grid (including row for navigation buttons)
lv_obj_t *create_page_grid(lv_obj_t *parent, lv_obj_t *home_page, lv_obj_t * cell1, lv_obj_t * cell2)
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

    // Add a home button
    cell1 = add_grid_cell(grid, 0, 0);
    cell2 = add_grid_cell(grid, 0, 1);
    lv_obj_set_style_bg_opa(cell1, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(cell2, LV_OPA_COVER, 0);
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_HOME, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, home_page); // home button callback

    return grid;
}
