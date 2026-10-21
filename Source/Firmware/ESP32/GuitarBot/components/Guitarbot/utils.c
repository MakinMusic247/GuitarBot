#include "utils.h"


static const char *UTILS_TAG = "UTILS";


/**********************************************************************************/
// Tab printing functions


// /// @brief Clear the tab string
// /// @param  
// void clear_tab(void)
// {
//     // Loop through each string in the tab_display array and set all beats to '-' (empty note character)
//     for(int i = 0; i <  DISPLAY_TAB_STRINGS; i++){
//         memset(tab_display[i], '-', DISPLAY_TAB_COLS); // set all the notes of the current string to empty
//         // Set the last char to either \n or \0 terminator
//         if(i == DISPLAY_TAB_STRINGS - 1) tab_display[i][DISPLAY_TAB_COLS] = '\0'; // string terminator
//         else tab_display[i][DISPLAY_TAB_COLS] = '\n'; // newline terminator
//     }
// }


// /// @brief Add a beat to the tab_display string
// /// TODO: support multiple notes per beat
// /// @param col column to write to
// /// @param beat beat to write
// esp_err_t write_tab_beat(int col, const beat_t *beat)
// {
//     // ensure valid beat
//     if(beat == NULL || beat->notes == NULL){
//         return ESP_ERR_FLASH_NOT_INITIALISED;
//     }

//     // clear current targetted beat
//     for(int row = 0; row < DISPLAY_TAB_STRINGS; row++){
//         memset(&tab_display[row][col*DISPLAY_TAB_CELL], '-', DISPLAY_TAB_CELL);
//     }

//     // Add the note to the string array. Note that the note->string index should be reversed since guitar tabs show high e string on top
//     const note_t *note = &beat->notes[0];
//     char cell[8]; // buffer to print string
//     snprintf(cell, sizeof(cell), "-%u-", note->fret);       // write to the buffer
//     int row_idx = DISPLAY_TAB_STRINGS - 1 - note->string;   // row index - flip it around (low E is displayed on bottom)
//     int col_idx = col * DISPLAY_TAB_CELL;                   // column index - account for cell size ('-x-')
//     memcpy(&tab_display[row_idx][col_idx], cell, DISPLAY_TAB_CELL); // copy the value into the string array

//     // TODO: support multiple notes in a beat Loop through each row - write the beat at the column location. 

//     return ESP_OK;
// }


// /// @brief Scroll the tab (pop the first column and add a new column at the end)
// /// @param beat the beat to add
// /// @return 
// esp_err_t scroll_tab(const beat_t *beat)
// {
//     // For each row - move column 
//     for(int row = 0; row < DISPLAY_TAB_STRINGS; row++){
//         // memset - move chars from source (current positions) to dest (curent position shifted by 3 spaces)
//         memmove(tab_display[row], tab_display[row] + DISPLAY_TAB_CELL, DISPLAY_TAB_COLS - DISPLAY_TAB_CELL); // move tab_display pointer 3 spaces, copy whole row skipping first column 
//     }

//     // add new beat to end of string
//     write_tab_beat(DISPLAY_TAB_COLS - 1, beat);

//     return ESP_OK;
// }


/**********************************************************************************/
// Helper functions

/// @brief Convert a song tempo (bpm) into a delay milliseconds
/// @param tempo 
/// @return 
float bpm_to_ms(int bpm)
{
    if(bpm <= 0) return 0.0;
    return (60000 / bpm);
}