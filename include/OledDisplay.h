#pragma once

namespace OledDisplay {
    void init();
    void setTextGasIndex(const char* text);
    void setTextGasValue(int value);
    void setTextTrashLevel(int value);
    void update();
}