// Proyecto 13: Clima en una página web
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* RED = "Wokwi-GUEST";
const char* CLAVE = "";
DHT dht(4, DHT22);   // Wokwi: DHT22 (en tu placa real usa DHT11)   // DATA en D4
WebServer server(80);

void pagina() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  String html = "<meta http-equiv='refresh' content='5'>";
  html += "<meta name='viewport' content='width=device-width'>";
  html += "<h1>Clima en casa</h1>";
  html += "<h2>Temperatura: " + String(t, 1) + " &deg;C</h2>";
  html += "<h2>Humedad: " + String(h, 0) + " %</h2>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());   // abre esta IP
  server.on("/", pagina);
  server.begin();
}

void loop() {
  server.handleClient();
}
