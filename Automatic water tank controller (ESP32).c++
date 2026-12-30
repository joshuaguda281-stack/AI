const int TRIG_PIN   = 5;
const int ECHO_PIN   = 18;
const int PUMP_PIN   = 26;
const int SOURCE_PIN = 27;   // float switch: LOW = empty (to GND)

const float LEVEL_LOW  = 20.0;   // %
const float LEVEL_HIGH = 90.0;   // %

unsigned long lastRead = 0;
unsigned long pumpOffTime = 0;
const unsigned long MIN_OFF_TIME = 10000;   // ms — anti-cycling delay

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(SOURCE_PIN, INPUT_PULLUP);
  digitalWrite(PUMP_PIN, LOW);          // pump OFF at boot
  pumpOffTime = millis();
  Serial.println("Tank controller started");
}

float readTankLevel() {
  // HC-SR04: send 10 us pulse, measure echo
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30 ms timeout
  float distanceCm = duration * 0.0343 / 2.0;
  // Example: tank depth 200 cm
  float level = 100.0 - (distanceCm / 200.0) * 100.0;
  return constrain(level, 0.0, 100.0);
}

void loop() {
  if (millis() - lastRead >= 500) {
    lastRead = millis();

    float level = readTankLevel();
    bool sourceEmpty = (digitalRead(SOURCE_PIN) == LOW);   // float open

    Serial.printf("Tank: %.1f %% | Source: %s | Pump: %s\n",
                  level,
                  sourceEmpty ? "EMPTY" : "OK",
                  digitalRead(PUMP_PIN) ? "ON" : "OFF");

    bool pumpOn = digitalRead(PUMP_PIN);

    if (sourceEmpty) {
      digitalWrite(PUMP_PIN, LOW);                 // dry-run protection
      pumpOffTime = millis();
    }
    else if (level <= LEVEL_LOW && !pumpOn &&
             millis() - pumpOffTime >= MIN_OFF_TIME) {
      digitalWrite(PUMP_PIN, HIGH);                // start pump
      Serial.println(">> Pump STARTED");
    }
    else if (level >= LEVEL_HIGH && pumpOn) {
      digitalWrite(PUMP_PIN, LOW);                 // stop pump
      pumpOffTime = millis();
      Serial.println(">> Pump STOPPED (tank full)");
    }
  }
}