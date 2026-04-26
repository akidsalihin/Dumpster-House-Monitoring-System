// external modules
#include <Arduino.h>
#include <Wire.h>

// custom made modules
#include "ConnectionManager.h"
#include "ThingSpeak.h"
#include "MQ135Sensor.h"
#include "TofSensor.h" // broken, replaced with ultrasonic sensor
#include "UltrasonicSensor.h"
#include "GPS.h"
#include "LedManager.h"
#include "BuzzerManager.h"
#include "OledDisplay.h"
#include "GasLedIndicator.h"

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = 

// gas index (in percentage)
enum class GasIndex { CLEAN, DIRTY, RISKY };
GasIndex currentGasIndex = GasIndex::CLEAN;
GasIndex lastGasIndex = currentGasIndex;
int gasValue;

// trash level (in percentage)
int trashLevel = 0;
const int trashLimit = 70;

// timer
unsigned long now = 0;
struct Timer { unsigned long last; unsigned long interval; };
Timer blinkTimer = {0, 500};
Timer oscTimer = {0, 300};
Timer displayTimer = {0, 700};
Timer sensorTimer = {0, 500};
Timer thingSpeak = {0, 15000};

// alert flag
bool warningFlagged = false;

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = 

// helper functions declaration
LedManager::Color gasIndexToColor(GasIndex index);
const char* gasIndexToString(GasIndex index);
GasIndex gasValueToGasIndex(int gasValue);
String sensorDatatoJson();
void resolveGps();

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = 

void setup() {
  // hardware setup
  Serial.begin(115200);
  Wire.begin();

  // async connectivity
  ConnectionManager::init();

  // sensor initialization
  MQ135Sensor::init();
  TofSensor::init();
  GPS::init();

  // devices intialization
  LedManager::init();
  LedManager::setActive(LedManager::Color::GREEN);
  GasLedIndicator::init();
  BuzzerManager::init();
  OledDisplay::init();
}

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = 

void loop() {
  // time tracker
  now = millis();

  // update sensor value
  if (now - sensorTimer.last >= sensorTimer.interval) {
    sensorTimer.last = now;
    
    // gas sensor value reader & clipping
    gasValue = MQ135Sensor::getGasReading();
    gasValue += ConnectionManager::debugGasValue;
    gasValue = constrain(gasValue, 0, 100);
    currentGasIndex = gasValueToGasIndex(gasValue);
    
    // trash level value reader & clipping
    int distance = TofSensor::getReading();
    trashLevel = distance;
    trashLevel += ConnectionManager::debugTrashLevel;

    if (ConnectionManager::connected()) {
      // send json formatted payload here
      ConnectionManager::sendPayload(
        ConnectionManager::Topic::SENSOR_DATA,
        sensorDatatoJson().c_str()
      );

      // send to thingspeak here
      if (now - thingSpeak.last >= thingSpeak.interval) {
        ThingSpeak::writeBoth(gasValue, trashLevel);
        thingSpeak.last = now;
      }
    }

    // only when gas index changed
    if (currentGasIndex != lastGasIndex) {
      lastGasIndex = currentGasIndex;
      LedManager::setActive(gasIndexToColor(currentGasIndex));
      BuzzerManager::mute();
    }

    // gas led indicator
    GasLedIndicator::setStrength(gasValue);
  }

  // blink active led
  if (trashLevel > trashLimit) {
    if (now - blinkTimer.last >= blinkTimer.interval) {
      blinkTimer.last = now;
      LedManager::blinkActive();
    }
  } else if (!LedManager::isActiveOn()) { // turn active led on in occasion of premature blink toggle
    LedManager::setActive(gasIndexToColor(currentGasIndex));
  }

  // oscillate buzzer
  if (currentGasIndex == GasIndex::RISKY) {
    if (now - oscTimer.last >= oscTimer.interval) {
      oscTimer.last = now;
      BuzzerManager::oscillate();
    }
  }

  // update oled display
  if (now - displayTimer.last >= displayTimer.interval) {
    displayTimer.last = now;
    OledDisplay::setTextGasIndex(gasIndexToString(currentGasIndex));
    OledDisplay::setTextGasValue(gasValue);
    OledDisplay::setTextTrashLevel(trashLevel);
    OledDisplay::update();
  }

  // gps related alert
  if (currentGasIndex == GasIndex::RISKY && !warningFlagged) {
    resolveGps();
  } else if (currentGasIndex != GasIndex::RISKY && warningFlagged) {
    warningFlagged = false;
    Serial.println("WARNING RESOLVED");
  }
}

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = 

// convert gas index to led color
LedManager::Color gasIndexToColor(GasIndex index) {
  switch (index) {
  case GasIndex::CLEAN:
    return LedManager::GREEN;
    break;
  case GasIndex::DIRTY:
    return LedManager::YELLOW;
    break;
  case GasIndex::RISKY:
    return LedManager::RED;
    break;
  default:
    return LedManager::GREEN;
    break;
  }
}

// convert gas index to string counterpart
const char* gasIndexToString(GasIndex index) {
  switch (index) {
  case GasIndex::CLEAN:
    return "CLEAN";
    break;
  case GasIndex::DIRTY:
    return "DIRTY";
    break;
  case GasIndex::RISKY:
    return "RISKY";
    break;
  default:
    return "CLEAN";
    break;
  }
}

// convert gas value to index
GasIndex gasValueToGasIndex(int gasValue) {
  if (gasValue < 50) {
    return GasIndex::CLEAN;
  } else if (gasValue <= 80) {
    return GasIndex::DIRTY;
  } else { 
    return GasIndex::RISKY;
  }
}

// compile the data to be sent into a json string
String sensorDatatoJson() {
  String json = "{";

  json += "\"gas_index\":\"" + String(gasIndexToString(currentGasIndex)) + "\",";
  json += "\"gas_value\":" + String(gasValue) + ",";
  json += "\"trash_level\":" + String(trashLevel);

  json += "}";

  return json;
}

// resolve GPS payload signal
void resolveGps() {
  GPS::update();

  double lat = GPS::getLatitude();
  double lon = GPS::getLongitude();
  int sattelites = GPS::getSatteliteAmount();

  Serial.printf(
    "WARNING AT: %.6f, %.6f | Gas Level: %d\n", lat, lon, gasValue
  );

  warningFlagged = true;

  String json = "{";

  json += "\"latitude\":"   + String(lat) + ",";
  json += "\"longitude\":"  + String(lon) + ",";
  json += "\"sattelites\":" + String(sattelites);

  json += "}";

  Serial.println(json);

  ConnectionManager::sendPayload(ConnectionManager::Topic::GPS_LOCATION, json.c_str());
}