// Proyecto 15: Riego automático
const int SENSOR = 32;   // D32
const int RELE = 25;     // D25
const int SECO = 2500;   // ajusta con tu tierra

void setup() {
  pinMode(RELE, OUTPUT);
  digitalWrite(RELE, HIGH);   // relé apagado
  Serial.begin(115200);
}

void loop() {
  int humedad = analogRead(SENSOR);   // seco = más alto
  Serial.println(humedad);
  if (humedad > SECO) {
    digitalWrite(RELE, LOW);    // bomba encendida
    delay(3000);                // riega 3 s
    digitalWrite(RELE, HIGH);   // bomba apagada
    delay(60000);               // espera 1 min
  }
  delay(1000);
}
