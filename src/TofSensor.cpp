#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include "TofSensor.h"

namespace TofSensor {
    // tof sensor configuration
    Adafruit_VL53L0X sensor;
    uint8_t ADDRESS = 0x29;
    bool isInitialized = false;

    bool i2cDevicePresent(uint8_t address);
    
    // initialize i2c for tof sensor
    void init() {
        // if i2c not wired, skip overall
        if (!i2cDevicePresent(ADDRESS)) {
            Serial.println("VL53L0X not present, skipping.");
            isInitialized = false;
            return;
        }

        // begin i2c init for tof sensor if wired
        if (sensor.begin()) {
            Serial.println("VL53L0X ready");
            isInitialized = true;
            return;
        } else {
            Serial.println("VL530X failed to initialize.");
            isInitialized = false;
        }
    }


    // give clipped percentage range
    int getReading() {
        if (!isInitialized) return -1;
        
        VL53L0X_RangingMeasurementData_t measure;

        sensor.rangingTest(&measure, false);
        if (measure.RangeStatus != 4) {
            float distance = measure.RangeMilliMeter;
            // clamp to usable range
            distance = constrain(distance, 30.0f, 50.0f);
            float t = (50.0f - distance) / 20.0f;
            int percent = constrain(t * 100, 0, 100);
            return percent;
        } else {
            return 0;
        }
    }

    // check if i2c is wired
    bool i2cDevicePresent(uint8_t address) {
        Wire.beginTransmission(address);
        return (Wire.endTransmission() == 0);
    }

}