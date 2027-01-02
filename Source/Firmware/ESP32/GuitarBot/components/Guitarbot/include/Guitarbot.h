/*
*   Guitarbot uses SG90 servos to play songs on the guitar
*   Guitar tabs (structured as .json files) are converted into instructions for the hardware
*   A PCA9685 16 channel PWM driver board is used to control the servo motors
*   Structure: 
*       the first 3 channels are reserved for the open strings (placed on the bridge of the guitar)
*       the next n channels (4-16) are available for the fretboard
*       The fret servos are ordered by fret and string (servo_1 is fret 1, E+A strings, servo_2 is fret 1, D+G strings, etc)
*/

#ifndef __GUITARBOT_H__
#define __GUITARBOT_H__

#include <stdio.h>
#include <inttypes.h>
#include "servo.h"
#include "sdkconfig.h"
#include "json_parser.h"
#include "SD_Card/SD_MMC.h"
#include "utils.h"


// Total number of servos being used
#ifndef CONFIG_GUITARBOT_NUM_SERVOS
    #define CONFIG_GUITARBOT_NUM_SERVOS 9 
#endif
// How many of the servos (first n channels) are for the open strings
#ifndef CONFIG_GUITARBOT_NUM_BRIDGE_SERVOS
    #define CONFIG_GUITARBOT_NUM_BRIDGE_SERVOS 3
#endif

// Default servo angles
#ifndef CONFIG_SERVO_ANGLE_DEFAULT
    #define CONFIG_SERVO_ANGLE_DEFAULT 90
#endif
#ifndef CONFIG_SERVO_ANGLE_TOP
    #define CONFIG_SERVO_ANGLE_TOP 160
#endif
#ifndef CONFIG_SERVO_ANGLE_BOTTOM
    #define CONFIG_SERVO_ANGLE_BOTTOM 35
#endif

#define N_SERVOS        CONFIG_GUITARBOT_NUM_SERVOS
#define N_BRIDGE_SERVOS CONFIG_GUITARBOT_NUM_BRIDGE_SERVOS
#define N_FRET_SERVOS   (N_SERVOS -  N_BRIDGE_SERVOS)

#define N_FRETS         N_FRET_SERVOS / 3
#define N_STRINGS       6

/* Servo angles */
#define SERVO_ANGLE_DEFAULT     CONFIG_SERVO_ANGLE_DEFAULT
#define SERVO_ANGLE_TOP         CONFIG_SERVO_ANGLE_TOP 
#define SERVO_ANGLE_BOTTOM      CONFIG_SERVO_ANGLE_BOTTOM 

/* Bridge servos are reversed (placed opposite way to fret servos) */
#define BRIDGE_SERVO_ANGLE_TOP         75
#define BRIDGE_SERVO_ANGLE_BOTTOM      105

#define STRING_FRET_VALUE_NULL          255 // If string or fret is set to 255 (max value of uint8_t), consider it NULL

/* Tab display constants */
#define DISPLAY_TAB_STRINGS     6 // number of strings (label rows) to display
#define DISPLAY_TAB_BEATS       8 // number of beats (label columns) to display
#define DISPLAY_TAB_CELL        3 // 3 characters make up a cell '-x-'
#define DISPLAY_TAB_COLS        (DISPLAY_TAB_BEATS * DISPLAY_TAB_CELL) // total number of columns (beats * cells)

typedef enum { ARM_TOP = 0, ARM_BOTTOM = 1 } servo_direction_t;


typedef struct {
    servo_t *servo;             // servo reference
    uint8_t fret;               // which fret the servo is placed on (1-24)
    uint8_t top_string;         // string is pressed down by the top side of the servo (EADGBe --> 1,2,3,4,5,6)
    uint8_t bottom_string;      // string is pressed down by the bottom side of the servo
    uint8_t prefered_string;    // which string is preferred to be played if both strings are requested at the same time
    float top_string_angle;     // servo angle to hit top string
    float bottom_string_angle;  // servo angle to hit bottom string
    float current_angle;        // current angle of the servo arm
} guitar_fret_servo_t;

typedef struct {
    servo_t *servo;              // servo reference
    uint8_t top_string;         // string is pressed down by the top side of the servo
    uint8_t bottom_string;      // string is pressed down by the bottom side of the servo
    float top_string_angle;     // servo angle to hit top string
    float bottom_string_angle;  // servo angle to hit bottom string
    float current_angle;        // current angle of the servo arm
} guitar_bridge_servo_t;


/// @brief A music note containing
// Use value of 255 to denote no values
typedef struct {
    uint8_t string; // 0-5 (EADGBe)
    uint8_t fret;   // Fret (0 = open string, 1 = fret 1, ...)
} note_t;

typedef struct {
    uint16_t num;       // beat number
    note_t *notes;      // An array of notes
    size_t n_notes;     // number of notes in this beat
    uint16_t measure;   // measure number
} beat_t;


typedef struct {
    char name[64];      // song name
    uint16_t tempo;     // tempo of the song
    size_t n_beats;     // number of beats in the song
    beat_t beats[];     // An array of beats
} guitar_tab_t;


extern guitar_tab_t *tab; // the current guitar tab

static const char *STRING_NAMES[6] = {"E", "A", "D", "G", "B", "e"};
static char tab_display[DISPLAY_TAB_STRINGS][DISPLAY_TAB_COLS + 1]; // string to display live guitar tab

/// @brief Play a note on the guitar given a string and fret
/// @param string 
/// @param fret 
/// @return 
esp_err_t play_note(uint8_t string, uint8_t fret);

/// @brief play the currently selected guitar tab
/// @return 
esp_err_t guitar_tab_play();

/// @brief stop the guitar tab
/// @return 
esp_err_t guitar_tab_stop();

/// @brief Initialize the GuitarBot, assigning servo motors to guitar strings and frets
/// @param servos 
/// @param out_fret_servos 
/// @param out_bridge_servos 
/// @return 
esp_err_t guitarbot_init(servo_t servos[], guitar_fret_servo_t **out_fret_servos, guitar_bridge_servo_t **out_bridge_servos);

/// @brief Read a guitar tab from the SD card
/// @param file_path 
/// @return 
esp_err_t read_tab(const char *file_path);

esp_err_t test_play();

esp_err_t reset_string(uint8_t string, uint8_t fret);


esp_err_t print_tab();
void clear_tab(void);
esp_err_t write_tab_beat(int col, const beat_t *beat);
esp_err_t scroll_tab(const beat_t *beat);

bool tab_playing();
bool setup_complete();
uint8_t get_fret_count();
esp_err_t reset_tab();

servo_t *get_servos(void);


#endif