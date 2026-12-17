// Proyecto 04: Regulador de brillo
const int POT = 34;   // D34
const int LED = 2;    // D2

void setup() {
  Serial.begin(115200);
}

void loop() {
  int lectura = analogRead(POT);  // 0 a 4095
  int brillo = map(lectura, 0, 4095, 0, 255);
  analogWrite(LED, brillo);       // PWM
  Serial.println(lectura);
  delay(20);
}
