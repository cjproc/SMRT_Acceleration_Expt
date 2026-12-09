#include <SMRT_Acceleration_Expt.h>


Gate gate1("gate1", 2, 3);
Gate gate2("gate2", 4, 5);

void setup(){
    Serial.begin(115200);

    Serial.println("\nSetting up experiment");

    gate1.setup();
    gate2.setup();
}

void loop(){

    Serial.println("\nWaiting for gate alignment");

    // This makes sure the IR is detected before running the measurement
    gate1.waitForGateAligned();
    gate2.waitForGateAligned();

    // Waits for an object to pass through and returns the traversal time
    Serial.println("\nWaiting for object");
    unsigned long gate1_time_us = gate1.measureElapsedTimeUs();
    Serial.println("\tEntered");
    unsigned long gate2_time_us = gate2.measureElapsedTimeUs();
    Serial.println("\tExited");

    // Calculates the interval between gates
    Serial.println("\nDoing calculations");
    unsigned long inter_time_us = gate2.enterTimeUs - gate1.enterTimeUs;

    Serial.println("\nShowing results");
    show_results(
        gate1_time_us,
        gate2_time_us,
        inter_time_us
    );
}
