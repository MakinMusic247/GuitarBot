#include "settings_view.h"


lv_obj_t *create_servo_view(lv_obj_t * parent, servo_t *servo, servo_settings_t *settings, uint8_t servo_num);
lv_obj_t *create_servo_grid(lv_obj_t * parent);
lv_obj_t *create_main_grid(lv_obj_t * parent);
static void btn_home_cb(lv_event_t * e);
void servo_create_setting(servo_t *servo, uint8_t servo_num);


static lv_obj_t *main_page = NULL;
static lv_obj_t *this_page = NULL;


static servo_t *servos_arr = NULL; // holds the servos 
static int servo_count = 0;
static servo_settings_t *servo_settings = NULL; // holds the servo UI settings


lv_obj_t *_lv_settings_page_create(lv_obj_t *parent){

    main_page = parent;
    this_page = lv_obj_create(NULL);

    // Create the overall pag structure
    lv_obj_t * main_grid = create_main_grid(this_page);

    // Add content
    lv_obj_t * cell1 = add_grid_cell(main_grid, 0, 0);
    lv_obj_t * cell2 = add_grid_cell(main_grid, 0, 1);
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_HOME, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, NULL); // home button callback
    lv_obj_t * servo_grid = create_servo_grid(cell2);

    // create_servo_arcs(page);

    // page style
    lv_obj_set_style_bg_color(this_page, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(this_page, LV_OPA_TRANSP, 0);


    servos_arr = get_servos();
    servo_count = N_SERVOS;

    if(N_SERVOS > 0){
        servo_settings = calloc(N_SERVOS, sizeof(servo_settings_t)); // initialize the array with empty values

        // Initialize the servo settings
        for(int i=0; i<N_SERVOS; i++){
            servo_create_setting(&servos_arr[i], i);
            lv_obj_t * cell = add_grid_cell(servo_grid, i % 5, i / 5);
            lv_obj_t * servo_view = create_servo_view(cell, &servos_arr[i], &servo_settings[i], i); 
        }
    }

    return this_page;
}


// return to home page
static void btn_home_cb(lv_event_t * e) {
    LV_UNUSED(e);
    lv_screen_load(main_page);
}



lv_obj_t *create_servo_view(lv_obj_t * parent, servo_t *servo, servo_settings_t *settings, uint8_t servo_num)
{
    lv_obj_t * screen = parent; // lv_screen_active();
    lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_flex_main_place(screen, LV_FLEX_ALIGN_SPACE_EVENLY, 0);
    lv_obj_set_style_flex_track_place(screen, LV_FLEX_ALIGN_CENTER, 0);

    /* Symmetrical mode: indicator grows from the middle */
    lv_obj_t * arc = lv_arc_create(screen);
    lv_obj_set_size(arc, LV_PCT(100), LV_PCT(100));
    lv_arc_set_mode(arc, LV_ARC_MODE_SYMMETRICAL);
    lv_arc_set_value(arc, 75);
    lv_obj_t * label_3 = lv_label_create(arc);
    lv_obj_set_align(label_3, LV_ALIGN_CENTER);
    lv_label_set_text(label_3, "sym.");

    return screen;
}



lv_obj_t *create_servo_grid(lv_obj_t * parent)
{
    static int32_t col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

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

    return grid;
}


/// @brief Create the overall grid view
/// @return 
lv_obj_t *create_main_grid(lv_obj_t * parent)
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

    return grid;
}



/**********************************************************************************/
// Utils


/// @brief Initialize the servo setting struct
/// @param servo 
/// @param servo_num 
void servo_create_setting(servo_t *servo, uint8_t servo_num)
{
    ESP_LOGI("Settings UI", "Initialize servo setting channel %u", servo_num);

    if(servo_settings == NULL || servo_num >= servo_count || servo == NULL){
        ESP_LOGE("Settings UI", "Create servo setting failed - check servo is initialized");
        return;
    }

    servo_settings_t *settings = &servo_settings[servo_num]; // Get the pointer to the current servo being set up
    settings->servo = servo;
    settings->servo_channel = servo_num;
}


// void create_servo_arcs(lv_obj_t * parent)
// {
//     lv_obj_t * screen = parent; // lv_screen_active();
//     lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_ROW);
//     lv_obj_set_style_flex_main_place(screen, LV_FLEX_ALIGN_SPACE_EVENLY, 0);
//     lv_obj_set_style_flex_track_place(screen, LV_FLEX_ALIGN_CENTER, 0);
//     /* Normal mode: clockwise from minimum to current value */
//     lv_obj_t * arc_1 = lv_arc_create(screen);
//     lv_obj_set_size(arc_1, 95, 95);
//     lv_arc_set_mode(arc_1, LV_ARC_MODE_NORMAL);
//     lv_arc_set_value(arc_1, 75);
//     lv_obj_t * label_1 = lv_label_create(arc_1);
//     lv_obj_set_align(label_1, LV_ALIGN_CENTER);
//     lv_label_set_text(label_1, "normal");
//     /* Reverse mode: counter-clockwise from maximum to current value */
//     lv_obj_t * arc_2 = lv_arc_create(screen);
//     lv_obj_set_size(arc_2, 95, 95);
//     lv_arc_set_mode(arc_2, LV_ARC_MODE_REVERSE);
//     lv_arc_set_value(arc_2, 75);
//     lv_obj_t * label_2 = lv_label_create(arc_2);
//     lv_obj_set_align(label_2, LV_ALIGN_CENTER);
//     lv_label_set_text(label_2, "rev.");
//     /* Symmetrical mode: indicator grows from the middle */
//     lv_obj_t * arc_3 = lv_arc_create(screen);
//     lv_obj_set_size(arc_3, 95, 95);
//     lv_arc_set_mode(arc_3, LV_ARC_MODE_SYMMETRICAL);
//     lv_arc_set_value(arc_3, 75);
//     lv_obj_t * label_3 = lv_label_create(arc_3);
//     lv_obj_set_align(label_3, LV_ALIGN_CENTER);
//     lv_label_set_text(label_3, "sym.");
// }
