
#include "fretboard_view.h"

static void btn_home_cb(lv_event_t * e);
static lv_obj_t *create_main_grid(lv_obj_t *parent);
static lv_obj_t *fretboard_matrix_create(lv_obj_t *parent);
static lv_obj_t *bridge_matrix_create(lv_obj_t *parent);
void set_style(lv_obj_t *page);

static lv_obj_t *main_page = NULL;
static lv_obj_t *this_page = NULL;

static servo_t *servos_arr = NULL; // holds the servos
static uint8_t n_frets = 0; 



lv_obj_t *_lv_fretboard_page_create(lv_obj_t *parent){
    main_page = parent;
    this_page = ui_page_create(); //lv_obj_create(NULL);
    servos_arr = get_servos(); // Get the servos
    n_frets = get_fret_count(); // Get the number of frets used

    // Create structure of page
    lv_obj_t * main_grid = create_main_grid(this_page);
    
    // Create content
    lv_obj_t * cell1 = add_grid_cell(main_grid, 0, 0);
    // lv_obj_set_style_bg_color(cell1, lv_color_hex(0x0000FF), 0);
    lv_obj_set_style_bg_opa(cell1, LV_OPA_COVER, 0);
    lv_obj_t * cell2 = add_grid_cell(main_grid, 0, 1);
    lv_obj_set_flex_flow(cell2, LV_FLEX_FLOW_ROW);
    lv_obj_t * btn = create_icon_text_button(cell1, LV_SYMBOL_HOME, "", LV_PALETTE_BLUE_GREY, LV_FLEX_FLOW_ROW, false); // home button
    // lv_obj_set_style_bg_color(btn, lv_color_hex(0x00FF00), 0);
    lv_obj_align(btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_add_event_cb(btn, btn_home_cb, LV_EVENT_CLICKED, main_page); // home button callback

    lv_obj_t * fret_matrix = fretboard_matrix_create(cell2);
    lv_obj_t * bridge_matrix = bridge_matrix_create(cell2);
    return this_page;
}



static void fret_pressed_event_cb(lv_event_t * e)
{
    lv_obj_t * bm = lv_event_get_target_obj(e);
    // lv_event_get_user_data
    uint32_t id = lv_buttonmatrix_get_selected_button(bm);

    if(id == LV_BUTTONMATRIX_BUTTON_NONE) return;

    const char * text = lv_buttonmatrix_get_button_text(bm, id);
    LV_LOG_USER("buttonmatrix: pressed %u (\"%s\")", (unsigned)id, text ? text : "");
    // lv_label_set_text_fmt(status_label, "Pressed: %s", text ? text : "");
    ESP_LOGI("UI", "buttonmatrix: pressed %u (\"%s\")", (unsigned)id, text ? text : "");
}


static void string_pressed_event_cb(lv_event_t * e)
{
    lv_obj_t * bm = lv_event_get_target_obj(e);
    // lv_event_get_user_data
    uint32_t id = lv_buttonmatrix_get_selected_button(bm);

    if(id == LV_BUTTONMATRIX_BUTTON_NONE) return;

    const char * text = lv_buttonmatrix_get_button_text(bm, id);
    LV_LOG_USER("buttonmatrix: pressed %u (\"%s\")", (unsigned)id, text ? text : "");
    // lv_label_set_text_fmt(status_label, "Pressed: %s", text ? text : "");
    ESP_LOGI("UI", "buttonmatrix: pressed %u (\"%s\")", (unsigned)id, text ? text : "");
}


// Size of button matrix = number of strings * (number of frets) 
static const char *fret_map[N_STRINGS * N_FRETS + (N_STRINGS - 1) + 1];


/// @brief Create the fretboard using a button matrix with height = 6 (strings) and rows = n (frets)
/// @param parent 
/// @return 
static lv_obj_t *fretboard_matrix_create(lv_obj_t *parent)
{
    /* setup the fretboard button map */
    int i = 0;
    for(int s = 0; s < N_STRINGS; s++){
        for(int f = 0; f < N_FRETS; f++){
            fret_map[i++] = " "; // empty label for frets
        }
        if(s < N_STRINGS - 1) fret_map[i++] = "\n"; // next row
    }
    fret_map[i] = NULL; // last item is null terminator


    /* Keyboard-style row with popover enabled on every button */
    lv_obj_t * buttonmatrix = lv_buttonmatrix_create(parent);
    lv_obj_set_align(buttonmatrix, LV_ALIGN_LEFT_MID); // LV_ALIGN_CENTER
    lv_obj_set_size(buttonmatrix, lv_pct(80), lv_pct(90));
    lv_obj_set_style_bg_color(buttonmatrix, lv_palette_main(LV_PALETTE_AMBER), LV_PART_MAIN);

    static const char * buttonmatrix_map_0[] = {"1", "\n", "2", "\n", "3", "\n", "4", "\n", "5", "\n", "6", NULL};
    lv_buttonmatrix_set_map(buttonmatrix, fret_map); //buttonmatrix_map_0);
    // static const lv_buttonmatrix_ctrl_t buttonmatrix_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER};
    // lv_buttonmatrix_set_ctrl_map(buttonmatrix, buttonmatrix_ctrl_map_0);

    lv_obj_add_event_cb(buttonmatrix, fret_pressed_event_cb, LV_EVENT_VALUE_CHANGED, NULL); // add the pressed event callback

    return buttonmatrix;
}

static lv_obj_t *bridge_matrix_create(lv_obj_t *parent)
{

    /* Keyboard-style row with popover enabled on every button */
    lv_obj_t * buttonmatrix = lv_buttonmatrix_create(parent);
    lv_obj_set_align(buttonmatrix, LV_ALIGN_RIGHT_MID); 
    lv_obj_set_size(buttonmatrix, lv_pct(20), lv_pct(90));
    lv_obj_set_style_bg_color(buttonmatrix, lv_palette_main(LV_PALETTE_AMBER), LV_PART_MAIN);

    static const char * buttonmatrix_map_0[] = {"E", "\n", "A", "\n", "D", "\n", "G", "\n", "B", "\n", "e", NULL};
    lv_buttonmatrix_set_map(buttonmatrix, buttonmatrix_map_0);
    static const lv_buttonmatrix_ctrl_t buttonmatrix_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER, LV_BUTTONMATRIX_CTRL_POPOVER};
    lv_buttonmatrix_set_ctrl_map(buttonmatrix, buttonmatrix_ctrl_map_0);

    lv_obj_add_event_cb(buttonmatrix, string_pressed_event_cb, LV_EVENT_VALUE_CHANGED, NULL); // add the pressed event callback

    return buttonmatrix;
}


// return to home page
static void btn_home_cb(lv_event_t * e) {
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

    return grid;
}



void set_style(lv_obj_t *page)
{
    lv_obj_set_style_bg_color(page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);
}


