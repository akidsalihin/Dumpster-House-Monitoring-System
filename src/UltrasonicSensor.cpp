#include <Arduino.h>
#include "UltrasonicSensor.h"

namespace UltrasonicSensor {

    const int TRIG_PIN = 5;
    const int ECHO_PIN = 21;

    bool isInitialized = false;

    void init() {
        pinMode(TRIG_PIN, OUTPUT);
        pinMode(ECHO_PIN, INPUT);

        digitalWrite(TRIG_PIN, LOW);
        delay(50);

        Serial.println("HC-SR04 ready");
        isInitialized = true;
    }

    int getReading() {
        if (!isInitialized) return -1;

        long duration;
        float distance;

        // trigger pulse
        digitalWrite(TRIG_PIN, LOW);
        delayMicroseconds(2);
        digitalWrite(TRIG_PIN, HIGH);
        delayMicroseconds(10);
        digitalWrite(TRIG_PIN, LOW);

        // read echo
        duration = pulseIn(ECHO_PIN, HIGH, 30000);

        // convert to cm
        distance = duration / 58.0;

        // convert distance to percentage
        float t = 1.0f - (distance - 4.0f) / 6.0f;
        int percent = constrain(t * 100, 0, 100);

        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.println(" cm");

        return percent;
    }

}