#ifndef GATE_H
#define GATE_H

class Gate {
public:

    void setup();
    bool readIR();
    void pauseIR();
    void pulseIR();
    bool IRDetected();

    void waitForGateAligned();
    bool objectPresent();
    unsigned long waitForObjectToEnter();
    unsigned long waitForObjectToExit();
    unsigned long measureElapsedTimeUs();


    // Number of sample reads after IR pulse
    // The detector does not immediately read low after an IR pulse
    static constexpr int IR_DETECTOR_ACTIVE_STATE=LOW; // active-low detector
    static constexpr int IR_READ_SAMPLES_MAX=5; // If no low, assume no IR
    static constexpr int IR_PULSE_TIME=150; // Fastest time which activates detector
    static constexpr int IR_PAUSE_TIME=150; // Unfounded - requires experiment

    // Constructor default arguments
    Gate(
        String gate_name = "gate1",
        int detector_pin = 2, // Assumes the detector data output is on this pin
        int emitter_pin = 3 // Assumes the emitter data input is on this pin
    );

    String gate_name;
    int emitter_pin;
    int detector_pin;

    // Allows gate to store when it was triggered
    // These values can be used to calculate the inter-gate time
    unsigned long enterTimeUs;
    unsigned long exitTimeUs;

    // Fake object presence
    bool objectIsPresent = false;
};

#endif
