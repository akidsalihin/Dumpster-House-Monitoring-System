#include <WiFi.h>
#include <PubSubClient.h>
#include "ConnectionManager.h"

namespace ConnectionManager {
    // wifi configurations
    const char* WIFI_SSID = "AK1D";
    const char* WIFI_PASS = "#AK1D#123#";

    // mqtt configuration
    const char* MQTT_BROKER = "broker.emqx.io";
    const int MQTT_PORT = 1883;
    const char* MQTT_USER = "emqx";
    const char* MQTT_PASS = "public";

    // debug payload variable for external usage
    int debugGasValue = 0;
    int debugTrashLevel = 0;

    // network configuration
    WiFiClient espClient;
    PubSubClient mqttClient(espClient);

    // inside function declaration
    void mqttCallback(char* mqttTopic, byte* payload, unsigned int length);
    void connectionTask(void* pvParameters);
    const char* topicToString(Topic t);
    
    // start async connection task
    void init() {
        // connection setup
        WiFi.setAutoReconnect(true);
        WiFi.persistent(false);
        mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
        mqttClient.setCallback(mqttCallback);

        // async task initializer
        xTaskCreate(connectionTask, "ConnectionTask", 4096, nullptr, 1, nullptr);
    }

    // establish wifi
    void establishWifi() {
        if (WiFi.status() == WL_CONNECTED) return;

        WiFi.begin(WIFI_SSID, WIFI_PASS);
        
        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 5000) {
            Serial.println("Connecting to WiFi...");
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    }

    // establish mqtt connection
    void establishMqtt() {
        while (!mqttClient.connected()) {
            String clientId = "esp32-client-" + String(WiFi.macAddress());
            Serial.printf("Connecting to MQTT as [%s]....", clientId.c_str());

            // if connection established
            if (mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASS)) {
                Serial.println("MQTT Connected");

                // subscription
                mqttClient.subscribe(topicToString(Topic::DEBUG_GAS_VALUE), 1);
                mqttClient.subscribe(topicToString(Topic::DEBUG_TRASH_LEVEL), 1);
            }
            
            // if connection failed
            else {
                Serial.print("Failed, rc=");
                Serial.print(mqttClient.state());
                Serial.println(" try again in 5 seconds");
                vTaskDelay(pdMS_TO_TICKS(5000));
            }
        }
    }

    // mqtt payload receiver (callback)
    void mqttCallback(char* mqttTopic, byte* payload, unsigned int length) {
        // turn payload into c-string, and then int
        char msg[length + 1];
        memcpy(msg, payload, length);
        msg[length] = '\0';
        int value = atoi(msg);

        // action based on topic
        if (strcmp(mqttTopic, topicToString(Topic::DEBUG_GAS_VALUE)) == 0) {
            debugGasValue = value;
        } else if (strcmp(mqttTopic, topicToString(Topic::DEBUG_TRASH_LEVEL)) == 0) {
            debugTrashLevel = value;
        }
    }

    // the async task for rtos
    void connectionTask(void* pvParameters) {
        for (;;) {
            if (WiFi.status() != WL_CONNECTED) {
                establishWifi();
            }
            else if (!mqttClient.connected()) {
                establishMqtt();
            }
            else {
                mqttClient.loop();
            }
            vTaskDelay(pdTICKS_TO_MS(100));
        }
    }

    // for sending payload into mqtt broker
    void sendPayload(Topic topic, const char* value) {
        mqttClient.publish(topicToString(topic), value);
    }

    // check for full connectivity
    bool connected() {
        return mqttClient.connected() && WiFi.status() == WL_CONNECTED;
    }

    // convert topic enum to its string counterpart
    const char* topicToString(Topic t) {
        switch (t) {
            case Topic::SENSOR_DATA:        return "tvetpj/ak_iot/sensor/data";
            case Topic::GPS_LOCATION:       return "tvetpj/ak_iot/sensor/gps";
            case Topic::DEBUG_GAS_VALUE:    return "tvetpj/ak_iot/debug/gas/value";
            case Topic::DEBUG_TRASH_LEVEL:  return "tvetpj/ak_iot/debug/trash/level";
            default:                        return "";
        }
    }


}