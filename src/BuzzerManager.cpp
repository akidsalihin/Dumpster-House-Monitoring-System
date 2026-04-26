#include <Arduino.h>
#include "BuzzerManager.h"

namespace BuzzerManager {
    // pin configuration
    static const int PIN_COUNT = 2;
    static const int pins[PIN_COUNT] = {18, 19};

    // initialization
    void init() {
        for (int i = 0; i < PIN_COUNT; i++) {
            pinMode(pins[i], OUTPUT);
        }
    }

    // mute all buzzer
    void mute() {
        for (int i = 0; i < PIN_COUNT; i++) {
            digitalWrite(pins[i], LOW);
        }
    }

    // oscillate between HIGH and LOW
    void oscillate() {
        for (int i = 0; i < PIN_COUNT; i++) {
            digitalWrite(pins[i], !digitalRead(pins[i]));
        }
    }
}
