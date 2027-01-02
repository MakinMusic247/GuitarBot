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
    lv_obj_set_style_bg_opa(cell1, LV_OPA_COVER, 0);
    lv_obj_t * cell2 = add_grid_cell(main_grid, 0, 1);
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_HOME, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, NULL); // home button callback
    lv_obj_t * servo_grid = create_servo_grid(cell2);

    // create_servo_arcs(page);

    // page style
    lv_obj_set_style_bg_color(this_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(this_page, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(main_grid, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_opa(main_grid, LV_OPA_TRANSP, LV_PART_MAIN | LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(servo_grid, LV_OPA_TRANSP, 0);


    servos_arr = get_servos();
    servo_count = N_SERVOS;

    if(N_SERVOS > 0){
        servo_settings = calloc(N_SERVOS, sizeof(servo_settings_t)); // initialize the array with empty values

        // Initialize the servo settings
        for(int i=0; i<N_SERVOS; i++){
            servo_create_setting(&servos_arr[i], i);
            lv_obj_t * cell = add_grid_cell(servo_grid, i % 3, i / 3);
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



static void arc_value_changed_event_cb(lv_event_t * e)
{
    lv_obj_t * arc = lv_event_get_target(e);
    servo_settings_t *settings = lv_event_get_user_data(e);
    int32_t value = lv_arc_get_value(arc);

    ESP_LOGI("UI", "update servo %u value: %d", settings->servo_channel, (int)value);
    lv_label_set_text_fmt(settings->angle_label, "%d deg", (int)value);

    // Set the servo angle
    servo_set_angle(settings->servo, value);
}



lv_obj_t *create_servo_view(lv_obj_t * parent, servo_t *servo, servo_settings_t *settings, uint8_t servo_num)
{
    lv_obj_t * screen = parent; 

    // Create a card container
    lv_obj_t * card = lv_obj_create(parent);
    lv_obj_center(card);
    lv_obj_set_clickable(card, false);
    lv_obj_set_scrollable(card, false);
    lv_obj_set_scroll_chain_hor(card, false);
    lv_obj_set_size(card, LV_PCT(100), LV_PCT(100));
    // lv_obj_set_width(card, LV_SIZE_CONTENT);
    // lv_obj_set_height(card, lv_pct(90)); //LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(card, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(card, 6, 0);
    lv_obj_set_style_pad_row(card, 6, 0);
    lv_obj_set_style_bg_opa(card, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(card, lv_palette_main(LV_PALETTE_AMBER), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_flex_main_place(card, LV_FLEX_ALIGN_SPACE_EVENLY, 0);
    lv_obj_set_style_flex_track_place(card, LV_FLEX_ALIGN_CENTER, 0);


    /* Label */
    lv_obj_t *name_label = lv_label_create(card);
    lv_label_set_text_fmt(name_label, "Servo %u", servo_num);
    lv_obj_set_width(name_label, LV_PCT(100));
    // lv_obj_set_size(name_label, 100, 10);
    lv_obj_set_style_text_align(name_label, LV_TEXT_ALIGN_CENTER, 0);

    /* Create arc to display servo angle */
    lv_obj_t * arc = lv_arc_create(card);
    lv_arc_set_range(arc, 0, 180);
    lv_obj_set_size(arc, LV_PCT(100), LV_PCT(100));
    // lv_obj_set_width(arc, LV_PCT(100));
    // lv_obj_set_flex_grow(arc, 1);
    lv_obj_set_style_bg_opa(arc, (255 * 0 / 100), LV_PART_KNOB);
    lv_arc_set_mode(arc, LV_ARC_MODE_SYMMETRICAL);

    lv_arc_set_bg_angles(arc, 180, 360);
    lv_arc_set_rotation(arc, 0);

    settings->subject_value = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(settings->subject_value, 0);
    lv_subject_set_max_value_int(settings->subject_value, 180);
    lv_subject_set_int(settings->subject_value, 90);
    lv_arc_set_value(arc, 90);

    lv_obj_add_event_cb(arc, arc_value_changed_event_cb, LV_EVENT_VALUE_CHANGED, settings);
    lv_arc_bind_value(arc, settings->subject_value);

    settings->angle_label = lv_label_create(card);
    lv_obj_center(settings->angle_label);
    lv_label_set_text_fmt(settings->angle_label, "%d deg", 90);
    lv_obj_set_align(settings->angle_label, LV_ALIGN_CENTER);
    settings->arc = arc;

    // lv_obj_t * label_3 = lv_label_create(arc);
    // lv_obj_set_align(label_3, LV_ALIGN_CENTER);
    // lv_label_set_text(label_3, "sym.");

    return card;
}



/// @brief Create a grid with 5 cols x 4 rows (leaves 1 column for scrolling for max 16 servos)
/// @param parent 
/// @return 
lv_obj_t *create_servo_grid(lv_obj_t * parent)
{

    // Get parent view height - ensure at least 3 rows visible
    // int32_t row_height = lv_obj_get_content_height(parent) / 3;
    int32_t row_height = lv_display_get_vertical_resolution(NULL) / 3;

    static int32_t col_dsc[] = {LV_GRID_FR(3), LV_GRID_FR(3), LV_GRID_FR(3), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    // static int32_t row_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
    static int32_t row_dsc[6];
    for (int i = 0; i < 5; i++) row_dsc[i] = row_height;
    row_dsc[5] = LV_GRID_TEMPLATE_LAST;

    lv_obj_t * grid = lv_obj_create(parent); 
    lv_obj_set_size(grid, lv_pct(100), lv_pct(100));
    lv_obj_set_layout(grid, LV_LAYOUT_GRID);
    lv_obj_set_grid_dsc_array(grid, col_dsc, row_dsc);
    
    lv_obj_set_style_pad_all(grid, 0, 0);
    lv_obj_set_style_border_width(grid, 0, 0);
    lv_obj_set_style_pad_row(grid, 4, 0);
    lv_obj_set_style_pad_column(grid, 4, 0);
    // lv_obj_remove_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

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
