/*
  Smart Security Alarm
  Alarm = A AND (D OR W)

  Wiring:
    A (armed switch)   -> GPIO 27  (INPUT_PULLUP, to GND when pressed)
    D (door sensor)    -> GPIO 26  (INPUT_PULLUP, switch to GND = open)
    W (window sensor)  -> GPIO 25  (INPUT_PULLUP, switch to GND = open)
    Alarm output       -> GPIO 14  -> 1k resistor -> NPN base (2N2222)
                                      emitter -> GND, collector -> siren(-)
                                      siren(+) -> +12V, flyback diode across siren
                                      motor/siren supply GND common with ESP32 GND
*/

const uint8_t PIN_ARMED  = 27;
const uint8_t PIN_DOOR   = 26;
const uint8_t PIN_WINDOW = 25;
const uint8_t PIN_ALARM  = 14;

bool lastAlarmState = false;

void setup() {
  Serial.begin(115200);

  pinMode(PIN_ARMED,  INPUT_PULLUP);
  pinMode(PIN_DOOR,   INPUT_PULLUP);
  pinMode(PIN_WINDOW, INPUT_PULLUP);
  pinMode(PIN_ALARM,  OUTPUT);
  digitalWrite(PIN_ALARM, LOW);

  Serial.println("Alarm system ready");
}

void loop() {
  // --- Read raw pins -------------------------------------------
  // INPUT_PULLUP: reading LOW means the switch is closed to GND.
  // We invert so that 1 = "armed" / "open" (breach), matching the truth table.
  bool armed  = (digitalRead(PIN_ARMED)  == LOW);
  bool door   = (digitalRead(PIN_DOOR)   == LOW);
  bool window = (digitalRead(PIN_WINDOW) == LOW);

  // --- Debounce: simple 30 ms confirmation ---------------------
  static uint32_t lastDebounce = 0;
  if (millis() - lastDebounce >= 30) {
    lastDebounce = millis();

    // --- The Boolean logic -------------------------------------
    // Alarm = A AND (D OR W)
    bool alarm = armed && (door || window);

    // --- Drive the output --------------------------------------
    digitalWrite(PIN_ALARM, alarm ? HIGH : LOW);

    // --- Report only on state change ---------------------------
    if (alarm != lastAlarmState) {
      lastAlarmState = alarm;
      Serial.println(alarm
        ? "!! ALARM TRIGGERED !!"
        : "Alarm cleared");

      if (alarm) {
        Serial.print("  Armed=");   Serial.print(armed);
        Serial.print("  Door=");    Serial.print(door);
        Serial.print("  Window=");  Serial.print(window);
      }
    }
  }

  delay(5);  // small yield so the loop is not a tight spin
}