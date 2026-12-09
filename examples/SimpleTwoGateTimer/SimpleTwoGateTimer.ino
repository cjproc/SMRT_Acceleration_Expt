#include <SMRT_Acceleration_Expt.h>

const unsigned long US_IN_SECONDS=1000000;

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


String to_standard_form(double d, int decimal_places = 3){
  // Converts a number from e.g. 12345.678 to 1.234e4
  // This allows us to show a large range of numerical results in a simple way
  char buffer[20]; // must be large enough to store ASCII for number: 1.234e5 = 7 bytes + 1 terminal byte
  // Higher precision means larger buffer
  // dtostre(double __val, char * __s, unsigned char __prec, unsigned char __flags)
  // e.g. dtostre(DOUBLE_NUMBER, CHAR_BUFFER_ARRAY, PRECISION, SETTINGS)
  // DOUBLE_NUMBER - Must be a 32b double e.g.
  // PRECISION - number of digits after the decimal point
  return dtostre(d, buffer, decimal_places, 0);
}

void show_results(
    unsigned long gate1_time_us,
    unsigned long gate2_time_us,
    unsigned long inter_time_us
){
    // Format and display the results
    Serial.print("\tGate1 time: ");
    Serial.print(to_standard_form((float)gate1_time_us/US_IN_SECONDS));
    Serial.println("s");

    Serial.print("\tGate2 time: ");
    Serial.print(to_standard_form((float)gate2_time_us/US_IN_SECONDS));
    Serial.println("s");

    Serial.print("\tInter time: ");
    Serial.print(to_standard_form((float)inter_time_us/US_IN_SECONDS));
    Serial.println("s");
}
