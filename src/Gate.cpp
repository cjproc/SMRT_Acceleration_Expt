#include <Arduino.h>
#include "GateConfig.h" // must be included before IRremote
#include <IRremote.hpp>
#include "Gate.h"


Gate::Gate(
    int detector_pin,
    int transmitter_pin
)
    : detector(detector_pin), transmitter_pin(transmitter_pin) {
}


void Gate::begin(){
    detector.begin();
    transmitter = new IRsend;
    transmitter->begin(transmitter_pin);
    transmitter->enableIROut(38);
}

bool Gate::irIsDetected() {
    // Returns true if the detector is activated
    // The detector expects at least 10 pulses of 26us period to be activated
    // Emits a carrier with frequency 38.46kHz, 50%
    transmitter->mark(600);

    // After a burst must come a pause (otherwise risk triggering the "AGC" which cuts detector output after too frequent bursts)
    // The detector should become activated from about 180us after signal start time
    //   by the time the output is read, it is likely to already be activated
    //
    // Default to detector inactive state, then if something is detected switch the latch and stop checking
    //bool ir_received = readDetector() == DETECTOR_ACTIVE_STATE; // A single poll may miss the detector becoming active
    bool ir_received = detector.recvBurst();

    // Detector expects a minimum wait time before next sample if sampling at a high rate
    transmitter->space(600);

    return ir_received;
}

bool Gate::objectIsDetected() {
    //  break_is_detect: bool
    //    true is beam-break based detection, false is beam-reflect based detection (the IR bounces off the object into the detector when object is present)
    bool means_object_detected = (irIsDetected() == IR_MEANS_DETECT);
    return means_object_detected;
}

unsigned long Gate::waitForObjectState(bool want_object_in_gate) {
    // Returns the time that the state was detected
    //int poll_interval = 250; // the fastest with an acceptable error rate (~1min before the gate "detects" an object)
    //int poll_interval = 26; // the fastest it will go before the AGC in the detector suppresses output
    const int poll_interval = 30; // Experimentally the fastest where a double false trigger is unlikely
    const int detect_threshold = 2; // How sure do we want to be?

    // This will repeatedly sample the detector and exit on
    int detections = 0;
    long first_detection_ms = 0;

    while(true){
        bool is_detected = objectIsDetected();

        if (is_detected == want_object_in_gate){
            detections++;

            if (detections == 1){
                first_detection_ms = millis();
            }

        } else {
            detections = 0; // Reject object detected candidate if state flips back too rapidly
        }

        if (detections >= detect_threshold){
            return first_detection_ms;
        }

        delay(poll_interval); // DEBUG don't work out exact timings
    }
}

unsigned long Gate::waitForObjectToEnter() {
    enterTime = waitForObjectState(true);
    return enterTime;
}

unsigned long Gate::waitForObjectToExit() {
    exitTime = waitForObjectState(false);
    return exitTime;
}

unsigned long Gate::measureObjectPresentTimeMs() {
    unsigned long enterTime = waitForObjectToEnter();
    unsigned long exitTime = waitForObjectToExit();
    return exitTime - enterTime;
}
