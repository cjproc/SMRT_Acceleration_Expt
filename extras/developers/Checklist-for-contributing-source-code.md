## Checklist for contributing source code

### General contributions

- Use doxygen style docstrings on functions and modules (see the examples below)
- Use camel case variable/function/method names
- Keep all-caps-constant names shorter while still being clear



### The public interface

- Generally when writing Arduino library source, you should think about usability from an inexperienced perspective
- Assume little programming background in your public interface (obscure C++ practices should be hidden or foregone)
- Only expose true capabilities e.g. A function which takes an int but only has three settings (define an enum)
- Think about the intended meaning of a word compared to what the average person would think e.g. "error"
- Provide `begin()` to initialise a library instance. Use `end()` to stop it. (This is in convention with e.g. `Serial.begin(115200)`)
- Think about what an ordinary person thinks the thing does and shape the API around that
- Avoid boolean arguments. Instead, provide two functions.



### Formatting docstrings

Below are some hypothetical example docstrings. The format is read by Doxygen to generate a readable markup while providing a consistent human readable commend in the source code. Please use the templates provided.

``` Cpp title=src/NewModule.h
/*!
 *  @file NewModule.h
 *
 *  This is a module for ...
 *
 *  Written by AUTHOR NAME (please do not modify original author names)
 *
 *  MIT license, all text above must be included in any redistribution
 */
```

``` Cpp
/**************************************************************************/
/*!
 *  @brief  Provide a summary which is one line at most
 *
 *  Followed by an optional text body describing how it operates in more depth
 *  Please refer to the writing and library style guides for what to include
 *  (generally assume the reader is a smart non-coder.)
 *  
 *  @param  distance The distance between the sensors.
 *  @param  startTime  The time it is expected to pass.
 *  @return The distance in centimetres.
 */
/**************************************************************************/
float Gate::measureDistanceCm(int distance, float startTime = 0) {
  // ...
}
```
