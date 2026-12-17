// Proyecto 10: Mini estación de clima OLED
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

Adafruit_SSD1306 pantalla(128, 64, &Wire, -1);
DHT dht(4, DHT22);   // Wokwi: DHT22 (en tu placa real usa DHT11)   // DATA en D4

void setup() {
  dht.begin();
  pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  pantalla.setTextColor(SSD1306_WHITE);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  pantalla.clearDisplay();
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);
  pantalla.print("Mi estacion de clima");
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 20);
  pantalla.print(t, 1);
  pantalla.print(" C");
  pantalla.setCursor(0, 44);
  pantalla.print(h, 0);
  pantalla.print(" %");
  pantalla.display();
  delay(2000);
}
