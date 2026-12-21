#include <digitalWriteFast.h>
#include "Detector.h"

Detector::Detector(int p) {
    detector_pin = p;
}

void Detector::begin(){
    pinMode(detector_pin, INPUT);
}

bool Detector::readState() {
    return digitalReadFast(detector_pin);
}

bool Detector::detectorActive() {
    return readState() == DETECTOR_ACTIVE_STATE;
}


bool Detector::recvBurst() {
    const int n_samples_max = 100;
    int ir_detected_arr[n_samples_max];
    int n_samples_taken = 0;
    bool ir_detected_latch = false;
    bool detectorIsActive = false;

    for (int i = 0; i < n_samples_max; i++) {
        detectorIsActive = detectorActive();
        if (detectorIsActive){
            break;
        }
    }

    return detectorIsActive;
}
