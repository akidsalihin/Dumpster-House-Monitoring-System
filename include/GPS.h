#pragma once

namespace GPS {
    void init();
    void update();

    double getLatitude();
    double getLongitude();
    int getSatteliteAmount();
}