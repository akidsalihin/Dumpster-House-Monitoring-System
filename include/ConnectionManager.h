#pragma once

namespace ConnectionManager {
    extern int debugGasValue;
    extern int debugTrashLevel;

    enum class Topic {
        SENSOR_DATA,
        GPS_LOCATION,
        DEBUG_GAS_VALUE,
        DEBUG_TRASH_LEVEL,
    };

    void init();
    void sendPayload(Topic topic, const char* value);
    bool connected();
}