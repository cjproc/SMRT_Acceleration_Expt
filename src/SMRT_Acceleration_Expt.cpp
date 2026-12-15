#include "SMRT_Acceleration_Expt.h"
#include <U8g2lib.h>



// Config pins
const int configPinShowResultAccel = 6;
const int configPinShowResultSpeed = 7;



// Experiment setup
bool SHOW_RESULT_SPEED = false;
bool SHOW_RESULT_ACCEL = false;


struct Configs {
    float cardLengthMetres;
};

// Experiment results
struct Results {
    float gate1Seconds;
    float gate2Seconds;
    float interSeconds;
    float speed1MPS;
    float speed2MPS;
    float accelMPS2;
};




// Scientific numbers
const unsigned long MS_IN_SECONDS = 1000;
const unsigned long US_IN_SECONDS = 1000000;

void show_results(Results results);
void serial_print(Results results);
void i2c_display(Results results);
void applyUserConfig();


U8G2_SH1106_128X64_NONAME_1_HW_I2C display(
    U8G2_R0,
    U8X8_PIN_NONE
);


// These store important values for the experiment
Configs configs;
Results results;


// The following functions are weak symbols are overwitten by user definitions of loop
// and setup. They provide a way to automatically set up an experiment to minimise the
// amount of setup required to access the library's features
void __attribute__((weak)) setup() {
    // Setup experiment IO
    Serial.begin(115200);
    Serial.println("Starting up...");
    display.begin();

    applyUserConfig();


    // Describe the experient setup
    configs.cardLengthMetres = 0.1;


    // Initialise equipment
    gate1.begin();
    gate2.begin();
}


void __attribute__((weak)) loop() {
    Serial.println("Waiting for object");


    // The experiment
    unsigned long gate1_time_ms = gate1.measureObjectPresentTimeMs();
    unsigned long gate2_time_ms = gate2.measureObjectPresentTimeMs();
    long inter_time_ms = gate2.enterTime - gate1.exitTime;


    // Process results into results object
    results.gate1Seconds = (float)gate1_time_ms/MS_IN_SECONDS;
    results.gate2Seconds = (float)gate2_time_ms/MS_IN_SECONDS;
    results.interSeconds = (float)inter_time_ms/MS_IN_SECONDS;
    results.speed1MPS = (float)configs.cardLengthMetres/(results.gate1Seconds);
    results.speed2MPS = (float)configs.cardLengthMetres/(results.gate2Seconds);
    results.accelMPS2 = (float)(results.speed2MPS-results.speed1MPS)/results.interSeconds;


    // Present the results
    show_results(
       results
    );

    Serial.println("Finished.");
    user_wait();
}


Gate gate1(2, 3);
Gate gate2(4, 5);


bool getConfigShowResultAccel(){
    // Define correpsondence between hardware state and user setting
    pinMode(configPinShowResultAccel , INPUT_PULLUP);
    return digitalRead(configPinShowResultAccel) == LOW;
}

bool getConfigShowResultSpeed(){
    // Define correpsondence between hardware state and user setting
    pinMode(configPinShowResultSpeed , INPUT_PULLUP);
    return digitalRead(configPinShowResultSpeed) == LOW;
}

void applyUserConfig(){
    // Apply hardware setting 1
    if (getConfigShowResultSpeed()) SHOW_RESULT_ACCEL = !SHOW_RESULT_ACCEL;
    if (getConfigShowResultAccel()) SHOW_RESULT_SPEED = !SHOW_RESULT_SPEED;
}

void serial_print(Results results){
    // Format and display the results
    Serial.print("\tGate1 time: ");
    Serial.print(to_standard_form(results.gate1Seconds));
    Serial.println("s");

    Serial.print("\tGate2 time: ");
    Serial.print(to_standard_form(results.gate2Seconds));
    Serial.println("s");

    Serial.print("\tInter time: ");
    Serial.print(to_standard_form(results.interSeconds));
    Serial.println("s");

    Serial.print("\tGate1 speed: ");
    if (SHOW_RESULT_SPEED){
      Serial.print(to_standard_form(results.speed1MPS));
    } else {
      Serial.print("????????");
    }
    Serial.println("m/s");

      Serial.print("\tGate2 speed: ");
    if (SHOW_RESULT_SPEED){
      Serial.print(to_standard_form(results.speed2MPS));
    } else {
      Serial.print("????????");
    }
    Serial.println("m/s");

    Serial.print("\tAcceleration: ");
    if (SHOW_RESULT_ACCEL){
      Serial.print(to_standard_form(results.accelMPS2));
    } else {
      Serial.print("????????");
    }
    Serial.println("m/s^2");

}



