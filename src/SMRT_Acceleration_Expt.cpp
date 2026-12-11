#include <SMRT_Acceleration_Expt.h>

// Gate 1
const int gate1Rx = 2; // Detector pin
const int gate1Tx = 3; // IR LED pin

const int gate2Rx = 4; // Detector pin
const int gate2Tx = 5; // IR LED pin

Gate gate1(gate1Rx, gate1Tx);
Gate gate2(gate2Rx, gate2Tx);


void user_wait(){
    Serial.println("[enter] to continue ");
    while (Serial.read() != '\n') {
        while (Serial.available() == 0) {}
    }
}


// The following functions are weak symbols are overwitten by user definitions of loop
// and setup. They provide a way to automatically set up an experiment to minimise the
// amount of setup required to access the library's features
__attribute__((weak)) void setup() {
    Serial.begin(115200);
}

__attribute__((weak)) void loop() {
    unsigned long gate1_time = gate1.measureObjectPresentTimeMs();
    unsigned long gate2_time = gate2.measureObjectPresentTimeMs();
    long inter_time = gate2.enterTime - gate1.exitTime;

    Serial.println("Time1(ms):" + String(gate1_time));
    Serial.println("Time2(ms):" + String(gate2_time));
    Serial.println("Interval(ms):" + String(inter_time));

    user_wait();
}
