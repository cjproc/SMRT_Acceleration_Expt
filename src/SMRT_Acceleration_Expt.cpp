#include "SMRT_Acceleration_Expt.h"

// The following functions are weak symbols are overwitten by user definitions of loop
// and setup. They provide a way to automatically set up an experiment to minimise the
// amount of setup required to access the library's features
void __attribute__((weak)) setup() {
    Serial.begin(115200);
    Serial.println("Starting up...");
    gate1.begin();
    gate2.begin();
}

void __attribute__((weak)) loop() {
    Serial.println("Waiting for object");

    unsigned long gate1_time = gate1.measureObjectPresentTimeMs();
    unsigned long gate2_time = gate2.measureObjectPresentTimeMs();
    long inter_time = gate2.enterTime - gate1.exitTime;

    Serial.println("Time1(ms):" + String(gate1_time));
    Serial.println("Time2(ms):" + String(gate2_time));
    Serial.println("Interval(ms):" + String(inter_time));

    Serial.println("Finished.");
    user_wait();
}


Gate gate1(2, 3);
Gate gate2(4, 5);
