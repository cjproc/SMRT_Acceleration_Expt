#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

extern const unsigned long US_IN_SECONDS;
String to_standard_form(double d, int decimal_places);
void show_results(unsigned long gate1_time_us, unsigned long gate2_time_us, unsigned long inter_time_us);

#endif
