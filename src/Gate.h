#pragma once

#include "GateConfig.h"



class IRsend;

#include "Detector.h"


class Gate {
public:
    int transmitter_pin;
    int detector_pin;

    Detector detector;
    unsigned long enterTime;
    unsigned long exitTime;


    Gate(
        int detector_pin,
        int transmitter_pin
    );

    void begin();

    bool irIsDetected();
    bool objectIsDetected();

    unsigned long waitForObjectState(bool object_in_gate);
    unsigned long waitForObjectToEnter();
    unsigned long waitForObjectToExit();

    unsigned long measureObjectPresentTimeMs();

private:
    IRsend* transmitter;
};
