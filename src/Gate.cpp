#include <Arduino.h>
#include "Gate.h"


Gate::Gate(
    String gate_name,
    int detector_pin,
    int emitter_pin
)
    : gate_name(gate_name), detector_pin(detector_pin), emitter_pin(emitter_pin) {
}


void Gate::setup(){
    Serial.println("\nSetting up gate: " + gate_name);
    Serial.println("\tdetector pin: " + String(detector_pin));
    Serial.println("\temitter pin: " + String(emitter_pin));

    // TODO include pin setup
}

// Raw functions which give access to the transmitter and receiver input/output
void Gate::pulseIR(){
    delayMicroseconds(IR_PULSE_TIME); // FAKED
}

void Gate::pauseIR(){
    delayMicroseconds(IR_PAUSE_TIME); // FAKED
}

bool Gate::readIR(){
    // Perform a single digital read of the IR detector
    delayMicroseconds(50);

    // Flip the value randomly simulates suddenly arriving after a long
    // wait then quickly leaving
    if (!objectIsPresent){
        if (random(0,100) == 0){
            objectIsPresent = true;
        }
    } else {
        if (random(0,20) == 0){
            objectIsPresent = false;
        }
    }

    return objectIsPresent; // FAKED
}


// Methods which make IR detection more understandable

bool Gate::IRDetected(){
    return readIR()==IR_DETECTOR_ACTIVE_STATE;
}

bool Gate::objectPresent(){
    // Take a bunch of samples until any zero is detected, then break
    // Returns true if ir is detected (opposite to the detector raw read-out value)
    for (int i=0; i<IR_READ_SAMPLES_MAX; i++){
        pulseIR();
        if (IRDetected()){
            return true;
        }
    }
    return false;
}

void Gate::waitForGateAligned(){
    delay(random(1,100)); // FAKED
}

unsigned long Gate::waitForObjectToEnter(){
    while (!objectPresent()){delay(25);};
    enterTimeUs = micros(); // Marks the time the object entered
    return enterTimeUs;
}

unsigned long Gate::waitForObjectToExit(){
    while (objectPresent()){delay(25);};
    exitTimeUs = micros(); // Marks the time the object exited
    return exitTimeUs;
}

unsigned long Gate::measureElapsedTimeUs(){
    unsigned long entered = waitForObjectToEnter();
    unsigned long exited = waitForObjectToExit();
    return exited - entered;
}
