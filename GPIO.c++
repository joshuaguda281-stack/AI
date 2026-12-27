pinMode(27, INPUT);
pinMode(14, OUTPUT);

int state = digitalRead(27);
digitalWrite(14, HIGH);
pinMode(27, INPUT_PULLUP);