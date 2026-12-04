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
    delay(IR_PULSE_TIME); // FAKED
}

void Gate::pauseIR(){ 
    delay(IR_PAUSE_TIME); // FAKED
}

bool Gate::readIR(){
    // Perform a single digital read of the IR detector
    return random(0,5) > 0; // FAKED
}


// Methods which make IR detection more understandable

bool Gate::IRDetected(){
    return readIR()==IR_DETECTOR_ACTIVE_STATE;
}

bool Gate::ObjectPresent(){
    // Take a bunch of samples until any zero is detected, then break
    // Returns true if ir is detected (opposite to the detector raw read-out value)
    for (int i=0; i<IR_READ_SAMPLES_MAX; i++){
        pulseIR();
        if (IRDetected()){ 
            return false; 
        }
    }
    return true;
}

void Gate::waitForGateAligned(){
    delay(random(1,100)); // FAKED
}

unsigned long Gate::waitForObjectToEnter(){
    while (!ObjectPresent());
    enterTimeUs = micros(); // Marks the time the object entered
    return enterTimeUs;
}

unsigned long Gate::waitForObjectToExit(){
    while (ObjectPresent());
    exitTimeUs = micros(); // Marks the time the object exited
    return exitTimeUs;
}

unsigned long Gate::measureElapsedTimeUs(){
    unsigned long entered = waitForObjectToEnter();
    unsigned long exited = waitForObjectToExit();
    return exited - entered;
}
