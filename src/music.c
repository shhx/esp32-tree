#include "music.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_log.h"

// LEDC configuration for buzzer
#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_12_BIT
#define LEDC_DUTY               3 // max duty cycle = 2**resolution -1

static const char *TAG = "MUSIC";

static MelodyType current_melody = MELODY_JINGLE_BELLS;

// Jingle Bells melody
static const Note jingle_bells[] = {
    {NOTE_E5, 250}, {NOTE_E5, 250}, {NOTE_E5, 500},
    {NOTE_E5, 250}, {NOTE_E5, 250}, {NOTE_E5, 500},
    {NOTE_E5, 250}, {NOTE_G5, 250}, {NOTE_C5, 250}, {NOTE_D5, 250},
    {NOTE_E5, 1000},

    {NOTE_F5, 250}, {NOTE_F5, 250}, {NOTE_F5, 250}, {NOTE_F5, 250},
    {NOTE_F5, 250}, {NOTE_E5, 250}, {NOTE_E5, 250}, {NOTE_E5, 125}, {NOTE_E5, 125},
    {NOTE_E5, 250}, {NOTE_D5, 250}, {NOTE_D5, 250}, {NOTE_E5, 250},
    {NOTE_D5, 500}, {NOTE_G5, 500},

    {NOTE_REST, 500},
};

// We Wish You a Merry Christmas
static const Note we_wish[] = {
    {NOTE_C5, 250}, {NOTE_F5, 250}, {NOTE_F5, 125}, {NOTE_G5, 125}, {NOTE_F5, 125}, {NOTE_E5, 125},
    {NOTE_D5, 250}, {NOTE_D5, 250}, {NOTE_D5, 250},
    {NOTE_G5, 250}, {NOTE_G5, 125}, {NOTE_A5, 125}, {NOTE_G5, 125}, {NOTE_F5, 125},
    {NOTE_E5, 250}, {NOTE_C5, 250}, {NOTE_C5, 250},
    {NOTE_A5, 250}, {NOTE_A5, 125}, {NOTE_AS5, 125}, {NOTE_A5, 125}, {NOTE_G5, 125},
    {NOTE_F5, 250}, {NOTE_D5, 250}, {NOTE_C5, 125}, {NOTE_C5, 125},
    {NOTE_D5, 250}, {NOTE_G5, 250}, {NOTE_E5, 250},
    {NOTE_F5, 500},

    {NOTE_REST, 500},
};

// Silent Night (simplified)
static const Note silent_night[] = {
    {NOTE_G4, 375}, {NOTE_A4, 125}, {NOTE_G4, 250},
    {NOTE_E4, 500},
    {NOTE_G4, 375}, {NOTE_A4, 125}, {NOTE_G4, 250},
    {NOTE_E4, 500},

    {NOTE_D5, 250}, {NOTE_D5, 250},
    {NOTE_B4, 500},
    {NOTE_C5, 250}, {NOTE_C5, 250},
    {NOTE_G4, 500},

    {NOTE_A4, 250}, {NOTE_A4, 250},
    {NOTE_C5, 375}, {NOTE_B4, 125}, {NOTE_A4, 250},
    {NOTE_G4, 375}, {NOTE_A4, 125}, {NOTE_G4, 250},
    {NOTE_E4, 500},

    {NOTE_A4, 250}, {NOTE_A4, 250},
    {NOTE_C5, 375}, {NOTE_B4, 125}, {NOTE_A4, 250},
    {NOTE_G4, 375}, {NOTE_A4, 125}, {NOTE_G4, 250},
    {NOTE_E4, 500},

    {NOTE_D5, 250}, {NOTE_D5, 250},
    {NOTE_F5, 375}, {NOTE_D5, 125}, {NOTE_B4, 250},
    {NOTE_C5, 500},
    {NOTE_E5, 500},
    {NOTE_C5, 250}, {NOTE_G4, 250}, {NOTE_E4, 250},
    {NOTE_G4, 375}, {NOTE_F4, 125}, {NOTE_D4, 250},
    {NOTE_C4, 500},

    {NOTE_REST, 1000},
};

// Melody array and sizes
static const Note* melodies[] = {
    jingle_bells,
    we_wish,
    silent_night
};

static const size_t melody_sizes[] = {
    sizeof(jingle_bells) / sizeof(Note),
    sizeof(we_wish) / sizeof(Note),
    sizeof(silent_night) / sizeof(Note)
};

void music_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = 1000,  // Initial frequency
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = BUZZER_PIN,
        .duty           = 0,  // Start with buzzer off
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    ESP_LOGI(TAG, "Music system initialized on GPIO %d", BUZZER_PIN);
}

void music_play_note(uint16_t frequency, uint16_t duration_ms) {
    if (frequency == NOTE_REST) {
        // Silence
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    } else {
        // Play tone
        ledc_set_freq(LEDC_MODE, LEDC_TIMER, frequency);
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, LEDC_DUTY);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    }

    vTaskDelay(duration_ms / portTICK_PERIOD_MS);

    // Small pause between notes
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    vTaskDelay(30 / portTICK_PERIOD_MS);
}

void music_set_melody(MelodyType melody) {
    if (melody < MELODY_COUNT) {
        current_melody = melody;
        ESP_LOGI(TAG, "Melody changed to %d", melody);
    }
}

static void music_task(void *pvParameters) {
    ESP_LOGI(TAG, "Music task started");

    size_t melody_index = 0;

    while (1) {
        const Note* melody = melodies[melody_index];
        size_t size = melody_sizes[melody_index];

        ESP_LOGI(TAG, "Playing melody %zu", melody_index);

        const int REPEAT_COUNT = 2;
        for (int repeat = 0; repeat < REPEAT_COUNT; repeat++) {
            for (size_t i = 0; i < size; i++) {
                music_play_note(melody[i].frequency, melody[i].duration_ms);
            }
        }

        // Pause before next melody
        vTaskDelay(200 / portTICK_PERIOD_MS);

        melody_index = (melody_index + 1) % MELODY_COUNT;
    }
}

void music_start_task(void) {
    xTaskCreate(music_task, "music_task", 2048, NULL, 5, NULL);
    ESP_LOGI(TAG, "Music task created");
}
