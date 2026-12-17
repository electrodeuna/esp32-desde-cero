// Proyecto 11: LED desde el celular
#include <WiFi.h>
#include <WebServer.h>

const char* RED = "TU_WIFI";
const char* CLAVE = "TU_CLAVE";
const int LED = 2;
WebServer server(80);

void pagina() {
  String html = "<meta name='viewport' content='width=device-width'>";
  html += "<h1>Mi ESP32</h1>";
  html += "<a href='/on'><button>ENCENDER</button></a> ";
  html += "<a href='/off'><button>APAGAR</button></a>";
  server.send(200, "text/html", html);
}
void encender() { digitalWrite(LED, HIGH); pagina(); }
void apagar() { digitalWrite(LED, LOW); pagina(); }

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(RED, CLAVE);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());   // abre esta IP
  server.on("/", pagina);
  server.on("/on", encender);
  server.on("/off", apagar);
  server.begin();
}

void loop() {
  server.handleClient();
}
