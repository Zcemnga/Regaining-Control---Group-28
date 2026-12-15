/*
  EMG mouse - 1 channel: CLICK (Demo 1)

  Adapted from the ButtonMouseControl example by Tom Igoe (2012),
  public domain: https://www.arduino.cc/en/Tutorial/ButtonMouseControl
  The push buttons are replaced by EMG channels (rectified EMG from the
  INA129P + TL084 + bridge-rectifier circuit).

  Hardware (Arduino Leonardo):
  - CLICK channel -> A0
  - Mouse ON/OFF switch between D2 and GND (closed = ON).
    If the wire falls out, the pull-up makes it read OFF.

  Set the thresholds from YOUR signal using Signal_Viewer.ino.
  WARNING: when the switch is ON, the Arduino controls the mouse.
*/

#include "Mouse.h"

const int clickPin  = A0;   // rectified EMG from the click circuit
const int switchPin = 2;    // mouse ON/OFF switch to GND

// thresholds in ADC counts (0-1023): set these from your signal
const float CLICK_ON  = 200;  // envelope above this -> press
const float CLICK_OFF = 150;  // envelope below this -> release

float clickEnv = 0;             // smoothed EMG (envelope)
unsigned long lastSample = 0;   // time of the last sample (us)
int count = 0;                  // counts samples up to 10 (= 10 ms)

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
  clickEnv = clickEnv + (analogRead(clickPin) - clickEnv) / 64.0;

  // act only every 10 ms (every 10th sample)
  count = count + 1;
  if (count < 10) return;
  count = 0;

  // print envelope(s) for the Serial Plotter (comment out for the demo)
  Serial.println(clickEnv);

  // safety: switch OFF -> no mouse output
  if (digitalRead(switchPin) == HIGH) {
    if (Mouse.isPressed(MOUSE_LEFT)) Mouse.release(MOUSE_LEFT);
    return;
  }

  // click: press while contracted, release when relaxed
  // (two thresholds stop the button flickering on and off)
  if (clickEnv > CLICK_ON && !Mouse.isPressed(MOUSE_LEFT)) {
    Mouse.press(MOUSE_LEFT);
  }
  if (clickEnv < CLICK_OFF && Mouse.isPressed(MOUSE_LEFT)) {
    Mouse.release(MOUSE_LEFT);
  }
}
