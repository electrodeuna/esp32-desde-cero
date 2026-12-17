// Proyecto 09: Servo con potenciómetro
#include <ESP32Servo.h>

Servo servo;
const int POT = 34;     // D34
const int SERVO = 13;   // D13

void setup() {
  servo.attach(SERVO);
}

void loop() {
  int lectura = analogRead(POT);   // 0 a 4095
  int angulo = map(lectura, 0, 4095, 0, 180);
  servo.write(angulo);
  delay(15);
}
