// Proyecto 03: Botón y LED
const int BOTON = 4;   // D4
const int LED = 2;     // D2

void setup() {
  pinMode(BOTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  // Presionado = LOW
  if (digitalRead(BOTON) == LOW) {
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
}
