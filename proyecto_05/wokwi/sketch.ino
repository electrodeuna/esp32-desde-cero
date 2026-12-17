// Proyecto 05: Luz nocturna automática
const int LDR = 35;       // D35
const int LED = 2;        // D2
const int UMBRAL = 1500;  // ajusta según tu luz

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // Wokwi: su módulo LDR da valores invertidos (más luz = más bajo),
  // por eso se resta de 4095. En tu circuito real usa analogRead(LDR) directo.
  int luz = 4095 - analogRead(LDR);  // más luz = más alto
  Serial.println(luz);
  if (luz < UMBRAL) {
    digitalWrite(LED, HIGH);  // oscuro: enciende
  } else {
    digitalWrite(LED, LOW);
  }
  delay(200);
}
