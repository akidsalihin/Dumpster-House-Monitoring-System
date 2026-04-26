#include <HTTPClient.h>
#include "ThingSpeak.h"

namespace ThingSpeak {
    // APIs
    const char* THINGSPEAK_HOST = "http://api.thingspeak.com/update";
    const char* API_KEY = "KEK1QY0GCT3P9T4J";
    
    // client object
    HTTPClient http;

    // write value into channel enum
   void writeBoth(int gas, int trash) {
        String url = String(THINGSPEAK_HOST) +
            "?api_key=" + API_KEY +
            "&field1=" + String(gas) +
            "&field2=" + String(trash);

        http.begin(url);
        http.GET();
        http.end();
    }
}