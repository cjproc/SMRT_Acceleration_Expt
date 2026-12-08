#include "SMRT_Acceleration_Expt.h"

// The following functions are weak symbols are overwitten by user definitions of loop 
// and setup. They provide a way to automatically set up an experiment to minimise the 
// amount of setup required to access the library's features
__attribute__((weak)) void setup() {
  Serial.begin(115200);
  Serial.println("Default setup");
  pinMode(LED_BUILTIN, OUTPUT);
}

__attribute__((weak)) void loop() {
  Serial.println("Default loop");
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  delay(1000);
}
