#include "animations.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "esp_timer.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static float get_time_sec() {
    return (float)(esp_timer_get_time() / 1000) / 1000.0f;
}
static int64_t get_time_ms() {
    return esp_timer_get_time() / 1000;
}

void anim_sine_wave(AnimationContext* ctx) {
    // Hardcoded parameters for this specific playlist entry
    const float speed = 4.0f;
    const float phase_offset_multiplier = 0.5f;

    float time = get_time_sec();

    for (int i = 0; i < NUM_LEDS; i++) {
        float angle = (time * speed) + (i * phase_offset_multiplier);
        int brightness = (int)(((sin(angle) + 1.0) / 2.0) * 100.0);
        ctx->target_brightness[i] = brightness;
    }
}

void anim_sparkle(AnimationContext* ctx) {
    const int chance_1_in_x = 10;
    const int decay_amount = 6;

    // 1. Random Ignition
    if ((rand() % chance_1_in_x) == 0) {
        int random_led = rand() % NUM_LEDS;
        ctx->target_brightness[random_led] = 100;
    }

    // 2. Decay
    for (int i = 0; i < NUM_LEDS; i++) {
        if (ctx->target_brightness[i] > 0) {
            ctx->target_brightness[i] -= decay_amount;
            if (ctx->target_brightness[i] < 0) ctx->target_brightness[i] = 0;
        }
    }
}

void anim_alternating(AnimationContext* ctx) {
    const int toggle_speed_ms = 500;

    int64_t current_time = get_time_ms();
    int state = (current_time / toggle_speed_ms) % 2;

    for (int i = 0; i < NUM_LEDS; i++) {
        if (i % 2 == state) {
            ctx->target_brightness[i] = 100;
        } else {
            ctx->target_brightness[i] = 0;
        }
    }
}

const AnimationEntry ANIMATION_PLAYLIST[] = {
    {&anim_sine_wave,                10},
    {&anim_sparkle,                  9},
    {&anim_alternating,              5},
    // Add more entries here without touching the manager logic!
};

const size_t ANIMATION_PLAYLIST_SIZE = sizeof(ANIMATION_PLAYLIST) / sizeof(AnimationEntry);


void anim_init(AnimationContext* ctx) {
    for(int i=0; i<NUM_LEDS; i++) ctx->target_brightness[i] = 0;
    ctx->phase = 0;
    ctx->last_update_time = 0;
    srand(get_time_ms());
}

void anim_manager(AnimationContext* ctx) {
    static size_t current_mode_idx = 0;
    static int64_t mode_start_time_ms = 0;

    int64_t current_time_ms = get_time_ms();
    AnimationEntry current_entry = ANIMATION_PLAYLIST[current_mode_idx];

    // Check if the current entry's duration has expired
    if (current_time_ms - mode_start_time_ms >= (int64_t)current_entry.duration_sec * 1000) {
        // Time expired: Advance to the next entry in the array
        current_mode_idx++;

        // Loop back if we reached the end of the playlist
        if (current_mode_idx >= ANIMATION_PLAYLIST_SIZE) {
            current_mode_idx = 0;
        }

        // Reset the timer and print the new mode
        mode_start_time_ms = current_time_ms;
        printf("Mode Change! Switching to playlist index: %zu\n", current_mode_idx);
    }

    current_entry = ANIMATION_PLAYLIST[current_mode_idx];
    current_entry.func(ctx);
}
