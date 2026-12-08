/* Sketch: SMRT_Acceleration_Expt
 *
 * This sketch provides a default entrypoint to this project
 *
 * Run `bin/sm.run` to compile and upload it
 *
 * */
#include "src/SMRT_Acceleration_Expt.h"

void setup(){
  Serial.begin(115200);
}

void loop(){
  Serial.println("Custom loop: run time "+String(millis()/1000)+"s");
  delay(1000);
}

