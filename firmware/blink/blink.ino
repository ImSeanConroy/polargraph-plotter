bool blinking = false;
unsigned long lastToggle = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "ON")         { blinking = false; digitalWrite(LED_BUILTIN, HIGH); Serial.println("ok"); }
    else if (cmd == "OFF")   { blinking = false; digitalWrite(LED_BUILTIN, LOW);  Serial.println("ok"); }
    else if (cmd == "BLINK") { blinking = true;  Serial.println("ok"); }
    else                     { Serial.println("error"); }
  }

  if (blinking && millis() - lastToggle >= 500) {
    lastToggle = millis();
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  }
}