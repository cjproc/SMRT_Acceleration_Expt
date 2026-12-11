#include <SMRT_Acceleration_Expt.h>


void setup(){
    Serial.begin(115200);

    Serial.println("\nSetting up experiment");

    gate1.begin();
    gate2.begin();
}

void loop(){

    Serial.println("\nWaiting for gate alignment");

    // This makes sure the IR is detected before running the measurement
    gate1.irIsDetected();
    gate2.irIsDetected();

    // Waits for an object to pass through and returns the traversal time
    Serial.println("\nWaiting for object");
    long gate1_time_us = gate1.measureObjectPresentTimeMs();
    Serial.println("\tEntered");
    long gate2_time_us = gate2.measureObjectPresentTimeMs();
    Serial.println("\tExited");

    // Calculates the interval between gates
    Serial.println("\nDoing calculations");
    long inter_time_us = gate2.enterTime - gate1.enterTime;

    Serial.println("\nShowing results");
    show_results(
        gate1_time_us,
        gate2_time_us,
        inter_time_us
    );
}
