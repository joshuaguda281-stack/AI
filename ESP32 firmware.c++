const int MOISTURE_PIN = 34;
const int PUMP_PIN = 14;
const int LED_PIN = 2;

const int DRY_RAW = 3000;
const int WET_RAW = 1200;

bool pumpOn = false;

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  pinMode(MOISTURE_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  int raw = analogRead(MOISTURE_PIN);

  int moisture = map(
    raw, DRY_RAW, WET_RAW, 0, 100
  );

  moisture = constrain(moisture, 0, 100);

  if (moisture < 30) {
    pumpOn = true;
  }
  else if (moisture > 60) {
    pumpOn = false;
  }

  digitalWrite(PUMP_PIN, pumpOn ? HIGH : LOW);
  digitalWrite(LED_PIN, pumpOn ? HIGH : LOW);

  Serial.print("Moisture: ");
  Serial.print(moisture);
  Serial.print("% | Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  delay(1000);
}