unsigned long previous = 0;
const long interval = 5000;

void loop() {
  // ... run control logic, read sensors, handle serial ...

  if (millis() - previous >= interval) {
    previous += interval;   // keeps timing accurate, avoids drift
    // do the 5-second task
  }
}