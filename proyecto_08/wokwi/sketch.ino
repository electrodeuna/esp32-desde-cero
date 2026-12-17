// Proyecto 08: Sensor de estacionamiento
const int TRIG = 19;    // D19
const int ECHO = 18;    // D18 (con divisor)
const int BUZZER = 26;  // D26

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(115200);
}

float medirCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  return t * 0.0343 / 2;
}

void loop() {
  float cm = medirCm();
  Serial.println(cm);
  if (cm > 0 && cm < 50) {
    int pausa = map(cm, 0, 50, 50, 500);
    digitalWrite(BUZZER, HIGH);
    delay(50);
    digitalWrite(BUZZER, LOW);
    delay(pausa);         // más cerca = más rápido
  } else {
    delay(200);
  }
}
