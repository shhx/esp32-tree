#ifndef MUSIC_H
#define MUSIC_H

#include <stdint.h>

#define BUZZER_PIN 5

// Note frequencies (in Hz)
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_REST 0

// Note structure
typedef struct {
    uint16_t frequency;
    uint16_t duration_ms;
} Note;

// Available melodies
typedef enum {
    MELODY_JINGLE_BELLS,
    MELODY_WE_WISH,
    MELODY_SILENT_NIGHT,
    MELODY_DECK_THE_HALLS,
    MELODY_OH_CHRISTMAS_TREE,
    MELODY_JOY_TO_THE_WORLD,
    MELODY_FIRST_NOEL,
    MELODY_COUNT
} MelodyType;

// Function declarations
void music_init(void);
void music_start_task(void);
void music_set_melody(MelodyType melody);
void music_play_note(uint16_t frequency, uint16_t duration_ms);

#endif
