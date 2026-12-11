#pragma once
#include <Arduino.h>
#include "GateConfig.h"

class Detector {
public:
    int detector_pin;

    Detector(int p);
    void begin();

    bool readState();
    bool detectorActive();
    bool recvBurst();
};
