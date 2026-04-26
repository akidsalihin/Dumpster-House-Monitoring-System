#include <Arduino.h>
#include "MQ135Sensor.h"

namespace MQ135Sensor {
    // gas sensor configuration
    static const int pin = 32;

    // initialize
    void init() {
        analogReadResolution(12);
        analogSetPinAttenuation(32, ADC_11db);
    }
    
    // get percentage reading
    int getGasReading() {
        int analogValue = analogRead(pin);
        return map(analogValue, 0, 4095, 0, 100);
    }
}