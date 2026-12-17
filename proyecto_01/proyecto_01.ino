// Proyecto 01 - LED parpadeante
const int LED = 2;   // D2 = GPIO 2

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);  // enciende
  delay(1000);              // espera 1 s
  digitalWrite(LED, LOW);   // apaga
  delay(1000);
}
