/*
  EMG mouse - 4 channels: LEFT / RIGHT / UP / DOWN

  Adapted from the ButtonMouseControl example by Tom Igoe (2012),
  public domain: https://www.arduino.cc/en/Tutorial/ButtonMouseControl
  The push buttons are replaced by EMG channels (rectified EMG from the
  INA129P + TL084 + bridge-rectifier circuit).

  Hardware (Arduino Leonardo):
  - LEFT -> A1, RIGHT -> A2, UP -> A3, DOWN -> A4
  - Mouse ON/OFF switch between D2 and GND (closed = ON).
    If the wire falls out, the pull-up makes it read OFF.

  Set the thresholds from YOUR signal using Signal_Viewer.ino.
  WARNING: when the switch is ON, the Arduino controls the mouse.
*/

#include "Mouse.h"

const int leftPin   = A1;
const int rightPin  = A2;
const int upPin     = A3;
const int downPin   = A4;
const int switchPin = 2;    // mouse ON/OFF switch to GND

// thresholds in ADC counts (0-1023): set these from your signal
const float LEFT_ON  = 200;
const float RIGHT_ON = 200;
const float UP_ON    = 200;
const float DOWN_ON  = 200;

int range = 5;              // pixels per move (every 10 ms = 500 pixels/s)

float leftEnv = 0, rightEnv = 0, upEnv = 0, downEnv = 0;   // envelopes
unsigned long lastSample = 0;
int count = 0;

void setup() {
  pinMode(switchPin, INPUT_PULLUP);
  Serial.begin(115200);
  Mouse.begin();
  lastSample = micros();
}

void loop() {
  // fixed-rate sampling: one sample every 1000 us (1 kHz)
  if (micros() - lastSample < 1000) return;
  lastSample += 1000;

  // read and smooth: one-line moving average (about 64 ms)
  leftEnv = leftEnv + (analogRead(leftPin) - leftEnv) / 64.0;
  rightEnv = rightEnv + (analogRead(rightPin) - rightEnv) / 64.0;
  upEnv = upEnv + (analogRead(upPin) - upEnv) / 64.0;
  downEnv = downEnv + (analogRead(downPin) - downEnv) / 64.0;

  // act only every 10 ms (every 10th sample)
  count = count + 1;
  if (count < 10) return;
  count = 0;

  // print envelope(s) for the Serial Plotter (comment out for the demo)
  Serial.print(leftEnv);
  Serial.print(',');
  Serial.print(rightEnv);
  Serial.print(',');
  Serial.print(upEnv);
  Serial.print(',');
  Serial.println(downEnv);

  // safety: switch OFF -> no mouse output
  if (digitalRead(switchPin) == HIGH) {
    return;
  }

  // is each muscle contracted? (1 = yes, 0 = no)
  int leftState  = (leftEnv  > LEFT_ON);
  int rightState = (rightEnv > RIGHT_ON);
  int upState    = (upEnv    > UP_ON);
  int downState  = (downEnv  > DOWN_ON);

  // right = +x, down = +y (screen y grows downwards)
  int xDistance = (rightState - leftState) * range;
  int yDistance = (downState  - upState)   * range;

  if ((xDistance != 0) || (yDistance != 0)) {
    Mouse.move(xDistance, yDistance, 0);
  }
}
