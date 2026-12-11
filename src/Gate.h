#pragma once

#define DETECTOR_ACTIVE_STATE LOW
#define NO_IR_MEANS_DETECT true
#define BEAM_BREAK_MODE NO_IR_MEANS_DETECT
#define BEAM_REFLECT_MODE !NO_IR_MEANS_DETECT

#define IR_SEND_DUTY_CYCLE_PERCENT 1



class IRsend;

class Detector {
public:
    int detector_pin;

    Detector(int p);
    void begin();

    bool readState();
    bool detectorActive();
    bool recvBurst();
};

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
