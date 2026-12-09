/* Sketch: SMRT_Acceleration_Expt
 *
 * This sketch provides a default entrypoint to this project
 *
 * Run `bin/sm.run` to compile and upload it
 *
 * */
#include <SMRT_Acceleration_Expt.h>

void loop(){
  Serial.println("Custom loop: run time "+String(millis()/1000)+"s");
  delay(1000);
}
