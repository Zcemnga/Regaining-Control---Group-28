/*
  Signal viewer: shows the EMG signal on the Serial Plotter
  so you can choose the thresholds for the mouse code.

  1. Upload, then open Tools > Serial Plotter at 115200 baud.
  2. Change PIN to A0, A1, A2, A3 or A4 to look at each channel.
  No mouse commands: this code never moves the cursor.
*/

const int PIN = A0;            // channel to look at

float env = 0;                 // smoothed EMG (envelope)
unsigned long lastSample = 0;
int count = 0;

void setup() {
  Serial.begin(115200);
  lastSample = micros();
}

void loop() {
  // one sample every 1000 us (1 kHz)
  if (micros() - lastSample < 1000) return;
  lastSample += 1000;

  int x = analogRead(PIN);            // 0-1023
  env = env + (x - env) / 64.0;       // one-line moving average

  // print every 10 ms: raw signal and envelope
  count = count + 1;
  if (count < 10) return;
  count = 0;
  Serial.print("raw:");
  Serial.print(x);
  Serial.print(",envelope:");
  Serial.println(env);
}
