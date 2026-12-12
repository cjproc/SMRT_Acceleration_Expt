# SMRT_Acceleration_Expt Library

This is a library for running the acceleration experiment.

> [NOTE]
> **Work in Progress**
>
> This library is currently under development. Features and APIs are subject to change.



## Installation

Install through the Arduino IDE Library Manager by searching for `SMRT_Acceleration_Expt`.

Install guide for [Arduino IDE v2](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-installing-a-library/#installing-a-library).

Install guide for [Arduino CLI](https://arduino.github.io/arduino-cli/1.6/commands/arduino-cli_lib/#examples).



## Features

- IR gate alignment
- IR gate timer
- Interval calculations
- Show results over serial and I2C display



## Usage

![diagram](extras/Diagram.drawio.png)

This shows a two gate experiment which can be modified as needed:

``` cpp
#include <SMRT_Acceleration_Expt.h>

Display display;
Gate gate1(2, 3, "gate1");
Gate gate2(4, 5, "gate2");

void setup(){
    Serial.begin(115200);
    display.begin();
    gate1.setup();
    gate2.setup();
}

void loop(){
    // This makes sure the IR is detected before running the measurement
    gate1.waitForGateAligned(); 
    gate2.waitForGateAligned();

    Serial.println("Waiting for object");
    
    // Waits for an object to pass through and returns the traversal time
    unsigned long gate1_time_us = gate1.measureElapsedTimeUs(); 
    unsigned long gate2_time_us = gate2.measureElapsedTimeUs();

    // Calculates the interval between gates
    unsigned long inter_time_us = gate2.enterTimeUs - gate1.enterTimeUs; 

    Serial.println("Showing results");

    display.show_results(
        gate1_time_us,
        gate2_time_us,
        inter_time_us
    );
}

```
