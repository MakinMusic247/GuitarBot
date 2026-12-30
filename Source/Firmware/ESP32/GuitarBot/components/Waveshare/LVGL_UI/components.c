
#include "components.h"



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
    lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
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