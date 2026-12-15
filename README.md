# SMRT_Acceleration_Expt Library

This is a library for running school science class acceleration experiment.

> [NOTE]
> **Work in Progress**
>
> This library is currently under development. Features and APIs are subject to change.


## Features

- Wait for IR gate alignment before experiment
- Single-interrupt IR gate timers 
- Beam-break or beam-reflect mode selection
- Experiment repeats
- Detector noise tolerance
- Interval, speed, and acceleration calculated on chip
- Outputs shown on display (I2C) and serial (USB) (either can be left out.)



## Installation

Upload to your Arduino in [one click](https://cjproc.github.io/SMRT_Acceleration_Expt/) via Web Browser (this will display a popup requesting access to serial devices which must be accepted.)

Install through the Arduino IDE Library Manager by searching for `SMRT_Acceleration_Expt`.

Install guide for [Arduino IDE v2](https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-installing-a-library/#installing-a-library).

Install guide for [Arduino CLI](https://arduino.github.io/arduino-cli/1.6/commands/arduino-cli_lib/#examples).


## Usage

This library offers a default experiment which works by simply including the library in a blank sketch. You don't even need to write `setup` and `loop`. Just download the library then write this sketch:

``` cpp title=sketch01.ino
// This is the entire sketch
#include <SMRT_Acceleration_Expt.h>
// This is the entire sketch
```

> ![diagram](extras/Diagram.drawio.png)
> **Diagram:** This shows the standard setup with a trolley passing through two infra-red beam gates (when the object breaks the beam, this is a beam-break configuration.)



### Examples

For further applications, please see the [examples](examples/).
