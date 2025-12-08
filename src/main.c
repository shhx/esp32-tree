#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "animations.h"
#include "music.h"

#define PWM_FREQ_HZ 100         // How many times per second the LED blinks
#define PWM_RESOLUTION 100      // Brightness steps (0-100)
#define TIMER_INTERVAL_US (1000000 / (PWM_FREQ_HZ * PWM_RESOLUTION)) // ~100us

// const int LED_PINS[NUM_LEDS] = {21, 20, 10, 0, 8, 1};
const int LED_PINS[NUM_LEDS] = {20, 8, 10, 21, 0, 1};

// The hardware interrupt needs access to these values
volatile int hw_brightness_buffer[NUM_LEDS] = {0}; 
volatile int pwm_counter = 0;

// This function is called every 100us by the hardware timer.
// It effectively "bit-bangs" PWM.
static void pwm_timer_callback(void* arg) {
    pwm_counter++;
    if (pwm_counter >= PWM_RESOLUTION) pwm_counter = 0;

    for (int i = 0; i < NUM_LEDS; i++) {
        if (pwm_counter < hw_brightness_buffer[i]) {
            gpio_set_level(LED_PINS[i], 1);
        } else {
            gpio_set_level(LED_PINS[i], 0);
        }
    }
}

// A single "Frame" of animation
typedef struct {
    uint8_t values[NUM_LEDS]; // Brightness 0-100 for each pin
    uint16_t duration_ms;     // How long to transition TO this state
} Keyframe;

const Keyframe animationSequence[] = {
    { {0, 100, 0, 0, 0, 0}, 200 }
};

void app_main(void) {
    for (int i = 0; i < NUM_LEDS; i++) {
        gpio_reset_pin(LED_PINS[i]);
        gpio_set_direction(LED_PINS[i], GPIO_MODE_OUTPUT);
    }
    gpio_reset_pin(2);
    gpio_set_direction(2, GPIO_MODE_OUTPUT);
    gpio_set_level(2, 0);

    AnimationContext animCtx;
    anim_init(&animCtx);

    const esp_timer_create_args_t periodic_timer_args = {
        .callback = &pwm_timer_callback,
        .name = "soft_pwm"
    };
    esp_timer_handle_t periodic_timer;
    ESP_ERROR_CHECK(esp_timer_create(&periodic_timer_args, &periodic_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(periodic_timer, TIMER_INTERVAL_US));

    printf("Animation System Loaded.\n");

    music_init();
    music_start_task();
    printf("Music System Started.\n");

    while (1) {
        anim_manager(&animCtx);

        // We copy from the Animation Context to the volatile buffer used by the interrupt
        for(int i=0; i<NUM_LEDS; i++) {
            hw_brightness_buffer[i] = animCtx.target_brightness[i];
        }

        vTaskDelay(20 / portTICK_PERIOD_MS); 
    }
}
