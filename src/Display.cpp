#include <Arduino.h>
#include "Display.h"

String to_standard_form(double d, int decimal_places){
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
