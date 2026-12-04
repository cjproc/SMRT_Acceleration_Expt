/*
    Basic

    Verifies that the gate is able to detect an object by printing to the Serial console
    

    The circuit:

    No circuit required (yet).

    Created 4th December 2026
    By Connor P

*/
#include "SMRT_Acceleration_Expt.h"

Gate gate;

void setup() {
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);


    gate.setup();
}

void loop() {
    // Prints whether the object is in the gate or not
    bool present = gate.ObjectPresent();
    Serial.println(present);

    if (present){
        digitalWrite(LED_BUILTIN, HIGH);
    } else {
        digitalWrite(LED_BUILTIN, LOW);
    }
    delay(250);
}
