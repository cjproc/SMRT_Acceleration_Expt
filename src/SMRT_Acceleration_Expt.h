#pragma once

#include <Arduino.h>
#include <IRremote.h>
#include "Display.h"
#include <digitalWriteFast.h>

#define DETECTOR_ACTIVE_STATE LOW
#define NO_IR_MEANS_DETECT true
#define BEAM_BREAK_MODE NO_IR_MEANS_DETECT
#define BEAM_REFLECT_MODE !NO_IR_MEANS_DETECT

#define IR_SEND_DUTY_CYCLE_PERCENT 1


class Detector {
    public:
        int detector_pin;
        Detector(int p){
            detector_pin = p;
        };

        bool readState(){
            return digitalReadFast(detector_pin);
        }

        bool detectorActive(){
            return readState() == DETECTOR_ACTIVE_STATE;
        }

        bool recvBurst(){

            const int n_samples_max = 100;
            int ir_detected_arr[n_samples_max];
            int n_samples_taken = 0;
            bool detectorIsActive = detectorActive();
            bool ir_detected_latch = false;
            for (int i=0; i<n_samples_max; i++){
                bool detectorIsActive = detectorActive();
                n_samples_taken++;
                ir_detected_arr[i] = detectorIsActive;
                if(detectorActive()){
                    ir_detected_latch = true;
                    break;
                };
            }

            const bool debug = false;
            if (debug){
                for (int i=0; i<n_samples_taken; i++){
                    Serial.print(ir_detected_arr[i]);
                }
                Serial.println("");
            }

            return ir_detected_latch;
        }

};

struct Gate {
    IRsend transmitter;
    Detector detector;
    unsigned long enterTime;
    unsigned long exitTime;

    Gate(int Rx, int Tx)
    : transmitter(), detector(Rx){
        pinMode(Rx, INPUT);
        transmitter.begin(Tx);
        transmitter.enableIROut(38);
    }

    bool irIsDetected(){
        // Returns true if the detector is activated
         static const int carrier_period_us = 26; // carrier of 38.46kHz
         static const int cycles_burst = 10; // Docs say >=10
         static const int cycles_pause = 12; // Docs say >=12 (old docs say >=10)

         // The detector expects 10 pulses of 26us period to be activated
         // Emits a carrier with frequency 38.46kHz, 50%
         //burst(cycles_burst);
         transmitter.mark(carrier_period_us*cycles_burst);

         // After a burst must come a pause (otherwise risk triggering the "AGC" which cuts detector output after too frequent bursts)
         // The detector should become activated from about 180us after signal start time
         //   by the time the output is read, it is likely to already be activated
         //
         // Default to detector inactive state, then if something is detected switch the latch and stop checking
         //bool ir_received = readDetector() == DETECTOR_ACTIVE_STATE; // A single poll may miss the detector becoming active
         bool ir_received = detector.recvBurst();

         // Detector expects a minimum wait time before next sample if sampling at a high rate
         //ir.space(carrier_period_us*cycles_pause);

         return ir_received;
    }

    bool objectIsDetected(){
        //  break_is_detect: bool
        //    true is beam-break based detection, false is beam-reflect based detection (the IR bounces off the object into the detector when object is present)
        bool means_object_detected = !irIsDetected()==NO_IR_MEANS_DETECT;
        return means_object_detected;
    }

    //bool objectIsPresent(){
    //    // Due to noise, we cannot be certain that object "detected" means object is present.
    //    // This method applies reasoning to improve the correctness of the result
    //    return objectIsDetected();
    //}

    unsigned long waitForObjectState(bool object_in_gate){
        // Returns the time that the state was detected
        int poll_interval = 250; // the fastest with an acceptable error rate (~1min before the gate "detects" an object)
        //int poll_interval = 26; // the fastest it will go before the AGC in the detector suppresses output
        while(objectIsDetected() != object_in_gate){
            delay(poll_interval);
        }
        unsigned long eventTime = millis();
        return eventTime;
    }

    unsigned long waitForObjectToEnter(){
        enterTime = waitForObjectState(true);
        return enterTime;
    }

    unsigned long waitForObjectToExit(){
        exitTime = waitForObjectState(false);
        return exitTime;
    }

    unsigned long measureObjectPresentTimeMs(){
        unsigned long enterTime = waitForObjectToEnter();
        unsigned long exitTime = waitForObjectToExit();
        return exitTime - enterTime;
    }
};
