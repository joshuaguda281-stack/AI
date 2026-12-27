const int SENSOR = 34;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  int reading = analogRead(SENSOR);
  Serial.println(reading);
  delay(500);
}