// Proyecto 02: Semáforo
const int ROJO = 27;
const int AMARILLO = 26;
const int VERDE = 25;

void setup() {
  pinMode(ROJO, OUTPUT);
  pinMode(AMARILLO, OUTPUT);
  pinMode(VERDE, OUTPUT);
}

// Enciende un LED "ms" milisegundos
void luz(int pin, int ms) {
  digitalWrite(pin, HIGH);
  delay(ms);
  digitalWrite(pin, LOW);
}

void loop() {
  luz(ROJO, 5000);
  luz(VERDE, 4000);
  luz(AMARILLO, 1000);
}
