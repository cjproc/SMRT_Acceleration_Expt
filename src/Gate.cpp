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
    static const int carrier_period_us = 26; // carrier of 38.46kHz
    static const int cycles_burst = 10; // Docs say >=10
    static const int cycles_pause = 12; // Docs say >=12 (old docs say >=10)

    // The detector expects 10 pulses of 26us period to be activated
    // Emits a carrier with frequency 38.46kHz, 50%
    //burst(cycles_burst);
    transmitter->mark(carrier_period_us * cycles_burst);

    // After a burst must come a pause (otherwise risk triggering the "AGC" which cuts detector output after too frequent bursts)
    // The detector should become activated from about 180us after signal start time
    //   by the time the output is read, it is likely to already be activated
    //
    // Default to detector inactive state, then if something is detected switch the latch and stop checking
    //bool ir_received = readDetector() == DETECTOR_ACTIVE_STATE; // A single poll may miss the detector becoming active
    bool ir_received = detector.recvBurst();

    // Detector expects a minimum wait time before next sample if sampling at a high rate
    //ir.space(carrier_period_us*cycles_pause);

    return ir_received;
}

bool Gate::objectIsDetected() {
    //  break_is_detect: bool
    //    true is beam-break based detection, false is beam-reflect based detection (the IR bounces off the object into the detector when object is present)
    bool means_object_detected = !irIsDetected() == NO_IR_MEANS_DETECT;
    return means_object_detected;
}

unsigned long Gate::waitForObjectState(bool object_in_gate) {
    // Returns the time that the state was detected
    int poll_interval = 30; // the fastest with an acceptable error rate (~1min before the gate "detects" an object)
    //int poll_interval = 26; // the fastest it will go before the AGC in the detector suppresses output
    //while (objectIsDetected() != object_in_gate) {
    //    delay(poll_interval);
    //}
    //unsigned long eventTime = millis();
    //return eventTime;


    // Due to noise, we cannot be certain that object "detected" means object is present.
    // This method applies reasoning to improve the correctness of the result
    // Returns the time at which the object was first detected

    bool present = !object_in_gate;
    int detect_threshold = 2; // How sure do we want to be?


    // This will repeatedly sample the detector and exit on
    int detections = 0;
    long first_detection_ms = 0;
    long wait_until = millis() + poll_interval;
    while(true){
        delay(1000);
        bool is_detected = objectIsDetected();
        Serial.print(String(is_detected));
        delay(1000);

        if (is_detected == present){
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

        //while (millis() < wait_until);
        //wait_until += poll_interval;
        delay(poll_interval); // DEBUG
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
