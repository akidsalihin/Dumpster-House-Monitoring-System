#pragma once

namespace LedManager {
    enum Color { GREEN, YELLOW, RED };

    void init();
    void setActive(Color color);
    bool isActiveOn();
    void blinkActive();
}