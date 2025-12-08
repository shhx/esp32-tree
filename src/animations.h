#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <stdint.h>
#include <stddef.h>

#define NUM_LEDS 6

// Context struct: Holds the state/memory for animations
typedef struct {
    int target_brightness[NUM_LEDS]; // Output values (0-100)
    float phase;                     // Used for Sine waves
    uint32_t last_update_time;       // Used for timing logic
} AnimationContext;

typedef void (*AnimationFunction)(AnimationContext*);

typedef struct {
    AnimationFunction func; // Pointer to the function to run
    uint16_t duration_sec;  // How long to run this animation before moving on
} AnimationEntry;

// 3. Declare the Animation Playlist Array (Defined in animations.c)
extern const AnimationEntry ANIMATION_PLAYLIST[];
extern const size_t ANIMATION_PLAYLIST_SIZE;

void anim_init(AnimationContext* ctx);

void anim_sine_wave(AnimationContext* ctx);
void anim_sparkle(AnimationContext* ctx);
void anim_alternating(AnimationContext* ctx);

// Function to handle automatic mode cycling
void anim_manager(AnimationContext* ctx);

#endif
