#include <Arduino.h>
#include "GPS.h"
#include "TinyGPSPlus.h"

namespace GPS {
    // config
    TinyGPSPlus gps;
    HardwareSerial gpsSerial(2);
    
    // initialize
    void init() {
        gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
    }

    // update gps coordinate
    void update() {
        while (gpsSerial.available()) {
            gps.encode(gpsSerial.read());
        }
    }
    
    // return latitude
    double getLatitude() {
        return gps.location.isValid()? gps.location.lat() : 0.0;
    }

    // return longitude
    double getLongitude() {
        return gps.location.isValid()? gps.location.lng() : 0.0;
    }

    int getSatteliteAmount() {
        return gps.satellites.value();
    }

}