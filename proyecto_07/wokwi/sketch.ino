// Proyecto 07: Alarma con sensor PIR
const int PIR = 27;     // D27
const int BUZZER = 26;  // D26

void setup() {
  pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(115200);
  Serial.println("Calibrando PIR...");
  delay(3000);          // real: 30000 (30 s para estabilizar)
}

void loop() {
  if (digitalRead(PIR) == HIGH) {
    Serial.println("¡Movimiento!");
    for (int i = 0; i < 5; i++) {
      digitalWrite(BUZZER, HIGH);
      delay(200);
      digitalWrite(BUZZER, LOW);
      delay(200);
    }
  }
  delay(100);
}
