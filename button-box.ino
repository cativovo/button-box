#include <Joystick.h>
#include <PCF8575.h>
#include <Wire.h>

#define DEBUG 1   // set to 0 for release

#if DEBUG
  #define DEBUG_BEGIN(baud)  Serial.begin(baud)
  #define DEBUG_PRINT(x)     Serial.print(x)
  #define DEBUG_PRINTLN(x)   Serial.println(x)
#else
  #define DEBUG_BEGIN(baud)
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif

PCF8575 pcf(0x20);

// Create the Joystick (64 buttons, no axes)
Joystick_ Joystick(0x06, JOYSTICK_TYPE_GAMEPAD, 64, 0,
                   false, false, false, false, false, false, false, false, false, false, false);

const int NUM_COLS = 2;
const int NUM_ROWS = 2;

const int colPins[NUM_COLS] = {7, 8};    // P07, P10 (driven)
const int rowPins[NUM_ROWS] = {10, 11};  // P12, P13 (read)

// Last known state of each button: lastState[col][row]
int lastState[NUM_COLS][NUM_ROWS] = {{0, 0}, {0, 0}};

void setup() {
  DEBUG_BEGIN(115200);
  Wire.begin();

  if (!pcf.begin()) {
    DEBUG_PRINTLN("PCF8575 not found!");
    while (1);
  }

  // Idle: everything HIGH (rows are inputs with weak pull-up)
  for (int c = 0; c < NUM_COLS; c++) pcf.write(colPins[c], HIGH);
  for (int r = 0; r < NUM_ROWS; r++) pcf.write(rowPins[r], HIGH);

  Joystick.begin();
}

void loop() {
  for (int c = 0; c < NUM_COLS; c++) {

    // Drive only this column LOW
    pcf.write(colPins[c], LOW);

    for (int r = 0; r < NUM_ROWS; r++) {
      int pressed = (pcf.read(rowPins[r]) == LOW) ? 1 : 0;

      if (pressed != lastState[c][r]) {
        int buttonNumber = c * NUM_ROWS + r;   // joystick button 0-3
        Joystick.setButton(buttonNumber, pressed);
        lastState[c][r] = pressed;

        DEBUG_PRINT("Button ");
        DEBUG_PRINT(buttonNumber);
        DEBUG_PRINTLN(pressed ? " pressed" : " released");
      }
    }

    // Release this column before moving to the next
    pcf.write(colPins[c], HIGH);
  }

  delay(10);
}