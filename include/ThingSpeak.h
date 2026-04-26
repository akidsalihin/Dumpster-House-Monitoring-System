#pragma once

namespace ThingSpeak {
    enum class Channel { GAS_CH = 1, TRASH_LEVEL_CH = 2 };
    
    void writeBoth(int gas, int trash);
}