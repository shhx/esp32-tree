#include <Arduino.h>
// hw_timer_t *samplingTimer = NULL;
// const uint32_t SAMPLE_RATE_HZ = 100;

// void IRAM_ATTR onTimer() {
//     // We just set a flag and let the main loop do the work.
// }
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
static int leds[] = {21, 20, 10, 0, 8, 1};

void setup() {
    Serial.begin(115200);
    for (size_t i = 0; i < ARRAY_SIZE(leds); i++) {
        pinMode(leds[i], OUTPUT);
        digitalWrite(leds[i], LOW);
    }
}

void loop() {
    for (size_t i = 0; i < ARRAY_SIZE(leds); i++) {
        digitalWrite(leds[i], HIGH);
        delay(500);
        digitalWrite(leds[i], LOW);
        Serial.printf("LED %d ON\n", leds[i]);
    }
    delay(1000);
}