// Display pixel dimensions
const int DISPLAY_HEIGHT = 64;
const int DISPLAY_WIDTH = 128;
const int DISPLAY_GRID_BOX_HEIGHT = 12;
const int DISPLAY_GRID_BOX_WIDTH = 64;
const uint8_t* DISPLAY_DEFAULT_FONT = u8g2_font_5x7_tf;
const uint8_t* DISPLAY_TINY_FONT = u8g2_font_4x6_tf;



void display_gridPrint(int row, int col, String text){
  // Prints any string into a box in a grid of 4 rows x 2 cols

  int x = col*DISPLAY_GRID_BOX_WIDTH;
  int y = (row + 1)*DISPLAY_GRID_BOX_HEIGHT;

  display.setCursor(x, y);
  display.print(text);
}


void i2c_display(Results results){

  display.firstPage();
  do {
      display.setFont(DISPLAY_DEFAULT_FONT);
      display.setDrawColor(1);

      // Draw a grid to segment the results
      // Vertical lines
      display.drawLine(7, 0, 7, DISPLAY_HEIGHT-DISPLAY_GRID_BOX_HEIGHT-3); // Point column rule
      display.drawLine(63, 0, 63, DISPLAY_HEIGHT); // Centre column rule

      // Horizontal lines
      display.drawLine(0, DISPLAY_GRID_BOX_HEIGHT+1, DISPLAY_WIDTH, DISPLAY_GRID_BOX_HEIGHT+1); // Title line
      display.drawLine(0, 2*DISPLAY_GRID_BOX_HEIGHT+1, DISPLAY_WIDTH, 2*DISPLAY_GRID_BOX_HEIGHT+1); // Row 1 underline
      display.drawLine(0, 3*DISPLAY_GRID_BOX_HEIGHT+1, DISPLAY_WIDTH, 3*DISPLAY_GRID_BOX_HEIGHT+1); // Row 2 underline
      display.drawLine(0, 4*DISPLAY_GRID_BOX_HEIGHT+1, DISPLAY_WIDTH-10, 4*DISPLAY_GRID_BOX_HEIGHT+1); // Row 3 underline

      // Comment out any of the lines you do not wish to be displayed
      // header
      display.drawStr(0, DISPLAY_GRID_BOX_HEIGHT, "P"); // P header (point)
      display_gridPrint(0, 0, "  Time(s)");
      display_gridPrint(0, 1, " Speed(m/s)");

      // Gate 1
      display_gridPrint(1, 0, "1 "+to_standard_form(results.gate1Seconds)); // Time in gate 1

      if (SHOW_RESULT_SPEED){
        display_gridPrint(1, 1, " "+to_standard_form(results.speed1MPS)); // Speed at gate 1
      } else {
        display_gridPrint(1, 1, " ?????????");
      }

      display_gridPrint(2, 0, "2 "+to_standard_form(results.gate2Seconds)); // Time in gate 2

      if (SHOW_RESULT_SPEED){
        display_gridPrint(2, 1, " "+to_standard_form(results.speed2MPS)); // Speed at gate 2
      } else {
        display_gridPrint(2, 1, " ?????????");
      }

      display_gridPrint(3, 0, "i " + to_standard_form(results.interSeconds)); // Intergate time

      if (SHOW_RESULT_ACCEL){
        display_gridPrint(4, 0, "Accel(m/s^2)  " + to_standard_form(results.accelMPS2)); // Acceleration
      } else {
        display_gridPrint(4, 0, "Accel(m/s^2)  ?????????"); // Acceleration
      }

  } while (display.nextPage());
}


void show_results(Results results){
    serial_print(results);
    i2c_display(results);
}
