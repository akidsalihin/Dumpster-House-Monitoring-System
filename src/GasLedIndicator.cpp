#include <Arduino.h>
#include "GasLedIndicator.h"

namespace GasLedIndicator {
    static const int pin = 33;
    
    void init() {
        pinMode(pin, OUTPUT);
    }
    
    void setStrength(int value) {
        int duty = map(value, 50, 100, 0, 255);
        duty = constrain(duty, 0, 255);
        analogWrite(pin, duty);
    }
}