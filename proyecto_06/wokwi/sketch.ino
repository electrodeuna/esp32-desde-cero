// Proyecto 06: Termómetro digital
#include <DHT.h>

DHT dht(4, DHT22);   // Wokwi: DHT22 (en tu placa real usa DHT11)   // DATA en D4

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    Serial.println("Error leyendo el DHT11");
  } else {
    Serial.print("Temperatura: ");
    Serial.print(t);
    Serial.print(" °C  Humedad: ");
    Serial.print(h);
    Serial.println(" %");
  }
  delay(2000);
}
