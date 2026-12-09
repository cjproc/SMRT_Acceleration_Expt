// Demonstrate how to detect an object using a beam break setup using IRremote
#include <Arduino.h>

#define IR_SEND_DUTY_CYCLE_PERCENT 1 // 1-99. If this is too high, the IR will light up the room and ALWAYS be detected
//#define IR_SEND_PIN 3 // If this is defined, the detector behaves differently to Active low
#define IR_CARRIER_FREQ 38
#include <IRremote.hpp>
IRsend ir;

const char Rx = 2; // Detector pin
const char Tx = 3; // IR LED pin

void setup(){
  Serial.begin(115200);

  // Setup IR detector
  pinMode(Rx, INPUT); // IR detector on pin 2

  // Setup IR output
  ir.begin(Tx); // IR output on pin 3
  ir.enableIROut(IR_CARRIER_FREQ); // Enables transmission power control by setting duty cycle config variable
}

void loop(){
  bool result = sample_gate();

  if (result){
    Serial.println("Object detected");
  } else {
    Serial.println("No object");
  }

  delay(1000);
}

bool sample_gate(){
  // Define the carrier waveform (the IRremote library does most of the work)
  static const int burst_period_us = 526;
  static const float burst_duty = 0.5;
  static const int burst_envelope_us = burst_period_us * burst_duty;
  static const int burst_wait_us = burst_period_us - burst_envelope_us;

  // The detector expects 10 pulses of 26us period to be activated
  // Emits a carrier with frequency 38.46kHz, 50%
  ir.mark(burst_envelope_us);

  // The detector should become activated from about 180us after signal start time
  //   by the time the output is read, it is likely to already be activated
  bool result = digitalRead(Rx); // Active low

  // The detector expects a wait time between signal bursts
  //   this matters when the rate of bursts is high
  ir.space(burst_wait_us);

  return result;
}
