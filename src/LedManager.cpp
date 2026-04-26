#include <Arduino.h>
#include "LedManager.h"

namespace LedManager {
    // pin configuration
    static const int PIN_COUNT = 3;    
    static const int pins[PIN_COUNT] = {25, 26, 27};
    static int activeLed = GREEN;

    // initialization
    void init() {
        for (int i = 0; i < PIN_COUNT; i++) {
            pinMode(pins[i], OUTPUT);
            digitalWrite(pins[i], LOW);
        }
    }

    // set single active led
    void setActive(Color color) {
        activeLed = color;
        for (int i = 0; i < PIN_COUNT; i++) {
            digitalWrite(pins[i], (pins[color] == pins[i])? HIGH : LOW);
        }
    }

    // check for active led state
    bool isActiveOn() {
        return digitalRead(pins[activeLed]);
    }

    // blink active led
    void blinkActive() {
        digitalWrite(pins[activeLed], !digitalRead(pins[activeLed]));
    }
}